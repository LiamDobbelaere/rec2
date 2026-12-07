/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "device.h"
#include "outfcty.h"
#include "plib.h"

br_device *C2_HOOK_CDECL BrDrv1GLRendBegin(const char *arguments) {
    br_device_glrend *device = &DriverDeviceGL;

    if (DeviceGLInitialise(device) != 0) {
        return NULL;
    }
    if (PrimitiveLibraryGLInitialise(&PrimitiveLibraryGL, device) != 0
        || OutputFacilityGLInitialise(device) == 0) {
        device->dispatch->_free((br_object *)device);
        return NULL;
    }
    return (br_device *)device;
}
