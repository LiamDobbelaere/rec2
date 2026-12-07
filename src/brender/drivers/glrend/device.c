/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "device.h"

#include "core/fw/object.h"
#include "core/fw/objectc.h"
#include "core/fw/resource.h"
#include "devclut.h"
#include "object.h"

#include "c2_string.h"


br_device_glrend DriverDeviceGL = {
    NULL,
    "glrend",
};

static br_error C2_HOOK_CDECL DeviceFind(br_object_container *self, br_object **object,
    br_token type, const char *pattern, br_token_value *tv) {
    br_device_glrend *dev = (br_device_glrend *)self;
    br_token_value *query;
    br_token_value *match;
    br_token_value *item;
    br_error result;

    if (type != BRT_OUTPUT_FACILITY || tv == NULL) {
        return _M_br_object_container_find(self, object, type, pattern, tv);
    }
    for (item = tv; item->t != BR_NULL_TOKEN; item++) {
    }
    match = BrResAllocate(dev->res, (item - tv + 1) * sizeof(*match), BR_MEMORY_APPLICATION);
    if (match == NULL) {
        return 0x1002;
    }
    query = match;
    for (item = tv; item->t != BR_NULL_TOKEN; item++) {
        /* The window handle and fullscreen are creation arguments, independent of the video mode. */
        if (item->t != BRT_WINDOW_HANDLE_H && item->t != BRT_WINDOW_FULLSCREEN_B) {
            *query++ = *item;
        }
    }
    *query = *item;
    result = _M_br_object_container_find(self, object, type, pattern, match);
    BrResFree(match);
    return result;
}

const br_device_dispatch deviceGLDispatch = {
    NULL,
    NULL,
    NULL,
    NULL,
    (void*)_M_br_device_glrend_free,
    (void*)_M_br_object_glrend_identifier,
    (void*)_M_br_device_glrend_type,
    (void*)_M_br_device_glrend_isType,
    (void*)_M_br_object_glrend_device,
    (void*)_M_br_device_glrend_space,
    (void*)_M_br_device_glrend_templateQuery,
    _M_br_object_query,
    (void*)_M_br_object_queryBuffer,
    _M_br_object_queryMany,
    _M_br_object_queryManySize,
    _M_br_object_queryAll,
    _M_br_object_queryAllSize,
    (void*)_M_br_device_glrend_listQuery,
    _M_br_object_container_tokensMatchBegin,
    _M_br_object_container_tokensMatch,
    _M_br_object_container_tokensMatchEnd,
    _M_br_object_container_addFront,
    _M_br_object_container_removeFront,
    _M_br_object_container_remove,
    DeviceFind,
    _M_br_object_container_findMany,
    _M_br_object_container_count
};

br_tv_template_entry deviceGLTemplateEntries[] = {
    { BRT_IDENTIFIER_CSTR,       0,  offsetof(br_device_glrend, identifier),       0x5,  0x0, },
    { BRT_VERSION_U32,           0,  offsetof(br_device_glrend, version),          0x5,  0x0, },
    { BRT_CREATOR_CSTR,          0,  offsetof(br_device_glrend, creator),          0x5,  0x0, },
    { BRT_TITLE_CSTR,            0,  offsetof(br_device_glrend, title),            0x5,  0x0, },
    { BRT_PRODUCT_CSTR,          0,  offsetof(br_device_glrend, product),          0x5,  0x0, },
    { BRT_PRODUCT_VERSION_CSTR,  0,  offsetof(br_device_glrend, product_version),  0x5,  0x0, },
    { BRT_CLUT_O,                0,  offsetof(br_device_glrend, clut),             0x5,  0x0, },
};

br_tv_template deviceGLTemplate = {
    BR_ASIZE(deviceGLTemplateEntries),
    deviceGLTemplateEntries,
};

br_error C2_HOOK_CDECL DeviceGLInitialise(br_device_glrend* self) {

    memset(&deviceGLTemplate, 0, sizeof(deviceGLTemplate));
    deviceGLTemplate.n_entries = BR_ASIZE(deviceGLTemplateEntries);
    deviceGLTemplate.entries = deviceGLTemplateEntries;

    self->dispatch = &deviceGLDispatch;

    self->res = BrResAllocate(NULL, 0, BR_MEMORY_DRIVER);
    self->object_list       = BrObjectListAllocate(self->res);
    self->version           = 0x10000; /* BR_VERSION(1, 0, 0); */
    self->creator           = "rec2 developers";
    self->title             = "SDL3 OpenGL renderer";
    self->product           = "glrend";
    self->product_version   = "glrend";
    self->clut = DeviceClutGLAllocate(self, "Pseudo-CLUT");
    return 0;
}

void C2_HOOK_CDECL _M_br_device_glrend_free(br_device* self) {
    br_device_glrend* dev = (br_device_glrend*)self;
    BrObjectContainerFree((br_object_container*)self, BR_NULL_TOKEN, NULL, NULL);
    BrResFree(dev->res);
    dev->res = NULL;
}

br_token C2_HOOK_CDECL _M_br_device_glrend_type(br_device* self) {
    return BRT_DEVICE;
}

br_boolean C2_HOOK_CDECL _M_br_device_glrend_isType(br_device* self, br_token t) {
    return t == BRT_DEVICE || t == BRT_OBJECT_CONTAINER || t == BRT_OBJECT;
}

br_int_32 C2_HOOK_CDECL _M_br_device_glrend_space(br_device *self) {

    return sizeof(br_device_glrend);
}

br_tv_template* C2_HOOK_CDECL _M_br_device_glrend_templateQuery(br_device* self) {
    br_device_glrend* dev = (br_device_glrend*)self;
    deviceGLTemplate.res = dev->res;
    return &deviceGLTemplate;
}

void* C2_HOOK_CDECL _M_br_device_glrend_listQuery(br_device* self) {
    br_device_glrend* dev = (br_device_glrend*)self;
    return dev->object_list;
}
