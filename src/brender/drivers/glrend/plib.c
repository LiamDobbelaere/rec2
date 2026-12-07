/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "plib.h"

#include "backend.h"

#include "core/fw/object.h"
#include "core/fw/objectc.h"
#include "device.h"
#include "object.h"
#include "pstate.h"
#include "sbuffer.h"

#include "c2_string.h"


br_primitive_library_glrend PrimitiveLibraryGL = {
    NULL, "glrend primitives",
};

br_token PrimPartsGLTokens[] = {
    BRT_PRIMITIVE,
    BRT_OUTPUT,
    0
};

br_tv_template_entry primitiveGLLibraryTemplateEntries[] = {
    { BRT_IDENTIFIER_CSTR,  0, offsetof(br_primitive_library_glrend, identifier),  0x5,    0x3, },
    { BRT_PARTS_TL,         0, (uintptr_t)PrimPartsGLTokens,              0xd,    0x1d, },
    { BRT_PARTS_U32,        0, 0xc0000100,                                      0x9,    0x3, },
};

br_tv_template primitiveGLLibraryTemplate = {
    BR_ASIZE(primitiveGLLibraryTemplateEntries),
    primitiveGLLibraryTemplateEntries
};

br_primitive_library_dispatch primitiveLibraryGLDispatch = {
    NULL,
    NULL,
    NULL,
    NULL,
    (void*)_M_br_primitive_glrend_library_free,
    (void*)_M_br_object_glrend_identifier,
    (void*)_M_br_primitive_glrend_library_type,
    (void*)_M_br_primitive_glrend_library_isType,
    (void*)_M_br_object_glrend_device,
    (void*)_M_br_primitive_glrend_library_space,

    (void*)_M_br_primitive_glrend_library_templateQuery,
    _M_br_object_query,
    (void*)_M_br_object_queryBuffer,
    _M_br_object_queryMany,
    _M_br_object_queryManySize,
    _M_br_object_queryAll,
    _M_br_object_queryAllSize,

    (void*)_M_br_primitive_glrend_library_listQuery,
    _M_br_object_container_tokensMatchBegin,
    _M_br_object_container_tokensMatch,
    _M_br_object_container_tokensMatchEnd,
    _M_br_object_container_addFront,
    _M_br_object_container_removeFront,
    _M_br_object_container_remove,
    _M_br_object_container_find,
    _M_br_object_container_findMany,
    _M_br_object_container_count,

    (void*)_M_br_primitive_glrend_library_stateNew,
    (void*)_M_br_primitive_glrend_library_bufferStoredNew,
    (void*)_M_br_primitive_glrend_library_bufferStoredAvail,
    (void*)_M_br_primitive_glrend_library_flush,
    (void*)_M_br_primitive_glrend_library_synchronise,
    (void*)_M_br_primitive_glrend_library_mask,
};


br_error C2_HOOK_CDECL PrimitiveLibraryGLInitialise(br_primitive_library_glrend* self, br_device_glrend* dev) {

    memset(&primitiveGLLibraryTemplate, 0, sizeof(primitiveGLLibraryTemplate));
    primitiveGLLibraryTemplate.n_entries = BR_ASIZE(primitiveGLLibraryTemplateEntries);
    primitiveGLLibraryTemplate.entries = primitiveGLLibraryTemplateEntries;

    PrimitiveStateGLClearTemplates();
    BufferStoredGLClearTemplate();


    self->dispatch = &primitiveLibraryGLDispatch;

    self->object_list = BrObjectListAllocate(DriverDeviceGL.res);

    dev->dispatch->_addFront((br_object_container*)dev, (br_object*)self);

    return 0;
}

void C2_HOOK_CDECL _M_br_primitive_glrend_library_free(br_primitive_library_glrend* self) {
    br_device* dev = self->dispatch->_device((br_object*)self);
    dev->dispatch->_remove((br_object_container*)self->dispatch->_device((br_object*)self), (br_object*)self);

    BrObjectContainerFree((br_object_container*)self, BR_NULL_TOKEN, NULL, NULL);
}

br_token C2_HOOK_CDECL _M_br_primitive_glrend_library_type(br_primitive_library_glrend* self) {
    return BRT_PRIMITIVE_LIBRARY;
}

br_boolean C2_HOOK_CDECL _M_br_primitive_glrend_library_isType(br_primitive_library_glrend* self, br_token t) {
    return t == BRT_PRIMITIVE_LIBRARY || t == BRT_OBJECT_CONTAINER || t == BRT_OBJECT;
}

br_int_32 C2_HOOK_CDECL _M_br_primitive_glrend_library_space(br_primitive_library_glrend* self) {
    return sizeof(br_primitive_library_glrend);
}

br_tv_template* C2_HOOK_CDECL _M_br_primitive_glrend_library_templateQuery(br_primitive_library_glrend* self) {
    primitiveGLLibraryTemplate.res = DriverDeviceGL.res;
    return &primitiveGLLibraryTemplate;
}

void * C2_HOOK_CDECL _M_br_primitive_glrend_library_listQuery(br_primitive_library_glrend* self) {
    return self->object_list;
}

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_stateNew(br_primitive_library_glrend* self, br_primitive_state_glrend** rps) {
    br_primitive_state_glrend* ps;

    ps = PrimitiveStateGLAllocate(self);
    if (ps == NULL) {
        return 0xa001;
    }
    *rps = ps;
    return 0;
}

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_bufferStoredNew(br_primitive_library_glrend* self, br_buffer_stored_glrend** psm, br_token use, br_device_pixelmap* pm, br_token_value* tv) {
    br_buffer_stored_glrend *sm;

    sm = BufferStoredGLAllocate(self, use, pm ,tv);
    if (sm == NULL) {
        return 0xa001;
    }
    *psm = sm;
    return 0;
}

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_bufferStoredAvail(br_primitive_library_glrend* self, br_int_32* space, br_token use, br_token_value* tv) {
    return 0xa005;
}

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_flush(br_primitive_library_glrend* self, br_boolean wait) {
    return GLRendFlush();
}

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_synchronise(br_primitive_library_glrend* self, br_token sync_type, br_boolean block) {
    return GLRendFlush();
}

br_error C2_HOOK_CDECL _M_br_primitive_glrend_library_mask(br_primitive_library_glrend* self, br_uint_32* mask, br_token* parts, int n_parts) {
    int i;
    br_uint_32 m = 0;

    for (i = 0; i < n_parts; i++) {
        switch (parts[i]) {
        case BRT_PRIMITIVE:
            m |= BR_STATE_PRIMITIVE;
            break;
        case BRT_OUTPUT:
            m |= BR_STATE_OUTPUT;
            break;
        default:
            break;
        }
    }
    *mask = m;
    return 0;
}
