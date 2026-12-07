/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "backend.h"

#include "device.h"
#include "drivers/softrend/types.h"
#include "core/fw/diag.h"

#include <SDL3/SDL_opengl.h>
#include <stdint.h>

#define GLREND_WIDTH 640
#define GLREND_HEIGHT 480

struct tGLRendBackend {
    unsigned int context_id;
    GLuint framebuffer;
    GLuint colour_buffer;
    GLuint depth_buffer;
    const br_device_pixelmap *target;
    br_uint_16 *readback;
    /* CPU copy of the framebuffer colour contents and the target rows they belong to, so a pass on the
     * same target only re-seeds the rows that the game changed in the pixelmap since the last flush. */
    br_uint_16 *shadow;
    const br_uint_8 *shadow_pixels;
    int shadow_width, shadow_height, shadow_row_bytes;
    int shadow_base_x, shadow_base_y;
    bool shadow_valid;
    /* Half-open bounds in top-down target pixel coordinates. */
    int dirty_left, dirty_top, dirty_right, dirty_bottom;
    bool full_readback;
    bool verify_readback;
    unsigned int checked_passes, mismatched_passes;
    void (APIENTRY *gen_framebuffers)(GLsizei count, GLuint *names);
    void (APIENTRY *bind_framebuffer)(GLenum target, GLuint name);
    GLenum (APIENTRY *check_framebuffer)(GLenum target);
    void (APIENTRY *gen_renderbuffers)(GLsizei count, GLuint *names);
    void (APIENTRY *bind_renderbuffer)(GLenum target, GLuint name);
    void (APIENTRY *renderbuffer_storage)(GLenum target, GLenum format, GLsizei width, GLsizei height);
    void (APIENTRY *attach_renderbuffer)(GLenum target, GLenum attachment, GLenum type, GLuint name);
    const GLubyte *(APIENTRY *get_string)(GLenum name);
    void (APIENTRY *get_boolean)(GLenum name, GLboolean *value);
    void (APIENTRY *read_pixels)(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, void *pixels);
    void (APIENTRY *enable)(GLenum cap);
    void (APIENTRY *depth_mask)(GLboolean enabled);
    void (APIENTRY *depth_func)(GLenum func);
    void (APIENTRY *clear_depth_value)(GLdouble value);
    void (APIENTRY *clear)(GLbitfield mask);
    void (APIENTRY *clear_colour)(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
    void (APIENTRY *colour_mask)(GLboolean r, GLboolean g, GLboolean b, GLboolean a);
    void (APIENTRY *blend_func)(GLenum src, GLenum dst);
    void (APIENTRY *alpha_func)(GLenum func, GLfloat ref);
    void (APIENTRY *begin)(GLenum mode);
    void (APIENTRY *end)(void);
    void (APIENTRY *colour)(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
    void (APIENTRY *texcoord)(GLfloat u, GLfloat v);
    void (APIENTRY *vertex)(GLfloat x, GLfloat y, GLfloat z, GLfloat w);
    void (APIENTRY *gen_textures)(GLsizei count, GLuint *names);
    void (APIENTRY *delete_textures)(GLsizei count, const GLuint *names);
    void (APIENTRY *bind_texture)(GLenum target, GLuint name);
    void (APIENTRY *texture_parameter)(GLenum target, GLenum param, GLint value);
    void (APIENTRY *texture_image)(GLenum target, GLint level, GLint internal_format, GLsizei width, GLsizei height,
        GLint border, GLenum format, GLenum type, const void *pixels);
    SDL_Window *window;
    SDL_GLContext context;
    void (APIENTRY *disable)(GLenum cap);
    void (APIENTRY *viewport)(GLint x, GLint y, GLsizei width, GLsizei height);
    void (APIENTRY *raster_pos)(GLfloat x, GLfloat y);
    void (APIENTRY *pixel_store)(GLenum name, GLint value);
    void (APIENTRY *pixel_zoom)(GLfloat x, GLfloat y);
    void (APIENTRY *draw_pixels)(GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels);
    void (APIENTRY *scissor)(GLint x, GLint y, GLsizei width, GLsizei height);
    /* From the framebuffer object extension; NULL disables mipmapping */
    void (APIENTRY *generate_mipmap)(GLenum target);
    void (APIENTRY *fog_i)(GLenum name, GLint value);
    void (APIENTRY *fog_f)(GLenum name, GLfloat value);
    void (APIENTRY *fog_fv)(GLenum name, const GLfloat *values);
    /* OpenGL 1.4 or EXT_fog_coord; without it materials are drawn without fog */
    void (APIENTRY *fog_coord)(GLfloat coord);
    bool fog;
};

static tGLRendBackend *gBackend;
static unsigned int gContextId;

#define LOAD_GL(member, symbol) do {                         \
    backend->member = (void *)SDL_GL_GetProcAddress(#symbol); \
    if (backend->member == NULL) {                           \
        SDL_SetError("Missing OpenGL entry point %s", #symbol); \
        GLRendClose(backend);                                \
        return NULL;                                         \
    }                                                        \
} while (0)

tGLRendBackend *GLRendOpen(SDL_Window *window) {
    tGLRendBackend *backend = SDL_calloc(1, sizeof(*backend));

    if (backend == NULL) {
        return NULL;
    }
    backend->window = window;
    backend->context = SDL_GL_CreateContext(window);
    if (backend->context == NULL) {
        GLRendClose(backend);
        return NULL;
    }
    /* Adaptive vsync when the driver has it, plain vsync otherwise */
    if (!SDL_GL_SetSwapInterval(-1)) {
        SDL_GL_SetSwapInterval(1);
    }
    LOAD_GL(disable, glDisable);
    LOAD_GL(viewport, glViewport);
    LOAD_GL(raster_pos, glRasterPos2f);
    LOAD_GL(pixel_store, glPixelStorei);
    LOAD_GL(pixel_zoom, glPixelZoom);
    LOAD_GL(draw_pixels, glDrawPixels);
    LOAD_GL(read_pixels, glReadPixels);
    LOAD_GL(enable, glEnable);
    LOAD_GL(get_boolean, glGetBooleanv);
    LOAD_GL(depth_mask, glDepthMask);
    LOAD_GL(depth_func, glDepthFunc);
    LOAD_GL(clear_depth_value, glClearDepth);
    LOAD_GL(clear, glClear);
    LOAD_GL(clear_colour, glClearColor);
    LOAD_GL(colour_mask, glColorMask);
    LOAD_GL(blend_func, glBlendFunc);
    LOAD_GL(alpha_func, glAlphaFunc);
    LOAD_GL(begin, glBegin);
    LOAD_GL(end, glEnd);
    LOAD_GL(colour, glColor4f);
    LOAD_GL(texcoord, glTexCoord2f);
    LOAD_GL(vertex, glVertex4f);
    LOAD_GL(gen_textures, glGenTextures);
    LOAD_GL(delete_textures, glDeleteTextures);
    LOAD_GL(bind_texture, glBindTexture);
    LOAD_GL(texture_parameter, glTexParameteri);
    LOAD_GL(texture_image, glTexImage2D);
    LOAD_GL(scissor, glScissor);
    LOAD_GL(fog_i, glFogi);
    LOAD_GL(fog_f, glFogf);
    LOAD_GL(fog_fv, glFogfv);
    backend->fog_coord = (void *)SDL_GL_GetProcAddress("glFogCoordf");
    if (backend->fog_coord == NULL && SDL_GL_ExtensionSupported("GL_EXT_fog_coord")) {
        backend->fog_coord = (void *)SDL_GL_GetProcAddress("glFogCoordfEXT");
    }
    if (SDL_GL_ExtensionSupported("GL_ARB_framebuffer_object")) {
        LOAD_GL(gen_framebuffers, glGenFramebuffers);
        LOAD_GL(bind_framebuffer, glBindFramebuffer);
        LOAD_GL(check_framebuffer, glCheckFramebufferStatus);
        LOAD_GL(gen_renderbuffers, glGenRenderbuffers);
        LOAD_GL(bind_renderbuffer, glBindRenderbuffer);
        LOAD_GL(renderbuffer_storage, glRenderbufferStorage);
        LOAD_GL(attach_renderbuffer, glFramebufferRenderbuffer);
        backend->generate_mipmap = (void *)SDL_GL_GetProcAddress("glGenerateMipmap");
    } else if (SDL_GL_ExtensionSupported("GL_EXT_framebuffer_object")) {
        LOAD_GL(gen_framebuffers, glGenFramebuffersEXT);
        LOAD_GL(bind_framebuffer, glBindFramebufferEXT);
        LOAD_GL(check_framebuffer, glCheckFramebufferStatusEXT);
        LOAD_GL(gen_renderbuffers, glGenRenderbuffersEXT);
        LOAD_GL(bind_renderbuffer, glBindRenderbufferEXT);
        LOAD_GL(renderbuffer_storage, glRenderbufferStorageEXT);
        LOAD_GL(attach_renderbuffer, glFramebufferRenderbufferEXT);
        backend->generate_mipmap = (void *)SDL_GL_GetProcAddress("glGenerateMipmapEXT");
    } else {
        SDL_SetError("glrend requires OpenGL framebuffer objects");
        GLRendClose(backend);
        return NULL;
    }

    backend->gen_framebuffers(1, &backend->framebuffer);
    backend->bind_framebuffer(GL_FRAMEBUFFER, backend->framebuffer);
    backend->gen_renderbuffers(1, &backend->colour_buffer);
    backend->bind_renderbuffer(GL_RENDERBUFFER, backend->colour_buffer);
    backend->renderbuffer_storage(GL_RENDERBUFFER, GL_RGB8, GLREND_WIDTH, GLREND_HEIGHT);
    backend->attach_renderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, backend->colour_buffer);
    backend->gen_renderbuffers(1, &backend->depth_buffer);
    backend->bind_renderbuffer(GL_RENDERBUFFER, backend->depth_buffer);
    backend->renderbuffer_storage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, GLREND_WIDTH, GLREND_HEIGHT);
    backend->attach_renderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, backend->depth_buffer);
    if (backend->check_framebuffer(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        SDL_SetError("glrend could not allocate its colour and depth buffers");
        GLRendClose(backend);
        return NULL;
    }
    backend->readback = SDL_malloc(GLREND_WIDTH * GLREND_HEIGHT * sizeof(*backend->readback));
    backend->shadow = SDL_malloc(GLREND_WIDTH * GLREND_HEIGHT * sizeof(*backend->shadow));
    if (backend->readback == NULL || backend->shadow == NULL) {
        GLRendClose(backend);
        return NULL;
    }
    backend->depth_mask(GL_TRUE);
    backend->clear_depth_value(1.0);
    backend->clear(GL_DEPTH_BUFFER_BIT);
    const char *mode = SDL_getenv("REC2_GL_READBACK");
    backend->full_readback = mode != NULL && SDL_strcmp(mode, "full") == 0;
    backend->verify_readback = mode != NULL && SDL_strcmp(mode, "verify") == 0;
    if (backend->verify_readback) {
        LOAD_GL(get_string, glGetString);
        SDL_Log("glrend verify: renderer=%s, OpenGL=%s", (const char *)backend->get_string(GL_RENDERER),
            (const char *)backend->get_string(GL_VERSION));
    }
    backend->context_id = ++gContextId;
    gBackend = backend;
    return backend;
}

void GLRendClose(tGLRendBackend *backend) {
    if (backend->context != NULL) {
        SDL_GL_DestroyContext(backend->context);
    }
    if (gBackend == backend) {
        gBackend = NULL;
    }
    if (backend->verify_readback && backend->checked_passes != 0) {
        SDL_Log("glrend verify: checked=%u mismatches=%u", backend->checked_passes, backend->mismatched_passes);
    }
    SDL_free(backend->readback);
    SDL_free(backend->shadow);
    SDL_free(backend);
}

/* Draws the source into the largest 4:3 area of the window, centred, with black bars around it. */
static void UploadPixels(tGLRendBackend *backend, const br_device_pixelmap *source, int width, int height) {
    const br_uint_8 *pixels;
    int view_x;
    int view_y;

    pixels = (const br_uint_8 *)source->pm_pixels
        + source->pm_base_y * source->pm_row_bytes + source->pm_base_x * 2;

    backend->viewport(0, 0, width, height);
    backend->disable(GL_DEPTH_TEST);
    backend->disable(GL_BLEND);
    backend->disable(GL_ALPHA_TEST);
    backend->disable(GL_TEXTURE_2D);
    backend->disable(GL_FOG);
    backend->colour_mask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    backend->clear_colour(0.0f, 0.0f, 0.0f, 1.0f);
    backend->clear(GL_COLOR_BUFFER_BIT);
    if (width * 3 > height * 4) {
        view_x = (width - height * 4 / 3) / 2;
        view_y = 0;
        width = height * 4 / 3;
    } else {
        view_x = 0;
        view_y = (height - width * 3 / 4) / 2;
        height = width * 3 / 4;
    }
    backend->viewport(view_x, view_y, width, height);
    backend->pixel_store(GL_UNPACK_ALIGNMENT, 1);
    backend->pixel_store(GL_UNPACK_ROW_LENGTH, source->pm_row_bytes / 2);
    backend->raster_pos(-1.0f, 1.0f);
    backend->pixel_zoom((float)width / source->pm_width, -(float)height / source->pm_height);
    backend->draw_pixels(source->pm_width, source->pm_height, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, pixels);
    backend->pixel_zoom(1.0f, 1.0f);
    backend->pixel_store(GL_UNPACK_ROW_LENGTH, 0);
}

static const br_uint_8 *TargetPixels(const br_device_pixelmap *target) {
    return (const br_uint_8 *)target->pm_pixels + target->pm_base_y * target->pm_row_bytes + target->pm_base_x * 2;
}

/* Colour targets and depth rectangles share the fixed framebuffer's top-down pixel grid. */
static void TargetScissor(tGLRendBackend *backend, const br_device_pixelmap *target) {
    backend->enable(GL_SCISSOR_TEST);
    backend->scissor(target->pm_base_x, GLREND_HEIGHT - target->pm_base_y - target->pm_height,
        target->pm_width, target->pm_height);
}

/* Seed rows [first, first + count) of the bound framebuffer from the target pixelmap. */
static void SeedRows(tGLRendBackend *backend, const br_device_pixelmap *target, int first, int count) {
    const br_uint_8 *pixels = TargetPixels(target);
    int y;

    backend->viewport(target->pm_base_x, GLREND_HEIGHT - target->pm_base_y - target->pm_height,
        target->pm_width, target->pm_height);
    backend->disable(GL_DEPTH_TEST);
    backend->disable(GL_BLEND);
    backend->disable(GL_ALPHA_TEST);
    backend->disable(GL_TEXTURE_2D);
    backend->disable(GL_FOG);
    backend->colour_mask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    backend->pixel_store(GL_UNPACK_ALIGNMENT, 1);
    backend->pixel_store(GL_UNPACK_ROW_LENGTH, target->pm_row_bytes / 2);
    backend->raster_pos(-1.0f, 1.0f - 2.0f * first / target->pm_height);
    backend->pixel_zoom(1.0f, -1.0f);
    backend->draw_pixels(target->pm_width, count, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, pixels + first * target->pm_row_bytes);
    backend->pixel_zoom(1.0f, 1.0f);
    backend->pixel_store(GL_UNPACK_ROW_LENGTH, 0);
    for (y = first; y < first + count; y++) {
        SDL_memcpy(backend->shadow + y * target->pm_width, pixels + y * target->pm_row_bytes,
            target->pm_width * sizeof(*backend->shadow));
    }
}

/* Make the framebuffer hold the target's pixels. When it already holds this target, only the rows
 * that differ from the shadow are uploaded: the frontend renders each 3D menu item as its own pass,
 * and a full-screen upload per pass made the main menu (and its cursor) slow. */
static void SeedTarget(tGLRendBackend *backend, const br_device_pixelmap *target) {
    const br_uint_8 *pixels = TargetPixels(target);
    size_t bytes = target->pm_width * sizeof(*backend->shadow);
    int first;
    int last;

    if (backend->full_readback || !backend->shadow_valid || backend->shadow_pixels != pixels
        || backend->shadow_width != target->pm_width || backend->shadow_height != target->pm_height
        || backend->shadow_row_bytes != target->pm_row_bytes
        || backend->shadow_base_x != target->pm_base_x || backend->shadow_base_y != target->pm_base_y) {
        SeedRows(backend, target, 0, target->pm_height);
        backend->shadow_pixels = pixels;
        backend->shadow_width = target->pm_width;
        backend->shadow_height = target->pm_height;
        backend->shadow_row_bytes = target->pm_row_bytes;
        backend->shadow_base_x = target->pm_base_x;
        backend->shadow_base_y = target->pm_base_y;
        backend->shadow_valid = !backend->full_readback;
        return;
    }
    for (first = 0; first < target->pm_height; first++) {
        if (SDL_memcmp(pixels + first * target->pm_row_bytes, backend->shadow + first * target->pm_width, bytes) != 0) {
            break;
        }
    }
    if (first == target->pm_height) {
        return;
    }
    for (last = target->pm_height - 1; last > first; last--) {
        if (SDL_memcmp(pixels + last * target->pm_row_bytes, backend->shadow + last * target->pm_width, bytes) != 0) {
            break;
        }
    }
    SeedRows(backend, target, first, last - first + 1);
}

static void IncludeVertex(tGLRendBackend *backend, const br_device_pixelmap *target, float x, float y) {
    /* Bound the cast and fall back conservatively for non-finite or extreme coordinates. */
    if (!(x >= -8192.0f && x <= 8192.0f && y >= -8192.0f && y <= 8192.0f)) {
        backend->dirty_left = backend->dirty_top = 0;
        backend->dirty_right = target->pm_width;
        backend->dirty_bottom = target->pm_height;
        return;
    }
    /* Include rasterization at primitive edges and rounding to integer pixels. */
    backend->dirty_left = SDL_min(backend->dirty_left, (int)x - 2);
    backend->dirty_top = SDL_min(backend->dirty_top, (int)y - 2);
    backend->dirty_right = SDL_max(backend->dirty_right, (int)x + 3);
    backend->dirty_bottom = SDL_max(backend->dirty_bottom, (int)y + 3);
}

static void VerifyReadback(tGLRendBackend *backend, const br_device_pixelmap *target, br_uint_8 *pixels) {
    int y;
    bool mismatch = false;

    backend->read_pixels(target->pm_base_x, GLREND_HEIGHT - target->pm_base_y - target->pm_height,
        target->pm_width, target->pm_height,
        GL_RGB, GL_UNSIGNED_SHORT_5_6_5, backend->readback);
    for (y = 0; y < target->pm_height; y++) {
        const br_uint_16 *reference = backend->readback + (target->pm_height - 1 - y) * target->pm_width;
        void *row = pixels + y * target->pm_row_bytes;
        size_t bytes = target->pm_width * sizeof(*reference);

        if (SDL_memcmp(row, reference, bytes) != 0) {
            if (!mismatch && backend->mismatched_passes == 0) {
                SDL_Log("glrend verify: first mismatch on pass %u, row %d", backend->checked_passes + 1, y);
            }
            mismatch = true;
            SDL_memcpy(row, reference, bytes);
        }
    }
    backend->checked_passes++;
    backend->mismatched_passes += mismatch;
    if (mismatch || backend->checked_passes == 1 || backend->checked_passes % 256 == 0) {
        SDL_Log("glrend verify: checked=%u mismatches=%u", backend->checked_passes, backend->mismatched_passes);
    }
}

br_error GLRendFlush(void) {
    tGLRendBackend *backend = gBackend;
    const br_device_pixelmap *target;
    br_uint_8 *pixels;
    int y;

    if (backend == NULL || backend->target == NULL) {
        return 0;
    }
    if (SDL_GL_GetCurrentContext() != backend->context
        && !SDL_GL_MakeCurrent(backend->window, backend->context)) {
        return 0x1002;
    }
    target = backend->target;
    backend->bind_framebuffer(GL_FRAMEBUFFER, backend->framebuffer);
    backend->pixel_store(GL_PACK_ALIGNMENT, 1);
    pixels = (br_uint_8 *)target->pm_pixels
        + target->pm_base_y * target->pm_row_bytes + target->pm_base_x * 2;
    int left = SDL_max(backend->dirty_left, 0);
    int top = SDL_max(backend->dirty_top, 0);
    int right = SDL_min(backend->dirty_right, target->pm_width);
    int bottom = SDL_min(backend->dirty_bottom, target->pm_height);
    int width = right - left;

    if (width > 0 && bottom > top) {
        backend->read_pixels(target->pm_base_x + left, GLREND_HEIGHT - target->pm_base_y - bottom,
            width, bottom - top,
            GL_RGB, GL_UNSIGNED_SHORT_5_6_5, backend->readback);
        for (y = top; y < bottom; y++) {
            SDL_memcpy(pixels + y * target->pm_row_bytes + left * sizeof(*backend->readback),
                backend->readback + (bottom - 1 - y) * width, width * sizeof(*backend->readback));
            if (backend->shadow_valid) {
                SDL_memcpy(backend->shadow + y * target->pm_width + left,
                    backend->readback + (bottom - 1 - y) * width, width * sizeof(*backend->readback));
            }
        }
    }
    if (backend->verify_readback) {
        VerifyReadback(backend, target, pixels);
    }
    backend->disable(GL_SCISSOR_TEST);
    backend->target = NULL;
    return 0;
}

br_error GLRendPresent(tGLRendBackend *backend, const br_device_pixelmap *source) {
    int width;
    int height;

    if (backend == NULL || backend->context == NULL || source == NULL
        || source->pm_type != BR_PMT_RGB_565 || source->pm_pixels == NULL
        || source->pm_width == 0 || source->pm_height == 0 || source->pm_row_bytes <= 0) {
        return 0x1002;
    }
    if (!SDL_GL_MakeCurrent(backend->window, backend->context)
        || !SDL_GetWindowSizeInPixels(backend->window, &width, &height)) {
        return 0x1002;
    }
    if (GLRendFlush() != 0 || width <= 0 || height <= 0) {
        return 0x1002;
    }
    backend->bind_framebuffer(GL_FRAMEBUFFER, 0);
    UploadPixels(backend, source, width, height);
    return SDL_GL_SwapWindow(backend->window) ? 0 : 0x1002;
}

/* The rectangle is clipped to the depth pixelmap and has already had its origin applied, but not its base.
 * Map it into the shared framebuffer independently of the current colour target; 0xffff is the far plane. */
void GLRendClearDepth(const br_device_pixelmap *depth, const br_rectangle *rect, br_uint_32 value) {
    tGLRendBackend *backend = gBackend;
    GLboolean depth_write;
    int left;
    int top;
    int width;
    int height;

    if (backend == NULL || backend->context == NULL || depth == NULL || rect == NULL
        || rect->x < 0 || rect->y < 0 || rect->w <= 0 || rect->h <= 0
        || rect->w > depth->pm_width - rect->x || rect->h > depth->pm_height - rect->y) {
        return;
    }
    left = depth->pm_base_x + rect->x;
    top = depth->pm_base_y + rect->y;
    /* ScreenSmaller shifts the depth base without shrinking its logical width. Clear the overlap. */
    width = SDL_min(rect->w, GLREND_WIDTH - left);
    height = SDL_min(rect->h, GLREND_HEIGHT - top);
    if (width <= 0 || height <= 0) {
        return;
    }
    if (SDL_GL_GetCurrentContext() != backend->context
        && !SDL_GL_MakeCurrent(backend->window, backend->context)) {
        return;
    }
    backend->bind_framebuffer(GL_FRAMEBUFFER, backend->framebuffer);
    backend->enable(GL_SCISSOR_TEST);
    backend->scissor(left, GLREND_HEIGHT - top - height, width, height);
    /* A clear between primitive submissions must preserve the material's depth-write state. */
    backend->get_boolean(GL_DEPTH_WRITEMASK, &depth_write);
    backend->depth_mask(GL_TRUE);
    backend->clear_depth_value((value & 0xffff) / 65535.0);
    backend->clear(GL_DEPTH_BUFFER_BIT);
    backend->depth_mask(depth_write);
    if (backend->target != NULL) {
        TargetScissor(backend, backend->target);
    } else {
        backend->disable(GL_SCISSOR_TEST);
    }
}

void GLRendReleaseTexture(br_buffer_stored_glrend *buffer) {
    if (gBackend != NULL && buffer->texture != 0 && buffer->context_id == gBackend->context_id) {
        gBackend->delete_textures(1, &buffer->texture);
    }
    buffer->texture = 0;
}

static bool BindTexture(tGLRendBackend *backend, br_buffer_stored_glrend *buffer) {
    const br_device_pixelmap *source = buffer->source;
    const br_uint_8 *pixels;
    const br_colour *palette;
    br_uint_32 palette_version = 0;
    br_uint_8 *converted;
    int bytes_per_pixel;
    int x;
    int y;

    if (buffer->context_id != backend->context_id) {
        buffer->texture = 0;
        buffer->dirty = 1;
        buffer->context_id = backend->context_id;
    }
    if (source == NULL || source->pm_pixels == NULL || source->pm_width == 0 || source->pm_height == 0) {
        return false;
    }
    if (source->pm_type == BR_PMT_INDEX_8 && (source->pm_map == NULL || source->pm_map->pixels == NULL)) {
        palette_version = DriverDeviceGL.clut->palette_version;
    }
    if (buffer->texture != 0 && !buffer->dirty && buffer->palette_version == palette_version) {
        backend->bind_texture(GL_TEXTURE_2D, buffer->texture);
        return true;
    }

    switch (source->pm_type) {
    case BR_PMT_INDEX_8:
        bytes_per_pixel = 1;
        break;
    case BR_PMT_RGB_565:
    case BR_PMT_RGB_555:
    case BR_PMT_ARGB_1555:
    case BR_PMT_RGBA_4444:
        bytes_per_pixel = 2;
        break;
    default:
        return false;
    }
    converted = SDL_malloc((size_t)source->pm_width * source->pm_height * 4);
    if (converted == NULL) {
        return false;
    }
    palette = source->pm_map != NULL && source->pm_map->pixels != NULL ? source->pm_map->pixels : DriverDeviceGL.clut->entries;
    pixels = (const br_uint_8 *)source->pm_pixels
        + source->pm_base_y * source->pm_row_bytes + source->pm_base_x * bytes_per_pixel;
    for (y = 0; y < source->pm_height; y++) {
        const br_uint_8 *row = pixels + y * source->pm_row_bytes;
        br_uint_8 *rgba = converted + y * source->pm_width * 4;

        for (x = 0; x < source->pm_width; x++, rgba += 4) {
            br_uint_16 value;
            if (source->pm_type == BR_PMT_INDEX_8) {
                br_colour colour = palette[row[x]];

                rgba[0] = colour >> 16;
                rgba[1] = colour >> 8;
                rgba[2] = colour;
                /* Index 0 is transparent: the TIFF loader and the SW frontend's buttons use it for the background */
                rgba[3] = row[x] != 0 ? 255 : 0;
                continue;
            }
            SDL_memcpy(&value, row + x * 2, sizeof(value));
            if (source->pm_type == BR_PMT_RGB_565) {
                rgba[0] = ((value >> 11) & 31) * 255 / 31;
                rgba[1] = ((value >> 5) & 63) * 255 / 63;
                rgba[2] = (value & 31) * 255 / 31;
                rgba[3] = 255;
            } else if (source->pm_type == BR_PMT_RGBA_4444) {
                rgba[0] = ((value >> 8) & 15) * 17;
                rgba[1] = ((value >> 4) & 15) * 17;
                rgba[2] = (value & 15) * 17;
                rgba[3] = (value >> 12) * 17;
            } else {
                rgba[0] = ((value >> 10) & 31) * 255 / 31;
                rgba[1] = ((value >> 5) & 31) * 255 / 31;
                rgba[2] = (value & 31) * 255 / 31;
                rgba[3] = source->pm_type == BR_PMT_RGB_555 || (value & 0x8000) ? 255 : 0;
            }
        }
    }
    if (buffer->texture == 0) {
        backend->gen_textures(1, &buffer->texture);
    }
    backend->bind_texture(GL_TEXTURE_2D, buffer->texture);
    backend->pixel_store(GL_UNPACK_ALIGNMENT, 1);
    backend->texture_image(GL_TEXTURE_2D, 0, GL_RGBA, source->pm_width, source->pm_height,
        0, GL_RGBA, GL_UNSIGNED_BYTE, converted);
    if (backend->generate_mipmap != NULL) {
        backend->generate_mipmap(GL_TEXTURE_2D);
    }
    SDL_free(converted);
    buffer->dirty = 0;
    buffer->palette_version = palette_version;
    return true;
}

br_error GLRendRenderBegin(br_primitive_state_glrend *state, const brp_block *block) {
    tGLRendBackend *backend = gBackend;
    const br_device_pixelmap *target = state->out.pixelmap;
    br_buffer_stored_glrend *texture = state->prim.colour_map;
    br_uint_32 flags = state->prim.flags;
    bool blended = (block->flags & BR_PRIMF_BLENDED) != 0;
    bool colour_write = (flags & PRIMF_COLOUR_WRITE) != 0;

    if (backend == NULL || backend->context == NULL || target == NULL || target->pm_pixels == NULL || target->pm_type != BR_PMT_RGB_565
        || target->pm_base_x + target->pm_width > GLREND_WIDTH
        || target->pm_base_y + target->pm_height > GLREND_HEIGHT
        || target->pm_width == 0 || target->pm_height == 0 || target->pm_row_bytes <= 0) {
        return 0x1002;
    }
    if (SDL_GL_GetCurrentContext() != backend->context
        && !SDL_GL_MakeCurrent(backend->window, backend->context)) {
        return 0x1002;
    }
    if (backend->target != target) {
        if (GLRendFlush() != 0) {
            return 0x1002;
        }
        backend->bind_framebuffer(GL_FRAMEBUFFER, backend->framebuffer);
        /* Presenting set the window-sized viewport, and SeedTarget only sets it when it uploads rows */
        backend->viewport(target->pm_base_x, GLREND_HEIGHT - target->pm_base_y - target->pm_height,
            target->pm_width, target->pm_height);
        /* Viewport edges alone do not confine point and line rasterization to the target. */
        TargetScissor(backend, target);
        SeedTarget(backend, target);
        backend->target = target;
        backend->dirty_left = backend->full_readback ? 0 : target->pm_width;
        backend->dirty_top = backend->full_readback ? 0 : target->pm_height;
        backend->dirty_right = backend->full_readback ? target->pm_width : 0;
        backend->dirty_bottom = backend->full_readback ? target->pm_height : 0;
    }
    if (state->out.depth != NULL && !(flags & PRIMF_DECAL)) {
        backend->enable(GL_DEPTH_TEST);
        backend->depth_func(GL_LEQUAL);
    } else {
        backend->disable(GL_DEPTH_TEST);
    }
    backend->depth_mask(!blended && (flags & PRIMF_DEPTH_WRITE) != 0);
    backend->colour_mask(colour_write, colour_write, colour_write, colour_write);
    if (blended) {
        backend->enable(GL_BLEND);
        backend->blend_func(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        backend->enable(GL_ALPHA_TEST);
        backend->alpha_func(GL_GREATER, 0.0f);
    } else {
        backend->disable(GL_BLEND);
        backend->disable(GL_ALPHA_TEST);
    }
    if (texture != NULL && BindTexture(backend, texture)) {
        GLint filter = state->prim.map_interpolation == BRT_LINEAR ? GL_LINEAR : GL_NEAREST;
        GLint min_filter = filter;

        /* BRender: map_antialiasing enables mipmapping, mip_interpolation blends between the levels (d3d/match.c) */
        if (state->prim.map_antialiasing != BRT_NONE && backend->generate_mipmap != NULL) {
            if (state->prim.mip_interpolation != BRT_NONE) {
                min_filter = filter == GL_LINEAR ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_LINEAR;
            } else {
                min_filter = filter == GL_LINEAR ? GL_LINEAR_MIPMAP_NEAREST : GL_NEAREST_MIPMAP_NEAREST;
            }
        }
        /* Indexed textures are cut out at index 0: drop those texels and keep them out of the depth buffer */
        if (texture->source != NULL && texture->source->pm_type == BR_PMT_INDEX_8 && !blended) {
            backend->enable(GL_ALPHA_TEST);
            backend->alpha_func(GL_GREATER, 0.0f);
        }
        backend->enable(GL_TEXTURE_2D);
        backend->texture_parameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, min_filter);
        backend->texture_parameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    } else {
        backend->disable(GL_TEXTURE_2D);
    }
    /* Linear fog over the view depth, as the Glide driver's fog table: fog_min/fog_max are view distances */
    backend->fog = state->prim.fog_type != BRT_NONE && backend->fog_coord != NULL && state->prim.fog_max > state->prim.fog_min;
    if (backend->fog) {
        GLfloat fog_colour[4];

        fog_colour[0] = BR_RED(state->prim.fog_colour) / 255.0f;
        fog_colour[1] = BR_GRN(state->prim.fog_colour) / 255.0f;
        fog_colour[2] = BR_BLU(state->prim.fog_colour) / 255.0f;
        fog_colour[3] = 1.0f;
        backend->enable(GL_FOG);
        backend->fog_i(GL_FOG_MODE, GL_LINEAR);
        backend->fog_i(GL_FOG_COORDINATE_SOURCE, GL_FOG_COORDINATE);
        backend->fog_f(GL_FOG_START, state->prim.fog_min);
        backend->fog_f(GL_FOG_END, state->prim.fog_max);
        backend->fog_fv(GL_FOG_COLOR, fog_colour);
    } else {
        backend->disable(GL_FOG);
    }
    return 0;
}

void GLRendDraw(const br_primitive_state_glrend *state, brp_vertex **vertices, int count, bool constant_colour) {
    tGLRendBackend *backend = gBackend;
    const br_device_pixelmap *target = state->out.pixelmap;
    GLenum mode = count == 3 ? GL_TRIANGLES : count == 2 ? GL_LINES : GL_POINTS;
    bool textured = state->prim.colour_map != NULL;
    bool use_colour = !textured || (state->prim.flags & PRIMF_MODULATE);
    float alpha = state->prim.flags & PRIMF_BLEND ? SDL_clamp(state->prim.alpha_val / 255.0f * state->prim.material_alpha, 0.0f, 1.0f) : 1.0f;
    int i;

    backend->begin(mode);
    for (i = 0; i < count; i++) {
        const float *v = vertices[i]->comp_f;
        const float *colour = vertices[constant_colour ? 0 : i]->comp_f;
        float x = (v[C_SX] - target->pm_base_x) * 2.0f / target->pm_width - 1.0f;
        float y = 1.0f - (v[C_SY] - target->pm_base_y) * 2.0f / target->pm_height;
        float z = v[C_SZ] / 32768.0f - 1.0f;
        float w = 1.0f;

        if (textured) {
            backend->texcoord(v[C_U], v[C_V]);
            if ((state->prim.flags & PRIMF_PERSPECTIVE) && v[C_W] > 0.0f) {
                w = v[C_W];
            }
        }
        if (use_colour) {
            backend->colour(colour[C_R] / 255.0f, colour[C_G] / 255.0f, colour[C_B] / 255.0f, alpha);
        } else {
            backend->colour(1.0f, 1.0f, 1.0f, alpha);
        }
        if (!backend->full_readback && (state->prim.flags & PRIMF_COLOUR_WRITE)) {
            IncludeVertex(backend, target, v[C_SX] - target->pm_base_x, v[C_SY] - target->pm_base_y);
        }
        if (backend->fog) {
            backend->fog_coord(v[C_W]);
        }
        backend->vertex(x * w, y * w, z * w, w);
    }
    backend->end();
}
