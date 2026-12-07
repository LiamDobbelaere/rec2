/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GL_OUTFCTY_H
#define GL_OUTFCTY_H

#include "types.h"

#include "c2_hooks.h"

br_uint_32 C2_HOOK_CDECL OutputFacilityGLInitialise(br_device_glrend* dev);

void C2_HOOK_CDECL _M_br_output_facility_glrend_free(br_output_facility_glrend* self);

br_token C2_HOOK_CDECL _M_br_output_facility_glrend_type(br_output_facility_glrend* self);

br_boolean C2_HOOK_CDECL _M_br_output_facility_glrend_isType(br_output_facility_glrend* self, br_token t);

br_int_32 C2_HOOK_CDECL _M_br_output_facility_glrend_space(br_output_facility_glrend* self);

struct br_tv_template * C2_HOOK_CDECL _M_br_output_facility_glrend_queryTemplate(br_output_facility_glrend* self);

br_error C2_HOOK_CDECL _M_br_output_facility_glrend_validSource(br_output_facility_glrend* self, br_boolean *bp, br_object *h);

br_error C2_HOOK_CDECL _M_br_output_facility_glrend_pixelmapNew(br_output_facility_glrend* self, br_device_pixelmap **ppmap, br_token_value *tv);

br_error C2_HOOK_CDECL _M_br_output_facility_glrend_clutNew(br_output_facility_glrend* self, br_device_clut **pclut, br_token_value *tv);

void * C2_HOOK_CDECL _M_br_output_facility_glrend_listQuery(br_output_facility_glrend* self);


#endif /* GL_OUTFCTY_H */