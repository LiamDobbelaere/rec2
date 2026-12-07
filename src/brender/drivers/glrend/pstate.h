/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GL_PSTATE_H
#define GL_PSTATE_H

#include "types.h"

#include "c2_hooks.h"

br_primitive_state_glrend* C2_HOOK_CDECL PrimitiveStateGLAllocate(br_primitive_library_glrend* plib);

void C2_HOOK_CDECL PrimitiveStateGLClearTemplates(void);


void C2_HOOK_CDECL _M_br_primitive_state_glrend_free(br_primitive_state_glrend* self);

br_token C2_HOOK_CDECL _M_br_primitive_state_glrend_type(br_primitive_state_glrend* self);

br_boolean C2_HOOK_CDECL _M_br_primitive_state_glrend_isType(br_primitive_state_glrend* self, br_token t);

br_int_32 C2_HOOK_CDECL _M_br_primitive_state_glrend_space(br_primitive_state_glrend *self);

br_tv_template * C2_HOOK_CDECL _M_br_primitive_state_glrend_templateQuery(br_primitive_state_glrend* self);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partSet(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_token t, br_uint_32 value);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partSetMany(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_token_value* tv, br_int_32* pcount);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQuery(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_uint_32* pvalue, br_token t);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryBuffer(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_uint_32* pvalue, br_uint_32 *buffer, br_size_t buffer_size, br_token t);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryMany(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_token_value* tv, void* extra, br_size_t extra_size, br_int_32* pcount);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryManySize(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_size_t* pextra_size, br_token_value* tv);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryAll(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_token_value* buffer, br_size_t buffer_size);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryAllSize(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_size_t* psize);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partIndexQuery(br_primitive_state_glrend* self, br_token part, br_int_32* pnindex);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_stateDefault(br_primitive_state_glrend* self, br_uint_32 mask);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_stateCopy(br_primitive_state_glrend *self, br_primitive_state_glrend *source, br_uint_32 mask);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryCapability(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_token_value* buffer, br_size_t buffer_size);

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_stateQueryPerformance(br_primitive_state_glrend* self, br_fixed_lu* speed);

#endif /* GL_PSTATE_H */