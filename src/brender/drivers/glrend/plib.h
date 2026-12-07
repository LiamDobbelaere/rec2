/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GL_PLIB_H
#define GL_PLIB_H

#include "types.h"

#include "c2_hooks.h"

extern br_primitive_library_glrend PrimitiveLibraryGL;

extern br_token PrimPartsGLTokens[3];

br_error C2_HOOK_CDECL PrimitiveLibraryGLInitialise(br_primitive_library_glrend* self, br_device_glrend* dev);

void C2_HOOK_CDECL _M_br_primitive_glrend_library_free(br_primitive_library_glrend* self);

br_token C2_HOOK_CDECL _M_br_primitive_glrend_library_type(br_primitive_library_glrend* self);

br_boolean C2_HOOK_CDECL _M_br_primitive_glrend_library_isType(br_primitive_library_glrend* self, br_token t);

br_int_32 C2_HOOK_CDECL _M_br_primitive_glrend_library_space(br_primitive_library_glrend* self);

struct br_tv_template* C2_HOOK_CDECL _M_br_primitive_glrend_library_templateQuery(br_primitive_library_glrend* self);

void * C2_HOOK_CDECL _M_br_primitive_glrend_library_listQuery(br_primitive_library_glrend* self);

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_stateNew(br_primitive_library_glrend* self, br_primitive_state_glrend **rps);

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_bufferStoredNew(br_primitive_library_glrend* self, br_buffer_stored_glrend **psm, br_token use, br_device_pixelmap *pm, br_token_value *tv);

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_bufferStoredAvail(br_primitive_library_glrend* self, br_int_32 *space, br_token use, br_token_value *tv);

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_flush(br_primitive_library_glrend* self, br_boolean wait);

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_synchronise(br_primitive_library_glrend* self, br_token sync_type, br_boolean block);

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_mask( br_primitive_library_glrend* self, br_uint_32 *mask, br_token *parts, int n_parts);


#endif /* GL_PLIB_H */