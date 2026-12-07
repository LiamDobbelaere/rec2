/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "sbuffer.h"

#include "core/fw/object.h"
#include "core/fw/resource.h"
#include "device.h"
#include "object.h"
#include "backend.h"

#include <stdlib.h>
#include "c2_string.h"

br_tv_template_entry bufferStoredGLTemplateEntries[] = {
    { BRT_IDENTIFIER_CSTR, 0, offsetof(br_buffer_stored_glrend, identifier), 0x5,  0x3, },
};

br_tv_template bufferStoredGLTemplate = {
    BR_ASIZE(bufferStoredGLTemplateEntries),
    bufferStoredGLTemplateEntries
};

br_buffer_stored_dispatch bufferStoredGLDispatch = {
    NULL,
    NULL,
    NULL,
    NULL,
    (void*)_M_br_buffer_stored_glrend_free,
    (void*)_M_br_object_glrend_identifier,
    (void*)_M_br_buffer_stored_glrend_type,
    (void*)_M_br_buffer_stored_glrend_isType,
    (void*)_M_br_object_glrend_device,
    (void*)_M_br_buffer_stored_glrend_space,
    (void*)_M_br_buffer_stored_glrend_templateQuery,
    _M_br_object_query,
    (void*)_M_br_object_queryBuffer,
    _M_br_object_queryMany,
    _M_br_object_queryManySize,
    _M_br_object_queryAll,
    _M_br_object_queryAllSize,
    (void*)_M_br_buffer_stored_glrend_update,
};

void C2_HOOK_CDECL BufferStoredGLClearTemplate(void) {

    memset(&bufferStoredGLTemplate, 0, sizeof(bufferStoredGLTemplate));
    bufferStoredGLTemplate.n_entries = BR_ASIZE(bufferStoredGLTemplateEntries);
    bufferStoredGLTemplate.entries = bufferStoredGLTemplateEntries;
}

br_buffer_stored_glrend *C2_HOOK_CDECL BufferStoredGLAllocate(br_primitive_library_glrend *plib,
    br_token use, br_device_pixelmap *pm, br_token_value *tv) {
    br_buffer_stored_glrend *self;

    if (use != BRT_TEXTURE_O && use != BRT_COLOUR_MAP_O) {
        return NULL;
    }
    self = BrResAllocate(DriverDeviceGL.res, sizeof(*self), BR_MEMORY_OBJECT);
    if (self == NULL) {
        return NULL;
    }
    self->dispatch = &bufferStoredGLDispatch;
    self->identifier = "OpenGL texture";
    self->plib = plib;
    self->source = pm;
    self->dirty = 1;
    plib->dispatch->_addFront((br_object_container *)plib, (br_object *)self);
    return self;
}

void C2_HOOK_CDECL _M_br_buffer_stored_glrend_free(br_buffer_stored_glrend *self) {
    GLRendReleaseTexture(self);
    self->plib->dispatch->_remove((br_object_container *)self->plib, (br_object *)self);
    BrResFreeNoCallback(self);
}

br_token C2_HOOK_CDECL _M_br_buffer_stored_glrend_type(br_buffer_stored_glrend* self) {
    return BRT_BUFFER_STORED;
}

br_boolean C2_HOOK_CDECL _M_br_buffer_stored_glrend_isType(br_buffer_stored_glrend* self, br_token t) {
    return t == BRT_BUFFER_STORED || t == BRT_OBJECT;
}

br_int_32 C2_HOOK_CDECL _M_br_buffer_stored_glrend_space(br_buffer_stored_glrend* self) {
    return BrResSizeTotal(self);
}

br_tv_template* C2_HOOK_CDECL _M_br_buffer_stored_glrend_templateQuery(br_buffer_stored_glrend* self) {
    bufferStoredGLTemplate.res = DriverDeviceGL.res;
    return &bufferStoredGLTemplate;
}

br_error C2_HOOK_CDECL _M_br_buffer_stored_glrend_update(br_buffer_stored_glrend *self,
    br_device_pixelmap *pm, br_token_value *tv) {

    self->source = pm;
    self->dirty = 1;
    return 0;
}
