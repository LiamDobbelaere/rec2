/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GL_SBUFFER_H
#define GL_SBUFFER_H

#include "types.h"

#include "c2_hooks.h"

void C2_HOOK_CDECL BufferStoredGLClearTemplate(void);

br_buffer_stored_glrend* C2_HOOK_CDECL BufferStoredGLAllocate(br_primitive_library_glrend* plib, br_token use, br_device_pixelmap* pm, br_token_value* tv);

void C2_HOOK_CDECL _M_br_buffer_stored_glrend_free(br_buffer_stored_glrend* self);

br_token C2_HOOK_CDECL _M_br_buffer_stored_glrend_type(br_buffer_stored_glrend* self);

br_boolean C2_HOOK_CDECL _M_br_buffer_stored_glrend_isType(br_buffer_stored_glrend* self, br_token t);

br_int_32 C2_HOOK_CDECL _M_br_buffer_stored_glrend_space(br_buffer_stored_glrend* self);

br_tv_template* C2_HOOK_CDECL _M_br_buffer_stored_glrend_templateQuery(br_buffer_stored_glrend* self);

br_error C2_HOOK_CDECL _M_br_buffer_stored_glrend_update(br_buffer_stored_glrend* self, br_device_pixelmap* pm, br_token_value* tv);

#endif /* GL_SBUFFER_H */