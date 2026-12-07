/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GLREND_DEVPIXMP_H
#define GLREND_DEVPIXMP_H

#include "types.h"

br_error C2_HOOK_CDECL DevicePixelmapGLAllocateMode(br_device_glrend *dev,
    br_output_facility_glrend *facility, br_device_pixelmap **newpm, br_token_value *tv);

#endif
