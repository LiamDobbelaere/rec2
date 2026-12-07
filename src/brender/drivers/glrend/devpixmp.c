/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "devpixmp.h"

#include "backend.h"
#include "plib.h"
#include "core/fw/diag.h"
#include "core/fw/object.h"
#include "core/fw/resource.h"
#include "core/pixelmap/genclip.h"
#include "core/pixelmap/pmmem.h"

typedef struct br_front_pixelmap_glrend {
    br_device_pixelmap pm;
    br_device_glrend *device;
    br_output_facility_glrend *facility;
    br_device_clut_glrend *clut;
    tGLRendBackend *backend;
} br_front_pixelmap_glrend;

static br_device_pixelmap_dispatch frontDispatch;
static br_device_pixelmap_dispatch backDispatch;
static br_device_pixelmap_dispatch depthDispatch;

static br_error C2_HOOK_CDECL DepthFill(br_device_pixelmap *self, br_uint_32 colour) {
    br_rectangle all;

    all.x = 0;
    all.y = 0;
    all.w = self->pm_width;
    all.h = self->pm_height;
    GLRendClearDepth(self, &all, colour);
    return _M_br_device_pixelmap_mem_fill(self, colour);
}

static br_error C2_HOOK_CDECL DepthRectangleFill(br_device_pixelmap *self, br_rectangle *rect, br_uint_32 colour) {
    br_rectangle clipped;

    if (PixelmapRectangleClip(&clipped, rect, (br_pixelmap *)self) != BR_CLIP_REJECT) {
        GLRendClearDepth(self, &clipped, colour);
    }
    return _M_br_device_pixelmap_mem_rectangleFill(self, rect, colour);
}

static br_error C2_HOOK_CDECL DepthAllocateSub(br_device_pixelmap *self, br_device_pixelmap **newpm, br_rectangle *rect) {
    br_error result = _M_br_device_pixelmap_mem_allocateSub(self, newpm, rect);

    if (result == 0) {
        (*newpm)->dispatch = self->dispatch;
    }
    return result;
}

static br_error C2_HOOK_CDECL BackLock(br_device_pixelmap *self, br_boolean block) {
    return GLRendFlush();
}

static br_error C2_HOOK_CDECL GLMatch(br_device_pixelmap *self, br_device_pixelmap **matched, br_token_value *tv) {
    br_error result = _M_br_device_pixelmap_mem_match(self, matched, tv);

    if (result != 0) {
        return result;
    }
    if ((*matched)->pm_type == BR_PMT_DEPTH_16) {
        depthDispatch = *(*matched)->dispatch;
        depthDispatch._fill = DepthFill;
        depthDispatch._rectangleFill = DepthRectangleFill;
        depthDispatch._allocateSub = DepthAllocateSub;
        (*matched)->dispatch = &depthDispatch;
    } else if ((*matched)->pm_type == BR_PMT_RGB_565) {
        backDispatch = *(*matched)->dispatch;
        backDispatch._match = GLMatch;
        backDispatch._directLock = BackLock;
        (*matched)->dispatch = &backDispatch;
    }
    return 0;
}
static br_tv_template_entry frontTemplateEntries[] = {
    { BRT_IDENTIFIER_CSTR,  0, offsetof(br_front_pixelmap_glrend, pm.pm_identifier), 0x5, 0x3 },
    { BRT_WIDTH_I32,        0, offsetof(br_front_pixelmap_glrend, pm.pm_width),      0x5, 0xd },
    { BRT_HEIGHT_I32,       0, offsetof(br_front_pixelmap_glrend, pm.pm_height),     0x5, 0xd },
    { BRT_PIXEL_TYPE_U8,    0, offsetof(br_front_pixelmap_glrend, pm.pm_type),       0x5, 0xc },
    { BRT_OUTPUT_FACILITY_O,0, offsetof(br_front_pixelmap_glrend, facility),        0x5, 0x3 },
    { BRT_FACILITY_O,       0, offsetof(br_front_pixelmap_glrend, facility),        0x5, 0x3 },
    { BRT_PRIMITIVE_LIBRARY_O, 0, 0, 0x5, 0x1, (uintptr_t)&PrimitiveLibraryGL },
    { BRT_CLUT_O,           0, offsetof(br_front_pixelmap_glrend, clut),            0x5, 0x3 },
};
static br_tv_template frontTemplate = {
    BR_ASIZE(frontTemplateEntries),
    frontTemplateEntries
};

static void C2_HOOK_CDECL FrontFree(br_object *object) {
    br_front_pixelmap_glrend *front = (br_front_pixelmap_glrend *)object;
    br_output_facility_glrend *facility = front->facility;

    facility->dispatch->_remove((br_object_container *)facility, object);
    facility->num_instances--;
    GLRendClose(front->backend);
    BrResFreeNoCallback(front);
}

static br_device *C2_HOOK_CDECL FrontDevice(br_object *object) {
    br_front_pixelmap_glrend *front = (br_front_pixelmap_glrend *)object;

    return (br_device *)front->device;
}

static br_tv_template *C2_HOOK_CDECL FrontQueryTemplate(br_object *object) {
    br_front_pixelmap_glrend *front = (br_front_pixelmap_glrend *)object;

    frontTemplate.res = front->device->res;
    return &frontTemplate;
}

static br_error C2_HOOK_CDECL FrontDoubleBuffer(br_device_pixelmap *self, br_device_pixelmap *source) {
    br_front_pixelmap_glrend *front = (br_front_pixelmap_glrend *)self;

    return GLRendPresent(front->backend, source);
}

br_error C2_HOOK_CDECL DevicePixelmapGLAllocateMode(br_device_glrend *dev,
    br_output_facility_glrend *facility, br_device_pixelmap **newpm, br_token_value *tv) {
    SDL_Window *window = NULL;
    bool fullscreen = false;
    tGLRendBackend *backend;
    br_front_pixelmap_glrend *front;
    br_device_pixelmap *memory;

    if (facility->num_instances != 0) {
        return 0xa00c;
    }
    for (; tv != NULL && tv->t != BR_NULL_TOKEN; tv++) {
        if (tv->t == BRT_WINDOW_HANDLE_H) {
            window = tv->v.p;
        } else if (tv->t == BRT_WINDOW_FULLSCREEN_B) {
            fullscreen = tv->v.b != 0;
        }
    }
    if (window == NULL) {
        return 0xa001;
    }
    backend = GLRendOpen(window);
    if (backend == NULL) {
        BrWarning("Could not initialize glrend: %s", SDL_GetError());
        return 0xa002;
    }
    /* Desktop fullscreen: the 640x480 screen is letterboxed into it when it is presented */
    if (!SDL_SetWindowFullscreen(window, fullscreen)) {
        BrWarning("glrend: cannot change the fullscreen state: %s", SDL_GetError());
    }
    memory = DevicePixelmapMemAllocate(BR_PMT_RGB_565, facility->width, facility->height, NULL, BR_PMAF_NO_PIXELS);
    frontDispatch = *memory->dispatch;
    frontDispatch._free = FrontFree;
    frontDispatch._device = FrontDevice;
    frontDispatch._templateQuery = FrontQueryTemplate;
    frontDispatch._doubleBuffer = FrontDoubleBuffer;
    frontDispatch._match = GLMatch;

    front = BrResAllocate(facility, sizeof(*front), BR_MEMORY_OBJECT);
    front->pm = *memory;
    BrResFree(memory);
    front->pm.dispatch = &frontDispatch;
    front->pm.pm_identifier = "glrend";
    front->pm.pm_pixels = BrResAllocate(front, front->pm.pm_row_bytes * front->pm.pm_height, BR_MEMORY_PIXELS);
    front->device = dev;
    front->facility = facility;
    front->clut = dev->clut;
    front->backend = backend;
    facility->dispatch->_addFront((br_object_container *)facility, (br_object *)front);
    *newpm = &front->pm;
    return 0;
}
