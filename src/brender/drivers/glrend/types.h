/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GLREND_TYPES_H
#define GLREND_TYPES_H

#include <brender/brender.h>

#define CLUT_SIZE 256

typedef struct br_object_glrend {
    void *dispatch;
    const char *identifier;
} br_object_glrend;

typedef struct br_device_clut_glrend {
    struct br_device_clut_dispatch *dispatch;
    const char *identifier;
    br_colour entries[CLUT_SIZE];
    br_uint_32 palette_version;
} br_device_clut_glrend;

typedef struct br_device_glrend {
    const struct br_device_dispatch *dispatch;
    const char *identifier;
    br_uint_32 version;
    const char *creator;
    const char *title;
    const char *product;
    const char *product_version;
    void *object_list;
    void *res;
    br_device_clut_glrend *clut;
} br_device_glrend;

typedef struct br_output_facility_glrend {
    struct br_output_facility_dispatch *dispatch;
    const char *identifier;
    void *object_list;
    br_int_32 width;
    br_int_32 height;
    br_int_32 colour_bits;
    br_uint_8 colour_type;
    br_boolean indexed;
    br_boolean fullscreen;
    br_int_32 num_instances;
} br_output_facility_glrend;

#define PRIMF_SMOOTH       0x001
#define PRIMF_PERSPECTIVE  0x002
#define PRIMF_DECAL        0x004
#define PRIMF_DEPTH_WRITE  0x010
#define PRIMF_COLOUR_WRITE 0x020
#define PRIMF_BLEND        0x080
#define PRIMF_MODULATE     0x200

typedef struct br_primitive_library_glrend {
    br_primitive_library_dispatch *dispatch;
    const char *identifier;
    void *object_list;
} br_primitive_library_glrend;

typedef struct br_buffer_stored_glrend {
    br_buffer_stored_dispatch *dispatch;
    const char *identifier;
    br_primitive_library_glrend *plib;
    const br_device_pixelmap *source;
    unsigned int texture;
    unsigned int context_id;
    br_uint_32 palette_version;
    br_boolean dirty;
} br_buffer_stored_glrend;

typedef struct br_primitive_state_glrend {
    br_primitive_state_dispatch *dispatch;
    const char *identifier;
    br_primitive_library_glrend *plib;
    struct {
        br_uint_32 timestamp;
        br_uint_32 timestamp_major;
        br_uint_32 flags;
        br_token colour_type;
        br_buffer_stored_glrend *colour_map;
        br_token map_antialiasing;
        br_token map_interpolation;
        br_token mip_interpolation;
        br_token fog_type;
        br_colour fog_colour;
        float fog_min;
        float fog_max;
        /* BRT_OPACITY_X, 0..255: the game's own translucency (BR_FIXED_INT(0x80) is 50%) */
        float alpha_val;
        /* BRT_OPACITY_F, 0..1: material opacity (prepmatl.c scales br_material.opacity by 1/255) */
        float material_alpha;
    } prim;
    struct {
        br_uint_32 timestamp;
        br_uint_32 timestamp_major;
        br_device_pixelmap *pixelmap;
        br_device_pixelmap *depth;
    } out;
    struct {
        br_token last_type;
        br_uint_32 block_flags;
        br_uint_32 vertex_components;
        br_uint_32 constant_components;
        br_uint_32 timestamp_out;
    } cache;
    brp_block point_block;
    brp_block line_block;
    brp_block triangle_block;
} br_primitive_state_glrend;

#endif
