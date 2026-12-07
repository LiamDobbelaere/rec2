/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "pstate.h"

#include "core/fw/object.h"
#include "core/fw/resource.h"
#include "core/fw/tokenval.h"
#include "device.h"
#include "match.h"
#include "object.h"
#include "plib.h"
#include "timestmp.h"

#include "c2_string.h"

br_tv_template_entry primitiveGLStateTemplateEntries[] = {
    { BRT_IDENTIFIER_CSTR,  0, offsetof(br_primitive_state_glrend, identifier), 0x5, 0x3,  },
    { BRT_PARTS_TL,         0, (uintptr_t)&PrimPartsGLTokens,          0xd, 0x1d, },
};

br_tv_template primitiveGLStateTemplate = {
    BR_ASIZE(primitiveGLStateTemplateEntries),
    primitiveGLStateTemplateEntries,
};

br_tv_template_entry outputGLTemplateEntries[] = {
    { BRT_COLOUR_BUFFER_O,  0,  offsetof(br_primitive_state_glrend, out.pixelmap), 0x7, 0x3, },
    { BRT_DEPTH_BUFFER_O,   0,  offsetof(br_primitive_state_glrend, out.depth),    0x7, 0x3, },
};

br_tv_template outputGLTemplate = {
    BR_ASIZE(outputGLTemplateEntries),
    outputGLTemplateEntries,
};

br_tv_template_entry primitiveGLTemplateEntries[] = {
    { BRT_SMOOTH_B,             0, offsetof(br_primitive_state_glrend, prim.flags),              0x7,    0x1f,    PRIMF_SMOOTH,            1, },
    { BRT_PERSPECTIVE_B,        0, offsetof(br_primitive_state_glrend, prim.flags),              0x7,    0x1f,    PRIMF_PERSPECTIVE,       1, },
    { BRT_DECAL_B,              0, offsetof(br_primitive_state_glrend, prim.flags),              0x7,    0x1f,    PRIMF_DECAL,             1, },
    { BRT_DEPTH_WRITE_B,        0, offsetof(br_primitive_state_glrend, prim.flags),              0x7,    0x1f,    PRIMF_DEPTH_WRITE,       1, },
    { BRT_COLOUR_WRITE_B,       0, offsetof(br_primitive_state_glrend, prim.flags),              0x7,    0x1f,    PRIMF_COLOUR_WRITE,      1, },
    { BRT_BLEND_B,              0, offsetof(br_primitive_state_glrend, prim.flags),              0x7,    0x1f,    PRIMF_BLEND,             1, },
    { BRT_MODULATE_B,           0, offsetof(br_primitive_state_glrend, prim.flags),              0x7,    0x1f,    PRIMF_MODULATE,          1, },
    { BRT_COLOUR_T,             0, offsetof(br_primitive_state_glrend, prim.colour_type),        0x7,    0x3,     0,                       1, },
    { BRT_COLOUR_B,             0, offsetof(br_primitive_state_glrend, prim.colour_type),        0x7,    0x1e,    BRT_DEFAULT,             1, },
    { BRT_COLOUR_MAP_O,         0, offsetof(br_primitive_state_glrend, prim.colour_map),         0x7,    0x3, },
    { BRT_TEXTURE_O,            0, offsetof(br_primitive_state_glrend, prim.colour_map),         0x7,    0x3, },
    { BRT_FOG_T,                0, offsetof(br_primitive_state_glrend, prim.fog_type),           0x7,    0x3, },
    { BRT_FOG_RGB,              0, offsetof(br_primitive_state_glrend, prim.fog_colour),         0x7,    0x3, },
    { BRT_FOG_MIN_X,            0, offsetof(br_primitive_state_glrend, prim.fog_min),            0x7,    0xe, },
    { BRT_FOG_MAX_X,            0, offsetof(br_primitive_state_glrend, prim.fog_max),            0x7,    0xe, },
    { BRT_FOG_MIN_F,            0, offsetof(br_primitive_state_glrend, prim.fog_min),            0x7,    0x3, },
    { BRT_FOG_MAX_F,            0, offsetof(br_primitive_state_glrend, prim.fog_max),            0x7,    0x3, },
    { BRT_OPACITY_X,            0, offsetof(br_primitive_state_glrend, prim.alpha_val),          0x7,    0xe, },
    { BRT_OPACITY_F,            0, offsetof(br_primitive_state_glrend, prim.material_alpha),     0x7,    0x3, },
    { BRT_MAP_ANTIALIASING_T,   0, offsetof(br_primitive_state_glrend, prim.map_antialiasing),   0x7,    0x3, },
    { BRT_MAP_INTERPOLATION_T,  0, offsetof(br_primitive_state_glrend, prim.map_interpolation),  0x7,    0x3, },
    { BRT_MIP_INTERPOLATION_T,  0, offsetof(br_primitive_state_glrend, prim.mip_interpolation),  0x7,    0x3, },
};

br_tv_template primitiveGLTemplate = {
    BR_ASIZE(primitiveGLTemplateEntries),
    primitiveGLTemplateEntries,
};

br_primitive_state_dispatch primitiveGLStateDispatch = {
    NULL,
    NULL,
    NULL,
    NULL,
    (void*)_M_br_primitive_state_glrend_free,
    (void*)_M_br_object_glrend_identifier,
    (void*)_M_br_primitive_state_glrend_type,
    (void*)_M_br_primitive_state_glrend_isType,
    (void*)_M_br_object_glrend_device,
    (void*)_M_br_primitive_state_glrend_space,
    (void*)_M_br_primitive_state_glrend_templateQuery,
    _M_br_object_query,
    (void*)_M_br_object_queryBuffer,
    _M_br_object_queryMany,
    _M_br_object_queryManySize,
    _M_br_object_queryAll,
    _M_br_object_queryAllSize,
    (void*)_M_br_primitive_state_glrend_partSet,
    (void*)_M_br_primitive_state_glrend_partSetMany,
    (void*)_M_br_primitive_state_glrend_partQuery,
    (void*)_M_br_primitive_state_glrend_partQueryBuffer,
    (void*)_M_br_primitive_state_glrend_partQueryMany,
    (void*)_M_br_primitive_state_glrend_partQueryManySize,
    (void*)_M_br_primitive_state_glrend_partQueryAll,
    (void*)_M_br_primitive_state_glrend_partQueryAllSize,
    (void*)_M_br_primitive_state_glrend_partIndexQuery,
    (void*)_M_br_primitive_state_glrend_stateDefault,
    (void*)_M_br_primitive_state_glrend_stateCopy,
    (void*)_M_br_primitive_state_glrend_renderBegin,
    (void*)_M_br_primitive_state_glrend_renderEnd,
    (void*)_M_br_primitive_state_glrend_rangesQueryF,
    (void*)_M_br_primitive_state_glrend_rangesQueryX,
    (void*)_M_br_primitive_state_glrend_partQueryCapability,
    (void*)_M_br_primitive_state_glrend_stateQueryPerformance,
};

static br_tv_template* findTemplate(br_token part) {
    switch(part) {
    case BRT_PRIMITIVE:
        return &primitiveGLTemplate;
    case BRT_OUTPUT:
        return &outputGLTemplate;
    default:
        break;
    }
    return NULL;
}

br_primitive_state_glrend* C2_HOOK_CDECL PrimitiveStateGLAllocate(br_primitive_library_glrend* plib) {
    br_primitive_state_glrend* self;

    self = BrResAllocate(DriverDeviceGL.res, sizeof(*self), BR_MEMORY_OBJECT);
    if (self == NULL) {
        return NULL;
    }
    self->plib = plib;
    self->dispatch = &primitiveGLStateDispatch;
    self->prim.map_antialiasing = BRT_NONE;
    self->prim.map_interpolation = BRT_NONE;
    self->prim.mip_interpolation = BRT_NONE;
    self->prim.fog_type = BRT_NONE;
    self->prim.alpha_val = 255.0f;
    self->prim.material_alpha = 1.0f;
    self->prim.fog_min = 0.0f;
    self->prim.fog_max = 1.0f;
    _M_br_primitive_state_glrend_stateDefault(self, BR_STATE_PRIMITIVE | BR_STATE_OUTPUT);
    plib->dispatch->_addFront((br_object_container*)plib, (br_object*)self);
    return self;
}

void C2_HOOK_CDECL PrimitiveStateGLClearTemplates(void) {
    memset(&primitiveGLStateTemplate, 0, sizeof(primitiveGLStateTemplate));
    primitiveGLStateTemplate.n_entries = BR_ASIZE(primitiveGLStateTemplateEntries);
    primitiveGLStateTemplate.entries = primitiveGLStateTemplateEntries;

    memset(&outputGLTemplate, 0, sizeof(outputGLTemplate));
    outputGLTemplate.n_entries = BR_ASIZE(outputGLTemplateEntries);
    outputGLTemplate.entries = outputGLTemplateEntries;

    memset(&primitiveGLTemplate, 0, sizeof(primitiveGLTemplate));
    primitiveGLTemplate.n_entries = BR_ASIZE(primitiveGLTemplateEntries);
    primitiveGLTemplate.entries = primitiveGLTemplateEntries;
#if 0
    CLEAR_TEMPLATE(primitiveState);
    CLEAR_TEMPLATE(output);
    CLEAR_TEMPLATE(primitive);
#endif
}

void C2_HOOK_CDECL _M_br_primitive_state_glrend_free(br_primitive_state_glrend* self) {
    self->plib->dispatch->_remove((br_object_container*)self->plib, (br_object*)self);
    BrResFreeNoCallback(self);
}

br_token C2_HOOK_CDECL _M_br_primitive_state_glrend_type(br_primitive_state_glrend* self) {
    return BRT_PRIMITIVE_STATE;
}

br_boolean C2_HOOK_CDECL _M_br_primitive_state_glrend_isType(br_primitive_state_glrend* self, br_token t) {
    return t == BRT_PRIMITIVE_STATE || t == BRT_OBJECT_CONTAINER || t == BRT_OBJECT;
}

br_int_32 C2_HOOK_CDECL _M_br_primitive_state_glrend_space(br_primitive_state_glrend *self) {
    return sizeof(br_primitive_state_glrend);
}

br_tv_template * C2_HOOK_CDECL _M_br_primitive_state_glrend_templateQuery(br_primitive_state_glrend* self) {
    primitiveGLStateTemplate.res = DriverDeviceGL.res;
    return &primitiveGLStateTemplate;
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partSet(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_token t, br_uint_32 value) {
    br_error r;
    br_tv_template* tp = findTemplate(part);
    br_uint_32 m;

    if (tp == NULL) {
        return 0xa001;
    }
    m = 0;
    r = BrTokenValueSet(self, &m, t, value, tp);

    if (r != 0) {
        return r;
    }
    switch (part) {
    case BRT_PRIMITIVE:
        self->prim.timestamp = Timestamp();
        if (m != 0) {
            self->prim.timestamp_major = Timestamp();
        }
        break;

    case BRT_OUTPUT:
        self->out.timestamp = Timestamp();
        if (m != 0) {
            self->out.timestamp_major = Timestamp();
        }
        break;
    default:
        break;
    }
    return 0;
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partSetMany(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_token_value* tv, br_int_32* pcount) {
    br_error r;
    br_tv_template* tp = findTemplate(part);
    br_uint_32 m;
    br_int_32 c;

    if (tp == NULL) {
        return 0xa001;
    }

    m = 0;
    r = BrTokenValueSetMany(self, &c, &m, tv, tp);
    if (r != 0 || c == 0) {
        return r;
    }
    if (pcount != NULL) {
        *pcount = c;
    }
    switch (part) {
    case BRT_PRIMITIVE:
        self->prim.timestamp = Timestamp();
        if (m != 0) {
            self->prim.timestamp_major = Timestamp();
        }
        break;

    case BRT_OUTPUT:
        self->out.timestamp = Timestamp();
        if (m != 0) {
            self->out.timestamp_major = Timestamp();
        }
        break;
    default:
        break;
    }
    return 0;
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQuery(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_uint_32* pvalue, br_token t) {
    br_tv_template* tp = findTemplate(part);

    if (tp == NULL) {
        return 0xa001;
    }
    return BrTokenValueQuery(pvalue, NULL, 0, t, self, tp);
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryBuffer(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_uint_32* pvalue, br_uint_32 *buffer, br_size_t buffer_size, br_token t) {
    br_tv_template* tp = findTemplate(part);

    if (tp == NULL) {
        return 0xa001;
    }
    return BrTokenValueQuery(pvalue, buffer, buffer_size, t, self, tp);
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryMany(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_token_value* tv, void* extra, br_size_t extra_size, br_int_32* pcount) {
    br_tv_template* tp = findTemplate(part);

    if (tp == NULL) {
        return 0xa001;
    }
    return BrTokenValueQueryMany(tv, extra, extra_size, pcount, self, tp);
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryManySize(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_size_t* pextra_size, br_token_value* tv) {
    br_tv_template* tp = findTemplate(part);

    if (tp == NULL) {
        return 0xa001;
    }
    return BrTokenValueQueryManySize(pextra_size, tv, self, tp);
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryAll(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_token_value* buffer, br_size_t buffer_size) {
    br_tv_template* tp = findTemplate(part);

    if (tp == NULL) {
        return 0xa001;
    }
    return BrTokenValueQueryAll(buffer, buffer_size, self, tp);
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryAllSize(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_size_t* psize) {
    br_tv_template* tp = findTemplate(part);

    if (tp == NULL) {
        return 0xa001;
    }
    return BrTokenValueQueryAllSize(psize, self, tp);
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partIndexQuery(br_primitive_state_glrend* self, br_token part, br_int_32* pnindex) {
    int n;

    switch (part) {
    case BRT_PRIMITIVE:
    case BRT_OUTPUT:
        n = 1;
        break;
    default:
        n = 0;
        break;
    }
    if (pnindex != NULL) {
        *pnindex = n;
        return 0;
    }
    return 0xa001;
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_stateDefault(br_primitive_state_glrend* self, br_uint_32 mask) {

    if (mask & BR_STATE_PRIMITIVE) {
        self->prim.flags = PRIMF_COLOUR_WRITE | PRIMF_DEPTH_WRITE;
        self->prim.colour_map = NULL;
        self->prim.alpha_val = 255.0f;
        self->prim.material_alpha = 1.0f;
        self->prim.colour_type = BRT_DEFAULT;

        self->prim.timestamp = Timestamp();
        self->prim.timestamp_major = Timestamp();
    }
    if (mask & BR_STATE_OUTPUT) {
        self->out.pixelmap = NULL;
        self->out.depth = NULL;

        self->out.timestamp = Timestamp();
        self->out.timestamp_major = Timestamp();
    }
    return 0;
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_stateCopy(br_primitive_state_glrend *self, br_primitive_state_glrend *source, br_uint_32 mask) {

    if ((mask & BR_STATE_PRIMITIVE) && self->prim.timestamp != source->prim.timestamp) {
        self->prim = source->prim;
    }
    if ((mask & BR_STATE_OUTPUT) && self->out.timestamp != source->out.timestamp) {

        self->out = source->out;
    }

    if (mask & BR_STATE_CACHE) {
        self->cache = source->cache;
    }

    return 0;
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_partQueryCapability(br_primitive_state_glrend* self, br_token part, br_int_32 index, br_token_value* buffer, br_size_t buffer_size) {

    return 0x1002;
}

br_error C2_HOOK_CDECL _M_br_primitive_state_glrend_stateQueryPerformance(br_primitive_state_glrend* self, br_fixed_lu* speed) {
    return 0x1002;
}
