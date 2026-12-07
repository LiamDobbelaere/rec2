/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "outfcty.h"

#include "core/fw/brprintf.h"
#include "core/fw/object.h"
#include "core/fw/objectc.h"
#include "core/fw/resource.h"
#include "device.h"
#include "devpixmp.h"
#include "object.h"

#include "c2_string.h"

br_tv_template_entry outputFacilityGLTemplateEntries[] = {
    { BRT_IDENTIFIER_CSTR,      0,  offsetof(br_output_facility_glrend, identifier),   0x5,    0x3, },
    { BRT_WIDTH_I32,            0,  offsetof(br_output_facility_glrend, width),        0x5,    0x3, },
    { BRT_WIDTH_MIN_I32,        0,  offsetof(br_output_facility_glrend, width),        0x5,    0x3, },
    { BRT_WIDTH_MAX_I32,        0,  offsetof(br_output_facility_glrend, width),        0x5,    0x3, },
    { BRT_HEIGHT_I32,           0,  offsetof(br_output_facility_glrend, height),       0x5,    0x3, },
    { BRT_HEIGHT_MIN_I32,       0,  offsetof(br_output_facility_glrend, height),       0x5,    0x3, },
    { BRT_HEIGHT_MAX_I32,       0,  offsetof(br_output_facility_glrend, height),       0x5,    0x3, },
    { BRT_PIXEL_TYPE_U8,        0,  offsetof(br_output_facility_glrend, colour_type),  0x5,    0xc, },
    { BRT_PIXEL_BITS_I32,       0,  offsetof(br_output_facility_glrend, colour_bits),  0x5,    0x3, },
    { BRT_INDEXED_B,            0,  offsetof(br_output_facility_glrend, indexed),      0x5,    0x3, },
    { BRT_WINDOW_FULLSCREEN_B,  0,  offsetof(br_output_facility_glrend, fullscreen),   0x5,    0x3, },
    { BRT_PIXELMAP_MAX_I32,     0,  0,                                              0x5,    0x1, 1, },
    { BRT_CLUT_MAX_I32,         0,  0,                                              0x5,    0x1, 0, },
};

br_tv_template outputFacilityGLTemplate = {
    BR_ASIZE(outputFacilityGLTemplateEntries),
    outputFacilityGLTemplateEntries
};

br_output_facility_dispatch outputFacilityGLDispatch = {
    NULL,
    NULL,
    NULL,
    NULL,
    (void*)_M_br_output_facility_glrend_free,
    (void*)_M_br_object_glrend_identifier,
    (void*)_M_br_output_facility_glrend_type,
    (void*)_M_br_output_facility_glrend_isType,
    (void*)_M_br_object_glrend_device,
    (void*)_M_br_output_facility_glrend_space,

    (void*)_M_br_output_facility_glrend_queryTemplate,
    (void*)_M_br_object_query,
    (void*)_M_br_object_queryBuffer,
    _M_br_object_queryMany,
    _M_br_object_queryManySize,
    _M_br_object_queryAll,
    _M_br_object_queryAllSize,

    (void*)_M_br_output_facility_glrend_listQuery,
    _M_br_object_container_tokensMatchBegin,
    _M_br_object_container_tokensMatch,
    _M_br_object_container_tokensMatchEnd,
    _M_br_object_container_addFront,
    _M_br_object_container_removeFront,
    _M_br_object_container_remove,
    _M_br_object_container_find,
    _M_br_object_container_findMany,
    _M_br_object_container_count,

    (void*)_M_br_output_facility_glrend_validSource,
    (void*)_M_br_output_facility_glrend_pixelmapNew,
    (void*)_M_br_output_facility_glrend_clutNew,
};

br_uint_32 C2_HOOK_CDECL OutputFacilityGLInitialise(br_device_glrend *dev) {
    br_output_facility_glrend *self = BrResAllocate(dev->res, sizeof(*self), BR_MEMORY_OBJECT);

    if (self == NULL) {
        return 0;
    }
    outputFacilityGLTemplate.res = dev->res;
    self->dispatch = &outputFacilityGLDispatch;
    self->object_list = BrObjectListAllocate(self);
    self->width = 640;
    self->height = 480;
    self->colour_bits = 16;
    self->colour_type = BR_PMT_RGB_565;
    self->fullscreen = 1;
    self->identifier = "640x480 RGB565";
    dev->dispatch->_addFront((br_object_container *)dev, (br_object *)self);
    return 1;
}

void C2_HOOK_CDECL _M_br_output_facility_glrend_free(br_output_facility_glrend* self) {
    br_device* dev = self->dispatch->_device((br_object*)self);
    dev->dispatch->_remove((br_object_container*)self->dispatch->_device((br_object*)self), (br_object*)self);
    BrObjectContainerFree((br_object_container*)self, BR_NULL_TOKEN, NULL, NULL);
    BrResFreeNoCallback(self);
}

br_token C2_HOOK_CDECL _M_br_output_facility_glrend_type(br_output_facility_glrend* self) {
    return BRT_OUTPUT_FACILITY;
}

br_boolean C2_HOOK_CDECL _M_br_output_facility_glrend_isType(br_output_facility_glrend* self, br_token t) {
    return t == BRT_OUTPUT_FACILITY || t == BRT_OBJECT_CONTAINER || t == BRT_OBJECT;
}

br_int_32 C2_HOOK_CDECL _M_br_output_facility_glrend_space(br_output_facility_glrend* self) {
    return sizeof(br_output_facility_glrend);
}

struct br_tv_template * C2_HOOK_CDECL _M_br_output_facility_glrend_queryTemplate(br_output_facility_glrend* self) {
    outputFacilityGLTemplate.res = DriverDeviceGL.res;
    return &outputFacilityGLTemplate;
}

// FIXME: folded at 0x100170c8
br_error C2_HOOK_CDECL _M_br_output_facility_glrend_validSource(br_output_facility_glrend* self, br_boolean *bp, br_object *h) {
    return 0;
}

br_error C2_HOOK_CDECL _M_br_output_facility_glrend_pixelmapNew(br_output_facility_glrend* self, br_device_pixelmap** ppmap, br_token_value* tv) {
    br_error result;
    br_device_pixelmap* pm;
    result = DevicePixelmapGLAllocateMode((br_device_glrend*)self->dispatch->_device((br_object*)self), self, &pm, tv);
    if (result == 0) {
        *ppmap = pm;
        self->num_instances += 1;
    }
    return result;
}

br_error C2_HOOK_CDECL _M_br_output_facility_glrend_clutNew(br_output_facility_glrend* self, br_device_clut** pclut, br_token_value* tv) {
    return 0xa001;
}

// FIXME: folded at 0x100068e0
void * C2_HOOK_CDECL _M_br_output_facility_glrend_listQuery(br_output_facility_glrend* self) {
    return self->object_list;
}
