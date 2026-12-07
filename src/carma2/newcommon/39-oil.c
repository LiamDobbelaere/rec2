/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "39-oil.h"

#include "01-network.h"
#include "23-piping.h"
#include "34-finteray.h"
#include "41-utility.h"
#include "49-physics.h"
#include "63-loading3.h"
#include "globvars.h"
#include "globvrpb.h"
#include "rec2_macros.h"

// GLOBAL: CARMA2_HW 0x0065a398
// GLOBAL: CARMA2_SW 0x00654cb0
// GLOBAL: CARMA2_CHEAT 0x00660d14
const char* gOil_pixie_names[1] = {
    "OIL.PIX",
};

// GLOBAL: CARMA2_HW 0x00690c88
// GLOBAL: CARMA2_SW 0x0068ace0
// GLOBAL: CARMA2_CHEAT 0x00698528
br_pixelmap* gOil_pixies[1];

// GLOBAL: CARMA2_HW 0x00690c90
// GLOBAL: CARMA2_SW 0x0068ace8
// GLOBAL: CARMA2_CHEAT 0x00698530
tOil_spill_info gOily_spills[32] = { 0 };

// GLOBAL: CARMA2_HW 0x00691710
// GLOBAL: CARMA2_SW 0x0068b768
// GLOBAL: CARMA2_CHEAT 0x00698fb0
int gNext_oil_pixie = 0;

// GLOBAL: CARMA2_HW 0x00691714
// GLOBAL: CARMA2_SW 0x0068b76c
// GLOBAL: CARMA2_CHEAT 0x00698fb4
int gBig_bang = 0;

// GLOBAL: CARMA2_HW 0x0074a68c
// GLOBAL: CARMA2_SW 0x0074114c
// GLOBAL: CARMA2_CHEAT 0x00751d2c
br_material* oily_material;

// FUNCTION: CARMA2_HW 0x004a6a10
// FUNCTION: CARMA2_SW 0x004a2b90
// FUNCTION: CARMA2_CHEAT 0x004a7d20
void C2_HOOK_FASTCALL InitOilSpills(void) {
    int i;
    br_model* the_model;

    C2_HOOK_BUG_ON(sizeof(tOil_spill_info) != 0x54);

    for (i = 0; i < (int)REC2_ASIZE(gOil_pixie_names); i++) {
        gOil_pixies[i] = LoadPixelmap(gOil_pixie_names[i]);
        BrMapAdd(gOil_pixies[i]);
    }

    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        oily_material = BrMaterialAllocate(NULL);
        BrMaterialAdd(oily_material);
        oily_material->flags |= BR_MATF_LIGHT;
        oily_material->flags |= BR_MATF_PERSPECTIVE;
        oily_material->flags |= BR_MATF_SMOOTH;
        oily_material->ka = 0.99f;
        oily_material->kd = 0.0f;
        oily_material->ks = 0.0f;
        oily_material->power = 0.0f;
        oily_material->index_base = 0;
        oily_material->index_range = 0;
        oily_material->colour_map = gOil_pixies[0];
        BrMatrix23Identity(&oily_material->map_transform);
        oily_material->index_shade = BrTableFind("IDENTITY.TAB");
#ifdef REC2_HW
        GlorifyMaterial(&oily_material, 1, kRendererShadingType_Specular);
#endif
        BrMaterialUpdate(oily_material, BR_MATU_ALL);
        the_model = BrModelAllocate(NULL, 4, 2);
        the_model->flags |= BR_MODF_KEEP_ORIGINAL;

        the_model->faces[0].vertices[0] = 2;
        the_model->faces[0].vertices[1] = 1;
        the_model->faces[0].vertices[2] = 0;
        the_model->faces[0].material = NULL;
        the_model->faces[0].smoothing = 1;

        the_model->faces[1].vertices[0] = 3;
        the_model->faces[1].vertices[1] = 2;
        the_model->faces[1].vertices[2] = 0;
        the_model->faces[1].material = NULL;
        the_model->faces[1].smoothing = 1;

        BrVector3Set(&the_model->vertices[0].p, -1.f, 0.f, -1.f);
        BrVector2Set(&the_model->vertices[0].map, 0.f, 1.f);
        BrVector3Set(&the_model->vertices[1].p, 1.f, 0.f, 1.f);
        BrVector2Set(&the_model->vertices[1].map, 0.f, 0.f);
        BrVector3Set(&the_model->vertices[2].p, 1.f, 0.f, -1.f);
        BrVector2Set(&the_model->vertices[2].map, 1.f, 0.f);
        BrVector3Set(&the_model->vertices[3].p, -1.f, 0.f, 1.f);
        BrVector2Set(&the_model->vertices[3].map, 1.f, 1.f);
        gOily_spills[i].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        gOily_spills[i].actor->model = the_model;
        gOily_spills[i].actor->render_style = BR_RSTYLE_NONE;
        gOily_spills[i].actor->material = oily_material;
        BrActorAdd(gOther_selfs[2], gOily_spills[i].actor);
    }
}

// FUNCTION: CARMA2_HW 0x004a6c50
// FUNCTION: CARMA2_SW 0x004a2dc0
// FUNCTION: CARMA2_CHEAT 0x004a7f60
void C2_HOOK_FASTCALL ResetOilSpills(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        gOily_spills[i].actor->render_style = BR_RSTYLE_NONE;
        gOily_spills[i].car = NULL;
        gOily_spills[i].car_actor = NULL;
        gOily_spills[i].stop_time = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004a6c80
// FUNCTION: CARMA2_SW 0x004a2df0
// FUNCTION: CARMA2_CHEAT 0x004a7f90
void C2_HOOK_FASTCALL QueueOilSpill2(tCar_spec* pCar, br_actor* pCar_actor, br_model* pCar_model, tU32 pTime_delay, br_scalar pMin_size, br_scalar pMax_size, br_scalar pMin_grow_rate, br_scalar pMax_grow_rate, br_scalar pInitial_size, br_scalar pField_0x48, br_scalar pField_0x4c, br_scalar pField_0x40, br_scalar pField_0x44, br_material* pMaterial, br_material* pField_0x50) {
    int i;
    int oily_index;
    int oldest_one;
    tU32 the_time;
    tU32 oldest_time;

    oldest_one = 0;
    oily_index = -1;
    the_time = GetTotalTime();
    oldest_time = GetTotalTime();

    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        if (pCar != NULL && gOily_spills[i].car_actor == pCar_actor && the_time < gOily_spills[i].spill_time + 5000) {
            return;
        }
    }

    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        if (gOily_spills[i].car_actor != NULL) {
            if (gOily_spills[i].spill_time < oldest_time) {
                oldest_time = gOily_spills[i].spill_time;
                oldest_one = i;
            }
        } else {
            oily_index = i;
            break;
        }
    }

    if (oily_index < 0) {
        oily_index = oldest_one;
    }
    gOily_spills[oily_index].actor->material = pMaterial;
    gOily_spills[oily_index].car = pCar;
    gOily_spills[oily_index].car_actor = pCar_actor;
    gOily_spills[oily_index].car_model = pCar_model;
    gOily_spills[oily_index].spill_time = the_time + pTime_delay;
    gOily_spills[oily_index].field_0x20 = pInitial_size;
    gOily_spills[oily_index].full_size = SRandomBetween(pMin_size, pMax_size);
    gOily_spills[oily_index].grow_rate = SRandomBetween(pMin_grow_rate, pMax_grow_rate);
    gOily_spills[oily_index].current_size = pInitial_size;
    gOily_spills[oily_index].actor->render_style = BR_RSTYLE_NONE;
    gOily_spills[oily_index].field_0x40 = pField_0x40;
    gOily_spills[oily_index].field_0x44 = pField_0x44;
    gOily_spills[oily_index].field_0x48 = pField_0x48;
    gOily_spills[oily_index].field_0x4c = pField_0x4c;
    gOily_spills[oily_index].field_0x50 = pField_0x50;
}

// FUNCTION: CARMA2_HW 0x004a6dd0
// FUNCTION: CARMA2_SW 0x004a2f40
// FUNCTION: CARMA2_CHEAT 0x004a80e0
void C2_HOOK_FASTCALL QueueOilSpill(tCar_spec* pCar) {
    QueueOilSpill2(pCar, pCar->car_master_actor, pCar->car_actor->model, 500,
        0.35f, 0.6f, 0.00003f, 0.0001f, 0.1f, 1.5f, 2.5f, 0.01f, 0.15f,
        oily_material, NULL);
}

inline int C2_HOOK_FASTCALL OKToSpillOil(tOil_spill_info* pOil) {
    br_scalar distance;
    br_scalar mr_dotty;
    br_vector3 pos;
    br_vector3 v;
    br_vector3 ray_pos;
    br_vector3 ray_dir;
    br_vector3 normal;
    tCar_spec* car;
    int i;
    int face_count;
    int found_one;
    br_angle angle_to_rotate_by;
    tBounds kev_bounds;
    tFace_ref the_list[10];
    tFace_ref* face_ref;

    car = pOil->car;
    if (car != NULL && car->driver >= eDriver_net_human && car->damage_units[eDamage_engine].damage_level < 99 && car->damage_units[eDamage_transmission].damage_level < 99) {
        return 0;
    }
    angle_to_rotate_by = IRandomBetween(0, 0xffff);
    BrVector3Set(&kev_bounds.original_bounds.min,
        -pOil->full_size,
        (br_scalar)(pOil->car_model->bounds.min.v[1] - 1.0 / WORLD_SCALE_D),
        -pOil->full_size);
    BrVector3Set(&kev_bounds.original_bounds.max,
        pOil->full_size,
        pOil->car_model->bounds.max.v[1],
        pOil->full_size);
    BrMatrix34PreRotateY(&pOil->actor->t.t.mat, angle_to_rotate_by);
    kev_bounds.mat = &pOil->car_actor->t.t.mat;
    face_count = FindFacesInBox(&kev_bounds, the_list, REC2_ASIZE(the_list), NULL);
    BrVector3Copy(&ray_pos, &pOil->car_actor->t.t.translate.t);
    ray_pos.v[1] += 0.2f;
    BrVector3Set(&ray_dir, 0.0f, kev_bounds.original_bounds.min.v[1] - kev_bounds.original_bounds.max.v[1], 0.0f);
    BrVector3Normalise(&ray_dir, &ray_dir);
    if (face_count == 0) {
        return 0;
    }
    found_one = 0;
    for (i = 0; i < face_count; i++) {
        face_ref = &the_list[i];
        if (!found_one) {
            CheckSingleFace(face_ref, &ray_pos, &ray_dir, &normal, &distance, &pos);
            if (distance < 100.0f) {
                found_one = 1;
                BrVector3Copy(&pOil->actor->t.t.look_up.up, &normal);
                BrVector3Set(&v, 0.0f, 0.0f, 1.0f);
                BrVector3Cross(&pOil->actor->t.t.look_up.look, &normal, &v);
                BrVector3Set(&v, -1.0f, 0.0f, 0.0f);
                BrVector3Cross((br_vector3*)pOil->actor->t.t.mat.m[2], &normal, &v);
                BrVector3Copy(&pOil->position, &pos);
                BrMatrix34PreRotateY(&pOil->actor->t.t.mat, angle_to_rotate_by);
            }
        }
    }
    if (!found_one || normal.v[1] < 0.97f) {
        return 0;
    }
    for (i = 0; i < face_count; i++) {
        face_ref = &the_list[i];
        mr_dotty = BrVector3Dot(&face_ref->normal, &normal);
        if (mr_dotty < 0.98f && (mr_dotty > 0.8f || !NormalSideOfPlane(&pOil->actor->t.t.translate.t, &face_ref->normal, face_ref->d))) {
            return 0;
        }
    }
    return 1;
}

void C2_HOOK_FASTCALL MungeOilsHeightAboveGround(tOil_spill_info* pOil) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOil_spill_info, actor, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOil_spill_info, position, 0x34);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_actor, t, 0x28);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_transform, t, 0x4);

    pOil->actor->t.t.translate.t = pOil->position;
}

// FUNCTION: CARMA2_HW 0x004a6e20
// FUNCTION: CARMA2_SW 0x004a2f90
// FUNCTION: CARMA2_CHEAT 0x004a8130
void C2_HOOK_FASTCALL MungeIndexedOilsHeightAboveGround(int pIndex) {

    C2_HOOK_BUG_ON(sizeof(tOil_spill_info) != 0x54);

    MungeOilsHeightAboveGround(&gOily_spills[pIndex]);
}

// FUNCTION: CARMA2_HW 0x004a7460
// FUNCTION: CARMA2_SW 0x004a35d0
// FUNCTION: CARMA2_CHEAT 0x004a8770
void C2_HOOK_FASTCALL SetInitialOilStuff(tOil_spill_info* pOil, br_model* pModel) {
    /* Resize the spill in the ground plane without changing vertex heights. */
    pModel->vertices[0].p.v[0] = -pOil->field_0x20;
    pModel->vertices[0].p.v[2] = -pOil->field_0x20;
    pModel->vertices[1].p.v[0] = pOil->field_0x20;
    pModel->vertices[1].p.v[2] = -pOil->field_0x20;
    pModel->vertices[2].p.v[0] = pOil->field_0x20;
    pModel->vertices[2].p.v[2] = pOil->field_0x20;
    pModel->vertices[3].p.v[0] = -pOil->field_0x20;
    pModel->vertices[3].p.v[2] = pOil->field_0x20;
    pOil->actor->render_style = BR_RSTYLE_FACES;
    BrMaterialUpdate(pOil->actor->material, BR_MATU_ALL);
    BrModelUpdate(pModel, BR_MODU_ALL);
}

// FUNCTION: CARMA2_HW 0x004a6e50
// FUNCTION: CARMA2_SW 0x004a2fc0
// FUNCTION: CARMA2_CHEAT 0x004a8160
void C2_HOOK_FASTCALL ProcessOilSpills(tU32 pFrame_period) {
    int i;
    tU32 time;
    br_scalar this_size;
    br_vector3 v;
    tNet_message* message;

    time = GetTotalTime();
    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        br_model* the_model;
        tOil_spill_info* oil = &gOily_spills[i];

        if (oil->car_actor == NULL) {
            oil->actor->render_style = BR_RSTYLE_NONE;
        } else {
            the_model = oil->actor->model;
            if (oil->actor->render_style == BR_RSTYLE_NONE
                    && time >= oil->spill_time
                    && (oil->car == NULL || ((br_scalar)fabs(oil->car->collision_info->v.v[0]) < 1 / WORLD_SCALE / 100.0f
                                          && (br_scalar)fabs(oil->car->collision_info->v.v[1]) < 1 / WORLD_SCALE / 100.0f
                                          && (br_scalar)fabs(oil->car->collision_info->v.v[2]) < 1 / WORLD_SCALE / 100.0f))) {
                if (gAction_replay_mode) {
                    SetInitialOilStuff(oil, the_model);
                } else {
                    if (!OKToSpillOil(oil)) {
                        oil->car = NULL;
                        oil->car_actor = NULL;
                    } else {
                        oil->spill_time = time;
                        if (gNext_oil_pixie > 0) {
                            gNext_oil_pixie = 0;
                        }
                        if (oil->car != NULL) {
                            BrVector3Copy(&oil->original_pos, &oil->car->pos);
                        } else {
                            BrVector3Copy(&oil->original_pos, &oil->car_actor->t.t.translate.t);
                        }
                        PipeSingleOilSpill(i,
                            &oil->actor->t.t.mat,
                            oil->full_size,
                            oil->grow_rate,
                            oil->spill_time,
                            oil->stop_time,
                            oil->car,
                            &oil->original_pos,
                            oil->actor->material->colour_map);
                        oil->stop_time = 0;
                        SetInitialOilStuff(oil, the_model);
                        if (gNet_mode == eNet_mode_host && oil->car != NULL) {
                            message = NetBuildGuaranteedMessage(eNet_message_chunk_type_oil_spill, 0);
                            message->contents.oil_spill.player = NetPlayerFromCar(oil->car)->ID;
                            message->contents.oil_spill.full_size = oil->full_size;
                            message->contents.oil_spill.grow_rate = oil->grow_rate;
                            message->contents.oil_spill.current_size = oil->current_size;
                            NetGuaranteedSendMessageToAllPlayers(gCurrent_net_game, message, NULL);
                        }
                    }
                }
            } else if (oil->actor->render_style == BR_RSTYLE_FACES
                    && (oil->stop_time == 0 || time < oil->stop_time)) {
                if (oil->car != NULL) {
                    BrVector3Sub(&v, &oil->original_pos, &oil->car->pos);
                    if (oil->stop_time == 0 && BrVector3LengthSquared(&v) > 0.2f) {
                        oil->stop_time = time;
                        continue;
                    }
                }
                this_size = (int)(time - oil->spill_time) * oil->grow_rate + oil->field_0x20;
                if (this_size < oil->field_0x20) {
                    oil->actor->render_style = BR_RSTYLE_NONE;
                } else {
                    oil->actor->render_style = BR_RSTYLE_FACES;
                    if (this_size > oil->full_size) {
                        the_model->vertices[0].p.v[0] = -oil->full_size;
                        the_model->vertices[0].p.v[2] = -oil->full_size;
                        the_model->vertices[1].p.v[0] = oil->full_size;
                        the_model->vertices[1].p.v[2] = -oil->full_size;
                        the_model->vertices[2].p.v[0] = oil->full_size;
                        the_model->vertices[2].p.v[2] = oil->full_size;
                        the_model->vertices[3].p.v[0] = -oil->full_size;
                        the_model->vertices[3].p.v[2] = oil->full_size;
                        oil->current_size = oil->full_size;
                    } else {
                        the_model->vertices[0].p.v[0] = -this_size;
                        the_model->vertices[0].p.v[2] = -this_size;
                        the_model->vertices[1].p.v[0] = this_size;
                        the_model->vertices[1].p.v[2] = -this_size;
                        the_model->vertices[2].p.v[0] = this_size;
                        the_model->vertices[2].p.v[2] = this_size;
                        the_model->vertices[3].p.v[0] = -this_size;
                        the_model->vertices[3].p.v[2] = this_size;
                        oil->current_size = this_size;
                    }
                    BrModelUpdate(the_model, BR_MODU_ALL);
                }
            }
        }
        if (oil->actor->render_style == BR_RSTYLE_FACES) {
            MungeOilsHeightAboveGround(oil);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004a74e0
// FUNCTION: CARMA2_SW 0x004a3650
// FUNCTION: CARMA2_CHEAT 0x004a87f0
int C2_HOOK_FASTCALL GetOilSpillCount(void) {
    return (int)REC2_ASIZE(gOily_spills);
}

// FUNCTION: CARMA2_HW 0x004a74f0
// FUNCTION: CARMA2_SW 0x004a3660
// FUNCTION: CARMA2_CHEAT 0x004a8800
void C2_HOOK_FASTCALL GetOilSpillDetails(int pIndex, br_actor** pActor, br_scalar* pSize) {
    if (gOily_spills[pIndex].car_actor != NULL) {
        *pActor = gOily_spills[pIndex].actor;
        *pSize = gOily_spills[pIndex].full_size;
    } else {
        *pActor = NULL;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004a77d0
// FUNCTION: CARMA2_SW 0x004a3940
// FUNCTION: CARMA2_CHEAT 0x004a8ae0
// STUB: CARMA2_CHEAT 0x004a8ae0
int C2_HOOK_FASTCALL PointInSpill(const br_vector3* pPoint, int pIndex) {
    br_scalar x;
    br_scalar size;

    size = gOily_spills[pIndex].current_size;
    x = pPoint->v[0] / WORLD_SCALE - gOily_spills[pIndex].actor->t.t.translate.t.v[0];
    size = size * size * 0.8f;
    if (x * x < size) {
        x = pPoint->v[2] / WORLD_SCALE - gOily_spills[pIndex].actor->t.t.translate.t.v[2];
        if (x * x < size && (float)fabs(pPoint->v[1] / WORLD_SCALE - gOily_spills[pIndex].actor->t.t.translate.t.v[1]) < 0.1f) {
            return 1;
        }
    }
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004a7530
// FUNCTION: CARMA2_SW 0x004a36a0
// FUNCTION: CARMA2_CHEAT 0x004a8840
void C2_HOOK_FASTCALL GetOilFrictionFactors(tCar_spec* pCar, br_scalar* pFl_factor, br_scalar* pFr_factor, br_scalar* pRl_factor, br_scalar* pRr_factor) {
    int i;
    br_vector3 wheel_world;

    *pFl_factor = 1.0f;
    *pFr_factor = 1.0f;
    *pRl_factor = 1.0f;
    *pRr_factor = 1.0f;

    if (pCar != NULL && pCar->driver > eDriver_5) {
        if (pCar->shadow_intersection_flags != 0) {
            for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
                float oil_min = gOily_spills[i].field_0x48;
                float oil_max = gOily_spills[i].field_0x4c;
                if (oil_max != 0.0f && ((1 << i) & pCar->shadow_intersection_flags)) {
                    float friction_min = gOily_spills[i].field_0x40;
                    float friction_max = gOily_spills[i].field_0x44;
                    BrMatrix34ApplyP(&wheel_world, &pCar->wpos[2], &pCar->car_master_actor->t.t.mat);
                    if (PointInSpill(&wheel_world, i)) {
                        pCar->oil_remaining[2] = SRandomBetween(oil_min, oil_max);
                        pCar->oil_wheel_friction[2] = SRandomBetween(friction_min, friction_max);
                        pCar->field_0x16fc[2] = gOily_spills[i].field_0x50;
                    }
                    BrMatrix34ApplyP(&wheel_world, &pCar->wpos[3], &pCar->car_master_actor->t.t.mat);
                    if (PointInSpill(&wheel_world, i)) {
                        pCar->oil_remaining[3] = SRandomBetween(oil_min, oil_max);
                        pCar->oil_wheel_friction[3] = SRandomBetween(friction_min, friction_max);
                        pCar->field_0x16fc[3] = gOily_spills[i].field_0x50;
                    }
                    BrMatrix34ApplyP(&wheel_world, &pCar->wpos[0], &pCar->car_master_actor->t.t.mat);
                    if (PointInSpill(&wheel_world, i)) {
                        pCar->oil_remaining[0] = SRandomBetween(oil_min, oil_max);
                        pCar->oil_wheel_friction[0] = SRandomBetween(friction_min, friction_max);
                        pCar->field_0x16fc[0] = gOily_spills[i].field_0x50;
                    }
                    BrMatrix34ApplyP(&wheel_world, &pCar->wpos[1], &pCar->car_master_actor->t.t.mat);
                    if (PointInSpill(&wheel_world, i)) {
                        pCar->oil_remaining[1] = SRandomBetween(oil_min, oil_max);
                        pCar->oil_wheel_friction[1] = SRandomBetween(friction_min, friction_max);
                        pCar->field_0x16fc[1] = gOily_spills[i].field_0x50;
                    }
                }
            }
        }
        if (pCar->oil_remaining[2] != 0.0f) {
            *pFl_factor = pCar->oil_wheel_friction[2];
        }
        if (pCar->oil_remaining[3] != 0.0f) {
            *pFr_factor = pCar->oil_wheel_friction[3];
        }
        if (pCar->oil_remaining[0] != 0.0f) {
            *pRl_factor = pCar->oil_wheel_friction[0];
        }
        if (pCar->oil_remaining[1] != 0.0f) {
            *pRr_factor = pCar->oil_wheel_friction[1];
        }
    }
}

// FUNCTION: CARMA2_HW 0x004a7860
// FUNCTION: CARMA2_SW 0x004a39d0
// FUNCTION: CARMA2_CHEAT 0x004a8b70
void C2_HOOK_FASTCALL AdjustOilSpill(int pIndex, br_matrix34* pMat, br_scalar pFull_size, br_scalar pGrow_rate, tU32 pSpill_time, tU32 pStop_time, tCar_spec* pCar, br_vector3* pOriginal_pos, br_pixelmap* pPixelmap) {

    BrMatrix34Copy(&gOily_spills[pIndex].actor->t.t.mat, pMat);
    gOily_spills[pIndex].full_size = pFull_size;
    gOily_spills[pIndex].grow_rate = pGrow_rate;
    gOily_spills[pIndex].spill_time = pSpill_time;
    gOily_spills[pIndex].stop_time = 0;
    gOily_spills[pIndex].car = pCar;
    BrVector3Copy(&gOily_spills[pIndex].original_pos, pOriginal_pos);
    gOily_spills[pIndex].actor->render_style = BR_RSTYLE_NONE;
}

// FUNCTION: CARMA2_HW 0x004a78e0
// FUNCTION: CARMA2_SW 0x004a3a50
// FUNCTION: CARMA2_CHEAT 0x004a8bf0
void C2_HOOK_FASTCALL ReceivedOilSpill(tNet_message_chunk* pContents) {
    tCar_spec* car;

    car = NetCarFromPlayerID(pContents->oil_spill.player);
    if (car == NULL) {
        return;
    }
    QueueOilSpill2(car, car->car_master_actor, car->car_actor->model, 500,
        0.35f, 0.6f, 0.00003f, 0.0001f, 0.1f, 1.5f, 2.5f, 0.01f, 0.15f,
        oily_material, NULL);
}

// FUNCTION: CARMA2_HW 0x004a7940
// FUNCTION: CARMA2_SW 0x004a3ab0
// FUNCTION: CARMA2_CHEAT 0x004a8c50
void C2_HOOK_FASTCALL RemoveCarsOilSlicks(tCar_spec* pCar) {
    int i;

    C2_HOOK_BUG_ON(sizeof(tOil_spill_info) != 0x54);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOil_spill_info, car_actor, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOil_spill_info, car, 0xc);

    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        if (gOily_spills[i].car_actor != NULL && gOily_spills[i].car == pCar) {
            gOily_spills[i].car = NULL;
            gOily_spills[i].car_actor = NULL;
        }
    }
}

