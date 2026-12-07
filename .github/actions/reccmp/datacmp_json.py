#!/usr/bin/env python3
"""Run reccmp's datacmp for one target, store the result as JSON and compare it with an earlier one.

    python datacmp_json.py --target TARGET --json TARGET-data.json
    python datacmp_json.py --target TARGET --json TARGET-data.json --baseline old.json

reccmp-datacmp only prints a table and exits 1 as soon as any variable differs, so it cannot tell
a pull request's new mismatches from the ones the main branch already has. This script runs the
same comparison (reccmp's Compare and VariableComparator), puts every mismatching member in a
category, and with --baseline reports mismatches that are new (NEW) or gone (FIXED):

    value        scalar member differs (wrong initialiser, type or layout)
    pointer      both sides point at known, different entities
    bss          initialised in one binary, uninitialised (.bss) in the other
    error        datacmp could not read the variable
    placeholder  the original points at an annotated entity, ours is NULL
    unannotated  a side points into the middle of an entity or at an unknown address
                 (an annotation is missing for that target)
    string       both sides point at equal string literals that reccmp did not pair
    same         the raw bytes are identical (a pointer-typed member holding a plain value)
    intptr       an integer member holding the address of the same paired entity in both
    raw          no type information (static variable), raw byte compare

Exit code: 0 when no NEW mismatch of a --fail-on category was found (always 0 without a
baseline), 1 when one was, 2 when the comparison could not run (e.g. an unsupported reccmp).
"""
import argparse
import json
import os
import re
import struct
import sys
from importlib import metadata

ALL_CATS = ('value', 'pointer', 'bss', 'error', 'placeholder', 'unannotated', 'string', 'same', 'intptr', 'raw')
DEFAULT_FAIL_ON = 'value,pointer,bss,error'
STRING_RE = re.compile(r'^Pointer to (".*") \(STRING\)$', re.S)
INNER_RE = re.compile(r'\+\d+ \(OFFSET\)$')


def u32(img, addr):
    try:
        return struct.unpack('<I', bytes(img.read(addr, 4)))[0]
    except Exception:  # pylint: disable=broad-except
        return None


def classify(cmp, item, c):
    orig, recomp = c.values
    if orig == '(uninitialized)' or recomp == '(uninitialized)':
        return 'bss'
    if item.raw_only:
        return 'raw'
    ptr = orig.startswith(('Pointer to', 'Unknown pointer')) or recomp.startswith(('Pointer to', 'Unknown pointer'))
    if ptr:
        a = u32(cmp.orig_bin, item.orig_addr + c.offset)
        b = u32(cmp.recomp_bin, item.recomp_addr + c.offset)
        if a is not None and a == b:
            return 'same'
    sa, sb = STRING_RE.match(orig), STRING_RE.match(recomp)
    if sa and sb and sa.group(1) == sb.group(1):
        return 'string'
    if orig.startswith('Unknown pointer') or recomp.startswith('Unknown pointer'):
        return 'unannotated'
    # reccmp names the nearest entity before an unannotated address and adds the offset
    # ("gFoo[12] (OFFSET)", "Bar+96 (OFFSET)").
    if orig.endswith('(OFFSET)') != recomp.endswith('(OFFSET)') or INNER_RE.search(orig) or INNER_RE.search(recomp):
        return 'unannotated'
    if recomp == 'nullptr' and orig.startswith('Pointer to'):
        return 'placeholder'
    if ptr or 'nullptr' in (orig, recomp):
        return 'pointer'
    if orig == recomp:
        # Equal display but marked as a mismatch: initialised in one binary only.
        return 'bss'
    if orig.isdigit() and recomp.isdigit():
        a, b = int(orig), int(recomp)
        if a and b and (cmp.db.is_match(a, b) or cmp.is_pointer_match_to_offset(a, b)):
            return 'intptr'
    return 'value'


def compare_target(target):
    """As reccmp.tools.datacmp.do_the_comparison, but keeps the comparator for classify()."""
    # pylint: disable=import-outside-toplevel
    from reccmp.compare import Compare
    from reccmp.compare.variables import VariableComparator
    compare = Compare.from_target(target)
    cmp = VariableComparator(db=compare._db, types=compare.types,  # pylint: disable=protected-access
                             orig_bin=compare.orig_bin, recomp_bin=compare.recomp_bin)
    out = []
    for var in compare.get_variables():
        if var.name in target.report_config.ignore_variables:
            continue
        item = cmp.compare_variable(var)
        if item.result.name == 'MATCH':
            out.append({'name': item.name, 'result': 'MATCH'})
            continue
        rec = {
            'name': item.name,
            'orig': '0x%x' % item.orig_addr,
            'recomp': '0x%x' % item.recomp_addr,
            'result': item.result.name,
            'members': [],
        }
        if item.error is not None:
            rec['error'] = item.error
        bss = None
        for c in item.compared:
            if c.match:
                continue
            m = {
                'offset': c.offset,
                'name': c.name or '',
                'orig': c.values[0],
                'recomp': c.values[1],
                'category': classify(cmp, item, c),
            }
            if m['category'] == 'bss':
                # A variable that is .bss on one side mismatches in every member: keep one entry.
                if bss is not None:
                    bss['count'] += 1
                    continue
                bss = m
                m['name'] = '<bss>'
                m['count'] = 1
            rec['members'].append(m)
        out.append(rec)
    return out


def mismatches(variables):
    """(variable, member) -> member record for every mismatch."""
    k = {}
    for r in variables:
        if r['result'] == 'ERROR':
            k[(r['name'], '<error>')] = {'category': 'error', 'orig': r.get('error', ''), 'recomp': ''}
        for m in r.get('members', []):
            k[(r['name'], m['name'] or '+0x%x' % m['offset'])] = m
    return k


def in_order(keys, detail):
    """Sort by variable name, then by member offset."""
    return sorted(keys, key=lambda k: (k[0], detail[k].get('offset', -1), k[1]))


def short(s, n=60):
    s = ' '.join(str(s).split())
    return s if len(s) <= n else s[:n - 3] + '...'


def group_lines(tag, keys, detail):
    """One line per variable: the first member in full, the rest as counts per category."""
    by_var = {}
    for k in keys:
        by_var.setdefault(k[0], []).append(k)
    lines = []
    for var, ks in sorted(by_var.items()):  # keys are already in member order per variable
        m = detail[ks[0]]
        line = '%-5s %s %s [%s]: original %s, ours %s' % (
            tag, var, ks[0][1], m['category'], short(m['orig']), short(m['recomp']))
        if m.get('count', 1) > 1:
            line += ' (%d members)' % m['count']
        if len(ks) > 1:
            cats = {}
            for k in ks[1:]:
                cats[detail[k]['category']] = cats.get(detail[k]['category'], 0) + detail[k].get('count', 1)
            line += ' (+%d more: %s)' % (sum(cats.values()), ', '.join('%s=%d' % kv for kv in sorted(cats.items())))
        lines.append(line)
    return lines


def main():
    # pylint: disable=import-outside-toplevel
    try:
        from reccmp.project.detect import argparse_add_project_target_args, argparse_parse_project_target
    except ImportError as ex:
        print('datacmp: cannot import reccmp (%s)' % ex)
        return 2
    p = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    argparse_add_project_target_args(p)
    p.add_argument('--json', help='write the result here')
    p.add_argument('--baseline', help='earlier JSON written by this script (missing file: report only)')
    p.add_argument('--fail-on', default=DEFAULT_FAIL_ON,
                   help='comma-separated categories whose new mismatches fail (default: %(default)s)')
    p.add_argument('--ignore', action='append', default=[],
                   help='regex of variable names never to fail on; may repeat')
    p.add_argument('--max-lines', type=int, default=30,
                   help='NEW/FIXED/note lines to print, one per variable (default: %(default)s)')
    a = p.parse_args()
    fail_on = {c.strip() for c in a.fail_on.split(',') if c.strip()}
    unknown = fail_on - set(ALL_CATS)
    if unknown:
        p.error('unknown --fail-on categories: %s' % ', '.join(sorted(unknown)))
    target = argparse_parse_project_target(a)

    try:
        records = compare_target(target)
    except Exception as ex:  # pylint: disable=broad-except
        # Most likely a reccmp release that changed the (partly private) API used above.
        print('datacmp: comparison failed (%s: %s)' % (type(ex).__name__, ex))
        return 2

    summary = {'variables': len(records)}
    for res in ('MATCH', 'DIFF', 'WARN', 'ERROR'):
        summary[res.lower()] = sum(1 for r in records if r['result'] == res)
    cats = {}
    for r in records:
        for m in r.get('members', []):
            cats[m['category']] = cats.get(m['category'], 0) + m.get('count', 1)
    summary['mismatching_members'] = cats
    try:
        reccmp_version = metadata.version('reccmp')
    except metadata.PackageNotFoundError:
        reccmp_version = 'unknown'
    doc = {'version': 1, 'reccmp': reccmp_version, 'target': a.target, 'summary': summary,
           'variables': [r for r in records if r['result'] != 'MATCH']}
    if a.json:
        with open(a.json, 'w', encoding='utf-8') as f:
            json.dump(doc, f, separators=(',', ':'))

    print('%s: %d variables, %d match, %d diff, %d warn (raw), %d error' % (
        a.target, summary['variables'], summary['match'], summary['diff'], summary['warn'], summary['error']))
    print('mismatching members: ' + (', '.join('%s=%d' % kv for kv in sorted(cats.items())) or 'none'))

    if not a.baseline:
        return 0
    if not os.path.isfile(a.baseline):
        print('no baseline: report only')
        return 0
    with open(a.baseline, encoding='utf-8') as f:
        base = json.load(f)

    ign = [re.compile(x) for x in a.ignore]
    now, before = mismatches(doc['variables']), mismatches(base['variables'])
    new = [k for k in now if k not in before]
    fixed = [k for k in before if k not in now]
    failing = in_order([k for k in new if now[k]['category'] in fail_on and not any(i.fullmatch(k[0]) for i in ign)], now)
    notes = in_order(set(new) - set(failing), now)
    fixed = in_order(fixed, before)
    print('vs baseline: %d new (%d in %s), %d fixed, %d known' % (
        len(new), len(failing), ','.join(sorted(fail_on)) or '-', len(fixed), len(now) - len(new)))
    strict = base.get('reccmp') == reccmp_version
    if not strict:
        # Another reccmp release can classify or display members differently.
        print('baseline was made with reccmp %s, this is %s: not failing' % (base.get('reccmp', 'unknown'), reccmp_version))

    lines = group_lines('NEW', failing, now) + group_lines('FIXED', fixed, before) + group_lines('note', notes, now)
    for line in lines[:a.max_lines]:
        print(line)
    if len(lines) > a.max_lines:
        print('... and %d more variables' % (len(lines) - a.max_lines))
    return 1 if failing and strict else 0


if __name__ == '__main__':
    sys.exit(main())
