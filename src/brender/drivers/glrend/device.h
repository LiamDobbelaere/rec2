/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GL_DEVICE_H
#define GL_DEVICE_H

#include "types.h"

#include "c2_hooks.h"

extern br_device_glrend DriverDeviceGL;

br_error C2_HOOK_CDECL DeviceGLInitialise(br_device_glrend* self);

void C2_HOOK_CDECL _M_br_device_glrend_free(br_device* self);

br_token C2_HOOK_CDECL _M_br_device_glrend_type(br_device* self);

br_boolean C2_HOOK_CDECL _M_br_device_glrend_isType(br_device* self, br_token t);

br_int_32 C2_HOOK_CDECL _M_br_device_glrend_space(br_device *self);

br_tv_template* C2_HOOK_CDECL _M_br_device_glrend_templateQuery(br_device* self);

void* C2_HOOK_CDECL _M_br_device_glrend_listQuery(br_device* self);

#endif /* GL_DEVICE_H */