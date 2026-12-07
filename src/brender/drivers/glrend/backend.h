/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GLREND_BACKEND_H
#define GLREND_BACKEND_H

#include <SDL3/SDL.h>
#include "types.h"

typedef struct tGLRendBackend tGLRendBackend;

tGLRendBackend *GLRendOpen(SDL_Window *window);
void GLRendClose(tGLRendBackend *backend);
br_error GLRendPresent(tGLRendBackend *backend, const br_device_pixelmap *source);

br_error GLRendFlush(void);
void GLRendClearDepth(const br_device_pixelmap *depth, const br_rectangle *rect, br_uint_32 value);
br_error GLRendRenderBegin(br_primitive_state_glrend *state, const brp_block *block);
void GLRendDraw(const br_primitive_state_glrend *state, brp_vertex **vertices, int count, bool constant_colour);
void GLRendReleaseTexture(br_buffer_stored_glrend *buffer);

#endif
