/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "devclut.h"

#include "core/fw/object.h"
#include "core/fw/resource.h"
#include "device.h"
#include "object.h"

#include "c2_string.h"

br_device_clut_dispatch deviceGLClutDispatch = {
    NULL,
    NULL,
    NULL,
    NULL,
    (void*)_M_br_device_clut_glrend_free,
    (void*)_M_br_object_glrend_identifier,
    (void*)_M_br_device_clut_glrend_type,
    (void*)_M_br_device_clut_glrend_isType,
    (void*)_M_br_object_glrend_device,
    (void*)_M_br_device_clut_glrend_space,

    (void*)_M_br_device_clut_glrend_queryTemplate,
    _M_br_object_query,
    (void*)_M_br_object_queryBuffer,
    _M_br_object_queryMany,
    _M_br_object_queryManySize,
    _M_br_object_queryAll,
    _M_br_object_queryAllSize,

    (void*)_M_br_device_clut_glrend_entrySet,
    (void*)_M_br_device_clut_glrend_entryQuery,
    (void*)_M_br_device_clut_glrend_entrySetMany,
    (void*)_M_br_device_clut_glrend_entryQueryMany,
};

br_tv_template_entry deviceGLClutTemplateEntries[] = {
    { BRT_IDENTIFIER_CSTR,  0,  offsetof(br_device_clut_glrend, identifier),   0x5,    0x3, },
};

br_tv_template deviceGLClutTemplate = {
    BR_ASIZE(deviceGLClutTemplateEntries),
    deviceGLClutTemplateEntries,
};

br_device_clut_glrend* C2_HOOK_CDECL DeviceClutGLAllocate(br_device_glrend* dev, const char* identifier) {
    br_device_clut_glrend* self;
    int i;

    memset(&deviceGLClutTemplate, 0, sizeof(deviceGLClutTemplate));
    deviceGLClutTemplate.n_entries = BR_ASIZE(deviceGLClutTemplateEntries);
    deviceGLClutTemplate.entries = deviceGLClutTemplateEntries;


    self = BrResAllocate(dev->res, sizeof(br_device_clut_glrend), BR_MEMORY_OBJECT);

    self->dispatch = &deviceGLClutDispatch;
    if (identifier != NULL) {
        self->identifier = identifier;
    }

    for (i = 0; i < CLUT_SIZE; i++) {
        self->entries[i] = BR_COLOUR_RGB(i, i, i);
    }

    dev->dispatch->_addFront((br_object_container*)dev, (br_object*)self);

    return self;
}

void C2_HOOK_CDECL _M_br_device_clut_glrend_free(br_device_clut* self) {
    br_device_clut_glrend* clut = (br_device_clut_glrend*)self;
    br_device_glrend* dev = (br_device_glrend*)clut->dispatch->_device((br_object*)clut);
    dev->dispatch->_remove((br_object_container*)clut->dispatch->_device((br_object*)clut), (br_object*)self);
    BrResFreeNoCallback(self);
}

br_token C2_HOOK_CDECL _M_br_device_clut_glrend_type(br_device_clut *self) {
    return BRT_DEVICE_CLUT;
}

br_boolean C2_HOOK_CDECL _M_br_device_clut_glrend_isType(br_device_clut *self, br_token t) {
    return t == BRT_DEVICE_CLUT || t == BRT_OBJECT;
}

br_int_32 C2_HOOK_CDECL _M_br_device_clut_glrend_space(br_device_clut *self) {
    return sizeof(br_device_clut_glrend);
}

struct br_tv_template * C2_HOOK_CDECL _M_br_device_clut_glrend_queryTemplate(br_device_clut *self) {
    deviceGLClutTemplate.res = DriverDeviceGL.res;
    return &deviceGLClutTemplate;
}

br_error C2_HOOK_CDECL _M_br_device_clut_glrend_entrySet(br_device_clut *self, br_int_32 index, br_colour entry) {
    br_device_clut_glrend* clut = (br_device_clut_glrend*)self;
    if (index < 0 || index >= CLUT_SIZE) {
        return 0x1004;
    }
    if (clut->entries[index] != entry) {
        clut->entries[index] = entry;
        clut->palette_version++;
    }
    return 0;
}

br_error C2_HOOK_CDECL _M_br_device_clut_glrend_entryQuery(br_device_clut *self, br_colour *entry, br_int_32 index) {
    br_device_clut_glrend* clut = (br_device_clut_glrend*)self;
    if (index < 0 || index >= CLUT_SIZE) {
        return 0x1004;
    }
    *entry = clut->entries[index];
    return 0;
}

br_error C2_HOOK_CDECL _M_br_device_clut_glrend_entrySetMany(br_device_clut *self, br_int_32 index, br_int_32 count, br_colour *entries) {
    int i;
    br_device_clut_glrend* clut = (br_device_clut_glrend*)self;

    if (index < 0 || index >= CLUT_SIZE) {
        return 0x1004;
    }
    if (count < 0 || count > CLUT_SIZE - index) {
        return 0x1004;
    }
    if (count == 0 || memcmp(&clut->entries[index], entries, count * sizeof(*entries)) == 0) {
        return 0;
    }
    for( i = 0; i < count; i++) {
        clut->entries[index + i] = entries[i];
    }
    clut->palette_version++;
    return 0;
}

br_error C2_HOOK_CDECL _M_br_device_clut_glrend_entryQueryMany(br_device_clut *self, br_colour *entries, br_int_32 index, br_int_32 count) {
    int i;
    br_device_clut_glrend* clut = (br_device_clut_glrend*)self;

    if (index < 0 || index >= CLUT_SIZE) {
        return 0x1004;
    }
    if (count < 0 || count > CLUT_SIZE - index) {
        return 0x1004;
    }
    for (i=0; i < count; i++) {
        entries[i] = clut->entries[index + i];
    }
    return 0;
}
