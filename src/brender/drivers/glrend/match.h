/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GLREND_MATCH_H
#define GLREND_MATCH_H

#include "types.h"

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_renderBegin(br_primitive_state_glrend *self,
    brp_block **block, br_boolean *block_changed, br_boolean *ranges_changed, br_boolean no_render, br_token type);
br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_renderEnd(br_primitive_state_glrend *self, brp_block *block);
br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_rangesQueryF(br_primitive_state_glrend *self,
    br_float *offset, br_float *scale, br_int_32 max_comp);
br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_rangesQueryX(br_primitive_state_glrend *self,
    br_fixed_ls *offset, br_fixed_ls *scale, br_int_32 max_comp);

#endif
