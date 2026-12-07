/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "32-spark.h"

#include "00-car.h"
#include "09-funks.h"
#include "08-loading1.h"
#include "10-loading2.h"
#include "13-crush1.h"
#include "15-displays.h"
#include "18-graphics2.h"
#include "23-piping.h"
#include "30-opponent.h"
#include "23-piping-ar.h"
#include "36-trig.h"
#include "41-utility.h"
#include "49-physics.h"
#include "49-physics-collide.h"
#include "52-errors.h"
#include "59-camera.h"
#include "60-phil.h"
#include "61-pedestrn.h"
#include "63-loading3.h"
#include "70-packfile.h"

#include "globvars.h"
#include "globvrkm.h"
#include "globvrpb.h"
#include "rec2_macros.h"

#include "c2_string.h"

// GLOBAL: CARMA2_HW 0x00660110
// GLOBAL: CARMA2_SW 0x0065aa58
// GLOBAL: CARMA2_CHEAT 0x00667958
int gSmoke_on = 1;

#ifdef REC2_HW
// GLOBAL: CARMA2_HW 0x006b7840
// GLOBAL: CARMA2_CHEAT 0x006beee0
int gShade_list[16];

// GLOBAL: CARMA2_HW 0x00660140
// GLOBAL: CARMA2_CHEAT 0x00667988
int* gShade_table = &gShade_list[8];
#endif

#ifdef REC2_SW
// GLOBAL: CARMA2_SW 0x006ae520
br_pixelmap* gShade_list[16];

// GLOBAL: CARMA2_SW 0x0065aa88
br_pixelmap** gShade_table = &gShade_list[8];
#endif

// GLOBAL: CARMA2_HW 0x006a82b4
// GLOBAL: CARMA2_SW 0x006a2314
// GLOBAL: CARMA2_CHEAT 0x006afe2c
int gNum_dust_tables;

// GLOBAL: CARMA2_HW 0x006aa57c
// GLOBAL: CARMA2_SW 0x006a3fc8
// GLOBAL: CARMA2_CHEAT 0x006b20f4
int gSpark_flags;

// GLOBAL: CARMA2_HW 0x006aa5ac
// GLOBAL: CARMA2_SW 0x006a3ffc
// GLOBAL: CARMA2_CHEAT 0x006b2124
br_pixelmap* gIt_shade_table;

// GLOBAL: CARMA2_HW 0x006aa5b0
// GLOBAL: CARMA2_SW 0x006a4000
// GLOBAL: CARMA2_CHEAT 0x006b2128
int gAFE_color_cycle;

// GLOBAL: CARMA2_HW 0x006aa590
// GLOBAL: CARMA2_SW 0x006a3fe0
// GLOBAL: CARMA2_CHEAT 0x006b2108
int gSmoke_flags;

// GLOBAL: CARMA2_HW 0x006aa594
// GLOBAL: CARMA2_SW 0x006a3fe4
// GLOBAL: CARMA2_CHEAT 0x006b210c
int gSmoke_num;

// GLOBAL: CARMA2_HW 0x006a8760
// GLOBAL: CARMA2_CHEAT 0x006b02d8
tBRender_smoke* gBR_smoke_pointers[35];

// GLOBAL: CARMA2_HW 0x006a87f0
// GLOBAL: CARMA2_CHEAT 0x006b0368
tBRender_smoke gBR_smoke_structs[35] = { 0 };

// GLOBAL: CARMA2_HW 0x006a8ce0
// GLOBAL: CARMA2_SW 0x006a2730
// GLOBAL: CARMA2_CHEAT 0x006b0858
tSmoke gSmoke[25] = { 0 };

// GLOBAL: CARMA2_HW 0x006aa388
// GLOBAL: CARMA2_SW 0x006a3dd8
// GLOBAL: CARMA2_CHEAT 0x006b1f00
tReplay_splash gReplay_splashes[10] = { 0 };

// GLOBAL: CARMA2_HW 0x006aa568
// GLOBAL: CARMA2_SW 0x006a3fb8
// GLOBAL: CARMA2_CHEAT 0x006b20e0
int gDust_rotate = 0;

// GLOBAL: CARMA2_HW 0x006aa56c
// GLOBAL: CARMA2_CHEAT 0x006b20e4
int gN_BR_smoke_structs;

// GLOBAL: CARMA2_HW 0x006aa574
// GLOBAL: CARMA2_SW 0x006a3fc0
// GLOBAL: CARMA2_CHEAT 0x006b20ec
int gReplay_splash_flags;

// GLOBAL: CARMA2_HW 0x006a9180
// GLOBAL: CARMA2_SW 0x006a2bd0
// GLOBAL: CARMA2_CHEAT 0x006b0cf8
tShrapnel gShrapnel[30] = { 0 };

// GLOBAL: CARMA2_HW 0x006a96a8
// GLOBAL: CARMA2_SW 0x006a30f8
// GLOBAL: CARMA2_CHEAT 0x006b1220
tSmoke_column gSmoke_column[10] = { 0 };

// GLOBAL: CARMA2_HW 0x006a9b80
// GLOBAL: CARMA2_SW 0x006a35d0
// GLOBAL: CARMA2_CHEAT 0x006b16f8
tSpark gSparks[32] = { 0 };

// GLOBAL: CARMA2_HW 0x006aa380
// GLOBAL: CARMA2_SW 0x006a3dd0
// GLOBAL: CARMA2_CHEAT 0x006b1ef8
br_model* gLollipop_model = NULL;

// GLOBAL: CARMA2_HW 0x006aa59c
// GLOBAL: CARMA2_SW 0x006a3fec
// GLOBAL: CARMA2_CHEAT 0x006b2114
int gColumn_flags;

// GLOBAL: CARMA2_HW 0x006aa5a0
// GLOBAL: CARMA2_SW 0x006a3ff0
// GLOBAL: CARMA2_CHEAT 0x006b2118
int gNext_column;

// GLOBAL: CARMA2_HW 0x006aa580
// GLOBAL: CARMA2_SW 0x006a3fcc
// GLOBAL: CARMA2_CHEAT 0x006b20f8
int gNext_shrapnel;

// GLOBAL: CARMA2_HW 0x006aa578
// GLOBAL: CARMA2_SW 0x006a3fc4
// GLOBAL: CARMA2_CHEAT 0x006b20f0
int gNext_spark;

// GLOBAL: CARMA2_HW 0x006a82ac
// GLOBAL: CARMA2_SW 0x006a230c
// GLOBAL: CARMA2_CHEAT 0x006afe24
int gNext_splash;

// GLOBAL: CARMA2_HW 0x006aa584
// GLOBAL: CARMA2_SW 0x006a3fd0
// GLOBAL: CARMA2_CHEAT 0x006b20fc
int gShrapnel_flags;

// GLOBAL: CARMA2_HW 0x006aa588
// GLOBAL: CARMA2_SW 0x006a3fd8
// GLOBAL: CARMA2_CHEAT 0x006b2100
br_model* gShrapnel_model[2];

// GLOBAL: CARMA2_HW 0x006b7880
// GLOBAL: CARMA2_SW 0x006ae560
// GLOBAL: CARMA2_CHEAT 0x006bef20
br_material* gBlack_material;

// GLOBAL: CARMA2_HW 0x006b7884
// GLOBAL: CARMA2_SW 0x006ae564
// GLOBAL: CARMA2_CHEAT 0x006bef24
tU32 gNext_AFE_color_cycle;

// GLOBAL: CARMA2_HW 0x006b7888
// GLOBAL: CARMA2_SW 0x006ae568
// GLOBAL: CARMA2_CHEAT 0x006bef28
tSmashable_environment_name* gSmashable_noncars;

// GLOBAL: CARMA2_HW 0x006b788c
// GLOBAL: CARMA2_SW 0x006ae56c
// GLOBAL: CARMA2_CHEAT 0x006bef2c
int gCount_smashable_noncars;

#ifdef REC2_SW
// GLOBAL: CARMA2_SW 0x006a3fe8
int gOffset;
#endif

// GLOBAL: CARMA2_HW 0x006a8718
// GLOBAL: CARMA2_SW 0x006a26e8
// GLOBAL: CARMA2_CHEAT 0x006b0290
br_matrix4 gCameraToScreen;

// GLOBAL: CARMA2_HW 0x006a82b0
// GLOBAL: CARMA2_SW 0x006a2310
// GLOBAL: CARMA2_CHEAT 0x006afe28
br_camera* gSpark_cam;

// GLOBAL: CARMA2_HW 0x006a82a8
// GLOBAL: CARMA2_SW 0x006a2308
// GLOBAL: CARMA2_CHEAT 0x006afe20
tCar_spec* gCar_of_material;

// GLOBAL: CARMA2_HW 0x00660118
// GLOBAL: CARMA2_SW 0x0065aa60
// GLOBAL: CARMA2_CHEAT 0x00667960
static tU8 gFlame_frame_size[20][2] = {
    { 20, 25 }, { 24, 32 }, { 24, 34 }, { 28, 44 }, { 28, 49 },
    { 32, 53 }, { 28, 61 }, { 28, 69 }, { 24, 61 }, { 28, 64 },
    { 24, 70 }, { 20, 65 }, { 20, 64 }, { 20, 74 }, { 28, 55 },
    { 24, 62 }, { 28, 47 }, { 20, 51 }, { 20, 45 }, { 20, 45 },
};

// GLOBAL: CARMA2_HW 0x006aa5a4
// GLOBAL: CARMA2_SW 0x006a3ff4
// GLOBAL: CARMA2_CHEAT 0x006b211c
int gNum_splash_types;

// GLOBAL: CARMA2_HW 0x006a82b8
// GLOBAL: CARMA2_SW 0x006a2318
// GLOBAL: CARMA2_CHEAT 0x006afe30
tSplash gSplash[32] = { 0 };

// GLOBAL: CARMA2_HW 0x006a8638
// GLOBAL: CARMA2_SW 0x006a2698
// GLOBAL: CARMA2_CHEAT 0x006b01b0
br_pixelmap* gFlame_map[20] = { 0 };

#if defined(REC2_SW)
// GLOBAL: CARMA2_SW 0x006a26e8
br_matrix4 gCameraToScreen = { { { 0.0f } } };
#elif defined(REC2_MATCHING)
#ifdef REC2_HW
// GLOBAL: CARMA2_HW 0x006a8688
// GLOBAL: CARMA2_CHEAT 0x006b0200
undefined4 gDAT_006a8688 = 0;
#endif
#endif

// GLOBAL: CARMA2_HW 0x006aa570
// GLOBAL: CARMA2_SW 0x006a3fbc
// GLOBAL: CARMA2_CHEAT 0x006b20e8
int gSplash_flags;

// GLOBAL: CARMA2_HW 0x006a9130
// GLOBAL: CARMA2_SW 0x006a2b80
// GLOBAL: CARMA2_CHEAT 0x006b0ca8
br_material* gSplash_material[20];

// GLOBAL: CARMA2_HW 0x006a8758
// GLOBAL: CARMA2_SW 0x006a2728
// GLOBAL: CARMA2_CHEAT 0x006b02d0
br_model* gSplash_model;

// GLOBAL: CARMA2_HW 0x0079ec38
// GLOBAL: CARMA2_SW 0x00795198
// GLOBAL: CARMA2_CHEAT 0x007a62d8
br_pixelmap* gFog_shade_table;

// GLOBAL: CARMA2_HW 0x0079ec24
// GLOBAL: CARMA2_SW 0x00795184
// GLOBAL: CARMA2_CHEAT 0x007a62c4
br_pixelmap* gAcid_shade_table;

inline void C2_HOOK_FASTCALL DrawDot(br_scalar z, tU8* scr_ptr, tU16* depth_ptr, tU8* shade_ptr) {

    z = (1.0f - z) * 32768.0f;
    if (z < *depth_ptr) {
        *depth_ptr = (tU16)z;
        *scr_ptr = shade_ptr[*scr_ptr];
    }
}

inline void C2_HOOK_FASTCALL SetWorldToScreen(br_pixelmap* pScreen) {
    br_matrix4 mat;
    br_matrix4 mat2;

    BrMatrix4Perspective(&mat, gSpark_cam->field_of_view, gSpark_cam->aspect, -gSpark_cam->hither_z, -gSpark_cam->yon_z);
    BrMatrix4Scale(&mat2, (br_scalar)(pScreen->width / 2), (br_scalar)(pScreen->height / 2), 1.0f);
    BrMatrix4Mul(&gCameraToScreen, &mat, &mat2);
}

// DrawLine3DThroughBRender

// FUNCTION: CARMA2_HW 0x004f6b80
// FUNCTION: CARMA2_SW 0x004f24b0
// FUNCTION: CARMA2_CHEAT 0x004fc820
int C2_HOOK_FASTCALL DrawLine3D(const br_vector3* pStart, const br_vector3* pEnd, br_pixelmap* pScreen, br_pixelmap* pDepth, br_pixelmap* pShade) {
    br_vector3 start;
    br_vector3 end;
    br_vector4 projected_start;
    br_vector4 projected_end;
    br_scalar fraction;

#ifdef REC2_HW
    if (gNo_2d_effects) {
        BrVector3Copy(&gLine_model->vertices[0].p, pStart);
        BrVector3Copy(&gLine_model->vertices[1].p, pEnd);
        BrModelUpdate(gLine_model, BR_MODU_VERTEX_POSITIONS);
        BrZsbSceneRenderAdd(gLine_actor);
        return 999;
    }
#endif
    BrVector3Copy(&start, pStart);
    BrVector3Copy(&end, pEnd);
    if (start.v[2] > -gSpark_cam->hither_z || end.v[2] > -gSpark_cam->hither_z) {
        if (start.v[2] > -gSpark_cam->hither_z && end.v[2] > -gSpark_cam->hither_z) {
            return 0;
        }
        fraction = (end.v[2] + gSpark_cam->hither_z) / (end.v[2] - start.v[2]);
        if (start.v[2] > -gSpark_cam->hither_z) {
            BrVector3Set(&start,
                end.v[0] - (end.v[0] - start.v[0]) * fraction,
                end.v[1] - (end.v[1] - start.v[1]) * fraction,
                -gSpark_cam->hither_z);
        }
        if (end.v[2] > -gSpark_cam->hither_z) {
            BrVector3Set(&end,
                end.v[0] - (end.v[0] - start.v[0]) * fraction,
                end.v[1] - (end.v[1] - start.v[1]) * fraction,
                -gSpark_cam->hither_z);
        }
    }
    BrMatrix4ApplyP(&projected_start, &start, &gCameraToScreen);
    BrMatrix4ApplyP(&projected_end, &end, &gCameraToScreen);
    BrVector3Set(&start,
        projected_start.v[0] / projected_start.v[3],
        projected_start.v[1] / projected_start.v[3],
        projected_start.v[2] / projected_start.v[3]);
    BrVector3Set(&end,
        projected_end.v[0] / projected_end.v[3],
        projected_end.v[1] / projected_end.v[3],
        projected_end.v[2] / projected_end.v[3]);
    return DrawLine2D(&start, &end, pScreen, pDepth, 1.f, pShade);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004f6de0
// FUNCTION: CARMA2_SW 0x004f2690
// FUNCTION: CARMA2_CHEAT 0x004fca80
// STUB: CARMA2_CHEAT 0x004fca80
int C2_HOOK_FASTCALL DrawLine2D(br_vector3* pStart, br_vector3* pEnd, br_pixelmap* pScreen, br_pixelmap* pDepth, br_scalar pBrightness, br_pixelmap* pShade) {
    tU8* scr_ptr;
    tU16* depth_ptr;
    tU8* shade_ptr;
    int x1;
    int x2;
    int y1;
    int y2;
    int d;
    int dx;
    int dy;
    int ax;
    int sx;
    int ay;
    int sy;
    int x;
    int y;
    br_scalar zbuff;
    br_scalar zbuff_inc;
    int darken_count;
    int darken_init;

    scr_ptr = (tU8*)pScreen->pixels + pScreen->base_x + pScreen->base_y * pScreen->row_bytes;
    depth_ptr = (tU16*)pDepth->pixels;
    shade_ptr = (tU8*)pShade->pixels + pShade->base_y * pShade->row_bytes;
    x1 = (int)pStart->v[0] + pScreen->width / 2;
    x2 = (int)pEnd->v[0] + pScreen->width / 2;
    y1 = pScreen->height / 2 - (int)pStart->v[1];
    y2 = pScreen->height / 2 - (int)pEnd->v[1];
    if (pBrightness < 0.001f || pBrightness > 1.0f) {
        return 0;
    }
    if (x1 < 0 || x2 < 0) {
        if (x1 < 0 && x2 < 0) {
            return 0;
        }
        if (x1 < 0) {
            y1 = y2 - (y2 - y1) * x2 / (x2 - x1);
            pStart->v[2] = pEnd->v[2] - (pEnd->v[2] - pStart->v[2]) * (float)x2 / (float)(x2 - x1);
            x1 = 0;
        } else {
            y2 = y1 - (y1 - y2) * x1 / (x1 - x2);
            pEnd->v[2] = pStart->v[2] - (pStart->v[2] - pEnd->v[2]) * (float)x1 / (float)(x1 - x2);
            x2 = 0;
        }
    }
    if (x1 >= pScreen->width || x2 >= pScreen->width) {
        if (x1 >= pScreen->width && x2 >= pScreen->width) {
            return 0;
        }
        if (x1 >= pScreen->width) {
            y1 = y2 - (y2 - y1) * (x2 - (pScreen->width - 1)) / (x2 - x1);
            pStart->v[2] = pEnd->v[2] - (pEnd->v[2] - pStart->v[2]) * (x2 - (pScreen->width - 1)) / (float)(x2 - x1);
            x1 = pScreen->width - 1;
        } else {
            y2 = y1 - (y1 - y2) * (x1 - (pScreen->width - 1)) / (x1 - x2);
            pEnd->v[2] = pStart->v[2] - (pStart->v[2] - pEnd->v[2]) * (x1 - (pScreen->width - 1)) / (float)(x1 - x2);
            x2 = pScreen->width - 1;
        }
    }
    if (y1 < 0 || y2 < 0) {
        if (y1 < 0 && y2 < 0) {
            return 0;
        }
        if (y1 < 0) {
            x1 = x2 - (x2 - x1) * y2 / (y2 - y1);
            pStart->v[2] = pEnd->v[2] - (pEnd->v[2] - pStart->v[2]) * (float)y2 / (float)(y2 - y1);
            y1 = 0;
        } else {
            x2 = x1 - (x1 - x2) * y1 / (y1 - y2);
            pEnd->v[2] = pStart->v[2] - (pStart->v[2] - pEnd->v[2]) * (float)y1 / (float)(y1 - y2);
            y2 = 0;
        }
    }
    if (y1 >= pScreen->height || y2 >= pScreen->height) {
        if (y1 >= pScreen->height && y2 >= pScreen->height) {
            return 0;
        }
        if (y1 >= pScreen->height) {
            x1 = x2 - (x2 - x1) * (y2 - (pScreen->height - 1)) / (y2 - y1);
            pStart->v[2] = pEnd->v[2] - (pEnd->v[2] - pStart->v[2]) * (y2 - (pScreen->height - 1)) / (float)(y2 - y1);
            y1 = pScreen->height - 1;
        } else {
            x2 = x1 - (x1 - x2) * (y1 - (pScreen->height - 1)) / (y1 - y2);
            pEnd->v[2] = pStart->v[2] - (pStart->v[2] - pEnd->v[2]) * (y1 - (pScreen->height - 1)) / (float)(y1 - y2);
            y2 = pScreen->height - 1;
        }
    }
    zbuff = pStart->v[2];
    dx = x2 - x1;
    dy = y2 - y1;
    ax = 2 * abs(dx);
    if (dx < 0) {
        sx = -1;
    } else {
        sx = 1;
    }
    ay = 2 * abs(dy);
    if (dy < 0) {
        sy = -1;
    } else {
        sy = 1;
    }
    x = x1;
    y = y1;
    scr_ptr += x + y * pScreen->row_bytes;
    depth_ptr += x + y * (pDepth->row_bytes / 2);
    darken_init = (int)((pBrightness - 0.001f) * pShade->height);
    if (ax > ay) {
        d = ay - ax / 2;
        darken_init = 500 * ax / darken_init;
        darken_count = darken_init;
        zbuff_inc = (pEnd->v[2] - pStart->v[2]) * 2.0f / (float)ax;
        while (1) {
            DrawDot(zbuff, scr_ptr, depth_ptr, shade_ptr);
            if (x == x2) {
                break;
            }
            if (d >= 0) {
                scr_ptr += sy * pScreen->row_bytes;
                depth_ptr += sy * (pDepth->row_bytes / 2);
                d -= ax;
            }
            x += sx;
            scr_ptr += sx;
            depth_ptr += sx;
            d += ay;
            zbuff = zbuff_inc + zbuff;
            darken_count -= 1000;
            while (darken_count <= 0) {
                darken_count += darken_init;
                shade_ptr += pShade->row_bytes;
            }
        }
    } else {
        d = ax - ay / 2;
        darken_init = 500 * ay / darken_init;
        darken_count = darken_init;
        zbuff_inc = (pEnd->v[2] - pStart->v[2]) * 2.0f / (float)ay;
        while (1) {
            DrawDot(zbuff, scr_ptr, depth_ptr, shade_ptr);
            if (y == y2) {
                break;
            }
            if (d >= 0) {
                scr_ptr += sx;
                depth_ptr += sx;
                d -= ay;
            }
            y += sy;
            d += ax;
            scr_ptr += sy * pScreen->row_bytes;
            depth_ptr += sy * (pDepth->row_bytes / 2);
            zbuff = zbuff_inc + zbuff;
            darken_count -= 1000;
            while (darken_count <= 0) {
                darken_count += darken_init;
                shade_ptr += pShade->row_bytes;
            }
        }
    }
    return 1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_HW
// FUNCTION: CARMA2_HW 0x004f7cb0
// FUNCTION: CARMA2_CHEAT 0x004fd950
void C2_HOOK_FASTCALL SetLineModelCols(tU8 pCol) {

    if (pCol != 0) {
        gLine_model->vertices[0].red = 0xff;
        gLine_model->vertices[0].grn = 0xff;
        gLine_model->vertices[0].blu = 0xff;
        gLine_model->vertices[1].red = 0xff;
        gLine_model->vertices[1].grn = 0xff;
        gLine_model->vertices[1].blu = 0xff;
    } else {
        gLine_model->vertices[0].red = 0xff;
        gLine_model->vertices[0].grn = 0x00;
        gLine_model->vertices[0].blu = 0x00;
        gLine_model->vertices[1].red = 0xff;
        gLine_model->vertices[1].grn = 0xff;
        gLine_model->vertices[1].blu = 0x00;
    }
    BrModelUpdate(gLine_model, BR_MODU_ALL);
}
#endif

inline void C2_HOOK_FASTCALL ReplaySparks(br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_actor* pCamera, tU32 pTime) {
    int i;
    br_vector3 pos;
    br_vector3 o;
    br_vector3 p;
    br_vector3 tv;
    br_vector3 new_pos;

    for (i = 0; i < (int)REC2_ASIZE(gSparks); i++) {
        if ((gSpark_flags & (1 << i)) == 0) {
            continue;
        }
        if (gSparks[i].car != NULL) {
            BrMatrix34ApplyP(&tv, &pos, &gSparks[i].car->car_master_actor->t.t.mat);
            BrVector3Copy(&pos, &tv);
            BrMatrix34ApplyP(&new_pos, &gSparks[i].pos, &gSparks[i].car->car_master_actor->t.t.mat);
        } else {
            BrVector3Copy(&new_pos, &gSparks[i].pos);
        }
        BrVector3Add(&pos, &new_pos, &gSparks[i].length);
#ifdef REC2_HW
        if (gRendering_mirror) {
            BrVector3Sub(&tv, &new_pos, (br_vector3*)gRearview_camera_to_world.m[3]);
            BrMatrix34TApplyV(&p, &tv, &gRearview_camera_to_world);
            BrVector3Sub(&tv, &pos, (br_vector3*)gRearview_camera_to_world.m[3]);
            BrMatrix34TApplyV(&o, &tv, &gRearview_camera_to_world);
        } else
#endif
        {
            BrVector3Sub(&tv, &new_pos, (br_vector3*)gCamera_to_world.m[3]);
            BrMatrix34TApplyV(&p, &tv, &gCamera_to_world);
            BrVector3Sub(&tv, &pos, (br_vector3*)gCamera_to_world.m[3]);
            BrMatrix34TApplyV(&o, &tv, &gCamera_to_world);
        }
#ifdef REC2_HW
        if (gNo_2d_effects) {
            SetLineModelCols(gSparks[i].colour);
        }
#endif
        if (gSparks[i].colour != 0) {
            DrawLine3D(&o, &p, pRender_screen, pDepth_buffer, gFog_shade_table);
        } else {
            DrawLine3D(&o, &p, pRender_screen, pDepth_buffer, gAcid_shade_table);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004f7450
// FUNCTION: CARMA2_SW 0x004f2d00
// FUNCTION: CARMA2_CHEAT 0x004fd0f0
void C2_HOOK_FASTCALL RenderSparks(br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_actor* pCamera, br_matrix34* pCamera_to_world, tU32 pTime) {
    int i;
    int time;
    br_vector3 tv;
    br_vector3 o;
    br_vector3 p;
    br_vector3 pos;
    br_vector3 new_pos;
    br_scalar ts;

    gSpark_cam = pCamera->type_data;
    SetWorldToScreen(pRender_screen);
    if (gSpark_flags == 0) {
        return;
    }
#ifdef REC2_HW
    if (gNo_2d_effects) {
        BrActorRemove(gLine_actor);
        BrActorAdd(pCamera, gLine_actor);
    }
#endif
    if (gAction_replay_mode) {
        ReplaySparks(pRender_screen, pDepth_buffer, pCamera, pTime);
#ifdef REC2_HW
        if (gNo_2d_effects) {
            BrActorRemove(gLine_actor);
            BrActorAdd(gDont_render_actor, gLine_actor);
        }
#endif
        return;
    }
    ARStartPipingSession(ePipe_chunk_spark);
    for (i = 0; i < (int)REC2_ASIZE(gSparks); i++) {
        if ((gSpark_flags & (1 << i)) == 0) {
            continue;
        }
        if (gSparks[i].count <= 0) {
            gSparks[i].count = 0;
            gSpark_flags &= ~(1 << i);
        }
        ts = BrVector3Dot(&gSparks[i].normal, &gSparks[i].v);
        BrVector3Scale(&tv, &gSparks[i].normal, ts);
        BrVector3Sub(&gSparks[i].v, &gSparks[i].v, &tv);
        if (gSparks[i].time_sync != 0) {
            BrVector3Scale(&o, &gSparks[i].v, gSparks[i].time_sync / 1000.0f);
            gSparks[i].count += gSparks[i].time_sync - pTime;
            gSparks[i].time_sync = 0;
        } else {
            BrVector3Scale(&o, &gSparks[i].v, pTime / 1000.0f);
            gSparks[i].count -= pTime;
        }
        BrVector3Accumulate(&gSparks[i].pos, &o);
        time = 1000 - gSparks[i].count;
        if (time > 150) {
            time = 150;
        }
        ts = -time / 1000.0f;
        if (gSparks[i].colour != 0) {
            ts /= 2.0f;
        }
        BrVector3Scale(&gSparks[i].length, &gSparks[i].v, ts);
        ts = pTime * 10.0f / (WORLD_SCALE * 100.0f);
        if (gSparks[i].car != NULL) {
            BrMatrix34ApplyV(&tv, &gSparks[i].length, &gSparks[i].car->car_master_actor->t.t.mat);
            BrVector3Copy(&gSparks[i].length, &tv);
            BrMatrix34ApplyP(&pos, &gSparks[i].pos, &gSparks[i].car->car_master_actor->t.t.mat);
            BrVector3Copy(&o, &tv);
            gSparks[i].v.v[0] -= gSparks[i].car->car_master_actor->t.t.mat.m[0][1] * ts;
            gSparks[i].v.v[1] -= gSparks[i].car->car_master_actor->t.t.mat.m[1][1] * ts;
            gSparks[i].v.v[2] -= gSparks[i].car->car_master_actor->t.t.mat.m[2][1] * ts;
        } else {
            BrVector3Copy(&pos, &gSparks[i].pos);
            gSparks[i].v.v[1] -= ts;
        }
        AddSparkToPipingSession(i + (gSparks[i].colour << 8), &pos, &gSparks[i].length);
        BrVector3Add(&o, &gSparks[i].length, &pos);
#ifdef REC2_HW
        if (gRendering_mirror) {
            BrVector3Sub(&tv, &pos, (br_vector3*)gRearview_camera_to_world.m[3]);
            BrMatrix34TApplyV(&new_pos, &tv, &gRearview_camera_to_world);
            BrVector3Sub(&tv, &o, (br_vector3*)gRearview_camera_to_world.m[3]);
            BrMatrix34TApplyV(&p, &tv, &gRearview_camera_to_world);
        } else
#endif
        {
            BrVector3Sub(&tv, &pos, (br_vector3*)gCamera_to_world.m[3]);
            BrMatrix34TApplyV(&new_pos, &tv, &gCamera_to_world);
            BrVector3Sub(&tv, &o, (br_vector3*)gCamera_to_world.m[3]);
            BrMatrix34TApplyV(&p, &tv, &gCamera_to_world);
        }
        BrVector3SetFloat(&tv, FRandomBetween(-0.1f, 0.1f), FRandomBetween(-0.1f, 0.1f), FRandomBetween(-0.1f, 0.1f));
        BrVector3Accumulate(&gSparks[i].v, &tv);
        ts = 1.0f - BrVector3Length(&gSparks[i].v) / 1.4f * pTime / 1000.0f;
        if (ts < 0.1f) {
            ts = 0.1f;
        }
        BrVector3Scale(&gSparks[i].v, &gSparks[i].v, ts);
#ifdef REC2_HW
        if (gNo_2d_effects) {
            SetLineModelCols(gSparks[i].colour);
        }
#endif
        if (gSparks[i].colour != 0) {
            DrawLine3D(&p, &new_pos, pRender_screen, pDepth_buffer, gFog_shade_table);
        } else {
            DrawLine3D(&p, &new_pos, pRender_screen, pDepth_buffer, gAcid_shade_table);
        }
    }
    AREndPipingSession();
#ifdef REC2_HW
    if (gNo_2d_effects) {
        BrActorRemove(gLine_actor);
        BrActorAdd(gDont_render_actor, gLine_actor);
    }
#endif
}

inline void C2_HOOK_FASTCALL CreateSingleSpark(tCar_spec* pCar, const br_vector3* pPos, const br_vector3* pVelocity) {

    BrVector3Copy(&gSparks[gNext_spark].pos, pPos);
    BrVector3SetFloat(&gSparks[gNext_spark].normal, 0.0f, 0.0f, 0.0f);
    BrVector3Copy(&gSparks[gNext_spark].v, pVelocity);
    gSparks[gNext_spark].count = 500;
    gSparks[gNext_spark].car = pCar;
    gSpark_flags |= 1 << gNext_spark;
    gSparks[gNext_spark].time_sync = 1;
    gSparks[gNext_spark].colour = 1;
    gNext_spark += 1;
    if (gNext_spark >= (int)REC2_ASIZE(gSparks)) {
        gNext_spark = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004f7d60
// FUNCTION: CARMA2_SW 0x004f33d0
// FUNCTION: CARMA2_CHEAT 0x004fda00
void C2_HOOK_FASTCALL CreateSparks(const br_vector3* pPosition, br_vector3* pVelocity, const br_vector3* pForce, br_scalar pSparkiness, tCar_spec* pCar) {
    br_vector3 norm;
    br_vector3 normal;
    br_vector3 tv;
    br_vector3 tv2;
    br_vector3 pos2;
    br_scalar ts;
    br_scalar ts2;
    int num;
    int i;

    ts = BrVector3Length(pForce);
    BrVector3InvScale(&normal, pForce, ts);
    ts2 = BrVector3Dot(pForce, pVelocity);
    if (ts2 < 0.0f) {
        ts2 = -(ts2 / REC2_SQR(ts)) + (br_scalar)(1.0 / (ts * 10.0f));
    } else {
        ts2 = (br_scalar)(1.0 / (ts * 10.0f));
    }
    BrVector3Scale(&norm, pForce, ts2);
    BrVector3Accumulate(pVelocity, &norm);

    num = (int)(FRandomBetween(0.0f, (br_scalar)(BrVector3Length(pVelocity) / 2.0f + 0.7)) * pSparkiness);
    if (num > 10) {
        num = 10;
    }
    for (i = 0; i < num; i++) {
        BrVector3Copy(&gSparks[gNext_spark].pos, pPosition);
        BrVector3Copy(&gSparks[gNext_spark].normal, &normal);
        BrVector3Copy(&gSparks[gNext_spark].v, pVelocity);
        gSparks[gNext_spark].v.v[0] *= FRandomBetween(0.5f, 0.9f);
        gSparks[gNext_spark].v.v[1] *= FRandomBetween(0.5f, 0.9f);
        gSparks[gNext_spark].v.v[2] *= FRandomBetween(0.5f, 0.9f);
        gSparks[gNext_spark].count = 1000;
        gSparks[gNext_spark].car = NULL;
        gSpark_flags |= 1 << gNext_spark;
        gSparks[gNext_spark].time_sync = gPHIL_mechanics_time_sync;
        gSparks[gNext_spark].colour = 0;
        gNext_spark++;
        if (gNext_spark >= (int)REC2_ASIZE(gSparks)) {
            gNext_spark = 0;
        }
    }

    pSparkiness *= ts;
    if (pSparkiness < 10.0f) {
        return;
    }
    BrVector3Sub(&tv, pPosition, &pCar->car_master_actor->t.t.translate.t);
    BrMatrix34TApplyV(&pos2, &tv, &pCar->car_master_actor->t.t.mat);
    BrMatrix34TApplyV(&norm, &normal, &pCar->car_master_actor->t.t.mat);
    BrVector3Scale(&tv, &norm, 0.01f);
    BrVector3Accumulate(&pos2, &tv);
    num = (int)(pSparkiness / 10.0f) + 3;
    if (num > 10) {
        num = 10;
    }
    for (i = 0; i < num; i++) {
        BrVector3Copy(&gSparks[gNext_spark].pos, &pos2);
        BrVector3Copy(&gSparks[gNext_spark].normal, &norm);
        BrVector3SetFloat(&tv,
            FRandomBetween(-1.0f, 1.0f),
            FRandomBetween(-0.2f, 1.0f),
            FRandomBetween(-1.0f, 1.0f));
        ts2 = BrVector3Dot(&tv, &norm);
        BrVector3Scale(&tv2, &norm, ts2);
        BrVector3Sub(&gSparks[gNext_spark].v, &tv, &tv2);
        gSparks[gNext_spark].count = 1000;
        gSparks[gNext_spark].car = pCar;
        gSpark_flags |= 1 << gNext_spark;
        gSparks[gNext_spark].time_sync = gPHIL_mechanics_time_sync;
        gSparks[gNext_spark].colour = 0;
        gNext_spark++;
        if (gNext_spark >= (int)REC2_ASIZE(gSparks)) {
            gNext_spark = 0;
        }
    }
    CreateShrapnelShower2(pPosition, pVelocity, &normal, ts, pCar, pCar, 0, NULL);
}

// FUNCTION: CARMA2_HW 0x004f8290
// FUNCTION: CARMA2_SW 0x004f3910
// FUNCTION: CARMA2_CHEAT 0x004fdf30
void C2_HOOK_FASTCALL CreateSparkShower(br_vector3* pPosition, br_vector3* pVelocity, br_vector3* pForce, tCar_spec* pCar1, tCar_spec* pCar2) {
    br_vector3 normal;
    br_vector3 tv;
    br_vector3 tv2;
    br_scalar ts;
    br_scalar ts2;
    tCar_spec* c;
    int num;
    int i;

    ts = BrVector3Length(pForce);
    if (pCar1 != NULL && pCar1->driver == eDriver_local_human) {
        c = pCar1;
    } else {
        c = pCar2;
    }
    BrVector3InvScale(&normal, pForce, ts);
    if (ts < 10.0f) {
        return;
    }
    CreateShrapnelShower2(pPosition, pVelocity, &normal, ts, pCar1, pCar2, 0, NULL);
    /* FIXME: the dword at tCar_spec+0x100 lies inside driver_name; PR #1505 names it flags */
    if ((pCar1 != NULL && pCar1->driver > 5)
            || (*(tU32*)&pCar1->driver_name[20] & 0x200000)
            || (pCar2 != NULL && pCar2->driver > 5)
            || (*(tU32*)&pCar2->driver_name[20] & 0x200000)) {
        ts2 = BrVector3Dot(pForce, pVelocity) / REC2_SQR(ts);
        BrVector3Scale(&tv, pForce, ts2);
        BrVector3Sub(&tv, pVelocity, &tv);
        BrMatrix34TApplyV(pVelocity, &tv, &pCar1->car_master_actor->t.t.mat);
        BrVector3Sub(&tv, pPosition, &c->car_master_actor->t.t.translate.t);
        BrMatrix34TApplyV(pPosition, &tv, &c->car_master_actor->t.t.mat);
        BrMatrix34TApplyV(&tv, pForce, &c->car_master_actor->t.t.mat);
        BrVector3Copy(pForce, &tv);
        num = (int)(ts / 10.0f) + 3;
        if (num > 20) {
            num = 20;
        }
        for (i = 0; i < num; i++) {
            BrVector3Copy(&gSparks[gNext_spark].pos, pPosition);
            BrVector3SetFloat(&gSparks[gNext_spark].normal, 0.0f, 0.0f, 0.0f);
            BrVector3SetFloat(&tv,
                FRandomBetween(-1.0f, 1.0f),
                FRandomBetween(-0.2f, 1.0f),
                FRandomBetween(-1.0f, 1.0f));
            ts2 = BrVector3Dot(pForce, &tv) / REC2_SQR(ts);
            BrVector3Scale(&tv2, pForce, ts2);
            BrVector3Sub(&gSparks[gNext_spark].v, &tv, &tv2);
            BrVector3Accumulate(&gSparks[gNext_spark].v, pVelocity);
            gSparks[gNext_spark].count = 1000;
            gSparks[gNext_spark].car = c;
            gSpark_flags |= 1 << gNext_spark;
            gSparks[gNext_spark].time_sync = gPHIL_mechanics_time_sync;
            gSparks[gNext_spark].colour = 0;
            gNext_spark += 1;
            if (gNext_spark >= (int)REC2_ASIZE(gSparks)) {
                gNext_spark = 0;
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004f8630
// FUNCTION: CARMA2_SW 0x004f3cb0
// FUNCTION: CARMA2_CHEAT 0x004fe2d0
void C2_HOOK_FASTCALL AdjustSpark(int pSpark_num, br_vector3* pPos, br_vector3* pLength) {
    br_vector3 tv;
    br_matrix34* mat;
    int i;

    i = pSpark_num & 0xff;
    gSpark_flags |= 1 << pSpark_num;
    if (gSparks[i].car != NULL) {
        mat = &gSparks[i].car->car_master_actor->t.t.mat;
        BrVector3Sub(&tv, pPos, (br_vector3*)mat->m[3]);
        BrMatrix34TApplyV(&gSparks[i].pos, &tv, mat);
    } else {
        BrVector3Copy(&gSparks[i].pos, pPos);
    }
    BrVector3Copy(&gSparks[i].length, pLength);
    gSparks[i].colour = (tU8)(pSpark_num >> 8);
}

// FUNCTION: CARMA2_HW 0x004f86f0
// FUNCTION: CARMA2_SW 0x004f3d70
// FUNCTION: CARMA2_CHEAT 0x004fe390
void C2_HOOK_FASTCALL AdjustShrapnel(int pShrapnel_num, br_vector3* pPos, tU16 pAge, br_material* pMaterial) {
    int i;

    i = pShrapnel_num & 0x7fff;
    if (!(gShrapnel_flags & (1 << i))) {
        BrActorAdd(gNon_track_actor, gShrapnel[i].actor);
    }
    gShrapnel_flags |= 1 << i;
    BrVector3Copy(&gShrapnel[i].actor->t.t.translate.t, pPos);
    if (pShrapnel_num & 0x8000) {
        gShrapnel[i].age = pAge;
        gShrapnel[i].actor->material = pMaterial;
    }
}

// FUNCTION: CARMA2_HW 0x004f87a0
// FUNCTION: CARMA2_SW 0x004f3e20
// FUNCTION: CARMA2_CHEAT 0x004fe440
void C2_HOOK_FASTCALL ResetSparks(void) {
    gSpark_flags = 0;
}

// FUNCTION: CARMA2_HW 0x004f87b0
// FUNCTION: CARMA2_SW 0x004f3e30
// FUNCTION: CARMA2_CHEAT 0x004fe450
void C2_HOOK_FASTCALL ResetShrapnel(void) {
    int i;

    if (gShrapnel_flags == 0) {
        return;
    }
    for (i = 0; i < (int)REC2_ASIZE(gShrapnel); i++) {
        if ((gShrapnel_flags & (1 << i)) != 0 && gShrapnel[i].actor->parent != NULL) {
            BrActorRemove(gShrapnel[i].actor);
        }
    }
    gShrapnel_flags = 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004f8800
// FUNCTION: CARMA2_SW 0x004f3e80
// FUNCTION: CARMA2_CHEAT 0x004fe4a0
void C2_HOOK_FASTCALL CreateShrapnelShower2(const br_vector3* pPosition, const br_vector3* pVelocity, const br_vector3* pDirection, br_scalar pStrength, tCar_spec* pCar1, tCar_spec* pCar2, int pMaterialCount, br_material** pMaterials) {
    br_scalar ts;
    br_scalar ts2;
    br_scalar rnd;
    int num;
    int i;
    tCar_spec* c;
    br_vector3 tv;
    br_vector3 tv2;
    br_vector3 vel;

    if (pStrength < 10.0f) {
        return;
    }
    if (pMaterials != NULL) {
        ts = 0.7f;
    } else {
        ts = 0.3f;
    }
    if (pVelocity->v[1] < 0.0f) {
        ts -= pVelocity->v[1];
    }
    ts2 = pDirection->v[1] * ts;
    tv2.v[0] = pDirection->v[0] * ts2;
    tv2.v[1] = pDirection->v[1] * ts2;
    tv2.v[2] = pDirection->v[2] * ts2;
    vel.v[0] = pVelocity->v[0] - tv2.v[0];
    vel.v[1] = pVelocity->v[1] + ts - tv2.v[1];
    vel.v[2] = pVelocity->v[2] - tv2.v[2];
    num = (int)(pStrength / 10.0f) * 12;
    if (num > 20) {
        num = 20;
    }
    rnd = (pStrength + 20.0f) * 3.0f / 200.0f;
    for (i = 0; i < num; i++) {
        if (!(gShrapnel_flags & (1 << gNext_shrapnel))) {
            BrActorAdd(gNon_track_actor, gShrapnel[gNext_shrapnel].actor);
        }
        gShrapnel_flags |= 1 << gNext_shrapnel;
        BrVector3Copy(&gShrapnel[gNext_shrapnel].actor->t.t.translate.t, pPosition);
        BrVector3SetFloat(&tv, FRandomBetween(-rnd, rnd), FRandomBetween((float)(-vel.v[1] + 0.3), rnd), FRandomBetween(-rnd, rnd));
        ts2 = BrVector3Dot(pDirection, &tv);
        tv2.v[0] = pDirection->v[0] * ts2;
        tv2.v[1] = pDirection->v[1] * ts2;
        tv2.v[2] = pDirection->v[2] * ts2;
        BrVector3Sub(&gShrapnel[gNext_shrapnel].v, &tv, &tv2);
        BrVector3Accumulate(&gShrapnel[gNext_shrapnel].v, &vel);
        gShrapnel[gNext_shrapnel].time_sync = gPHIL_mechanics_time_sync;
        gShrapnel[gNext_shrapnel].age = 0;
        if (pMaterials != NULL) {
            gShrapnel[gNext_shrapnel].actor->material = pMaterials[IRandomBetween(0, pMaterialCount - 1)];
        } else if (IRandomBetween(0, 2) == 0) {
            gShrapnel[gNext_shrapnel].actor->material = gBlack_material;
        } else {
            if (IRandomBetween(0, 1) != 0) {
                c = pCar1;
            } else {
                c = pCar2;
            }
            gShrapnel[gNext_shrapnel].actor->material = c->shrapnel_materials[IRandomBetween(0, c->count_shrapnel_materials - 1)];
        }
        gNext_shrapnel++;
        if (gNext_shrapnel >= (int)REC2_ASIZE(gShrapnel)) {
            gNext_shrapnel = 0;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004f8b50
// FUNCTION: CARMA2_SW 0x004f41d0
// FUNCTION: CARMA2_CHEAT 0x004fe7f0
void C2_HOOK_FASTCALL CreateShrapnelShowerWorld(const br_vector3* pPosition, const br_vector3* pVelocity, const br_vector3* pDirection, br_scalar pStrength, int pMaterialCount, br_material** pMaterials) {
    CreateShrapnelShower2(pPosition, pVelocity, pDirection, pStrength, NULL, NULL, pMaterialCount, pMaterials);
}

// FUNCTION: CARMA2_HW 0x004f8b70
// FUNCTION: CARMA2_SW 0x004f41f0
// FUNCTION: CARMA2_CHEAT 0x004fe810
void C2_HOOK_FASTCALL CreateShrapnelShower(const br_vector3* pPosition, const br_vector3* pVelocity, const br_vector3* pDirection, br_scalar pStrength, tCar_spec* pCar1, tCar_spec* pCar2) {
    CreateShrapnelShower2(pPosition, pVelocity, pDirection, pStrength, pCar1, pCar2, 0, NULL);
}

// random

inline void C2_HOOK_FASTCALL InitShrapnel(void) {
    int i;
    br_scalar scale;
    double dscale;

    for (i = 0; i < (int)REC2_ASIZE(gShrapnel); i++) {
        gShrapnel[i].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        gShrapnel[i].actor->parent = NULL;
        gShrapnel[i].actor->model = gShrapnel_model[i & 1];
        gShrapnel[i].actor->render_style = BR_RSTYLE_DEFAULT;
        gShrapnel[i].actor->t.type = BR_TRANSFORM_MATRIX34;
        gShrapnel[i].actor->material = BrMaterialFind("DEBRIS.MAT");
        gShrapnel[i].age = 0;
        gShrapnel[i].shear1 = FRandomBetween(-2.0f, 2.0f);
        gShrapnel[i].shear2 = FRandomBetween(-2.0f, 2.0f);
        BrVector3SetFloat(&gShrapnel[i].axis,
            FRandomBetween(-1.f, 1.f),
            FRandomBetween(-1.f, 1.f),
            FRandomBetween(-1.f, 1.f));
        scale = BR_LENGTH3(gShrapnel[i].axis.v[0], gShrapnel[i].axis.v[1], gShrapnel[i].axis.v[2]);
        if (scale > BR_SCALAR_EPSILON * 2) {
            dscale = 1.0 / scale;
            gShrapnel[i].axis.v[0] = (br_scalar)(gShrapnel[i].axis.v[0] * dscale);
            gShrapnel[i].axis.v[1] = (br_scalar)(gShrapnel[i].axis.v[1] * dscale);
            gShrapnel[i].axis.v[2] = (br_scalar)(gShrapnel[i].axis.v[2] * dscale);
        } else {
            gShrapnel[i].axis.v[0] = 1.0f;
            gShrapnel[i].axis.v[1] = 0.0f;
            gShrapnel[i].axis.v[2] = 0.0f;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004f8b90
// FUNCTION: CARMA2_SW 0x004f4210
// FUNCTION: CARMA2_CHEAT 0x004fe830
inline void C2_HOOK_FASTCALL LoadInShrapnel(void) {
    gShrapnel_model[0] = LoadModel("FRAG4.DAT");
    DRScaleModel(gShrapnel_model[0], 0.5f);
    gShrapnel_model[1] = LoadModel("FRAG5.DAT");
    DRScaleModel(gShrapnel_model[1], 0.5f);
    BrModelAdd(gShrapnel_model[0]);
    BrModelAdd(gShrapnel_model[1]);
    gBlack_material = GetSimpleMaterial("M14.MAT", kRendererShadingType_AmbientOnly);
    gNon_track_actor->material = gBlack_material;
}

inline void C2_HOOK_FASTCALL KillShrapnel(int i) {

    if (gShrapnel[i].actor->parent != NULL) {
        BrActorRemove(gShrapnel[i].actor);
    }
    gShrapnel_flags &= ~(1 << i);
}

// FUNCTION: CARMA2_HW 0x004f8c10
// FUNCTION: CARMA2_SW 0x004f4290
// FUNCTION: CARMA2_CHEAT 0x004fe8b0
void C2_HOOK_FASTCALL DisposeShrapnel(void) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gShrapnel) != 30);
    C2_HOOK_BUG_ON(sizeof(tShrapnel) != 0x2c);
    C2_HOOK_BUG_ON(REC2_ASIZE(gSmoke_column) != 10);

    for (i = 0; i < (int)REC2_ASIZE(gShrapnel); i++) {
        if ((gShrapnel_flags & (1 << i)) && gShrapnel[i].actor->parent != NULL) {
            BrActorRemove(gShrapnel[i].actor);
        }
        BrActorFree(gShrapnel[i].actor);
    }
    gShrapnel_flags = 0;
    BrModelRemove(gShrapnel_model[0]);
    BrModelRemove(gShrapnel_model[1]);
    BrModelFree(gShrapnel_model[0]);
    BrModelFree(gShrapnel_model[1]);
}

inline void C2_HOOK_FASTCALL ReplayShrapnel(tU32 pTime) {
    int i;
    br_matrix34* mat;

    for (i = 0; i < (int)REC2_ASIZE(gShrapnel); i++) {
        mat = &gShrapnel[i].actor->t.t.mat;
        if (gShrapnel_flags & (1 << i)) {
            gShrapnel[i].age = (tU32)(ARGetReplayRate() * pTime + gShrapnel[i].age);
            DrMatrix34Rotate(mat, (br_angle)(gShrapnel[i].age * BR_ANGLE_DEG(1)), &gShrapnel[i].axis);
            BrMatrix34PreShearX(mat, gShrapnel[i].shear1, gShrapnel[i].shear2);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004f8dc0
// FUNCTION: CARMA2_SW 0x004f4440
// FUNCTION: CARMA2_CHEAT 0x004fea60
intptr_t C2_HOOK_CDECL ActorFunks(br_actor* pActor, void* pContext) {
    tFunk_index_cbfn* funk_index_callback = pContext;
    tCar_crush_buffer_entry* crush_data;
    int i;

    if (pActor->user != NULL) {
        crush_data = ((tUser_crush_data*)pActor->user)->crush_data;
        if (crush_data != NULL && crush_data->smashables != NULL) {
            for (i = 0; i < crush_data->count_smashables; i++) {
                if (crush_data->smashables[i].funk >= 0) {
                    funk_index_callback(crush_data->smashables[i].funk);
                }
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004f8ca0
// FUNCTION: CARMA2_SW 0x004f4320
// FUNCTION: CARMA2_CHEAT 0x004fe940
void C2_HOOK_FASTCALL MasterDisableCarFunks(tCar_spec* pCar) {
    tCar_crush_spec* crush_spec;
    int i;

    crush_spec = pCar->car_crush_spec;
    DRActorEnumRecurse(pCar->car_model_actor, ActorFunks, (void*)MasterDisableFunkotronic);
    for (i = 0; i < crush_spec->field_0x270; i++) {
        ActorFunks(crush_spec->field_0x274[i].field_0x0, (void*)MasterDisableFunkotronic);
    }
    for (i = 0; i < crush_spec->field_0x2b0; i++) {
        ActorFunks(crush_spec->field_0x2b4[i].field_0x0, (void*)MasterDisableFunkotronic);
    }
}

// FUNCTION: CARMA2_HW 0x004f8e10
// FUNCTION: CARMA2_SW 0x004f4490
// FUNCTION: CARMA2_CHEAT 0x004feab0
void C2_HOOK_FASTCALL MasterEnableCarFunks(tCar_spec* pCar) {
    tCar_crush_spec* crush_spec;
    int i;

    crush_spec = pCar->car_crush_spec;
    DRActorEnumRecurse(pCar->car_model_actor, ActorFunks, (void*)MasterEnableFunkotronic);
    for (i = 0; i < crush_spec->field_0x270; i++) {
        ActorFunks(crush_spec->field_0x274[i].field_0x0, (void*)MasterEnableFunkotronic);
    }
    for (i = 0; i < crush_spec->field_0x2b0; i++) {
        ActorFunks(crush_spec->field_0x2b4[i].field_0x0, (void*)MasterEnableFunkotronic);
    }
}

// FUNCTION: CARMA2_HW 0x004f8ff0
// FUNCTION: CARMA2_SW 0x004f4670
// FUNCTION: CARMA2_CHEAT 0x004fec90
int C2_HOOK_FASTCALL SetPixelmap(br_material* pMaterial) {
    if (pMaterial->colour_map != gCar_of_material->field_0x1960) {
        pMaterial->colour_map = gCar_of_material->field_0x1960;
        BrMaterialUpdate(pMaterial, BR_MATU_ALL);
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x004f8f30
// FUNCTION: CARMA2_SW 0x004f45b0
// FUNCTION: CARMA2_CHEAT 0x004febd0
void C2_HOOK_FASTCALL DoCamouflageThing(tCar_spec* pCar) {
    br_vector3 direction;
    br_vector3 position;
    br_vector3 collision_position;
    br_vector3 normal;
    br_scalar t;
    tFace_ref* face;

    BrVector3Set(&direction, 0.f, -0.5f, 0.f);
    t = 10.f;
    BrMatrix34ApplyP(&position, &pCar->collision_info->cmpos, &pCar->collision_info->transform_matrix);
    face = RayCastThruFaceList2(&position, &direction, &normal, &t, &collision_position,
        &gFace_list__car[pCar->collision_info->box_face_start],
        pCar->collision_info->box_face_end - pCar->collision_info->box_face_start);
    if (face != NULL && face->material != NULL && face->material->colour_map != NULL
        && face->material->colour_map != pCar->field_0x1960) {
        pCar->field_0x1960 = face->material->colour_map;
        gCar_of_material = pCar;
        ForEveryCarMaterial(pCar, SetPixelmap, 1);
    }
}

// FUNCTION: CARMA2_HW 0x004f9020
// FUNCTION: CARMA2_SW 0x004f46a0
// FUNCTION: CARMA2_CHEAT 0x004fecc0
void C2_HOOK_FASTCALL DoSolidGraniteThing(tCar_spec* pCar) {
    br_material* material;

    MasterDisableCarFunks(pCar);
    material = BrMaterialFind("solidgrn");
    if (material != NULL && material->colour_map != NULL) {
        gCar_of_material = pCar;
        pCar->field_0x1960 = material->colour_map;
        ForEveryCarMaterial(pCar, SetPixelmap, 1);
    }
}

// FUNCTION: CARMA2_HW 0x004f9180
// FUNCTION: CARMA2_SW 0x004f4800
// FUNCTION: CARMA2_CHEAT 0x004fee20
void C2_HOOK_CDECL DoTrueColModelThing(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pArg4, br_uint_8 pArg5, int pArg6) {
    int i;
    int j;
    int time;
    br_vertex* vertex;

    if (gAFE_color_cycle) {
        time = GetTotalTime();
        if (pModel != NULL) {
            time >>= 1;
            for (i = 0; i < pModel->prepared->ngroups; i++) {
                for (j = 0; j < pModel->prepared->groups[i].nvertices; j++) {
                    vertex = &pModel->vertices[pModel->prepared->groups[i].vertex_user[j]];
                    if (vertex != NULL) {
#define SAWTOOTH(V, PERIOD) ((V) & (PERIOD - 1)) < 0x100 ? ((V) & (PERIOD - 1)) : 0x3ff - ((V) & (PERIOD - 1));
                        vertex->red = SAWTOOTH(time,         0x4000);
                        vertex->grn = SAWTOOTH(time + 0x100, 0x0400);
                        vertex->blu = SAWTOOTH(time - 0x200, 0x0400);
#undef SAWTOOTH
                    }
                }
            }
        }
        if (pModel->flags & BR_MODF_UPDATEABLE) {
            BrModelUpdate(pModel, BR_MODU_VERTICES);
        }
    }
    BrZsModelRender(pActor, pModel, pMaterial, pArg4, pArg5, BrOnScreenCheck(&pModel->bounds), 0);
}

// FUNCTION: CARMA2_HW 0x004f95e0
// FUNCTION: CARMA2_SW 0x004f4c60
// FUNCTION: CARMA2_CHEAT 0x004ff280
int C2_HOOK_FASTCALL SetFoxModelCallback(br_model* pModel) {

    pModel->custom = DoTrueColModelThing;
    pModel->flags |= BR_MODF_CUSTOM;
    return 1;
}

// FUNCTION: CARMA2_HW 0x004f9390
// FUNCTION: CARMA2_SW 0x004f4a10
// FUNCTION: CARMA2_CHEAT 0x004ff030
int C2_HOOK_FASTCALL ResetFoxModelCallback(br_model* pModel) {
    pModel->custom = NULL;
    pModel->flags &= ~BR_MODF_CUSTOM;
    return 1;
}

// FUNCTION: CARMA2_HW 0x004f93b0
// FUNCTION: CARMA2_SW 0x004f4a30
// FUNCTION: CARMA2_CHEAT 0x004ff050
int C2_HOOK_FASTCALL ResetFoxLighting(br_material* pMaterial) {

    if (pMaterial->flags & BR_MATF_PRELIT) {
        pMaterial->flags &= ~BR_MATF_PRELIT;
        BrMaterialUpdate(pMaterial, BR_MATU_LIGHTING | BR_MATU_RENDERING);
        return 1;
    } else {
        return 0;
    }
}

#ifdef REC2_HW
// FUNCTION: CARMA2_HW 0x004f92d0
// FUNCTION: CARMA2_CHEAT 0x004fef70
inline void C2_HOOK_FASTCALL CancelAlternateFoxEffect(tCar_spec* pCar_spec) {

    ForEveryCarModel(pCar_spec, ResetFoxModelCallback, 1);
    ForEveryCarMaterial(pCar_spec, ResetFoxLighting, 1);
}
#endif

// FUNCTION: CARMA2_HW 0x004f9600
// FUNCTION: CARMA2_SW 0x004f4c80
// FUNCTION: CARMA2_CHEAT 0x004ff2a0
int C2_HOOK_FASTCALL SetFoxLighting(br_material* pMaterial) {

    if (!(pMaterial->flags & BR_MATF_PRELIT)) {
        pMaterial->flags |= BR_MATF_PRELIT;
        BrMaterialUpdate(pMaterial, BR_MATU_LIGHTING | BR_MATU_RENDERING);
        return 1;
    } else {
        return 0;
    }
}

#ifdef REC2_HW
// FUNCTION: CARMA2_HW 0x004f93d0
// FUNCTION: CARMA2_CHEAT 0x004ff070
inline void C2_HOOK_FASTCALL SetupAlternateFoxEffect(tCar_spec* pCar_spec) {
    br_material* material;

    MasterDisableCarFunks(pCar_spec);
    material = BrMaterialFind("solidgrn");
    if (material != NULL && material->colour_map != NULL) {
        gCar_of_material = pCar_spec;
        pCar_spec->field_0x1960 = material->colour_map;
        ForEveryCarMaterial(pCar_spec, SetFoxLighting, 1);
        ForEveryCarModel(pCar_spec, SetFoxModelCallback, 1);
    }
}
#endif
#ifdef REC2_SW
// FUNCTION: CARMA2_SW 0x004f9b00
void C2_HOOK_CDECL DoModelThing(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pArg4, br_uint_8 pArg5, int pArg6) {
    int i;
    int j;
    int alpha;

    GetRaceTime();
    for (i = 0; i < pModel->prepared->ngroups; i++) {
        for (j = 0; j < pModel->prepared->groups[i].nvertices; j++) {
            if (pModel->prepared->groups[i].vertex_colours[j] & 0x1000000) {
                if ((pModel->prepared->groups[i].vertex_colours[j] & 0xff000000) < 0x14000000) {
                    pModel->prepared->groups[i].vertex_colours[j] = 0;
                    if (pModel->flags & BR_MODF_UPDATEABLE) {
                        pModel->vertices[pModel->prepared->groups[i].vertex_user[j]].index = 0;
                    }
                } else {
                    alpha = BR_ALPHA(pModel->prepared->groups[i].vertex_colours[j]) - 2 * IRandomBetween(5, 10);
                    pModel->prepared->groups[i].vertex_colours[j] = alpha << 24;
                    if (pModel->flags & BR_MODF_UPDATEABLE) {
                        pModel->vertices[pModel->prepared->groups[i].vertex_user[j]].index = alpha;
                    }
                }
            } else {
                if ((pModel->prepared->groups[i].vertex_colours[j] & 0xff000000) > 0xc8000000) {
                    pModel->prepared->groups[i].vertex_colours[j] = 0xc9000000;
                    if (pModel->flags & BR_MODF_UPDATEABLE) {
                        pModel->vertices[pModel->prepared->groups[i].vertex_user[j]].index = 0xc9;
                    }
                } else {
                    alpha = BR_ALPHA(pModel->prepared->groups[i].vertex_colours[j]) + 2 * IRandomBetween(5, 10);
                    pModel->prepared->groups[i].vertex_colours[j] = alpha << 24;
                    if (pModel->flags & BR_MODF_UPDATEABLE) {
                        pModel->vertices[pModel->prepared->groups[i].vertex_user[j]].index = alpha;
                    }
                }
            }
        }
    }
    if ((pModel->flags & BR_MODF_UPDATEABLE) && pModel->user != NULL && ((tUser_detail_level_model*)pModel->user)->field_0x0) {
        BrModelUpdate(pModel, BR_MODU_VERTEX_POSITIONS);
        ((tUser_detail_level_model*)pModel->user)->field_0x0 = 0;
    }
    BrZsModelRender(pActor, pModel, pMaterial, pArg4, pArg5, BrOnScreenCheck(&pModel->bounds), 0);
}

inline void C2_HOOK_FASTCALL SetModelShade(br_model* pModel, br_pixelmap* pIndex_shade, int pArg3) {
    int i;
    br_material* mat;

    for (i = 0; i < pModel->nfaces; i++) {
        mat = pModel->faces[i].material;
        if (mat != NULL && mat->index_shade != pIndex_shade) {
            mat->index_shade = pIndex_shade;
            if (pArg3) {
                mat->flags |= BR_MATF_LIGHT | BR_MATF_PRELIT | BR_MATF_SMOOTH;
            } else {
                mat->flags &= ~(BR_MATF_LIGHT | BR_MATF_PRELIT | BR_MATF_SMOOTH);
            }
            BrMaterialUpdate(mat, BR_MATU_ALL);
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004f9760
// FUNCTION: CARMA2_SW 0x004f4de0
// FUNCTION: CARMA2_CHEAT 0x004ff400
int C2_HOOK_FASTCALL RestorePixelmap(br_material* pMaterial) {

    if (pMaterial->colour_map != pMaterial->user) {
        pMaterial->colour_map = pMaterial->user;
        BrMaterialUpdate(pMaterial, BR_MATU_ALL);
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x004f9620
// FUNCTION: CARMA2_SW 0x004f4ca0
// FUNCTION: CARMA2_CHEAT 0x004ff2c0
void C2_HOOK_FASTCALL RestoreCarPixelmaps(tCar_spec* pCar_spec) {

    MasterEnableCarFunks(pCar_spec);
    ForEveryCarMaterial(pCar_spec, RestorePixelmap, 1);
    pCar_spec->field_0x1960 = NULL;
}

// FUNCTION: CARMA2_HW 0x004f9790
// FUNCTION: CARMA2_SW 0x004f4e10
// FUNCTION: CARMA2_CHEAT 0x004ff430
void C2_HOOK_FASTCALL MungeShrapnel(tU32 pTime) {
    int i;
    tU32 now;
    br_matrix34* mat;
    br_vector3 disp;
    br_scalar ts;

    MungeSmokeColumn(pTime);
    MungeSplash(pTime);
    if (gAFE) {
        now = GetTotalTime();
        if (now - gNext_AFE_color_cycle > 100) {
            gAFE_color_cycle = 1;
            gNext_AFE_color_cycle = now;
        } else {
            gAFE_color_cycle = 0;
        }
    }
    if (gAction_replay_mode) {
        ReplayShrapnel(pTime);
        return;
    }
    ARStartPipingSession(ePipe_chunk_shrapnel);
    for (i = 0; i < (int)REC2_ASIZE(gShrapnel); i++) {
        mat = &gShrapnel[i].actor->t.t.mat;
        if (!(gShrapnel_flags & (1 << i))) {
            continue;
        }
        if (gShrapnel[i].age == (tU32)-1) {
            KillShrapnel(i);
        } else {
            if (gShrapnel[i].time_sync != 0) {
                BrVector3Scale(&disp, &gShrapnel[i].v, gShrapnel[i].time_sync / 1000.0f);
                gShrapnel[i].time_sync = 0;
            } else {
                BrVector3Scale(&disp, &gShrapnel[i].v, pTime / 1000.0f);
                gShrapnel[i].age += pTime;
            }
            BrVector3Accumulate((br_vector3*)mat->m[3], &disp);
            gShrapnel[i].v.v[1] -= (10 * pTime) / (1000.0f * WORLD_SCALE);
            DrMatrix34Rotate(mat, (br_angle)(gShrapnel[i].age * BR_ANGLE_DEG(1)), &gShrapnel[i].axis);
            BrMatrix34PreShearX(mat, gShrapnel[i].shear1, gShrapnel[i].shear2);
            ts = 1.0f - BrVector3Length(&gShrapnel[i].v) / 1.4f * pTime / 1000.0f;
            if (ts < 0.1f) {
                ts = 0.1f;
            }
            BrVector3Scale(&gShrapnel[i].v, &gShrapnel[i].v, ts);
            AddShrapnelToPipingSession(i + ((gShrapnel[i].age > 1000 || gShrapnel[i].age < pTime) << 15),
                (br_vector3*)mat->m[3], (tU16)(gShrapnel[i].age - pTime), gShrapnel[i].actor->material);
            if (gShrapnel[i].age > 1000) {
                gShrapnel[i].age = (tU32)-1;
            }
        }
    }
    AREndPipingSession();
}

// FUNCTION: CARMA2_HW 0x004f9e80
// FUNCTION: CARMA2_SW 0x004f5500
// FUNCTION: CARMA2_CHEAT 0x004ffb20
void C2_HOOK_FASTCALL DrMatrix34Rotate(br_matrix34* mat, br_angle r, const br_vector3* a) {
    br_scalar t;
    br_scalar s;
    br_scalar c;
    br_scalar txy;
    br_scalar txz;
    br_scalar tyz;
    br_scalar sx;
    br_scalar sy;
    br_scalar sz;

    s = FastScalarSinAngle(r);
    c = FastScalarCosAngle(r);
    t = 1.0f - c;
    txy = t * a->v[0];
    txz = txy * a->v[2];
    txy = txy * a->v[1];
    tyz = t * (a->v[1] * a->v[2]);
    sx = s * a->v[0];
    sy = s * a->v[1];
    sz = s * a->v[2];
    mat->m[0][0] = t * (a->v[0] * a->v[0]) + c;
    mat->m[0][1] = txy + sz;
    mat->m[0][2] = txz - sy;
    mat->m[1][0] = txy - sz;
    mat->m[1][1] = t * (a->v[1] * a->v[1]) + c;
    mat->m[1][2] = tyz + sx;
    mat->m[2][0] = txz + sy;
    mat->m[2][1] = tyz - sx;
    mat->m[2][2] = t * (a->v[2] * a->v[2]) + c;
}

// FUNCTION: CARMA2_HW 0x004fb2f0
// FUNCTION: CARMA2_CHEAT 0x00500f90
int C2_HOOK_CDECL CmpSmokeZ(const void* p1, const void* p2) {
    tBRender_smoke* const* a;
    tBRender_smoke* const* b;

    a = (tBRender_smoke* const*)p1;
    b = (tBRender_smoke* const*)p2;
    if ((*a)->pos.v[2] < (*b)->pos.v[2]) {
        return -1;
    } else if ((*a)->pos.v[2] > (*b)->pos.v[2]) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x004f9fc0
// FUNCTION: CARMA2_CHEAT 0x004ffc60
void C2_HOOK_FASTCALL InitSmokeStuff(void) {

    int i;
    br_pixelmap* smoke_pm;
    char s[256];
    // GLOBAL: CARMA2_HW 0x00660148
    // GLOBAL: CARMA2_CHEAT 0x00667990
    static br_token_value fadealpha[3] = {
        { BRT_BLEND_B, { 1 } },
        { BRT_OPACITY_X, { BR_FIXED_INT(75) } },
        { 0 },
    };

    gBlend_model = BrModelAllocate("gBlend_model", 4, 2);
    gBlend_model2 = BrModelAllocate("gBlend_model2", 6, 4);
    gBlend_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    for (i = 0; i < (int)REC2_ASIZE(gBR_smoke_structs); i++) {
        gBR_smoke_structs[i].material = BrMaterialAllocate("some smoke");
        if (gBR_smoke_structs[i].material == NULL) {
            break;
        }
    }
    if (gBlend_model == NULL || i != (int)REC2_ASIZE(gBR_smoke_structs) || gBlend_actor == NULL) {
        FatalError(kFatalError_OOM_S);
    }
    gBlend_actor->identifier = "gBlend_actor";
    gBlend_actor->model = gBlend_model;

    gBlend_model->faces[0].vertices[0] = 0;
    gBlend_model->faces[0].vertices[1] = 1;
    gBlend_model->faces[0].vertices[2] = 2;
    gBlend_model->faces[1].vertices[0] = 2;
    gBlend_model->faces[1].vertices[1] = 3;
    gBlend_model->faces[1].vertices[2] = 0;

    gBlend_model2->faces[0].vertices[0] = 0;
    gBlend_model2->faces[0].vertices[1] = 1;
    gBlend_model2->faces[0].vertices[2] = 2;
    gBlend_model2->faces[1].vertices[0] = 2;
    gBlend_model2->faces[1].vertices[1] = 3;
    gBlend_model2->faces[1].vertices[2] = 0;
    gBlend_model2->faces[2].vertices[0] = 1;
    gBlend_model2->faces[2].vertices[1] = 5;
    gBlend_model2->faces[2].vertices[2] = 2;
    gBlend_model2->faces[3].vertices[0] = 1;
    gBlend_model2->faces[3].vertices[1] = 4;
    gBlend_model2->faces[3].vertices[2] = 5;

    BrVector3Set(&gBlend_model->vertices[0].p, -1.0f,  1.0f, 0.0f);
    BrVector3Set(&gBlend_model->vertices[1].p, -1.0f, -1.0f, 0.0f);
    BrVector3Set(&gBlend_model->vertices[2].p,  1.0f, -1.0f, 0.0f);
    BrVector3Set(&gBlend_model->vertices[3].p,  1.0f,  1.0f, 0.0f);

    BrVector3Set(&gBlend_model2->vertices[0].p, -1.0f, 1.0f, 0.0f);
    BrVector3Set(&gBlend_model2->vertices[1].p, -1.0f, 0.0f, 0.0f);
    BrVector3Set(&gBlend_model2->vertices[2].p,  1.0f, 0.0f, 0.0f);
    BrVector3Set(&gBlend_model2->vertices[3].p,  1.0f, 1.0f, 0.0f);
    BrVector3Set(&gBlend_model2->vertices[4].p, -1.0f, -0.25f, 0.0f);
    BrVector3Set(&gBlend_model2->vertices[5].p,  1.0f, -0.25f, 0.0f);
    gBlend_model->flags |= BR_MODF_KEEP_ORIGINAL;
    gBlend_model2->flags |= BR_MODF_KEEP_ORIGINAL;

    strcpy(s, "SMOKE.PIX");
    smoke_pm = LoadPixelmap(s);
    if (smoke_pm == NULL) {
        FatalError(kFatalError_CantLoadPixelmapFile_S, s);
    }
    smoke_pm->map = gRender_palette;
    BrMapAdd(smoke_pm);

    for (i = 0; i < (int)REC2_ASIZE(gBR_smoke_structs); i++) {
        gBR_smoke_structs[i].material->flags = BR_MATF_LIGHT | BR_MATF_PRELIT | BR_MATF_SMOOTH | BR_MATF_PERSPECTIVE;
        gBR_smoke_structs[i].material->extra_prim = fadealpha;
        gBR_smoke_structs[i].material->colour_map = smoke_pm;
        BrMaterialAdd(gBR_smoke_structs[i].material);
    }

    BrVector2Set(&gBlend_model->vertices[0].map, 0.0f, 1.0f - 1.0f / (float)smoke_pm->height);
    BrVector2Set(&gBlend_model->vertices[1].map, 0.0f, 0.0f);
    BrVector2Set(&gBlend_model->vertices[2].map, 1.0f - 1.0f / (float)smoke_pm->width, 0.0f);
    BrVector2Set(&gBlend_model->vertices[3].map, 1.0f - 1.0f / (float)smoke_pm->width, 1.0f - 1.0f / (float)smoke_pm->height);

    BrVector2Set(&gBlend_model2->vertices[0].map, 0.0f, 1.0f - 1.0f / (float)smoke_pm->height);
    BrVector2Set(&gBlend_model2->vertices[1].map, 0.0f, 0.5f);
    BrVector2Set(&gBlend_model2->vertices[2].map, 1.0f - 1.0f / (float)smoke_pm->width, 0.5f);
    BrVector2Set(&gBlend_model2->vertices[3].map, 1.0f - 1.0f / (float)smoke_pm->width, 1.0f - 1.0f / (float)smoke_pm->height);
    BrVector2Set(&gBlend_model2->vertices[4].map, 0.0f, 0.0f);
    BrVector2Set(&gBlend_model2->vertices[5].map, 1.0f - 1.0f / (float)smoke_pm->width, 0.0f);

    BrModelAdd(gBlend_model);
    BrModelAdd(gBlend_model2);

    BrActorAdd(gDont_render_actor, gBlend_actor);
}

// FUNCTION: CARMA2_HW 0x004fa8d0
// FUNCTION: CARMA2_SW 0x004f5960
// FUNCTION: CARMA2_CHEAT 0x00500570
void C2_HOOK_FASTCALL DustRotate(void) {

    gDust_rotate += 1;
    if (gDust_rotate >= gNum_dust_tables) {
        gDust_rotate = 0;
    }
    NewTextHeadupSlot(4, 0, 1000, -4, "Dust colour rotated");
}

// FUNCTION: CARMA2_HW 0x004fb1b0
// FUNCTION: CARMA2_CHEAT 0x00500e50
void C2_HOOK_FASTCALL RenderRecordedSmokeCircles(void) {
    int i;
    int j;
    tBRender_smoke* smoke;
    br_model* model;
    tU8 red;
    tU8 grn;
    tU8 blu;

    C2_HOOK_BUG_ON(REC2_ASIZE(gBR_smoke_pointers) != 35);
    C2_HOOK_BUG_ON(sizeof(gBR_smoke_pointers[0]) != 4);

    BrQsort(gBR_smoke_pointers, gN_BR_smoke_structs, sizeof(gBR_smoke_pointers[0]), CmpSmokeZ);
    for (i = gN_BR_smoke_structs - 1; i >= 0; i--) {
        smoke = gBR_smoke_pointers[i];
        BrVector3Copy(&gBlend_actor->t.t.translate.t, &smoke->pos);
        gBlend_actor->t.t.mat.m[0][0] = smoke->r;
        gBlend_actor->t.t.mat.m[1][1] = smoke->r / smoke->aspect;
        gBlend_actor->material = smoke->material;
        smoke->material->extra_prim[1].v.x = BrFloatToFixed(smoke->strength * 150.f);
        BrMaterialUpdate(smoke->material, BR_MATU_EXTRA_PRIM);
        red = BR_RED(smoke->col);
        grn = BR_GRN(smoke->col);
        blu = BR_BLU(smoke->col);
        model = gBR_smoke_pointers[i]->model;
        for (j = 0; j < model->nvertices; j++) {
            model->vertices[j].red = red;
            model->vertices[j].grn = grn;
            model->vertices[j].blu = blu;
        }
        BrModelUpdate(model, BR_MODU_VERTEX_COLOURS);
        gBlend_actor->model = model;
        BrZsbSceneRenderAdd(gBlend_actor);
    }
}

#ifdef REC2_HW
inline void C2_HOOK_FASTCALL RecordSmokeCircle(br_vector3* pCent, br_scalar pR, br_scalar pStrength, br_colour pShade, br_scalar pAspect) {
    br_matrix34* camera_to_world;

    if (gRendering_mirror) {
        camera_to_world = &gRearview_camera_to_world;
    } else {
        camera_to_world = &gCamera_to_world;
    }
    DRMatrix34TApplyP(&gBR_smoke_structs[gN_BR_smoke_structs].pos, pCent, camera_to_world);
    gBR_smoke_structs[gN_BR_smoke_structs].r = pR;
    gBR_smoke_structs[gN_BR_smoke_structs].strength = pStrength;
    gBR_smoke_structs[gN_BR_smoke_structs].col = pShade;
    gBR_smoke_structs[gN_BR_smoke_structs].aspect = pAspect;
    gBR_smoke_pointers[gN_BR_smoke_structs] = &gBR_smoke_structs[gN_BR_smoke_structs];
    if (pShade == (br_colour)gShade_list[7]) {
        gBR_smoke_structs[gN_BR_smoke_structs].model = gBlend_model2;
    } else {
        gBR_smoke_structs[gN_BR_smoke_structs].model = gBlend_model;
    }
    gN_BR_smoke_structs += 1;
}

inline void C2_HOOK_FASTCALL SmokeCircle3D(br_vector3* o, br_scalar r, br_scalar strength, br_scalar pAspect, br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_colour pShade, br_actor* pCamera) {

    if (gNo_2d_effects) {
        RecordSmokeCircle(o, r, strength, pShade, pAspect);
    }
}
#endif

inline void C2_HOOK_FASTCALL ReplaySmoke(br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_actor* pCamera) {
    br_scalar aspect;
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gSmoke); i++) {
        if ((gSmoke_flags & (1 << i)) != 0) {
            aspect = (br_scalar)(1.0 + (gSmoke[i].radius - 0.05f) / 0.25f * 0.5);
            if ((gSmoke[i].type & 0x10) != 0) {
                SmokeCircle3D(&gSmoke[i].pos, gSmoke[i].radius / aspect, gSmoke[i].strength, 1.0f,
                    pRender_screen, pDepth_buffer, gShade_list[gSmoke[i].type & 0xf], pCamera);
            } else {
                SmokeCircle3D(&gSmoke[i].pos, gSmoke[i].radius, gSmoke[i].strength, aspect,
                    pRender_screen, pDepth_buffer, gShade_list[gSmoke[i].type & 0xf], pCamera);
            }
        }
    }
}

inline void C2_HOOK_FASTCALL DrawTheGlow(br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_actor* pCamera) {
    int i;
    br_scalar strength;
    br_vector3 tv;
    tU32 seed;

    if (gColumn_flags == 0) {
        return;
    }
    seed = rand();
    srand(GetTotalTime());
    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        if ((gColumn_flags & (1 << i)) == 0 || gSmoke_column[i].colour > 1) {
            continue;
        }
        strength = 0.5f;
        if (gSmoke_column[i].lifetime < 4000) {
            strength = gSmoke_column[i].lifetime * strength / 4000.0f;
        }
        BrVector3Set(&tv, gSmoke_column[i].pos.v[0], (br_scalar)(gSmoke_column[i].pos.v[1] + 0.02), gSmoke_column[i].pos.v[2]);
        SmokeCircle3D(&tv, 0.07f, strength, SRandomBetween(0.5f, 0.99f), pRender_screen, pDepth_buffer, gShade_list[7], pCamera);
    }
    srand(seed);
}

// FUNCTION: CARMA2_HW 0x004fa5b0
// FUNCTION: CARMA2_SW 0x004f5640
// FUNCTION: CARMA2_CHEAT 0x00500250
void C2_HOOK_FASTCALL GenerateContinuousSmoke(tCar_spec* pCar, int pWheel, tU32 pTime) {
    br_vector3 pos;
    br_vector3 v;
    br_vector3 vcs;
    br_vector3 tv;
    br_scalar decay_factor;
    br_scalar ts;
    br_scalar alpha;
    br_scalar beta;
    int colour;

    if ((tU32)pCar->dust_time[pWheel] > pTime) {
        pCar->dust_time[pWheel] -= pTime;
        return;
    }
    pCar->dust_time[pWheel] += IRandomBetween(200, 400) - pTime;
    if (pCar->dust_time[pWheel] < 0) {
        pCar->dust_time[pWheel] = 0;
    }
    BrVector3Cross(&tv, &pCar->collision_info->omega, &pCar->wpos[pWheel]);
    BrVector3Scale(&vcs, &pCar->collision_info->velocity_car_space, WORLD_SCALE);
    BrVector3Accumulate(&vcs, &tv);
    ts = BrVector3LengthSquared(&vcs);
    if (ts < 25.0f) {
        return;
    }
    decay_factor = (br_scalar)sqrt(ts) * 0.04f;
    if (decay_factor > 1.0f) {
        decay_factor = 1.0f;
    }
    BrVector3InvScale(&tv, &pCar->wpos[pWheel], WORLD_SCALE);
    tv.v[1] -= (br_scalar)(pCar->oldd[pWheel] / WORLD_SCALE_D);
    alpha = -1000.0f;
    if (vcs.v[2] < 0.0f) {
        alpha = (pCar->collision_info->bb2.max.v[2] - tv.v[2]) / vcs.v[2];
    } else if (vcs.v[2] > 0.0f) {
        alpha = (pCar->collision_info->bb2.min.v[2] - tv.v[2]) / vcs.v[2];
    }
    beta = -1000.0f;
    if (vcs.v[0] < 0.0f) {
        beta = (pCar->collision_info->bb2.max.v[0] - tv.v[0]) / vcs.v[0];
    } else if (vcs.v[0] > 0.0f) {
        beta = (pCar->collision_info->bb2.min.v[0] - tv.v[0]) / vcs.v[0];
    }
    ts = MAX(alpha, beta);
    BrVector3Scale(&pos, &vcs, ts);
    BrVector3Accumulate(&tv, &pos);
    BrMatrix34ApplyP(&pos, &tv, &pCar->car_master_actor->t.t.mat);
    BrMatrix34ApplyV(&v, &vcs, &pCar->car_master_actor->t.t.mat);
    colour = gDust_rotate + gCurrent_race.material_modifiers[pCar->material_index[pWheel]].smoke_type - 2;
    while (colour >= gNum_dust_tables) {
        colour -= gNum_dust_tables;
    }
    CreatePuffOfSmoke(&pos, &v, decay_factor, 2 * decay_factor, colour + 8);
}

// FUNCTION: CARMA2_HW 0x004fa910
// FUNCTION: CARMA2_SW 0x004f59a0
// FUNCTION: CARMA2_CHEAT 0x005005b0
void C2_HOOK_FASTCALL RenderSmoke(br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_actor* pCamera, br_matrix34* pCamera_to_world, tU32 pTime) {
    int i;
    int j;
    br_vector3 tv;
    br_scalar aspect;
    br_scalar ts;
    tU32 seed;
    tU32 not_lonely;

    not_lonely = 0;
#ifdef REC2_HW
    if (gNo_2d_effects) {
        gBlend_actor->render_style = BR_RSTYLE_FACES;
        if (gBlend_actor->parent != NULL) {
            BrActorRemove(gBlend_actor);
        }
        BrActorAdd(pCamera, gBlend_actor);
        gN_BR_smoke_structs = 0;
    }
#endif
    DrawTheGlow(pRender_screen, pDepth_buffer, pCamera);
    if (gSmoke_flags == 0) {
#ifdef REC2_HW
        if (gNo_2d_effects) {
            if (gBlend_actor->parent != NULL) {
                BrActorRemove(gBlend_actor);
            }
            BrActorAdd(gDont_render_actor, gBlend_actor);
        }
#endif
        return;
    }
    seed = rand();
    if (gAction_replay_mode) {
        ReplaySmoke(pRender_screen, pDepth_buffer, pCamera);
        srand(seed);
#ifdef REC2_HW
        if (gNo_2d_effects) {
            RenderRecordedSmokeCircles();
            if (gBlend_actor->parent != NULL) {
                BrActorRemove(gBlend_actor);
            }
            BrActorAdd(gDont_render_actor, gBlend_actor);
        }
#endif
        return;
    }
    ARStartPipingSession(ePipe_chunk_smoke);
    for (i = 0; i < (int)REC2_ASIZE(gSmoke); i++) {
        if ((gSmoke_flags & (1 << i)) != 0) {
            if (gSmoke[i].strength > 0.0f) {
                if (gSmoke[i].time_sync != 0) {
                    BrVector3Scale(&tv, &gSmoke[i].v, gSmoke[i].time_sync / 1000.0f);
                    gSmoke[i].time_sync = 0;
                } else {
                    BrVector3Scale(&tv, &gSmoke[i].v, pTime / 1000.0f);
                }
                BrVector3Accumulate(&gSmoke[i].pos, &tv);
            } else {
                gSmoke_flags &= ~(1 << i);
            }
        }
    }
    for (i = 0; i < (int)REC2_ASIZE(gSmoke); i++) {
        if ((gSmoke_flags & (1 << i)) != 0) {
            if ((gSmoke[i].type & 0xf) == 7) {
                not_lonely |= 1 << i;
            } else if ((not_lonely & (1 << i)) == 0) {
                for (j = i + 1; j < (int)REC2_ASIZE(gSmoke); j++) {
                    if ((gSmoke_flags & (1 << j)) != 0) {
                        /* FIXME: this measures the distance of smoke i to itself, so ts is always 0 */
                        BrVector3Sub(&tv, &gSmoke[i].pos, &gSmoke[i].pos);
                        ts = BrVector3LengthSquared(&tv);
                        if (REC2_SQR(gSmoke[i].radius + gSmoke[j].radius) > ts) {
                            not_lonely |= (1 << j) | (1 << i);
                            break;
                        }
                    }
                }
            }
            if ((not_lonely & (1 << i)) == 0) {
                gSmoke[i].strength = gSmoke[i].strength / 2.0f;
            }
            aspect = (br_scalar)(1.0 + (gSmoke[i].radius - 0.05f) / 0.25f * 0.5);
            if ((gSmoke[i].type & 0x10) != 0) {
                SmokeCircle3D(&gSmoke[i].pos, gSmoke[i].radius / aspect, gSmoke[i].strength, 1.0f,
                    pRender_screen, pDepth_buffer, gShade_list[gSmoke[i].type & 0xf], pCamera);
            } else {
                SmokeCircle3D(&gSmoke[i].pos, gSmoke[i].radius, gSmoke[i].strength, aspect,
                    pRender_screen, pDepth_buffer, gShade_list[gSmoke[i].type & 0xf], pCamera);
            }
            if (gSmoke[i].pipe_me) {
                AddSmokeToPipingSession(i, gSmoke[i].type, &gSmoke[i].pos, gSmoke[i].radius, gSmoke[i].strength);
            }
            gSmoke[i].radius = (br_scalar)(pTime / 1000.0f * gSmoke[i].strength * 0.5 + gSmoke[i].radius);
            gSmoke[i].strength -= pTime * gSmoke[i].decay_factor / 1000.0f;
            if (gSmoke[i].radius > 0.3f) {
                gSmoke[i].radius = 0.3f;
            }
            if (gSmoke[i].strength > 0.0f) {
                ts = 1.0f - pTime * 0.002f;
                if (ts < 0.5f) {
                    ts = 0.5f;
                }
                BrVector3Scale(&gSmoke[i].v, &gSmoke[i].v, ts);
                if (fabs(gSmoke[i].v.v[1]) < 0.43478259f && (gSmoke[i].type & 0xf) < 7) {
                    if (gSmoke[i].v.v[1] < 0.0f) {
                        gSmoke[i].v.v[1] += 0.43478259f;
                    } else {
                        gSmoke[i].v.v[1] = 0.43478259f;
                    }
                }
            } else {
                gSmoke_flags &= ~(1 << i);
            }
        }
    }
    AREndPipingSession();
    srand(seed);
#ifdef REC2_HW
    if (gNo_2d_effects) {
        RenderRecordedSmokeCircles();
        if (gBlend_actor->parent != NULL) {
            BrActorRemove(gBlend_actor);
        }
        BrActorAdd(gDont_render_actor, gBlend_actor);
    }
#endif
}

#ifdef REC2_SW
// FUNCTION: CARMA2_SW 0x004f5ea0
void C2_HOOK_FASTCALL SmokeCircle3D(br_vector3* o, br_scalar r, br_scalar strength, br_scalar pAspect, br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_pixelmap* pShade_table, br_actor* pCam) {
    br_vector3 tv;
    br_vector3 p;
    br_vector4 o2;
    br_camera* cam;
    int scaled_r;
    br_scalar extra_z;
    br_scalar z;

    cam = pCam->type_data;
    srand((int)(o->v[2] * 16777216.0f + o->v[0] * 256.0f + o->v[1] * 65536.0f + r));
    BrVector3Sub(&tv, o, (br_vector3*)gCamera_to_world.m[3]);
    BrMatrix34TApplyV(&p, &tv, &gCamera_to_world);
    z = -p.v[2];
    if (z >= cam->hither_z && z <= cam->yon_z) {
        scaled_r = (int)(gCameraToScreen.m[0][0] * r / z);
        extra_z = gCameraToScreen.m[3][2] * r / (p.v[2] * p.v[2]);
        BrMatrix4ApplyP(&o2, &p, &gCameraToScreen);
        BrVector3Set(&p,
            o2.v[0] / o2.v[3],
            o2.v[1] / o2.v[3],
            o2.v[2] / o2.v[3]);
        SmokeCircle(&p, (br_scalar)scaled_r, extra_z, strength, pAspect, pRender_screen, pDepth_buffer, pShade_table);
    }
}

// FUNCTION: CARMA2_SW 0x004f6010
void C2_HOOK_FASTCALL SmokeCircle(br_vector3* o, br_scalar r, br_scalar extra_z, br_scalar strength, br_scalar pAspect, br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_pixelmap* pShade_table) {
    tU8* scr_ptr;
    tU16* depth_ptr;
    tU8* shade_ptr;
    tU8* osp;
    tU16* odp;
    int ox;
    int oy;
    int i;
    int r_squared;
    int max_r_squared;
    int l;
    int l2;
    int x;
    int x2;
    int sx;
    int y;
    int inc;
    int y_limit;
    int max_x;
    int min_x;
    br_scalar shade_offset;
    br_scalar r_multiplier;
    br_scalar ry;
    br_scalar z_multiplier;
    br_scalar zbuff;
    br_scalar aspect_squared;

    scr_ptr = (tU8*)pRender_screen->pixels + pRender_screen->base_y * pRender_screen->row_bytes + pRender_screen->base_x;
    depth_ptr = (tU16*)pDepth_buffer->pixels;
    ox = (int)o->v[0] + pRender_screen->width / 2;
    oy = (int)o->v[1] + pRender_screen->height / 2;
    max_r_squared = (int)(r * r);
    zbuff = o->v[2];
    aspect_squared = pAspect * pAspect;
    if (pRender_screen->width / 4 <= r) {
        return;
    }
    if (ox - r >= pRender_screen->width || ox + r < 0.0f) {
        return;
    }
    shade_ptr = (tU8*)pShade_table->pixels + (pShade_table->base_y + 1) * pShade_table->row_bytes;
    shade_offset = strength * 14.99f;
    r_multiplier = shade_offset / (br_scalar)max_r_squared;
    z_multiplier = extra_z / (br_scalar)max_r_squared;
    max_x = pRender_screen->width - ox - 1;
    min_x = -ox;
    ry = r / pAspect;
    l = pRender_screen->height - oy - 1;
    scr_ptr += ox + l * pRender_screen->row_bytes;
    depth_ptr += ox + l * (pDepth_buffer->row_bytes / 2);
    osp = scr_ptr;
    odp = depth_ptr;
    if (oy < pRender_screen->height && oy + ry >= 0.0f) {
        r_squared = max_r_squared;
        x = (int)(-r);
        y = 0;
        y_limit = (int)ry;
        if (oy < 0) {
            y = -oy;
            r_squared = (int)((y * y) * aspect_squared);
            scr_ptr += oy * pRender_screen->row_bytes;
            depth_ptr += oy * (pDepth_buffer->row_bytes / 2);
            x = max_r_squared - r_squared;
            x = -(int)sqrt(x);
            r_squared += x * x;
        }
        if (oy + ry > pRender_screen->height) {
            y_limit = pRender_screen->height - oy - 1;
        }
        l = -2 * x;
        scr_ptr += x;
        depth_ptr += x;
        gOffset = 0;
        while (1) {
            sx = gOffset + x;
            if (sx < min_x || sx + l - 1 > max_x) {
                if (sx > max_x || sx + l < min_x) {
                    break;
                }
                l2 = l;
                i = sx - max_x + l - 1;
                if (i > 0) {
                    l2 -= i;
                }
                i = min_x - sx;
                if (i > 0) {
                    x2 = x + i;
                    SmokeLine(l2 - i, x2, zbuff, x2 * x2 + y * y, &scr_ptr[i], &depth_ptr[i], shade_ptr, r_multiplier, z_multiplier, shade_offset);
                } else {
                    SmokeLine(l2, x, zbuff, r_squared, scr_ptr, depth_ptr, shade_ptr, r_multiplier, z_multiplier, shade_offset);
                }
            } else {
                SmokeLine(l, x, zbuff, r_squared, scr_ptr, depth_ptr, shade_ptr, r_multiplier, z_multiplier, shade_offset);
            }
            if (y >= y_limit) {
                break;
            }
            y++;
            scr_ptr -= pRender_screen->row_bytes;
            depth_ptr -= pDepth_buffer->row_bytes / 2;
            r_squared += (int)((2 * y - 1) * aspect_squared);
            while (r_squared > max_r_squared && x < 0) {
                x++;
                scr_ptr++;
                depth_ptr++;
                l -= 2;
                r_squared += 2 * x - 1;
            }
            gOffset += IRandomBetween(-1, 1);
            if (gOffset > r / 5.f) {
                gOffset = (int)(r / 5.f);
            }
            if (gOffset < r / -5.f) {
                gOffset = (int)(r / -5.f);
            }
        }
    }
    if (pAspect < 1.0f) {
        pAspect = 3.f;
        aspect_squared = 9.f;
        ry = r / pAspect;
    }
    if (oy <= 0 || oy > pRender_screen->height + ry - 2.f) {
        return;
    }
    r_squared = max_r_squared;
    x = (int)(-r);
    y = 0;
    scr_ptr = osp;
    depth_ptr = odp;
    y_limit = (int)ry;
    if (oy > pRender_screen->height) {
        inc = oy - pRender_screen->height;
        y = -inc;
        r_squared = (int)(y * y * aspect_squared);
        scr_ptr += inc * pRender_screen->row_bytes;
        depth_ptr += inc * (pDepth_buffer->row_bytes / 2);
        x = max_r_squared - r_squared;
        x = -(int)sqrt(x);
        r_squared += x * x;
    }
    if (oy - ry < 0.f) {
        y_limit = oy;
    }
    l = -2 * x;
    scr_ptr += x;
    depth_ptr += x;
    gOffset = 0;
    do {
        y--;
        scr_ptr += pRender_screen->row_bytes;
        depth_ptr += pDepth_buffer->row_bytes / 2;
        r_squared -= (int)((2 * y - 1) * aspect_squared);
        while (r_squared > max_r_squared && x < 0) {
            x++;
            scr_ptr++;
            depth_ptr++;
            l -= 2;
            r_squared += 2 * x - 1;
        }
        sx = gOffset + x;
        if (sx < min_x || sx + l - 1 > max_x) {
            if (sx > max_x || sx + l < min_x) {
                return;
            }
            l2 = l;
            i = sx - max_x + l - 1;
            if (i > 0) {
                l2 -= i;
            }
            i = min_x - sx;
            if (i > 0) {
                x2 = x + i;
                SmokeLine(l2 - i, x2, zbuff, x2 * x2 + y * y, &scr_ptr[i], &depth_ptr[i], shade_ptr, r_multiplier, z_multiplier, shade_offset);
            } else {
                SmokeLine(l2, x, zbuff, r_squared, scr_ptr, depth_ptr, shade_ptr, r_multiplier, z_multiplier, shade_offset);
            }
        } else {
            SmokeLine(l, x, zbuff, r_squared, scr_ptr, depth_ptr, shade_ptr, r_multiplier, z_multiplier, shade_offset);
        }
        gOffset += IRandomBetween(-1, 1);
        if (gOffset > r / 5.0f) {
            gOffset = (int)(r / 5.0f);
        }
        if (gOffset < r / -5.0f) {
            gOffset = (int)(r / -5.0f);
        }
    } while (-y < y_limit);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_SW 0x004f67b0
void C2_HOOK_FASTCALL SmokeLine(int l, int x, br_scalar zbuff, int r_squared, tU8* scr_ptr, tU16* depth_ptr, tU8* shade_ptr, br_scalar r_multiplier, br_scalar z_multiplier, br_scalar shade_offset) {
    int i;
    int r_multiplier_int;
    int shade_offset_int;
    tU16 z;

    z = (tU16)((1.f - zbuff) * 32768.0f);
    scr_ptr += gOffset;
    if (gProgram_state.cockpit_on) {
        depth_ptr += gOffset;
    }
    r_multiplier_int = (int)(r_multiplier * 65536.0f);
    shade_offset_int = (int)(shade_offset * 65536.0f);

    for (i = 0; i < l; i++) {
        if (z < *depth_ptr) {
            *scr_ptr = shade_ptr[*scr_ptr + (((shade_offset_int - r_squared * r_multiplier_int) >> 8) & 0xffffff00)];
        }
        r_squared += x;
        scr_ptr++;
        x++;
        depth_ptr++;
        r_squared += x;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif
#endif

// FUNCTION: CARMA2_HW 0x004fb330
// FUNCTION: CARMA2_SW 0x004f6870
// FUNCTION: CARMA2_CHEAT 0x00500fd0
void C2_HOOK_FASTCALL CreatePuffOfSmoke(br_vector3* pPos, br_vector3* pV, float pStrength, float pDecay_factor, int pType) {
    br_vector3 tv;

    C2_HOOK_BUG_ON(REC2_ASIZE(gSmoke) != 25);

    if (!gSmoke_on) {
        return;
    }
    BrVector3Sub(&tv, pPos, &gProgram_state.current_car.pos);
    if (BrVector3LengthSquared(&tv) > 625.f) {
        if (gCar_to_view == &gProgram_state.current_car) {
            return;
        }
        BrVector3Sub(&tv, pPos, &gCar_to_view->pos);
        if (BrVector3LengthSquared(&tv) > 625.f) {
            return;
        }
    }
    BrVector3InvScale(&gSmoke[gSmoke_num].v, pV, WORLD_SCALE);
    gSmoke[gSmoke_num].v.v[1] = (br_scalar)(gSmoke[gSmoke_num].v.v[1] + 1.0 / 6.9);
    BrVector3Copy(&gSmoke[gSmoke_num].pos, pPos);
    gSmoke[gSmoke_num].radius = 0.05f;
    if ((pType & 0xf) == 7) {
        gSmoke[gSmoke_num].radius = 0.1f;
    } else {
        gSmoke[gSmoke_num].pos.v[1] += 0.04f;
    }
    gSmoke[gSmoke_num].pos.v[1] += 0.04f;
    if (pStrength > 1.f) {
        pStrength = 1.f;
    }
    gSmoke[gSmoke_num].strength = pStrength;
    gSmoke_flags |= 1 << gSmoke_num;
    gSmoke[gSmoke_num].time_sync = gPHIL_mechanics_time_sync;
    gSmoke[gSmoke_num].type = (tU8)pType;
    gSmoke[gSmoke_num].decay_factor = pDecay_factor;
    gSmoke[gSmoke_num].pipe_me = 1;
    gSmoke_num++;
    if (gSmoke_num >= (int)REC2_ASIZE(gSmoke)) {
        gSmoke_num = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004fb510
// FUNCTION: CARMA2_SW 0x004f6a50
// FUNCTION: CARMA2_CHEAT 0x005011b0
void C2_HOOK_FASTCALL ResetSmoke(void) {
    gSmoke_flags = 0;
}

// FUNCTION: CARMA2_HW 0x004fb520
// FUNCTION: CARMA2_SW 0x004f6a60
// FUNCTION: CARMA2_CHEAT 0x005011c0
void C2_HOOK_FASTCALL AdjustSmoke(int pIndex, tU8 pType, br_vector3* pPos, br_scalar pRadius, br_scalar pStrength) {
    gSmoke[pIndex].type = pType;
    gSmoke[pIndex].radius = pRadius;
    gSmoke[pIndex].strength = pStrength;
    BrVector3Copy(&gSmoke[pIndex].pos, pPos);
    gSmoke_flags |= 1 << pIndex;
}

// ActorError

// FUNCTION: CARMA2_HW 0x004fb580
// FUNCTION: CARMA2_SW 0x004f6ac0
// FUNCTION: CARMA2_CHEAT 0x00501220
void C2_HOOK_FASTCALL AdjustSmokeColumn(int pIndex, const tSmoke_column_core* pCore, int pVertex, int pColour) {
    tU32 bit;

    bit = 1 << pIndex;
    gColumn_flags ^= bit;
    gSmoke_column[pIndex].core = *pCore;
    gSmoke_column[pIndex].vertex_index = pVertex;
    gSmoke_column[pIndex].colour = pColour;
    gSmoke_column[pIndex].frame_count[0] = 100;
    gSmoke_column[pIndex].frame_count[1] = 100;
    gSmoke_column[pIndex].frame_count[2] = 100;
    if (pColour == 0) {
        if ((gColumn_flags & bit) != 0) {
            BrActorAdd(gNon_track_actor, gSmoke_column[pIndex].flame_actor);
        } else if (gSmoke_column[pIndex].flame_actor->depth != 0) {
            BrActorRemove(gSmoke_column[pIndex].flame_actor);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004fb630
// FUNCTION: CARMA2_SW 0x004f6b70
// FUNCTION: CARMA2_CHEAT 0x005012d0
void C2_HOOK_FASTCALL CreateSmokeColumn2(int pType, br_actor* pActor, tCar_spec* pCar, tPhysics_object* pObject, int pColour, int pVertex_index, tU32 pLifetime) {
    int i;
    br_actor* actor;
    tSmoke_column* col;
    tSmoke_column_core core;

    C2_HOOK_BUG_ON(REC2_ASIZE(gSmoke_column) != 10);
    C2_HOOK_BUG_ON(REC2_ASIZE(gSmoke_column[0].frame_count) != 3);

    col = &gSmoke_column[gNext_column];
    if (pObject == NULL) {
        if (pCar != NULL) {
            pObject = pCar->collision_info;
        } else {
            pObject = NULL;
        }
    }
    core.field_0x0 = pType;
    core.car = pCar;
    core.collision_info = pObject;
    core.car_actor = pActor;
    if (!gSmoke_on) {
        return;
    }
    if (gColumn_flags & (1 << gNext_column)) {
        ARStartPipingSession(ePipe_chunk_smoke_column);
        AddSmokeColumnToPipingSession(gNext_column, &gSmoke_column[gNext_column].core, gSmoke_column[gNext_column].vertex_index, gSmoke_column[gNext_column].colour);
        AREndPipingSession();
        if (gSmoke_column[gNext_column].colour == 0) {
            ARStartPipingSession(ePipe_chunk_flame);
            actor = col->flame_actor->children;
            for (i = 0; i < (int)REC2_ASIZE(col->frame_count); i++) {
                if (actor->type == BR_ACTOR_MODEL) {
                    AddFlameToPipingSession(i + 16 * gNext_column, col->frame_count[i], col->scale_x[i], col->scale_y[i], col->offset_x[i], col->offset_z[i]);
                }
                actor->type = BR_ACTOR_NONE;
                actor = actor->next;
            }
            AREndPipingSession();
        }
    }
    if (pColour == 0 && (!(gColumn_flags & (1 << gNext_column)) || gSmoke_column[gNext_column].colour != 0)) {
        BrActorAdd(gNon_track_actor, gSmoke_column[gNext_column].flame_actor);
    }
    if (pColour != 0 && (gColumn_flags & (1 << gNext_column)) && gSmoke_column[gNext_column].colour == 0) {
        BrActorRemove(gSmoke_column[gNext_column].flame_actor);
    }
    ARStartPipingSession(ePipe_chunk_smoke_column);
    AddSmokeColumnToPipingSession(gNext_column, &core, pVertex_index, pColour);
    AREndPipingSession();
    gSmoke_column[gNext_column].core = core;
    gSmoke_column[gNext_column].colour = pColour;
    gSmoke_column[gNext_column].lifetime = pLifetime;
    gSmoke_column[gNext_column].time = 0;
    gSmoke_column[gNext_column].smudge_timer = 1000;
    gSmoke_column[gNext_column].vertex_index = pVertex_index;
    gSmoke_column[gNext_column].upright = 1;
    gColumn_flags |= 1 << gNext_column;
    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column[gNext_column].frame_count); i++) {
        gSmoke_column[gNext_column].frame_count[i] = 100;
    }
    gNext_column++;
    if (gNext_column >= (int)REC2_ASIZE(gSmoke_column)) {
        gNext_column = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004fb890
// FUNCTION: CARMA2_SW 0x004f6dd0
// FUNCTION: CARMA2_CHEAT 0x00501530
void C2_HOOK_FASTCALL CreateSmokeColumn(tCar_spec *pCar, br_colour pColour, int pVertex_index, tU32 pLifetime) {

    if (pCar->collision_info->last_special_volume == NULL || pCar->collision_info->last_special_volume->gravity_multiplier >= 1.f) {
        SmudgeCar(pCar, pVertex_index);
        if (pCar->knackered) {
            SmudgeCar(pCar, pCar->fire_vertex[IRandomBetween(0, (int)REC2_ASIZE(pCar->fire_vertex) - 1)]);
        }
        CreateSmokeColumn2(1, pCar->car_master_actor, pCar, NULL, pColour, pVertex_index, pLifetime);
    }
}

// FUNCTION: CARMA2_HW 0x004fb910
// FUNCTION: CARMA2_SW 0x004f6e50
// FUNCTION: CARMA2_CHEAT 0x005015b0
void C2_HOOK_FASTCALL GenerateSmokeShades(void) {
    // GLOBAL: CARMA2_HW 0x006aa5b4
    // GLOBAL: CARMA2_SW 0x006a4004
    // GLOBAL: CARMA2_CHEAT 0x006b212c
    static int rb = 0;
    // GLOBAL: CARMA2_HW 0x006aa5b8
    // GLOBAL: CARMA2_SW 0x006a4008
    // GLOBAL: CARMA2_CHEAT 0x006b2130
    static int gb = 0;
    // GLOBAL: CARMA2_HW 0x006aa5bc
    // GLOBAL: CARMA2_SW 0x006a400c
    // GLOBAL: CARMA2_CHEAT 0x006b2134
    static int bb = 0;
    // GLOBAL: CARMA2_HW 0x00660160
    // GLOBAL: CARMA2_SW 0x0065aa8c
    // GLOBAL: CARMA2_CHEAT 0x006679a8
    static int rl = 0x40;
    // GLOBAL: CARMA2_HW 0x00660164
    // GLOBAL: CARMA2_SW 0x0065aa90
    // GLOBAL: CARMA2_CHEAT 0x006679ac
    static int gl = 0x40;
    // GLOBAL: CARMA2_HW 0x00660168
    // GLOBAL: CARMA2_SW 0x0065aa94
    // GLOBAL: CARMA2_CHEAT 0x006679b0
    static int bl = 0x40;
    // GLOBAL: CARMA2_HW 0x00660178
    // GLOBAL: CARMA2_SW 0x0065aaa4
    // GLOBAL: CARMA2_CHEAT 0x006679c0
    static int rs = 0xc8;
    // GLOBAL: CARMA2_HW 0x0066017c
    // GLOBAL: CARMA2_SW 0x0065aaa8
    // GLOBAL: CARMA2_CHEAT 0x006679c4
    static int gs = 0xc8;
    // GLOBAL: CARMA2_HW 0x00660180
    // GLOBAL: CARMA2_SW 0x0065aaac
    // GLOBAL: CARMA2_CHEAT 0x006679c8
    static int bs = 0xc8;
    // GLOBAL: CARMA2_HW 0x0066016c
    // GLOBAL: CARMA2_SW 0x0065aa98
    // GLOBAL: CARMA2_CHEAT 0x006679b4
    static int rg = 0x80;
    // GLOBAL: CARMA2_HW 0x00660170
    // GLOBAL: CARMA2_SW 0x0065aa9c
    // GLOBAL: CARMA2_CHEAT 0x006679b8
    static int gg = 0x80;
    // GLOBAL: CARMA2_HW 0x00660174
    // GLOBAL: CARMA2_SW 0x0065aaa0
    // GLOBAL: CARMA2_CHEAT 0x006679bc
    static int bg = 0x80;
    // GLOBAL: CARMA2_HW 0x00660184
    // GLOBAL: CARMA2_SW 0x0065aab0
    // GLOBAL: CARMA2_CHEAT 0x006679cc
    static int ra = 0xfe;
    // GLOBAL: CARMA2_HW 0x00660188
    // GLOBAL: CARMA2_SW 0x0065aab4
    // GLOBAL: CARMA2_CHEAT 0x006679d0
    static int ga = 0xdf;
    // GLOBAL: CARMA2_HW 0x0066018c
    // GLOBAL: CARMA2_SW 0x0065aab8
    // GLOBAL: CARMA2_CHEAT 0x006679d4
    static int ba = 0x43;

#ifdef REC2_HW
    gShade_list[0] = BR_COLOUR_RGB(rb, gb, bb);
    gShade_list[1] = BR_COLOUR_RGB(rl, gl, bl);
    gShade_list[2] = BR_COLOUR_RGB(rg, gg, bg);
    gShade_list[3] = BR_COLOUR_RGB(rs, gs, bs);
    gShade_list[4] = gShade_list[3];
    gShade_list[7] = BR_COLOUR_RGB(ra, ga, ba);
#endif
#ifdef REC2_SW
    br_pixelmap* black_smoke_shade_table;
    br_pixelmap* dark_smoke_shade_table;
    br_pixelmap* yellow_shade_table;

    (void)rs; (void)gs; (void)bs;
    (void)ra; (void)ga; (void)ba;

    black_smoke_shade_table = GenerateShadeTable(16, gRender_palette, rb, gb, bb, 0.25f, 0.6f, 0.9f);
    dark_smoke_shade_table = GenerateShadeTable(16, gRender_palette, rl, gl, bl, 0.25f, 0.6f, 0.9f);
    yellow_shade_table = GenerateShadeTable(16, gRender_palette, rg, gg, bg, 0.25f, 0.6f, 0.9f);
    gShade_list[2] = yellow_shade_table;
    gShade_list[3] = gFog_shade_table;
    gShade_list[4] = gFog_shade_table;
    gShade_list[1] = dark_smoke_shade_table;
    gShade_list[0] = black_smoke_shade_table;
    gShade_list[7] = gAcid_shade_table;
#endif
}

// FUNCTION: CARMA2_HW 0x004fb9c0
// FUNCTION: CARMA2_SW 0x004f6f20
// FUNCTION: CARMA2_CHEAT 0x00501660
void C2_HOOK_FASTCALL GenerateItFoxShadeTable(void) {
    if (gIt_shade_table == NULL) {
        gIt_shade_table = GenerateDarkenedShadeTable(16, gRender_palette, 0, 255, 254, .25f, .5f, .75f, .6f);
    }
}

// FUNCTION: CARMA2_HW 0x004fba00
// FUNCTION: CARMA2_SW 0x004f6f60
// FUNCTION: CARMA2_CHEAT 0x005016a0
void C2_HOOK_FASTCALL AdjustFlame(int pIndex, int pFrame_count, br_scalar pScale_x, br_scalar pScale_y, br_scalar pOffset_x, br_scalar pOffset_z) {
    int i;
    tSmoke_column* col;

    i = pIndex & 0xf;
    col = &gSmoke_column[(pIndex & ~0xf) >> 4];
    col->frame_count[i] = pFrame_count;
    col->scale_x[i] = pScale_x;
    col->scale_y[i] = pScale_y;
    col->offset_x[i] = pOffset_x;
    col->offset_z[i] = pOffset_z;
}

inline void C2_HOOK_FASTCALL ReplayFlame(tSmoke_column* pColumn, br_actor* pActor) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(pColumn->frame_count); i++) {
        pColumn->frame_count[i] = (int)(ARGetReplayRate() + pColumn->frame_count[i]);
        if (pColumn->frame_count[i] >= 0 && pColumn->frame_count[i] < (int)REC2_ASIZE(gFlame_map)) {
            pActor->type = BR_ACTOR_MODEL;
            pActor->material->colour_map = gFlame_map[pColumn->frame_count[i]];
            BrMaterialUpdate(pActor->material, BR_MATU_ALL);
            BrMatrix34Scale(&pActor->t.t.mat,
                pColumn->scale_x[i] * gFlame_map[pColumn->frame_count[i]]->width,
                pColumn->scale_y[i] * gFlame_map[pColumn->frame_count[i]]->height,
                1.f);
            pActor->t.t.translate.t.v[0] = pColumn->offset_x[i];
            pActor->t.t.translate.t.v[2] = pColumn->offset_z[i];
        } else {
            pActor->type = BR_ACTOR_NONE;
        }
        pActor = pActor->next;
    }
}

// FUNCTION: CARMA2_HW 0x004fbdd0
// FUNCTION: CARMA2_SW 0x004f7330
// FUNCTION: CARMA2_CHEAT 0x00501a70
void C2_HOOK_FASTCALL FlameAnimate(int pColumn, const br_vector3* pPos, tU32 pTime) {
    tSmoke_column* col;
    br_actor* actor;
    int i;
    br_scalar scale;

    C2_HOOK_BUG_ON(REC2_ASIZE(gFlame_frame_size) != 20);
    C2_HOOK_BUG_ON(REC2_ASIZE(gFlame_frame_size[0]) != 2);

    col = &gSmoke_column[pColumn];
    actor = col->flame_actor;
    DRMatrix34RotateY(&actor->t.t.mat, FastScalarArcTan2Angle(gCamera_to_world.m[2][0], gCamera_to_world.m[2][2]));
    BrVector3Copy(&actor->t.t.translate.t, pPos);
    actor = actor->children;

    if (gAction_replay_mode) {
        ReplayFlame(col, actor);
        return;
    }
    for (i = 0; i < (int)REC2_ASIZE(col->frame_count); i++) {
        col->frame_count[i]++;
        if (col->frame_count[i] >= (int)REC2_ASIZE(gFlame_map)) {
            ARStartPipingSession(ePipe_chunk_flame);
            AddFlameToPipingSession(i + 16 * pColumn, col->frame_count[i] + 1, col->scale_x[i], col->scale_y[i], col->offset_x[i], col->offset_z[i]);
            AREndPipingSession();
            col->frame_count[i] = IRandomBetween(-5, -1);
#ifdef REC2_SW
            scale = (float)(2 * IRandomBetween(0, 1) - 1);
            col->scale_x[i] = scale * (SRandomBetween(1.0f, 1.5f) * 0.003f);
#else
            scale = SRandomBetween(1.0f, 1.5f) * 0.003f;
            col->scale_x[i] = (2 * IRandomBetween(0, 1) - 1) * scale;
#endif
            col->scale_y[i] = SRandomBetween(0.5f, 1.0f) * 0.003f;
            col->offset_x[i] = SRandomPosNeg(0.03f);
            col->offset_z[i] = SRandomBetween(-0.03f, 0.0f);
            actor->type = BR_ACTOR_NONE;
        }
        if (col->frame_count[i] == 0) {
            if ((col->core.car == NULL || BrVector3LengthSquared(&col->core.car->collision_info->v) < 80.0 / WORLD_SCALE_D)
                    && col->lifetime > 30 * pTime) {
                actor->type = BR_ACTOR_MODEL;
                ARStartPipingSession(ePipe_chunk_flame);
                AddFlameToPipingSession(i + 16 * pColumn, col->frame_count[i] - 1, col->scale_x[i], col->scale_y[i], col->offset_x[i], col->offset_z[i]);
                AREndPipingSession();
            } else {
                col->frame_count[i] = -5;
            }
        }
        if (col->frame_count[i] >= 0) {
            actor->material->colour_map = gFlame_map[col->frame_count[i]];
            BrMaterialUpdate(actor->material, BR_MATU_ALL);
            BrMatrix34Scale(&actor->t.t.mat, gFlame_frame_size[col->frame_count[i]][0] * col->scale_x[i], gFlame_frame_size[col->frame_count[i]][1] * col->scale_y[i], 1.f);
            actor->t.t.translate.t.v[0] = col->offset_x[i];
            actor->t.t.translate.t.v[2] = col->offset_z[i];
        }
        actor = actor->next;
    }
}

// FUNCTION: CARMA2_HW 0x004fc0e0
// FUNCTION: CARMA2_SW 0x004f7640
// FUNCTION: CARMA2_CHEAT 0x00501d80
void C2_HOOK_FASTCALL DoSmokeColumn(int pColumn, tU32 pTime, br_vector3* pRet_car_pos) {
    br_actor* actor;
    br_actor* bonny;

    if (gSmoke_column[pColumn].core.field_0x0 == 1) {
        if (gSmoke_column[pColumn].core.car->car_master_actor->t.t.mat.m[1][1] > 0.1f) {
            gSmoke_column[pColumn].upright = 1;
        }
        if (gSmoke_column[pColumn].core.car->car_master_actor->t.t.mat.m[1][1] < -0.1f) {
            gSmoke_column[pColumn].upright = 0;
        }
        actor = gSmoke_column[pColumn].core.car->car_actor;
        bonny = gSmoke_column[pColumn].core.car->car_actor;
        BrVector3Add(pRet_car_pos, &actor->model->prepared->groups[0].vertices[gSmoke_column[pColumn].vertex_index].p, &actor->t.t.translate.t);
    } else {
        actor = gSmoke_column[pColumn].core.car_actor;
        gSmoke_column[pColumn].upright = 1;
        BrVector3Copy(pRet_car_pos, &actor->model->prepared->groups[0].vertices[gSmoke_column[pColumn].vertex_index].p);
    }
    if (gSmoke_column[pColumn].core.field_0x0 == 1 && gProgram_state.cockpit_on && gSmoke_column[pColumn].core.car != NULL
        && gSmoke_column[pColumn].core.car->driver == eDriver_local_human) {
        if (gSmoke_column[pColumn].core.car->driver_z_offset + .2 > pRet_car_pos->v[2]) {
            BrMatrix34ApplyP(pRet_car_pos, &actor->model->prepared->groups[0].vertices[gSmoke_column[pColumn].vertex_index].p, &bonny->t.t.mat);
        } else {
            pRet_car_pos->v[1] = (float)(pRet_car_pos->v[1] - .07);
        }
    }
    if (!gSmoke_column[pColumn].upright) {
        pRet_car_pos->v[1] = gSmoke_column[pColumn].core.car->collision_info->shape->common.bb.min.v[1] * (1.0f / WORLD_SCALE);
    }
    BrMatrix34ApplyP(&gSmoke_column[pColumn].pos, pRet_car_pos, &gSmoke_column[pColumn].core.car_actor->t.t.mat);
    gSmoke_column[pColumn].pos.v[1] -= 0.03f;
}

inline void C2_HOOK_FASTCALL ReplaySmokeColumn(tU32 pTime) {
    int i;
    br_vector3 dummy;

    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        if ((gColumn_flags & (1 << i)) != 0) {
            DoSmokeColumn(i, pTime, &dummy);
            if (gSmoke_column[i].colour == 0) {
                FlameAnimate(i, &gSmoke_column[i].pos, pTime);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004fba40
// FUNCTION: CARMA2_SW 0x004f6fa0
// FUNCTION: CARMA2_CHEAT 0x005016e0
void C2_HOOK_FASTCALL MungeSmokeColumn(tU32 pTime) {
    int i;
    tCar_spec* c;
    tPhysics_object* object;
    br_vector3 car_pos;
    br_vector3 pos;
    br_vector3 v;
    br_scalar decay_factor;

    if (gColumn_flags == 0) {
        return;
    }
    if (gAction_replay_mode) {
        ReplaySmokeColumn(pTime);
        return;
    }
    gPHIL_mechanics_time_sync = 1;
    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        if ((gColumn_flags & (1 << i)) == 0) {
            continue;
        }
        if (gSmoke_column[i].lifetime < pTime) {
            if (gSmoke_column[i].core.field_0x0 != 0) {
                ARStartPipingSession(ePipe_chunk_smoke_column);
                AddSmokeColumnToPipingSession(i, &gSmoke_column[i].core, gSmoke_column[i].vertex_index, gSmoke_column[i].colour);
                AREndPipingSession();
            }
            gColumn_flags &= ~(1 << i);
            if (gSmoke_column[i].colour == 0) {
                BrActorRemove(gSmoke_column[i].flame_actor);
            }
            continue;
        }
        gSmoke_column[i].lifetime -= pTime;
        c = gSmoke_column[i].core.car;
        object = gSmoke_column[i].core.collision_info;
        DoSmokeColumn(i, pTime, &car_pos);
        if (gSmoke_column[i].core.field_0x0 == 1 && c->car_crush_spec->field_0x4b8 != 0 && IsOnNonCarHalf(c, &car_pos)) {
            gSmoke_column[i].lifetime = 0;
        }
        if (gSmoke_column[i].colour == 0) {
            FlameAnimate(i, &gSmoke_column[i].pos, pTime);
            if (gSmoke_column[i].core.field_0x0 == 1) {
                if (gSmoke_column[i].smudge_timer < pTime) {
                    gSmoke_column[i].smudge_timer += 2000;
                    if (c != NULL) {
                        SmudgeCar(c, gSmoke_column[i].vertex_index);
                        if (c->knackered) {
                            SmudgeCar(c, c->fire_vertex[IRandomBetween(0, REC2_ASIZE(c->fire_vertex) - 1)]);
                        }
                    }
                } else {
                    gSmoke_column[i].smudge_timer -= pTime;
                }
            }
        }
        gSmoke_column[i].time += pTime;
        if (gSmoke_column[i].time > 200) {
            gSmoke_column[i].time -= pTime;
            gSmoke_column[i].count++;
            pos.v[0] = SRandomBetween(-0.03f, 0.03f) + gSmoke_column[i].pos.v[0];
            pos.v[1] = (gSmoke_column[i].colour == 0) * 0.05f + gSmoke_column[i].pos.v[1];
            pos.v[2] = SRandomBetween(-0.03f, 0.03f) + gSmoke_column[i].pos.v[2];
            if ((gSmoke_column[i].whiter & 0x2) != 0 && IRandomBetween(0, 3) == 0) {
                gSmoke_column[i].whiter &= 0x1;
            } else if (gSmoke_column[i].whiter < 1) {
                gSmoke_column[i].whiter = -1;
            } else {
                gSmoke_column[i].whiter = 2;
            }
            decay_factor = ((gSmoke_column[i].whiter > 0) + 1.0f) / 2.0f;
            if (gSmoke_column[i].lifetime < 4000) {
                decay_factor = gSmoke_column[i].lifetime * decay_factor / 4000.0f;
            }
            if (gSmoke_column[i].core.collision_info != NULL) {
                BrVector3Cross(&v, &object->omega, &car_pos);
                BrMatrix34ApplyV(&car_pos, &v, &object->actor->t.t.mat);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244 4305) // conversion and truncation from 'double' to 'br_scalar'
#endif
                BrVector3Scale(&v, &object->v, WORLD_SCALE_D);
                BrVector3Accumulate(&v, &car_pos);
                v.v[1] += 20.0 / WORLD_SCALE_D;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
            } else {
                BrVector3SetFloat(&v, 0.0f, 20.0f / WORLD_SCALE, 0.0f);
            }
            CreatePuffOfSmoke(&pos, &v, decay_factor, decay_factor, gSmoke_column[i].colour + 16);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004fc2e0
// FUNCTION: CARMA2_SW 0x004f7840
// FUNCTION: CARMA2_CHEAT 0x00501f80
void C2_HOOK_FASTCALL DisposeFlame(void) {
    int i;
    int j;
    br_actor* actor;

    C2_HOOK_BUG_ON(REC2_ASIZE(gFlame_map) != 20);

    for (i = 0; i < (int)REC2_ASIZE(gFlame_map); i++) {
        BrMapRemove(gFlame_map[i]);
        BrPixelmapFree(gFlame_map[i]);
    }
    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        if ((gColumn_flags & (1 << i)) != 0 && gSmoke_column[i].colour == 0) {
            BrActorRemove(gSmoke_column[i].flame_actor);
        }
        actor = gSmoke_column[i].flame_actor->children;
        for (j = 0; j < (int)REC2_ASIZE(gSmoke_column[0].frame_count); j++) {
            BrMaterialRemove(actor->material);
            BrMaterialFree(actor->material);
            actor = actor->next;
        }
        BrActorFree(gSmoke_column[i].flame_actor);
    }
    BrModelRemove(gLollipop_model);
    BrModelFree(gLollipop_model);
}

// FUNCTION: CARMA2_HW 0x004fc3a0
// FUNCTION: CARMA2_SW 0x004f7900
// FUNCTION: CARMA2_CHEAT 0x00502040
void C2_HOOK_FASTCALL InitFlame(void) {
    int i;
    int j;
    int num;
    char the_path[256];
    br_actor* actor;
    br_material* material;

    gColumn_flags = 0;
    gLollipop_model = BrModelAllocate("Lollipop", 4, 2);
    strcpy(the_path, "FLAMES.PIX");
    strcpy(gCurrent_load_directory, "COMMON");
    num = DRLoadMultiplePix(the_path, gFlame_map, REC2_ASIZE(gFlame_map));
    if (num != (int)REC2_ASIZE(gFlame_map)) {
        FatalError(kFatalError_CantLoadPixelmapFile_S, the_path);
    }
    BrMapAddMany(gFlame_map, num);
    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        gSmoke_column[i].flame_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
        for (j = 0; j < (int)REC2_ASIZE(gSmoke_column[0].frame_count); j++) {
            actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
            material = BrMaterialAllocate(NULL);
            BrActorAdd(gSmoke_column[i].flame_actor, actor);
            actor->model = gLollipop_model;
            actor->material = material;
            material->flags &= ~BR_MATF_LIGHT;
            material->flags |= BR_MATF_ALWAYS_VISIBLE;
            material->colour_map = gFlame_map[0];
            GlorifyMaterial(&material, 1, kRendererShadingType_AmbientOnly);
            BrMaterialAdd(material);
            gSmoke_column[i].frame_count[j] = 100;
        }
    }
    gLollipop_model->nvertices = 4;
    BrVector3SetFloat(&gLollipop_model->vertices[0].p, -0.5f, 0.0f, 0.0f);
    BrVector3SetFloat(&gLollipop_model->vertices[1].p, 0.5f, 0.0f, 0.0f);
    BrVector3SetFloat(&gLollipop_model->vertices[2].p, 0.5f, 1.0f, 0.0f);
    BrVector3SetFloat(&gLollipop_model->vertices[3].p, -0.5f, 1.0f, 0.0f);
    BrVector2Set(&gLollipop_model->vertices[0].map, 0.0f, 1.0f);
    BrVector2Set(&gLollipop_model->vertices[1].map, 1.0f, 1.0f);
    BrVector2Set(&gLollipop_model->vertices[2].map, 1.0f, 0.0f);
    BrVector2Set(&gLollipop_model->vertices[3].map, 0.0f, 0.0f);
    gLollipop_model->nfaces = 2;
    gLollipop_model->faces[0].vertices[0] = 0;
    gLollipop_model->faces[0].vertices[1] = 1;
    gLollipop_model->faces[0].vertices[2] = 2;
    gLollipop_model->faces[1].vertices[0] = 0;
    gLollipop_model->faces[1].vertices[1] = 2;
    gLollipop_model->faces[1].vertices[2] = 3;
    gLollipop_model->faces[0].smoothing = 1;
    gLollipop_model->faces[1].smoothing = 1;
    BrModelAdd(gLollipop_model);
}

// FUNCTION: CARMA2_HW 0x004fdde0
// FUNCTION: CARMA2_SW 0x004f9380
// FUNCTION: CARMA2_CHEAT 0x00503a80
void C2_HOOK_FASTCALL InitSplash(FILE* pF) {
    int i;
    int num_files;
    int num;
    br_scalar direction;
    br_actor* actor;
    br_material* material;
    char the_path[256];
    char s[256];
    br_pixelmap* splash_maps[20];

    C2_HOOK_BUG_ON(REC2_ASIZE(gSplash) != 32);
    C2_HOOK_BUG_ON(sizeof(tSplash) != 0x1c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSplash, scale_x, 0x18);
    C2_HOOK_BUG_ON(REC2_ASIZE(gFlame_map) != 20);

    gSplash_flags = 0;
    gSplash_model = BrModelAllocate("Splash", 4, 2);
    strcpy(gCurrent_load_directory, "COMMON");
    if (pF != NULL) {
        num_files = GetAnInt(pF);
        gNum_splash_types = 0;
        for (i = 0; i < num_files; i++) {
            GetAString(pF, s);
#ifndef REC2_FIX_BUGS
            /* Reads the_path before it is set (the strcpy below replaces the result): with no NUL in it, this
             * overruns the stack */
            PathCat(the_path, the_path, s);
#endif
            strcpy(the_path, s);
            num = DRLoadMultiplePix(the_path, &splash_maps[gNum_splash_types], REC2_ASIZE(splash_maps) - gNum_splash_types);
            if (num == 0) {
                FatalError(kFatalError_CantLoadPixelmapFile_S, the_path);
            }
            gNum_splash_types += num;
        }
    } else {
        strcpy(the_path, "SPLSHBLU.PIX");
        gNum_splash_types = DRLoadMultiplePix(the_path, splash_maps, REC2_ASIZE(splash_maps));
    }
    BrMapAddMany(splash_maps, gNum_splash_types);
    for (i = 0; i < gNum_splash_types; i++) {
        gSplash_material[i] = BrMaterialAllocate(NULL);
        gSplash_material[i]->flags &= ~BR_MATF_LIGHT;
        gSplash_material[i]->flags |= BR_MATF_ALWAYS_VISIBLE;
        gSplash_material[i]->colour_map = splash_maps[i];
        BrMaterialAdd(gSplash_material[i]);
    }
    gSplash_model->nvertices = 4;
    BrVector3SetFloat(&gSplash_model->vertices[0].p, -.5f, 0.f, 0.f);
    BrVector3SetFloat(&gSplash_model->vertices[1].p, .5f, 0.f, 0.f);
    BrVector3SetFloat(&gSplash_model->vertices[2].p, .5f, 1.f, 0.f);
    BrVector3SetFloat(&gSplash_model->vertices[3].p, -.5f, 1.f, 0.f);
    BrVector2Set(&gSplash_model->vertices[0].map, 0.f, 1.f);
    BrVector2Set(&gSplash_model->vertices[1].map, 1.f, 1.f);
    BrVector2Set(&gSplash_model->vertices[2].map, 1.f, 0.f);
    BrVector2Set(&gSplash_model->vertices[3].map, 0.f, 0.f);
    gSplash_model->nfaces = 2;
    gSplash_model->faces[0].vertices[0] = 0;
    gSplash_model->faces[0].vertices[1] = 1;
    gSplash_model->faces[0].vertices[2] = 2;
    gSplash_model->faces[1].vertices[0] = 0;
    gSplash_model->faces[1].vertices[1] = 2;
    gSplash_model->faces[1].vertices[2] = 3;
    gSplash_model->faces[0].smoothing = 1;
    gSplash_model->faces[1].smoothing = 1;
    BrModelAdd(gSplash_model);
    for (i = 0; i < (int)REC2_ASIZE(gSplash); i++) {
        gSplash[i].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        actor = gSplash[i].actor;
        actor->model = gSplash_model;
        if (gNum_splash_types != 0) {
            material = gSplash_material[IRandomBetween(0, gNum_splash_types - 1)];
        } else {
            material = NULL;
        }
        actor->material = material;
        direction = (br_scalar)(2 * IRandomBetween(0, 1) - 1);
        gSplash[i].scale_x = direction * SRandomBetween(0.9f, 1.1f);
    }
}

inline void C2_HOOK_FASTCALL DisposeSplash(void) {
    int i;

    for (i = 0; i < gNum_splash_types; i++) {
        BrMapRemove(gSplash_material[i]->colour_map);
        BrPixelmapFree(gSplash_material[i]->colour_map);
        BrMaterialRemove(gSplash_material[i]);
        BrMaterialFree(gSplash_material[i]);
    }
    for (i = 0; i < (int)REC2_ASIZE(gSplash); i++) {
        if ((gSplash_flags & (1 << i)) != 0 && gSplash[i].actor->parent != NULL) {
            BrActorRemove(gSplash[i].actor);
        }
        BrActorFree(gSplash[i].actor);
    }
    BrModelRemove(gSplash_model);
    BrModelFree(gSplash_model);
}

// DrawTheGlow (moved above RenderSmoke for inlining purposes)

// FUNCTION: CARMA2_HW 0x004fc740
// FUNCTION: CARMA2_SW 0x004f7ca0
// FUNCTION: CARMA2_CHEAT 0x005023e0
void C2_HOOK_FASTCALL PipeInstantUnSmudge(tCar_spec* pCar) {
    br_model* model;
    br_model* b_model;
    br_actor* actor;
    br_actor* bonny;
    int j;
    int n;
    int v;
    int group;
    tSmudged_vertex data[1000];

    if (gAction_replay_mode) {
        return;
    }
    actor = pCar->car_actor;
    model = actor->model;
    bonny = pCar->car_actor;
    n = 0;
    if ((model->flags & BR_MODF_KEEP_ORIGINAL) != 0 || (model->flags & BR_MODF_UPDATEABLE) != 0) {
        ARStartPipingSession(ePipe_chunk_smudge);
        j = 0;
        for (group = 0; group < model->prepared->ngroups; group++) {
            for (v = 0; v < model->prepared->groups[group].nvertices; v++) {
                if ((model->prepared->groups[group].vertex_colours[v] >> 24) != 0) {
                    data[n].vertex_index = j;
                    data[n].light_index = -(int)(model->prepared->groups[group].vertex_colours[v] >> 24);
                    n += 1;
                    model->prepared->groups[group].vertex_colours[v] = 0;
                    if ((model->flags & BR_MODF_UPDATEABLE) != 0) {
                        model->vertices[model->prepared->groups[group].vertex_user[v]].index = 0;
                    }
                    if (n >= (int)REC2_ASIZE(data)) {
                        group = model->prepared->ngroups;
                        break;
                    }
                }
                j += 1;
            }
        }
        if (n != 0) {
            AddSmudgeToPipingSession(pCar->car_ID, 0, n, data);
        }
        if (bonny != actor) {
            b_model = bonny->model;
            n = 0;
            j = 0;
            for (group = 0; group < b_model->prepared->ngroups; group++) {
                for (v = 0; v < b_model->prepared->groups[group].nvertices; v++) {
                    if ((b_model->prepared->groups[group].vertex_colours[v] >> 24) != 0) {
                        data[n].vertex_index = j;
                        data[n].light_index = -b_model->prepared->groups[group].nvertices;
                        n += 1;
                        b_model->prepared->groups[group].vertex_colours[v] = 0;
                        if ((b_model->flags & BR_MODF_UPDATEABLE) != 0) {
                            b_model->vertices[b_model->prepared->groups[group].vertex_user[v]].index = 0;
                        }
                        if (n >= (int)REC2_ASIZE(data)) {
                            group = b_model->prepared->groups[group].nvertices;
                            break;
                        }
                    }
                    j += 1;
                }
            }
            if (n != 0) {
                AddSmudgeToPipingSession(pCar->car_ID, 0, n, data);
            }
        }
        AREndPipingSession();
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004fc9c0
// FUNCTION: CARMA2_SW 0x004f7f20
// FUNCTION: CARMA2_CHEAT 0x00502660
void C2_HOOK_FASTCALL SmudgeCar(tCar_spec* pCar, int pFire_point) {
    (void)pCar;
    (void)pFire_point;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

void C2_HOOK_FASTCALL ResetSmokeColumns(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        if (gColumn_flags & (1 << i)) {
            BrActorRemove(gSmoke_column[i].flame_actor);
        }
    }
    gColumn_flags = 0;
}

// FUNCTION: CARMA2_HW 0x004fc9d0
// FUNCTION: CARMA2_SW 0x004f7f30
// FUNCTION: CARMA2_CHEAT 0x00502670
void C2_HOOK_FASTCALL SetSmokeOn(int pSmoke_on) {

    gSmoke_on = pSmoke_on;
}

// FUNCTION: CARMA2_HW 0x004fc9e0
// FUNCTION: CARMA2_SW 0x004f7f40
// FUNCTION: CARMA2_CHEAT 0x00502680
void C2_HOOK_FASTCALL ReallySetSmokeOn(int pSmoke_on) {

    C2_HOOK_BUG_ON(REC2_ASIZE(gSmoke_column) != 10);
    C2_HOOK_BUG_ON(sizeof(tSmoke_column) != 0x7c);
    C2_HOOK_BUG_ON(REC2_ASIZE(gSparks) != 32);

    (void)pSmoke_on;
    ResetSmoke();
    ResetSmokeColumns();
}

// FUNCTION: CARMA2_HW 0x004fca30
// FUNCTION: CARMA2_SW 0x004f7f90
// FUNCTION: CARMA2_CHEAT 0x005026d0
int C2_HOOK_FASTCALL GetSmokeOn(void) {

    return gSmoke_on;
}

// FUNCTION: CARMA2_HW 0x004fca40
// FUNCTION: CARMA2_SW 0x004f7fa0
// FUNCTION: CARMA2_CHEAT 0x005026e0
void C2_HOOK_FASTCALL StopCarSmoking(tCar_spec* pCar) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        if (gSmoke_column[i].core.car == pCar && gSmoke_column[i].lifetime > 2000) {
            gSmoke_column[i].lifetime = 2000;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004fca70
// FUNCTION: CARMA2_SW 0x004f7fd0
// FUNCTION: CARMA2_CHEAT 0x00502710
void C2_HOOK_FASTCALL StopCarSmokingInstantly(tCar_spec* pCar_spec) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        if (gSmoke_column[i].core.car == pCar_spec) {
            gSmoke_column[i].lifetime = 0;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004fca90
// FUNCTION: CARMA2_SW 0x004f7ff0
// FUNCTION: CARMA2_CHEAT 0x00502730
void C2_HOOK_FASTCALL StopObjectSmokingInstantly(tPhysics_object* pObject) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        if (gSmoke_column[i].core.collision_info == pObject) {
            gSmoke_column[i].lifetime = 0;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004fcab0
// FUNCTION: CARMA2_SW 0x004f8010
// FUNCTION: CARMA2_CHEAT 0x00502750
void C2_HOOK_FASTCALL ConditionalSmokeColumn(tCar_spec* pCar, int pFire_point, int pColour) {
    int i;

    if (pColour == 0 && (pCar == NULL || pCar->driver < eDriver_net_human)) {
        pColour = 1;
    }
    if (IsCarSmoking(pCar) > 0) {
        for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
            if (gSmoke_column[i].core.car == pCar) {
                if ((gColumn_flags & (1 << i)) && gSmoke_column[i].colour <= pColour && gSmoke_column[i].lifetime != 0) {
                    return;
                }
                gSmoke_column[i].lifetime = 2000;
            }
        }
    }
    CreateSmokeColumn(pCar, pColour, pCar->fire_vertex[pFire_point], 10000000);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004fd530
// FUNCTION: CARMA2_SW 0x004f8a90
// FUNCTION: CARMA2_CHEAT 0x005031d0
void C2_HOOK_FASTCALL SingleSplash(tPhysics_object* pObject, const br_matrix34* pMatrix, const br_vector3* pVelocity, const br_vector3* pNormal_velocity, const br_vector3* pOmega, const br_vector3* pPoint, const br_vector3* pNormal, tU32 pTime) {
    br_vector3 tv;
    br_vector3 vel;
    br_scalar speed;
    br_scalar size;
    br_scalar ts;
    tCar_spec* car;

    BrMatrix34ApplyP(&gSplash[gNext_splash].actor->t.t.translate.t, pPoint, pMatrix);
    tv.v[0] = pOmega->v[1] * pPoint->v[2] - pOmega->v[2] * pPoint->v[1];
    tv.v[1] = pOmega->v[2] * pPoint->v[0] - pOmega->v[0] * pPoint->v[2];
    tv.v[2] = pOmega->v[0] * pPoint->v[1] - pOmega->v[1] * pPoint->v[0];
    BrMatrix34ApplyV(&vel, &tv, pMatrix);
    tv.v[0] = (br_scalar)(pVelocity->v[0] *  WORLD_SCALE);
    tv.v[1] = (br_scalar)(pVelocity->v[1] *  WORLD_SCALE);
    tv.v[2] = (br_scalar)(pVelocity->v[2] *  WORLD_SCALE);
    BrVector3Accumulate(&vel, &tv);
    speed = BrVector3Length(&vel);
    size = (br_scalar)((fabs(BrVector3Dot(pNormal, &vel)) * 5.0f + speed) / 150.0f);
    size += 99.0f / 300.0f / WORLD_SCALE;
    if (size > 0.5f) {
        size = 0.5f;
    }
    if (0.0f > BrVector3Dot(pNormal_velocity, pPoint)) {
        size = size / 2.0f;
    }
    gSplash[gNext_splash].size = SRandomBetween(size / 2.0f, size);
    if (!(gSplash_flags & (1 << gNext_splash))) {
        BrActorAdd(gNon_track_actor, gSplash[gNext_splash].actor);
    }
    gSplash_flags |= 1 << gNext_splash;
    gSplash[gNext_splash].just_done = 1;
    if (pObject != NULL && !gAction_replay_mode) {
        car = pObject->owner;
        if (car == NULL || pObject->flags_0x238 != 1) {
            car = NULL;
        }
        if (car != NULL) {
            if (pTime * 0.003f > SRandomBetween(0.0f, 1.0f)) {
                BrVector3InvScale(&vel, &vel, WORLD_SCALE);
                BrVector3Scale(&tv, &vel, -0.1f);
                ts = (br_scalar)sqrt(speed / 70.0f) * 15.0f;
                if (ts > 15.0f) {
                    ts = 15.0f;
                }
                tv.v[1] = (br_scalar)(tv.v[1] + SRandomBetween(5.0f, ts) / WORLD_SCALE_D);
                BrMatrix34TApplyV(&vel, &tv, &pObject->actor->t.t.mat);
                BrVector3Cross(&tv, &vel, &pObject->water_normal);
                if (BrVector3Dot(pPoint, &tv) > 0.0f) {
                    BrVector3Accumulate(&vel, &tv);
                } else {
                    BrVector3Sub(&vel, &vel, &tv);
                }
                CreateSingleSpark(car, pPoint, &vel);
            }
        }
    }
    gNext_splash += 1;
    if (gNext_splash >= (int)REC2_ASIZE(gSplash)) {
        gNext_splash = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004fcbb0
// FUNCTION: CARMA2_SW 0x004f8110
// FUNCTION: CARMA2_CHEAT 0x00502850
void C2_HOOK_FASTCALL GeneralCreateSplash(tPhysics_object* pObject, const br_vector3* pVelocity, const br_vector3* pOmega, const br_vector3* pNormal, br_scalar pWater_distance, const br_bounds3* pBounds, const br_matrix34* pMatrix, tU32 pTime) {
    br_vector3 normal;
    br_vector3 velocity;
    br_vector3 tv;
    br_vector3 point;
    br_vector3 lowest_point;
    br_vector3 second_point;
    br_vector3 dir;
    br_bounds3 bounds;
    br_scalar lowest;
    br_scalar second;
    br_scalar d;
    br_scalar d_lo;
    br_scalar d_hi;
    br_scalar t;
    br_scalar x;
    br_scalar y;
    br_scalar z;
    br_scalar d1;
    br_scalar d2;
    tCar_spec* car;
    tPhysics_shape* shape;
    int i;
    int j;
    int k;
    int c;
    int bits;
    int random;

    lowest = 0.0f;
    second = 0.0f;
    if (BrVector3LengthSquared(pVelocity) * (WORLD_SCALE_D * WORLD_SCALE_D) < 1.0) {
        return;
    }
    BrMatrix34TApplyV(&normal, pNormal, pMatrix);
    BrMatrix34ApplyP(&tv, &pBounds->min, pMatrix);
    d_lo = d_hi = BrVector3Dot(&tv, pNormal) - pWater_distance;
    for (i = 0; i < 3; i++) {
        if (normal.v[i] > 0.0f) {
            d_hi += (pBounds->max.v[i] - pBounds->min.v[i]) * normal.v[i];
        } else {
            d_lo += (pBounds->max.v[i] - pBounds->min.v[i]) * normal.v[i];
        }
    }
    if (d_lo * d_hi > 0.0f) {
        return;
    }
    bounds.min.v[0] = pBounds->min.v[0];
    bounds.min.v[2] = pBounds->min.v[2];
    bounds.max.v[0] = pBounds->max.v[0];
    bounds.max.v[1] = pBounds->max.v[1];
    bounds.max.v[2] = pBounds->max.v[2];
    bounds.min.v[1] = 0.01f;
    t = BrVector3Dot(pVelocity, pNormal);
    BrVector3Scale(&tv, &normal, t);
    BrMatrix34TApplyV(&velocity, pVelocity, pMatrix);
    d = pWater_distance - BrVector3Dot((br_vector3*)pMatrix->m[3], pNormal);
    random = IRandomBetween(0, 3);
    for (i = 0, j = 2; i < 3; j = i, i++) {
        k = 3 - i - j;
        for (c = 0; c < 4; c++) {
            bits = c ^ random;
            point.v[k] = (bits & 0x1) ? bounds.min.v[k] : bounds.max.v[k];
            point.v[j] = (bits & 0x2) ? bounds.min.v[j] : bounds.max.v[j];
            t = (d - normal.v[k] * point.v[k] - normal.v[j] * point.v[j]) / normal.v[i];
            if (t >= bounds.min.v[i] && t <= bounds.max.v[i]) {
                point.v[i] = t;
                t = BrVector3Dot(&point, &velocity);
                if (t < lowest) {
                    if (second < 0.0f) {
                        SingleSplash(pObject, pMatrix, pVelocity, &velocity, pOmega, &second_point, &normal, pTime);
                    }
                    second = lowest;
                    lowest = t;
                    BrVector3Copy(&second_point, &lowest_point);
                    BrVector3Copy(&lowest_point, &point);
                } else if (t < second) {
                    if (second < 0.0f) {
                        SingleSplash(pObject, pMatrix, pVelocity, &velocity, pOmega, &second_point, &normal, pTime);
                    }
                    second = t;
                    BrVector3Copy(&second_point, &point);
                } else {
                    SingleSplash(pObject, pMatrix, pVelocity, &velocity, pOmega, &point, &normal, pTime);
                }
            }
        }
    }
    if (second < 0.0f) {
        BrVector3Sub(&tv, &second_point, &lowest_point);
        t = SRandomBetween(0.4f, 0.6f);
        point.v[0] = tv.v[0] * t + lowest_point.v[0];
        point.v[1] = tv.v[1] * t + lowest_point.v[1];
        point.v[2] = tv.v[2] * t + lowest_point.v[2];
        t = SRandomBetween(0.2f, 0.3f);
        lowest_point.v[0] += tv.v[0] * t;
        lowest_point.v[1] += tv.v[1] * t;
        lowest_point.v[2] += tv.v[2] * t;
        t = SRandomBetween(0.2f, 0.3f);
        t = -t;
        second_point.v[0] += tv.v[0] * t;
        second_point.v[1] += tv.v[1] * t;
        second_point.v[2] += tv.v[2] * t;
        BrVector3Scale(&tv, &normal, -BrVector3Dot(&normal, &velocity));
        BrVector3Add(&dir, &velocity, &tv);
        BrVector3Normalise(&tv, &dir);
        BrVector3Scale(&tv, &tv, -0.2f / WORLD_SCALE);
        BrVector3Accumulate(&point, &tv);
        BrVector3Scale(&tv, &tv, 0.5f);
        BrVector3Accumulate(&lowest_point, &tv);
        BrVector3Accumulate(&second_point, &tv);
        SingleSplash(pObject, pMatrix, pVelocity, &velocity, pOmega, &point, &normal, pTime);
        SingleSplash(pObject, pMatrix, pVelocity, &velocity, pOmega, &lowest_point, &normal, pTime);
        SingleSplash(pObject, pMatrix, pVelocity, &velocity, pOmega, &second_point, &normal, pTime);
    } else if (lowest < 0.0f) {
        SingleSplash(pObject, pMatrix, pVelocity, &velocity, pOmega, &lowest_point, &normal, pTime);
    }
    d *= WORLD_SCALE;
    if (pObject == NULL) {
        return;
    }
    if (pObject->owner != NULL && pObject->flags_0x238 == 1) {
        car = pObject->owner;
    } else {
        car = NULL;
    }
    if (car == NULL || car->driver <= eDriver_5) {
        return;
    }
    for (i = 0; i < 4; i++) {
        shape = pObject->shape;
        if (i & 0x1) {
            x = (br_scalar)(shape->common.bb.max.v[0] * WORLD_SCALE_D);
        } else {
            x = (br_scalar)(shape->common.bb.min.v[0] * WORLD_SCALE_D);
        }
        y = (br_scalar)(shape->common.bb.max.v[1] * WORLD_SCALE_D);
        z = car->wpos[i].v[2];
        d1 = d - (x * normal.v[0] + y * normal.v[1] + z * normal.v[2]);
        d2 = d1 + (shape->common.bb.max.v[1] - 0.01f) * normal.v[1] * WORLD_SCALE;
        if ((d1 > 0.0f) != (d2 > 0.0f)) {
            tv.v[0] = x / WORLD_SCALE;
            tv.v[1] = (br_scalar)((y - (y - 0.01) * (d1 / (d1 - d2))) / WORLD_SCALE);
            tv.v[2] = z / WORLD_SCALE;
            SingleSplash(pObject, pMatrix, pVelocity, &velocity, pOmega, &tv, &normal, pTime);
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004fda40
// FUNCTION: CARMA2_SW 0x004f8fa0
// FUNCTION: CARMA2_CHEAT 0x005036e0
void C2_HOOK_FASTCALL CreateSplash(tPhysics_object* pObject, tU32 pTime) {
    GeneralCreateSplash(pObject, &pObject->v, &pObject->omega, &pObject->water_normal,
        pObject->water_d, &pObject->bb1, &pObject->actor->t.t.mat, pTime);
}

// FUNCTION: CARMA2_HW 0x004fda70
// FUNCTION: CARMA2_SW 0x004f8fd0
// FUNCTION: CARMA2_CHEAT 0x00503710
void C2_HOOK_FASTCALL GetVelocitiesFromMatrices(br_vector3* pVel, br_vector3* pRot, br_matrix34* pMat_now, br_matrix34* pMat_prev, tU32 pTime) {
    br_quat quat_now;
    br_quat quat_prev;
    br_quat quat_speed;
    br_scalar ts;

    ts = (br_scalar)(pTime / 1000.0);
    BrVector3Sub(pVel, (br_vector3*)pMat_prev->m[3], (br_vector3*)pMat_now->m[3]);
    pVel->v[0] /= ts;
    pVel->v[1] /= ts;
    pVel->v[2] /= ts;

    BrMatrix34ToQuat(&quat_now, pMat_now);
    BrMatrix34ToQuat(&quat_prev, pMat_now);
    BrQuatInvert(&quat_now, &quat_now);
    BrQuatMul(&quat_speed, &quat_now, &quat_prev);
    pRot->v[0] = 2 * quat_speed.x / ts;
    pRot->v[1] = 2 * quat_speed.y / ts;
    pRot->v[2] = 2 * quat_speed.z / ts;
}

inline void C2_HOOK_FASTCALL MungeSplash(tU32 pTime) {
    int i;
    int j;
    tVehicle_type type;
    tCar_spec* car;
    tReplay_splash* replay_splash;
    tPipe_chunk* chunk;
    tPhysics_object* object;
    tSplash* splash;
    br_actor* actor;
    br_vector3 vel;
    br_vector3 rot;
    br_scalar dt;
    br_scalar ts;
    const char* ident;

    if (gNum_splash_types == 0) {
        return;
    }
    if (gAction_replay_mode && ARGetReplayRate() != 0.0f) {
        for (type = eVehicle_net_player; type <= eVehicle_rozzer; type++) {
            for (j = 0; j < (type == eVehicle_self ? 1 : GetCarCount(type)); j++) {
                if (type == eVehicle_self) {
                    car = &gProgram_state.current_car;
                } else {
                    car = GetCarSpec(type, j);
                }
                if (car->collision_info->water_d != 10000.0f && !(car != NULL && car->driver == eDriver_local_human)) {
                    CreateSplash(car->collision_info, pTime);
                }
            }
        }
        if (gProgram_state.current_car.collision_info->water_d != 10000.0f) {
            CreateSplash(gProgram_state.current_car.collision_info, pTime);
        }
        for (i = 0; i < (int)REC2_ASIZE(gReplay_splashes); i++) {
            replay_splash = &gReplay_splashes[i];
            if (!(gReplay_splash_flags & (1 << i))) {
                continue;
            }
            switch (replay_splash->type) {
            case 1:
                ident = replay_splash->object.actor->identifier;
                chunk = FindNextChunk(ePipe_chunk_non_car, (ident[4] - '0') * 1000 + (ident[5] - '0') * 100 + (ident[6] - '0') * 10 + (ident[7] - '0'));
                if (chunk != NULL) {
                    GetVelocitiesFromMatrices(&vel, &rot, &replay_splash->object.actor->t.t.mat, &chunk->data.non_car.matrix, pTime);
                    GeneralCreateSplash(NULL, &vel, &rot, &replay_splash->normal, replay_splash->water_density, &replay_splash->bb, &replay_splash->object.actor->t.t.mat, pTime);
                }
                break;
            case 2:
                actor = GetCharacterActorPtr(replay_splash->object.ped->character);
                chunk = FindNextChunk(ePipe_chunk_ped_physics, (replay_splash->object.ped - gPedestrian_array) | (replay_splash->object.ped->field_0x06 << 16));
                if (chunk != NULL) {
                    GetVelocitiesFromMatrices(&vel, &rot, &actor->t.t.mat, &chunk->data.ped_physics.matrix, pTime);
                    GeneralCreateSplash(NULL, &vel, &rot, &replay_splash->normal, replay_splash->water_density, &replay_splash->bb, &actor->t.t.mat, pTime);
                }
                break;
            case 255:
                actor = replay_splash->object.phil_object->actor;
                chunk = FindNextChunk(ePipe_chunk_phil_object, (uintptr_t)replay_splash->object.phil_object);
                if (chunk != NULL) {
                    GetVelocitiesFromMatrices(&vel, &rot, &actor->t.t.mat, &chunk->data.phil_object.matrix, pTime);
                    GeneralCreateSplash(NULL, &vel, &rot, &replay_splash->normal, replay_splash->water_density, &replay_splash->bb, &actor->t.t.mat, pTime);
                }
                break;
            }
        }
    } else if (!gAction_replay_mode) {
        for (object = PHILGetFirstObject(); object != NULL; object = PHILGetNextObject(object)) {
            if (object->water_d != 10000.0f && object->last_special_volume != NULL && object->last_special_volume->gravity_multiplier < 1.0f) {
                if (object != NULL && object->owner != NULL && object->flags_0x238 == 1 && object->owner != NULL && ((tCar_spec*)object->owner)->driver == eDriver_local_human) {
                    CreateSplash(object, 100);
                } else {
                    CreateSplash(object, pTime);
                }
            }
        }
    }
    if (gSplash_flags != 0) {
        for (i = 0; i < (int)REC2_ASIZE(gSplash); i++) {
            splash = &gSplash[i];
            if (!(gSplash_flags & (1 << i))) {
                continue;
            }
            if (splash->just_done || (gAction_replay_mode && ARGetReplayRate() == 0.0f)) {
                dt = splash->scale_x * splash->size;
                BrVector3Scale((br_vector3*)splash->actor->t.t.mat.m[0], (br_vector3*)gCamera_to_world.m[0], dt);
                BrVector3Scale((br_vector3*)splash->actor->t.t.mat.m[1], (br_vector3*)gCamera_to_world.m[1], splash->size);
                BrVector3Scale((br_vector3*)splash->actor->t.t.mat.m[2], (br_vector3*)gCamera_to_world.m[2], splash->size);
                if (gProgram_state.cockpit_on) {
                    ts = (br_scalar)sqrt(gCamera_to_world.m[0][0] * gCamera_to_world.m[0][0] + gCamera_to_world.m[0][2] * gCamera_to_world.m[0][2]);
                    DRMatrix34PreRotateZ(&splash->actor->t.t.mat, (br_angle)-FastScalarArcTan2Angle(gCamera_to_world.m[0][1], ts));
                }
                splash->just_done = 0;
            } else {
                gSplash_flags &= ~(1 << i);
                if (splash->actor->parent != NULL) {
                    BrActorRemove(splash->actor);
                }
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004fdb70
// FUNCTION: CARMA2_SW 0x004f90d0
// FUNCTION: CARMA2_CHEAT 0x00503810
void C2_HOOK_FASTCALL GetSmokeShadeTables(FILE* pF) {
    int i;
    int red;
    int green;
    int blue;
    br_scalar quarter;
    br_scalar half;
    br_scalar three_quarter;

    gNum_dust_tables = GetAnInt(pF);
    if (gNum_dust_tables > 8) {
        gNum_dust_tables = 8;
    }
    for (i = 0; i < gNum_dust_tables; i++) {
        PossibleService();
        GetThreeInts(pF, &red, &green, &blue);
        GetThreeScalars(pF, &quarter, &half, &three_quarter);
#ifdef REC2_HW
        gShade_table[i] = BR_COLOUR_RGB(red, green, blue);
#endif
#ifdef REC2_SW
        gShade_table[i] = GenerateShadeTable(16, gRender_palette, red, green, blue, quarter, half, three_quarter);
#endif
    }
}

// FUNCTION: CARMA2_HW 0x004fdc00
// FUNCTION: CARMA2_SW 0x004f9170
// FUNCTION: CARMA2_CHEAT 0x005038a0
void C2_HOOK_FASTCALL FreeSmokeShadeTables(void) {
#ifdef REC2_SW
    int i;

    for (i = 0; i < gNum_dust_tables; i++) {
        PossibleService();
        BrTableRemove(gShade_table[i]);
        BrPixelmapFree(gShade_table[i]);
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004fdc10
// FUNCTION: CARMA2_SW 0x004f91b0
// FUNCTION: CARMA2_CHEAT 0x005038b0
void C2_HOOK_FASTCALL LoadInKevStuff(FILE* pF) {

    PackFileRevertTiffLoading();
    PossibleService();
    LoadInShrapnel();
    PossibleService();
    InitShrapnel();
    PossibleService();
    InitFlame();
    PossibleService();
    InitSplash(pF);
    PackFileRerevertTiffLoading();
}

// FUNCTION: CARMA2_HW 0x004fe180
// FUNCTION: CARMA2_SW 0x004f9720
// FUNCTION: CARMA2_CHEAT 0x00503e20
void C2_HOOK_FASTCALL DisposeKevStuff(void) {

    DisposeShrapnel();
    DisposeFlame();
    DisposeSplash();
}

// FUNCTION: CARMA2_HW 0x004fe2c0
// FUNCTION: CARMA2_SW 0x004f9860
// FUNCTION: CARMA2_CHEAT 0x00503f60
void C2_HOOK_FASTCALL DisposeKevStuffCar(tCar_spec* pCar) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        if (gSmoke_column[i].core.car == pCar) {
            gSmoke_column[i].lifetime = 0;
            gSmoke_column[i].core.car = NULL;
            gSmoke_column[i].core.car_actor = NULL;
        }
    }
    for (i = 0; i < (int)REC2_ASIZE(gSparks); i++) {
        if (!(gSpark_flags & (1 << i))) {
            continue;
        }
        if (gSparks[i].car == pCar) {
            gSparks[i].count = 0;
            gSpark_flags &= ~(1 << i);
        }
    }
    if (pCar == gCar_to_view) {
        gCamera_yaw = 0;
        gCar_to_view = &gProgram_state.current_car;
        InitialiseExternalCamera();
        PositionExternalCamera(gCar_to_view, 200);
        gCar_to_view = &gProgram_state.current_car;
    }
}

// FUNCTION: CARMA2_HW 0x004fe360
// FUNCTION: CARMA2_SW 0x004f9900
// FUNCTION: CARMA2_CHEAT 0x00504000
void C2_HOOK_FASTCALL MakeCarIt(tCar_spec* pCar) {

#ifdef REC2_HW
    if (gAFE) {
        SetupAlternateFoxEffect(pCar);
    }
#endif
#ifdef REC2_SW
    int i;
    tCar_crush_spec* car_crush;;

    car_crush = pCar->car_crush_spec;
    FoxifyModel(pCar->shell_model);
    DRActorEnumRecurse(pCar->car_model_actor, FoxifyModelCB, pCar);
    for (i = 0; i < car_crush->field_0x270; i++) {
        FoxifyModel(car_crush->field_0x274[i].field_0x0->model);
    }
    for (i = 0; i < car_crush->field_0x2b0; i++) {
        FoxifyModel(car_crush->field_0x2b4[i].field_0x0->model);
    }
#endif
}

#ifdef REC2_SW
inline void C2_HOOK_FASTCALL FoxifyModel(br_model *pModel) {

    if (pModel != NULL) {
        pModel->custom = DoModelThing;
        pModel->flags |= BR_MODF_CUSTOM;
        if (pModel->user != NULL) {
            ((tUser_detail_level_model*)pModel->user)->field_0x0 = 1;
        }
        SetModelShade(pModel, gIt_shade_table, 1);
    }
}

// FUNCTION: CARMA2_SW 0x004f9cf0
intptr_t C2_HOOK_CDECL FoxifyModelCB(br_actor* pActor, void* pContext) {
    tUser_crush_data* user_crush;

    if (pActor->type == BR_ACTOR_MODEL && pActor->model != NULL
            && (user_crush = pActor->user) != NULL && user_crush->crush_data != NULL && user_crush->groove == NULL && pActor->model != NULL) {
        FoxifyModel(pActor->model);
    }
    return 0;
}
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004fe570
// FUNCTION: CARMA2_SW 0x004f9d90
// FUNCTION: CARMA2_CHEAT 0x00504210
void C2_HOOK_FASTCALL StopCarBeingIt(tCar_spec* pCar) {

#ifdef REC2_HW
    if (gAFE) {
        CancelAlternateFoxEffect(pCar);
    }
#endif
#ifdef REC2_SW
    int i;
    tCar_crush_spec* car_crush;;

    car_crush = pCar->car_crush_spec;
    UnFoxifyModel(pCar->shell_model);
    DRActorEnumRecurse(pCar->car_model_actor, UnFoxifyModelCB, pCar);
    for (i = 0; i < car_crush->field_0x270; i++) {
        UnFoxifyModel(car_crush->field_0x274[i].field_0x0->model);
    }
    for (i = 0; i < car_crush->field_0x2b0; i++) {
        UnFoxifyModel(car_crush->field_0x2b4[i].field_0x0->model);
    }
#endif
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL ForEveryModelMaterial(br_model* pModel, tMaterialMaybeUpdate_cbfn* pCallback) {
    int i;
    int need_update;

    need_update = 0;
    if (pModel == NULL) {
        return;
    }
    for (i = 0; i < pModel->prepared->ngroups; i++) {
        br_material* material = pModel->faces[pModel->prepared->groups[i].face_user[0]].material;

        if (material != NULL) {
            need_update |= pCallback(material);
        }
    }
    if (need_update) {
        BrModelUpdate(pModel, BR_MODU_PRIMITIVE_MATERIALS);
    }
}

// FUNCTION: CARMA2_HW 0x004fe8a0
// FUNCTION: CARMA2_SW 0x004fa180
// FUNCTION: CARMA2_CHEAT 0x00504540
intptr_t C2_HOOK_CDECL ForEveryActorMaterial(br_actor* pActor, void* pContext) {
    tUser_crush_data* user_crush_data;
    tMaterialMaybeUpdate_cbfn* callback;

    callback = pContext;
    if (pActor->type != BR_ACTOR_MODEL) {
        return 0;
    }
    if (pActor->model == NULL) {
        return 0;
    }
    user_crush_data = pActor->user;
    if (user_crush_data == NULL) {
        return 0;
    }
    if (pActor->material != NULL) {
        callback(pActor->material);
    }
    ForEveryModelMaterial(pActor->model, callback);
    return 0;
}

// FUNCTION: CARMA2_HW 0x004fe930
// FUNCTION: CARMA2_SW 0x004fa210
// FUNCTION: CARMA2_CHEAT 0x005045d0
intptr_t C2_HOOK_CDECL ForEveryActorMaterialNoGrooves(br_actor* pActor, void* pContext) {
    tUser_crush_data* user_crush_data;
    tMaterialMaybeUpdate_cbfn* callback;

    callback = pContext;
    if (pActor->type != BR_ACTOR_MODEL) {
        return 0;
    }
    if (pActor->model == NULL) {
        return 0;
    }
    user_crush_data = pActor->user;
    if (user_crush_data == NULL) {
        return 0;
    }
    if (user_crush_data->groove != NULL) {
        return 0;
    }
    if (pActor->material != NULL) {
        callback(pActor->material);
    }
    ForEveryModelMaterial(pActor->model, callback);
    return 0;
}

inline void C2_HOOK_FASTCALL ForEveryModelVertex(br_model* pModel, int (C2_HOOK_FASTCALL* pCallback)(br_vertex*)) {
    int i;
    int j;
    int need_update;

    need_update = 0;
    if (pModel == NULL) {
        return;
    }
    for (i = 0; i < pModel->prepared->ngroups; i++) {
        for (j = 0; j < pModel->prepared->groups[i].nvertices; j++) {
            br_vertex* vertex = &pModel->vertices[pModel->prepared->groups[i].vertex_user[j]];

            if (vertex != NULL) {
                need_update |= pCallback(vertex);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004fe9c0
// FUNCTION: CARMA2_SW 0x004fa2a0
// FUNCTION: CARMA2_CHEAT 0x00504660
void C2_HOOK_FASTCALL FUN_004fe9c0(tCar_spec* pCar_spec, int (C2_HOOK_FASTCALL* pCallback)(br_vertex*)) {
    tCar_crush_spec* crush_spec;
    int i;

    crush_spec = pCar_spec->car_crush_spec;
    ForEveryModelVertex(pCar_spec->shell_model, pCallback);
    ForEveryModelVertex(((tUser_crush_data*)pCar_spec->car_model_actor->user)->models[1], pCallback);
    for (i = 0; i < crush_spec->field_0x270; i++) {
        ForEveryModelVertex(crush_spec->field_0x274[i].field_0x0->model, pCallback);
    }
    for (i = 0; i < crush_spec->field_0x2b0; i++) {
        ForEveryModelVertex(crush_spec->field_0x2b4[i].field_0x0->model, pCallback);
    }
}

#ifdef REC2_SW
// FUNCTION: CARMA2_SW 0x004f9e10
void C2_HOOK_FASTCALL UnFoxifyModel(br_model *pModel) {
    br_pixelmap* shade0;
    br_material* mat;
    int i;
    int j;

    if (pModel != NULL) {
        pModel->flags &= ~BR_MODF_CUSTOM;
        pModel->custom = NULL;
        shade0 = gShade_list[0];
        for (i = 0; i < pModel->nfaces; i++) {
            mat = pModel->faces[i].material;

            if (mat != NULL && mat->index_shade != shade0) {

                mat->index_shade = shade0;
                mat->flags &= ~(BR_MATF_LIGHT | BR_MATF_PRELIT | BR_MATF_SMOOTH);
                BrMaterialUpdate(mat, BR_MATU_ALL);
            }
        }
        for (i = 0; i < pModel->prepared->ngroups; i++) {
            for (j = 0; j < pModel->prepared->groups[i].nvertices; j++) {
                pModel->prepared->groups[i].vertex_colours[j] = 0;
                if (pModel->flags & BR_MATF_I_FROM_U) {
                    pModel->vertices[pModel->prepared->groups[i].vertex_user[j]].index = 0;
                }
            }
        }
        SetModelForUpdate(pModel);
    }
}

// FUNCTION: CARMA2_SW 0x004f9ef0
intptr_t C2_HOOK_CDECL UnFoxifyModelCB(br_actor* pActor, void* pContext) {

    if (pActor->type == BR_ACTOR_MODEL && pActor->model != NULL
            && pActor->user != NULL && ((tUser_crush_data*)pActor->user)->groove == NULL) {
        UnFoxifyModel(pActor->model);
    }
    return 0;
}
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004fe640
// FUNCTION: CARMA2_SW 0x004f9f20
// FUNCTION: CARMA2_CHEAT 0x005042e0
void C2_HOOK_FASTCALL ForEveryCarMaterial(tCar_spec* pCar_spec, tMaterialMaybeUpdate_cbfn* pCallback, int pGrooves) {
    tCar_crush_spec* crush_spec;
    int i;

    crush_spec = pCar_spec->car_crush_spec;
    if (pCar_spec->car_master_actor->material != NULL) {
        pCallback(pCar_spec->car_master_actor->material);
    }
    ForEveryModelMaterial(pCar_spec->shell_model, pCallback);
    ForEveryModelMaterial(((tUser_crush_data*)pCar_spec->car_model_actor->user)->models[1], pCallback);
    if (pGrooves) {
        DRActorEnumRecurse(pCar_spec->car_model_actor, ForEveryActorMaterial, pCallback);
    } else {
        DRActorEnumRecurse(pCar_spec->car_model_actor, ForEveryActorMaterialNoGrooves, pCallback);
    }
    for (i = 0; i < crush_spec->field_0x270; i++) {
        ForEveryModelMaterial(crush_spec->field_0x274[i].field_0x0->model, pCallback);
    }
    for (i = 0; i < crush_spec->field_0x2b0; i++) {
        ForEveryModelMaterial(crush_spec->field_0x2b4[i].field_0x0->model, pCallback);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004fec30
// FUNCTION: CARMA2_SW 0x004fa510
// FUNCTION: CARMA2_CHEAT 0x005048d0
intptr_t C2_HOOK_CDECL ForEveryCarModelCB(br_actor* pActor, void* pContext) {
    tUser_crush_data* user_crush;
    int (C2_HOOK_FASTCALL* model_callback)(br_model*) = pContext;

    if (pActor->type == BR_ACTOR_MODEL && pActor->model != NULL) {
        user_crush = pActor->user;
        if (user_crush != NULL && user_crush->groove == NULL) {
            model_callback(pActor->model);
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004fec60
// FUNCTION: CARMA2_SW 0x004fa540
// FUNCTION: CARMA2_CHEAT 0x00504900
inline void C2_HOOK_FASTCALL ForEveryCarModel(tCar_spec* pCar_spec, intptr_t (C2_HOOK_FASTCALL* pCallback)(br_model*), int pGrooves) {
    tCar_crush_spec* crush_spec;
    int i;

    crush_spec = pCar_spec->car_crush_spec;
    pCallback(pCar_spec->shell_model);
    if (((tUser_crush_data*)pCar_spec->car_model_actor->user)->models[1] != NULL) {
        pCallback(((tUser_crush_data*)pCar_spec->car_model_actor->user)->models[1]);
    }
    DRActorEnumRecurse(pCar_spec->car_model_actor, ForEveryCarModelCB, (void*)pCallback);
    for (i = 0; i < crush_spec->field_0x270; i++) {
        pCallback(crush_spec->field_0x274[i].field_0x0->model);
    }
    for (i = 0; i < crush_spec->field_0x2b0; i++) {
        pCallback(crush_spec->field_0x2b4[i].field_0x0->model);
    }
}

int C2_HOOK_FASTCALL MightBlendifyMaterial(br_material* pMaterial, int pBlend_factor) {

    if (GetBlenficatiousnessOfMaterial(pMaterial) != pBlend_factor) {
        BlendifyMaterial(pMaterial, pBlend_factor);
        BrMaterialUpdate(pMaterial, BR_MATU_ALL);
        return 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004fed00
// FUNCTION: CARMA2_SW 0x004fa5e0
// FUNCTION: CARMA2_CHEAT 0x005049a0
int C2_HOOK_FASTCALL BlendifyMaterialCB(br_material* pMaterial) {
    return MightBlendifyMaterial(pMaterial, 25);
}

// FUNCTION: CARMA2_HW 0x004fecf0
// FUNCTION: CARMA2_SW 0x004fa5d0
// FUNCTION: CARMA2_CHEAT 0x00504990
void C2_HOOK_FASTCALL BlendifyCar(tCar_spec* pCar) {
    ForEveryCarMaterial(pCar, BlendifyMaterialCB, 1);
}

// FUNCTION: CARMA2_HW 0x004fed50
// FUNCTION: CARMA2_SW 0x004fa630
// FUNCTION: CARMA2_CHEAT 0x005049f0
int C2_HOOK_FASTCALL UnBlendifyMaterialCB(br_material* pMaterial) {
    return MightBlendifyMaterial(pMaterial, 100);
}

// FUNCTION: CARMA2_HW 0x004fed40
// FUNCTION: CARMA2_SW 0x004fa620
// FUNCTION: CARMA2_CHEAT 0x005049e0
void C2_HOOK_FASTCALL UnBlendifyCar(tCar_spec* pCar_spec) {
    ForEveryCarMaterial(pCar_spec, UnBlendifyMaterialCB, 1);
}

// FUNCTION: CARMA2_HW 0x004fed90
// FUNCTION: CARMA2_SW 0x004fa670
// FUNCTION: CARMA2_CHEAT 0x00504a30
int C2_HOOK_FASTCALL IsCarSmoking(tCar_spec* pCar) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gSmoke_column); i++) {
        if ((gColumn_flags & (1 << i)) && gSmoke_column[i].core.car == pCar) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004fedd0
// FUNCTION: CARMA2_SW 0x004fa6b0
// FUNCTION: CARMA2_CHEAT 0x00504a70
void C2_HOOK_FASTCALL ClearSplashReplay(uintptr_t pObject) {
    int flags;
    int i;

    flags = gReplay_splash_flags;
    for (i = 0; i < (int)REC2_ASIZE(gReplay_splashes); i++) {
        if (pObject == (uintptr_t)gReplay_splashes[i].object.ptr) {
            flags &= ~(1 << i);
        }
    }
    gReplay_splash_flags = flags;
}

// FUNCTION: CARMA2_HW 0x004fee10
// FUNCTION: CARMA2_SW 0x004fa6f0
// FUNCTION: CARMA2_CHEAT 0x00504ab0
void* C2_HOOK_FASTCALL GetSplashIndex(tPhysics_object* pObject) {

    if (PHILGetObjectProperty(pObject, 6) != 0.f) {
        return pObject;
    }
    if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 == 1) {
        return pObject->actor;
    }
    if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 >= 2 && pObject->flags_0x238 <= 4) {
        return pObject->owner;
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x004fee70
// FUNCTION: CARMA2_SW 0x004fa750
// FUNCTION: CARMA2_CHEAT 0x00504b10
void C2_HOOK_FASTCALL ClearSplashes(tPhysics_object* pObject) {
    void* subject;
    int i;

    if (pObject->water_d != 10000.0f) {
        pObject->water_d = 10000.0f;
        subject = GetSplashIndex(pObject);
        if (subject != NULL) {
            for (i = 0; i < (int)REC2_ASIZE(gReplay_splashes); i++) {
                if ((gReplay_splash_flags & (1 << i)) && subject == gReplay_splashes[i].object.ptr) {
                    ARStartPipingSession(ePipe_chunk_extended_splash);
                    AddExtendedSplashToPipingSession(pObject, subject);
                    AREndPipingSession();
                    return;
                }
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004fef40
// FUNCTION: CARMA2_SW 0x004fa820
// FUNCTION: CARMA2_CHEAT 0x00504be0
void C2_HOOK_FASTCALL AdjustSplashReplay(void* pObject, int pType, float pWater_density, br_vector3* pNormal, br_bounds3* pBounds) {
    int i;
    int free_index;

    C2_HOOK_BUG_ON(sizeof(tReplay_splash) != 0x30);
    C2_HOOK_BUG_ON(REC2_ASIZE(gReplay_splashes) != 10);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tReplay_splash, type, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tReplay_splash, water_density, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tReplay_splash, normal, 0xc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tReplay_splash, bb, 0x18);

    free_index = -1;
    for (i = 0; i < (int)REC2_ASIZE(gReplay_splashes); i++) {
        if (!(gReplay_splash_flags & (1 << i))) {
            if (free_index < 0) {
                free_index = i;
            }
        } else if (pObject == gReplay_splashes[i].object.ptr) {
            gReplay_splashes[i].water_density = pWater_density;
            BrVector3Copy(&gReplay_splashes[i].normal, pNormal);
            BrVector3Copy(&gReplay_splashes[i].bb.min, &pBounds->min);
            BrVector3Copy(&gReplay_splashes[i].bb.max, &pBounds->max);
            return;
        }
    }
    if (free_index < 0) {
        i = IRandomBetween(0, REC2_ASIZE(gReplay_splashes));
    } else {
        i = free_index;
    }
    gReplay_splash_flags |= 1 << i;
    gReplay_splashes[i].object.ptr = pObject;
    gReplay_splashes[i].type = pType;
    gReplay_splashes[i].water_density = pWater_density;
    BrVector3Copy(&gReplay_splashes[i].normal, pNormal);
    BrVector3Copy(&gReplay_splashes[i].bb.min, &pBounds->min);
    BrVector3Copy(&gReplay_splashes[i].bb.max, &pBounds->max);
}

// FUNCTION: CARMA2_HW 0x004ff030
// FUNCTION: CARMA2_SW 0x004fa910
// FUNCTION: CARMA2_CHEAT 0x00504cd0
void C2_HOOK_FASTCALL InitReplaySplashes(void) {
    tPhysics_object* object;
    void* owner;
    tU8 type;
    tCar_spec* car;

    gReplay_splash_flags = 0;
    for (object = gPHIL_list_collision_infos; object != NULL; object = object->next) {
        if (object->water_d != 10000.0f) {
            owner = NULL;
            if (PHILGetObjectProperty(object, 6) != 0.0f) {
                owner = object;
                type = 0xff;
            } else if (object != NULL && object->owner != NULL && object->flags_0x238 == 1) {
                car = (tCar_spec*)object->owner;
                if (car == NULL || car->driver <= eDriver_5) {
                    owner = object->actor;
                    type = 1;
                }
            } else if (object != NULL && object->owner != NULL && object->flags_0x238 >= 2 && object->flags_0x238 <= 4) {
                owner = object->owner;
                type = object->flags_0x238;
            }
            if (owner != NULL) {
                AdjustSplashReplay(owner, type, object->water_d, &object->water_normal, &object->bb1);
            }
        }
    }
}
