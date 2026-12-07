/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "61-pedestrn-phys.h"

#include "00-car.h"
#include "07-structur.h"
#include "08-loading1.h"
#include "10-loading2.h"
#include "15-displays.h"
#include "20-skidmark.h"
#include "21-mainloop.h"
#include "22-replay.h"
#include "23-piping.h"
#include "27-powerup.h"
#include "28-world3.h"
#include "30-opponent.h"
#include "32-spark.h"
#include "34-finteray.h"
#include "41-utility.h"
#include "42-input.h"
#include "43-pratcam.h"
#include "49-physics.h"
#include "51-smash.h"
#include "52-errors.h"
#include "54-runtime.h"
#include "60-phil.h"
#include "61-pedestrn.h"
#include "62-graphics3.h"
#include "63-loading3.h"
#include "69-sound.h"
#include "70-packfile.h"
#include "globvars.h"
#include "globvrkm.h"
#include "platform.h"

#include "rec2_macros.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

/* FIXME: name is a guess: MakePedNoise only interrupts a playing noise whose entry is set with one whose entry is not */
// GLOBAL: CARMA2_HW 0x0065d758
// GLOBAL: CARMA2_SW 0x00658090
// GLOBAL: CARMA2_CHEAT 0x00664e10
tU8 gPed_noise_interruptible[11] = { 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1 };

// GLOBAL: CARMA2_HW 0x0065d7c8
// GLOBAL: CARMA2_SW 0x00658100
// GLOBAL: CARMA2_CHEAT 0x00664e80
int gAnimalsOn = 1;

// GLOBAL: CARMA2_HW 0x0065d7cc
// GLOBAL: CARMA2_SW 0x00658104
// GLOBAL: CARMA2_CHEAT 0x00664e84
int gFlameThrowerOn = 1;

// GLOBAL: CARMA2_HW 0x0065d7d0
// GLOBAL: CARMA2_SW 0x00658108
// GLOBAL: CARMA2_CHEAT 0x00664e88
int gExplosives_on = 1;

// GLOBAL: CARMA2_HW 0x0065d79c
// GLOBAL: CARMA2_SW 0x006580d4
// GLOBAL: CARMA2_CHEAT 0x00664e54
int gNext_gib_shower_id = -1;

// GLOBAL: CARMA2_HW 0x0065d7a0
// GLOBAL: CARMA2_SW 0x006580d8
// GLOBAL: CARMA2_CHEAT 0x00664e58
int gNext_blood_spurt_id = 0xbfffffff;

// GLOBAL: CARMA2_HW 0x0065d7d4
// GLOBAL: CARMA2_SW 0x0065810c
// GLOBAL: CARMA2_CHEAT 0x00664e8c
int gGoreLevel = 2;

// GLOBAL: CARMA2_HW 0x0065e4d8
// GLOBAL: CARMA2_SW 0x00658e10
// GLOBAL: CARMA2_CHEAT 0x00665b90
const tPed_anim_seq gScare_ped_anim_sequence = {
    4, { 1, 2, 1, 99 },
};

// GLOBAL: CARMA2_HW 0x0065e4e4
// GLOBAL: CARMA2_SW 0x00658e1c
// GLOBAL: CARMA2_CHEAT 0x00665b9c
const tPed_anim_seq gCalm_ped_anim_sequence = {
    2, { 0, 99 },
};

// GLOBAL: CARMA2_HW 0x0065e560
// GLOBAL: CARMA2_SW 0x00658e98
// GLOBAL: CARMA2_CHEAT 0x00665c18
const char* gForm_non_humanoid_names[1] = {
    "NONHUMANOID",
};

#define GET_PED_COLLISION_OBJECT(PED) (((PED)->character->field_0x14 & 0x1) ? (PED)->character->personality->form->simple_physicing[(tS8)(PED)->character->field_0x5].collision_info : GetRootObject((PED)->character))

// GLOBAL: CARMA2_HW 0x006a0414
// GLOBAL: CARMA2_SW 0x0069a46c
// GLOBAL: CARMA2_CHEAT 0x006a7f8c
const char* gPedsFolder;

// GLOBAL: CARMA2_HW 0x007447a0
// GLOBAL: CARMA2_SW 0x0073b260
// GLOBAL: CARMA2_CHEAT 0x0074be40
int gGhost_pedestrians = 0;

// FUNCTION: CARMA2_HW 0x004d5730
// FUNCTION: CARMA2_SW 0x004d1e20
// FUNCTION: CARMA2_CHEAT 0x004db2f0
inline int C2_HOOK_FASTCALL OrientationChanged(const br_matrix34* pOrientation_1, const br_matrix34* pOrientation_2, float pCos_angle) {
    if (BrVector3Dot((br_vector3*)pOrientation_1->m[0], (br_vector3*)pOrientation_2->m[0]) < pCos_angle
        || BrVector3Dot((br_vector3*)pOrientation_1->m[1], (br_vector3*)pOrientation_2->m[1]) < pCos_angle
        || BrVector3Dot((br_vector3*)pOrientation_1->m[2], (br_vector3*)pOrientation_2->m[2]) < pCos_angle) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x004d57c0
// FUNCTION: CARMA2_SW 0x004d1eb0
// FUNCTION: CARMA2_CHEAT 0x004db380
void C2_HOOK_FASTCALL AssertRootObjectsMatrix(tPed_character_instance* pPed) {
    tPhysics_object* collision_info;
    int i;

    if (pPed->field_0x14 & 0x1) {
        collision_info = pPed->personality->form->simple_physicing[(tS8)pPed->field_0x5].collision_info;
    } else {
        collision_info = GetRootObject(pPed);
    }
    for (i = 0; i < 3; i++) {
        int j;

        for (j = 0; j < 3; j++) {
            collision_info->transform_matrix.m[i][j] = collision_info->actor->t.t.mat.m[i][j];
        }
    }
    collision_info->flags |= 0x100;
}

// InitFaceCaches

inline void C2_HOOK_FASTCALL ResetPedFaceCache(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gPed_cache_sizes_1); i++) {
        int j;

        gPed_face_caches[i] = gPed_face_cache_heads[i];
        for (j = 0; j < gPed_cache_sizes_1[i]; j++) {
            gPed_face_cache_heads[i][j].field_0x14 = NULL;
            if (j != gPed_cache_sizes_1[i] - 1) {
                gPed_face_cache_heads[i][j].next = &gPed_face_cache_heads[i][j + 1];
                gPed_face_cache_heads[i][j + 1].prev = &gPed_face_cache_heads[i][j];
            } else {
                gPed_face_cache_heads[i][j].next = &gPed_face_cache_heads[i][0];
                gPed_face_cache_heads[i][0].prev = &gPed_face_cache_heads[i][j];
            }
        }
    }
    for (i = 0; i < (int)REC2_ASIZE(gPed_cache_006944c0); i++) {
        gPed_cache_006944c0[i].field_0xb4 = NULL;
        gPed_cache_006944c0[i].field_0xb0 = NULL;
        gPed_cache_006944c0[i].field_0x74 = 0;
    }
}

inline void C2_HOOK_FASTCALL SetPedCurrentFace(tPedestrian* pPed, br_vector3* pPos) {
    tPed_face_cache_0x34* face_cache;
    br_matrix34* mat;

    if (pPed->field_0x0c != NULL) {
        face_cache = pPed->field_0x0c->field_0xb0;
        mat = GetCharacterMatrixPtr(pPed->character);
        face_cache->field_0x30 = CastRayDownThruFaces((br_vector3*)mat->m[3], face_cache->field_0x0, face_cache->field_0x4,
            GetClearanceFromCharacterInstance(pPed->character, 0), pPos);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004d2060
// FUNCTION: CARMA2_SW 0x004ce760
// FUNCTION: CARMA2_CHEAT 0x004d7c00
void C2_HOOK_FASTCALL RecachePedestrian(tPedestrian* pPed, br_vector3* pPos, tU32 pTime) {
    br_matrix34* mat;
    br_matrix34 bounds_mat;
    tBounds bounds;
    int count;
    int i;
    tPed_face_cache_0x34* face_cache;

    if (pPed->hit_points <= 0 && !gBOOL_00744804) {
        SetPedMove(pPed, 0x5e, -1, 0, 1, GetTotalTime(), ePed_action_dead);
        return;
    }
    mat = GetCharacterMatrixPtr(pPed->character);
    bounds_mat.m[0][0] = pPed->character->field_0x5c.m[0][0];
    bounds_mat.m[0][1] = pPed->character->field_0x5c.m[0][1];
    bounds_mat.m[0][2] = pPed->character->field_0x5c.m[0][2];
    bounds_mat.m[1][0] = pPed->character->field_0x5c.m[1][0];
    bounds_mat.m[1][1] = pPed->character->field_0x5c.m[1][1];
    bounds_mat.m[1][2] = pPed->character->field_0x5c.m[1][2];
    bounds_mat.m[2][0] = pPed->character->field_0x5c.m[2][0];
    bounds_mat.m[2][1] = pPed->character->field_0x5c.m[2][1];
    bounds_mat.m[2][2] = pPed->character->field_0x5c.m[2][2];
    bounds_mat.m[3][0] = mat->m[3][0];
    bounds_mat.m[3][1] = mat->m[3][1];
    bounds_mat.m[3][2] = mat->m[3][2];
    bounds.mat = &bounds_mat;
    bounds.original_bounds.min.v[0] = -0.43478259f;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
    bounds.original_bounds.min.v[1] = -.36231884057971014 - pPed->character->personality->jump_height;
    bounds.original_bounds.min.v[2] = -0.28985506f;
    bounds.original_bounds.max.v[0] = 0.43478259f;
    bounds.original_bounds.max.v[1] = pPed->character->personality->jump_height - -.36231884057971014;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    bounds.original_bounds.max.v[2] = 1.4492754f;
    FillInBounds(&bounds);
    bounds.original_bounds.min.v[0] = bounds.real_bounds.min.v[0];
    bounds.original_bounds.min.v[1] = bounds.real_bounds.min.v[1];
    bounds.original_bounds.min.v[2] = bounds.real_bounds.min.v[2];
    bounds.original_bounds.max.v[0] = bounds.real_bounds.max.v[0];
    bounds.original_bounds.max.v[1] = bounds.real_bounds.max.v[1];
    bounds.original_bounds.max.v[2] = bounds.real_bounds.max.v[2];
    bounds.mat = &gPed_identity_matrix;
    count = FindFacesInBox(&bounds, gPed_face_cache, gPed_cache_sizes_2[REC2_ASIZE(gPed_cache_sizes_2) - 1] + 1, &gWorld_callbacks);
    if (count > gPed_cache_sizes_2[REC2_ASIZE(gPed_cache_sizes_2) - 1]) {
        gPed_cache_notify_flags |= 0x2;
        count = gPed_cache_sizes_2[REC2_ASIZE(gPed_cache_sizes_2) - 1];
    }
    for (i = 0; i < (int)REC2_ASIZE(gPed_cache_sizes_2); i++) {
        if (count <= gPed_cache_sizes_2[i]) {
            break;
        }
    }
    face_cache = pPed->field_0x0c->field_0xb0;
    if (face_cache == NULL || face_cache->count != gPed_cache_sizes_2[i]) {
        if (face_cache != NULL) {
            face_cache->field_0x14 = NULL;
        }
        face_cache = gPed_face_caches[i];
        if (face_cache->field_0x14 != NULL) {
            face_cache->field_0x14->field_0x0c->field_0xb0 = NULL;
            if (face_cache->field_0x8 == pTime) {
                gPed_cache_notify_flags |= 0x1;
            }
        }
    }
    if (face_cache == gPed_face_caches[i]) {
        gPed_face_caches[i] = gPed_face_caches[i]->next;
    } else {
        face_cache->next->prev = face_cache->prev;
        face_cache->prev->next = face_cache->next;
        face_cache->prev = gPed_face_caches[i]->prev;
        face_cache->next = gPed_face_caches[i];
        gPed_face_caches[i]->prev->next = face_cache;
        gPed_face_caches[i]->prev = face_cache;
    }
    memcpy(face_cache->field_0x0, gPed_face_cache, count * sizeof(tFace_ref));
    face_cache->field_0x8 = pTime;
    face_cache->field_0x14 = pPed;
    face_cache->field_0x4 = count;
    face_cache->field_0x18 = bounds.real_bounds;
    pPed->field_0x0c->field_0xb0 = face_cache;
    SetPedCurrentFace(pPed, pPos);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004d3360
// FUNCTION: CARMA2_SW 0x004cfa50
// FUNCTION: CARMA2_CHEAT 0x004d8f20
void C2_HOOK_FASTCALL SetCharacterDirectionAR(tPed_character_instance* pPed, const br_vector3* pDir, const br_vector3* pUp) {
    tPhysics_object* object;

    if (pPed->field_0x14 & 0x1) {
        object = pPed->personality->form->simple_physicing[(tS8)pPed->field_0x5].collision_info;
    } else {
        object = GetRootObject(pPed);
    }
    if (gAction_replay_mode && !gBOOL_00744804) {
        return;
    }
    if (!(pPed->field_0x14 & 0x4) && gProgram_state.racing) {
        PipeSinglePedDir(((tS16)pPed->ped->field_0x06 << 16) | (pPed->ped - gPedestrian_array), pDir);
    }
    SetCharacterDirection(pPed, pDir, pUp);
    if (gProgram_state.racing && OrientationChanged(&object->transform_matrix, &object->actor->t.t.mat, 0.7f)) {
        AssertRootObjectsMatrix(pPed);
    }
}

// FUNCTION: CARMA2_HW 0x004ca470
// FUNCTION: CARMA2_SW 0x004c6ba0
// FUNCTION: CARMA2_CHEAT 0x004cffb0
int C2_HOOK_FASTCALL FUN_004ca470(const tPedestrian* pPedestrian) {

    if (pPedestrian->field_0x0c != NULL && pPedestrian->field_0x0c->field_0xb0 != NULL) {
        return pPedestrian->field_0x0c->field_0xb0->field_0x4;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004ca490
// FUNCTION: CARMA2_SW 0x004c6bc0
// FUNCTION: CARMA2_CHEAT 0x004cffd0
int C2_HOOK_FASTCALL FUN_004ca490(const tPedestrian* pPedestrian) {

    if (pPedestrian->field_0x0c != NULL && (pPedestrian->field_0x0c->field_0x18 & 0x1) && !(pPedestrian->field_0x0c->field_0x18 & 0x2)) {
        return 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004ca4b0
// FUNCTION: CARMA2_SW 0x004c6be0
// FUNCTION: CARMA2_CHEAT 0x004cfff0
int C2_HOOK_FASTCALL FUN_004ca4b0(const tPedestrian* pPedestrian) {

    if (pPedestrian->field_0x0c != NULL) {
        return pPedestrian->field_0x0c->field_0x18 & 0x2;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004ca4d0
// FUNCTION: CARMA2_SW 0x004c6c00
// FUNCTION: CARMA2_CHEAT 0x004d0010
void C2_HOOK_FASTCALL PedApplyPedDir(tU32 pId, const br_vector3* pDir) {
    if (!gBOOL_00744804) {
        SetCharacterDirection(gPedestrian_array[pId & 0xffff].character, pDir, &y_unit_vector);
    }
}

static inline int C2_HOOK_CDECL GetCurrentPedMoveId(const tPed_character_instance* pCharacter) {
    const tPed_form* form = pCharacter->personality->form;
    int move_index = pCharacter->field_0x7;

#ifdef REC2_FIX_BUGS
    /* A new character has no current move until SetCharacterMove selects one. */
    if (move_index < 0 || move_index >= form->count_moves) {
        return -1;
    }
#endif
    return form->moves[move_index].id;
}

// FUNCTION: CARMA2_HW 0x004d1c60
// FUNCTION: CARMA2_SW 0x004ce360
// FUNCTION: CARMA2_CHEAT 0x004d7800
void C2_HOOK_FASTCALL SetCharacterMoveAR(tPed_character_instance* pCharacter, int pMove_action, float pSpeed, int pArg4, int pArg5, tU32 pTime) {
    br_matrix34* mat;
    br_vector3 old_pos;
    int old_move;
    int old_frame;
    float old_speed;

    if (gAction_replay_mode && !gBOOL_00744804) {
        return;
    }
    if (pSpeed == 0.0f) {
        pSpeed = 0.0f;
    }
    mat = GetCharacterMatrixPtr(pCharacter);
    BrVector3Copy(&old_pos, (br_vector3*)mat->m[3]);
    old_move = GetCurrentPedMoveId(pCharacter);
    old_frame = pCharacter->field_0x1c;
    old_speed = (float)(tS16)pCharacter->field_0x1e;
    SetCharacterMove(pCharacter, pMove_action, pSpeed, pArg4, pArg5, pTime);
    if (pMove_action == -1) {
        PipeSinglePedFPChange(pCharacter->ped, (float)(tS16)pCharacter->field_0x1e, pSpeed);
    } else {
        PipeSinglePedMove(pCharacter->ped, (tS16)old_frame, (tS16)old_move, (tS16)pMove_action, old_speed, pSpeed, pArg5, pArg4, &old_pos, (br_vector3*)mat->m[3], -1, -1, &pCharacter->field_0x8c);
    }
}

// SetPedStartRun

// FUNCTION: CARMA2_HW 0x004ca500
// FUNCTION: CARMA2_SW 0x004c6c30
// FUNCTION: CARMA2_CHEAT 0x004d0040
void C2_HOOK_FASTCALL PedApplyPedMove(tPedestrian* pPed, int pMove_action, float pSpeed, int pArg5, int pArg4, int pFrame, br_vector3* pPos, int pAction, br_matrix34* pMat) {
    int old_move;

    if (!gBOOL_00744804) {
        if (pMove_action != -1) {
            old_move = pPed->character->personality->form->moves[pPed->character->field_0x7].id;
            BrMatrix34Copy(&pPed->character->field_0x8c, pMat);
            SetCharacterMove(pPed->character, pMove_action, pSpeed, pArg4, pArg5, GetTotalTime());
            if (!(pPed->character->field_0x14 & 0x4)) {
                SetCharacterPosition(pPed->character, pPos, -1);
            }
            if (old_move != pMove_action) {
                pPed->character->field_0x1c = pFrame;
                SetCharacterBonePositions(pPed->character, 0, 0);
            }
        }
        if (pAction != -1) {
            pPed->action = pAction;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ca5a0
// FUNCTION: CARMA2_SW 0x004c6cd0
// FUNCTION: CARMA2_CHEAT 0x004d00e0
void C2_HOOK_FASTCALL PedUndoPedMove(tPedestrian* pPed, int pMove_action, float pSpeed, int pArg5, int pArg4, int pFrame, br_vector3* pPos, int pAction, br_matrix34* pMat) {
    int old_move;

    if (!gBOOL_00744804) {
        if (pMove_action != -1) {
            old_move = pPed->character->personality->form->moves[pPed->character->field_0x7].id;
            BrMatrix34Copy(&pPed->character->field_0x8c, pMat);
            SetCharacterMove(pPed->character, pMove_action, pSpeed, pArg4, pArg5, GetTotalTime());
            if (!(pPed->character->field_0x14 & 0x4)) {
                SetCharacterPosition(pPed->character, pPos, -1);
            }
            if (old_move != pMove_action) {
                pPed->character->field_0x1c = pFrame;
                SetCharacterBonePositions(pPed->character, 0, 0);
                pPed->character->field_0x24 = GetTotalTime();
            }
        }
        if (pAction != -1) {
            pPed->action = pAction;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ca650
// FUNCTION: CARMA2_SW 0x004c6d80
// FUNCTION: CARMA2_CHEAT 0x004d0190
void C2_HOOK_FASTCALL PedApplyPedFPChange(tPedestrian* pPed, float pSpeed) {

    if (gBOOL_00744804 == 0) {
        SetCharacterMove(pPed->character, -1, pSpeed, 0, 0, GetTotalTime());
    }
}

// FUNCTION: CARMA2_HW 0x004ca680
// FUNCTION: CARMA2_SW 0x004c6db0
// FUNCTION: CARMA2_CHEAT 0x004d01c0
void C2_HOOK_FASTCALL PedApplyStatus(tPedestrian* pPed, tS8 pArg2, tS8 pArg3, tS8 pArg4, tS8 pArg5, tS8 pArg6, tS8 pArg7, br_vector3* pArg8, br_vector3* pArg9, br_matrix34* pArg10) {

    if (pArg3 != -1) {
        if (pArg3 != 0) {
            pPed->flags |= 0x1;
            MakeCharacterRenderable2(pPed->character, pArg6);
        } else {
            pPed->flags &= ~0x1;
            CharacterNoLongerRenderable(pPed->character);
        }
    }
    if (pArg5 != -1) {
        pPed->character->field_0x14 = pArg5;
        pPed->character->field_0x5 = pArg7;
        if ((pArg4 & 0x4) && !(pArg5 & 0x4)) {
            RecalculateOrientationOfRoot(pPed->character);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ca6e0
// FUNCTION: CARMA2_SW 0x004c6e10
// FUNCTION: CARMA2_CHEAT 0x004d0220
void C2_HOOK_FASTCALL PedUndoStatus(tPedestrian* pPed, tS8 pArg2, tS8 pArg3, tS8 pArg4, tS8 pArg5, tS8 pArg6, tS8 pArg7, br_vector3* pArg8, br_vector3* pArg9, br_matrix34* pArg10) {

    if (pArg2 != -1) {
        if (pArg2 != 0) {
            pPed->flags |= 0x1;
            MakeCharacterRenderable2(pPed->character, pArg6);
        } else {
            pPed->flags &= ~0x1;
            CharacterNoLongerRenderable(pPed->character);
        }
    }
    if (pArg4 != -1) {
        if (!(pArg4 & 0x4) && (pArg5 & 0x4)) {
            pPed->character->field_0x14 = pArg4;
            pPed->character->field_0x5 = pArg7;
            SetCharacterDirection(pPed->character, pArg8, pArg9);
            BrMatrix34Copy(&pPed->character->field_0x8c, pArg10);
            SetCharacterBonePositions(pPed->character, 0, 0);
        } else if (!(pArg5 & 0x4) && (pArg4 & 0x4)) {
            BrMatrix34Copy(&pPed->character->field_0x8c, pArg10);
            SetCharacterBonePositions(pPed->character, 0, 0);
            pPed->character->field_0x14 = pArg4;
            pPed->character->field_0x5 = pArg7;
        } else {
            pPed->character->field_0x14 = pArg4;
            pPed->character->field_0x5 = pArg7;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004cc860
// FUNCTION: CARMA2_SW 0x004c8f60
// FUNCTION: CARMA2_CHEAT 0x004d23d0
void C2_HOOK_CDECL SetCharacterPhysicsLevelAR(tPed_character_instance* pCharacter, tU32 pLevel, ...) {
    tU32 old_level;
    tU32 old_bit;
    tS8 old_field_0x4;
    undefined old_field_0x5;
    va_list ap;

    old_level = pCharacter->field_0x14;
    old_bit = (old_level >> 2) & 0x1;
    old_field_0x4 = pCharacter->field_0x4;
    old_field_0x5 = pCharacter->field_0x5;
    if (pLevel == 1) {
        va_start(ap, pLevel);
        SetCharacterPhysicsLevel(pCharacter, 1, va_arg(ap, int));
        va_end(ap);
    } else {
        SetCharacterPhysicsLevel(pCharacter, pLevel);
    }
    if (((pLevel >> 2) & 0x1) ^ old_bit) {
        PipeSinglePedStatus(pCharacter->ped, -1, -1, old_level, pLevel, old_field_0x4, pCharacter->field_0x4, old_field_0x5, pCharacter->field_0x5,
            &pCharacter->field_0xc0, &pCharacter->field_0xcc, &pCharacter->field_0x8c);
        pCharacter->ped->field_0x06++;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004ca7d0
// FUNCTION: CARMA2_SW 0x004c6f00
// FUNCTION: CARMA2_CHEAT 0x004d0310
void C2_HOOK_FASTCALL PedApplyPedPhysics(int pId, br_matrix34* pMat) {
    tPedestrian* ped;

    ped = &gPedestrian_array[(tU16)pId];
    BrMatrix34Copy(GetCharacterMatrixPtr(ped->character), pMat);
    BrVector3Copy(&ped->pos, (br_vector3*)pMat->m[3]);
    RecalculateOrientationOfRoot(ped->character);
    SetCharacterBonePositions(ped->character, 3, 0);
}

// FUNCTION: CARMA2_HW 0x004ca830
// FUNCTION: CARMA2_SW 0x004c6f60
// FUNCTION: CARMA2_CHEAT 0x004d0370
void C2_HOOK_FASTCALL PedApplyPedPos(tPedestrian* pPedestrian, br_vector3* pPos) {

    if (!gBOOL_00744804) {
        if (Vector3IsZero(pPos)) {
            pPedestrian->flags |= 0x80;
        } else {
            SetCharacterPosition(pPedestrian->character, pPos, -1);
            if (pPedestrian->flags & 0x80) {
                pPedestrian->flags &= ~0x80;
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ca890
// FUNCTION: CARMA2_SW 0x004c6fc0
// FUNCTION: CARMA2_CHEAT 0x004d03d0
void C2_HOOK_FASTCALL PedApplyVanishDismembered(tPedestrian* pPedestrian, tU32 pValue) {
    pPedestrian->character->field_0x10 = pValue;
}

// SetCharacterPositionAR

// FUNCTION: CARMA2_HW 0x004cfa30
// FUNCTION: CARMA2_SW 0x004cc130
// FUNCTION: CARMA2_CHEAT 0x004d55c0
inline void C2_HOOK_FASTCALL SetCharacterBoneModelAR(tPed_character_instance* pCharacter, int pBone_index, int pModel_index, int pModel_set) {

    if (pCharacter->field_0x4 >= 0) {
        if (pBone_index < 0) {
            PipeSinglePedModelChange(pCharacter->ped,
                pBone_index,
                NULL,
                -1,
                GetCharacterModelSet(pCharacter),
                pModel_set);
            SetCharacterAllBonesModel(pCharacter, pModel_index, pModel_set);
        } else {
            PipeSinglePedModelChange(pCharacter->ped,
                pBone_index,
                GetCharacterBoneModel(pCharacter, pBone_index),
                pModel_index,
                GetCharacterModelSet(pCharacter),
                pModel_set);
            SetCharacterBoneModel(pCharacter, pBone_index, pModel_index, pModel_set);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ca8a0
// FUNCTION: CARMA2_SW 0x004c6fd0
// FUNCTION: CARMA2_CHEAT 0x004d03e0
void C2_HOOK_FASTCALL PedApplyPedModelChangeP(tPedestrian* pPed, int pBone_index, br_model* pModel, int pModel_set) {

    if (pBone_index < 0) {
        SetCharacterAllBonesModel(pPed->character, -1, pModel_set);
    } else {
        SetCharacterBoneModelP(pPed->character, pBone_index, pModel, pModel_set);
    }
}

// FUNCTION: CARMA2_HW 0x004ca8d0
// FUNCTION: CARMA2_SW 0x004c7000
// FUNCTION: CARMA2_CHEAT 0x004d0410
void C2_HOOK_FASTCALL PedApplyPedModelChange(tPedestrian* pPed, int pBone_index, int pModel_index, int pModel_set) {

    if (pBone_index < 0) {
        SetCharacterAllBonesModel(pPed->character, pModel_index, pModel_set);
    } else {
        SetCharacterBoneModel(pPed->character, pBone_index, pModel_index, pModel_set);
    }
}

inline int C2_HOOK_FASTCALL DismemberCharacterAR(tPed_character_instance* pCharacter, int pBone_index, br_vector3* pVelocity, br_vector3* pAngular_velocity) {
    tPed_form_actor_set* actor_set;
    int result;
    int old_value;

    old_value = pCharacter->field_0x6;
    result = DismemberCharacter(pCharacter, pBone_index, pVelocity, pAngular_velocity);
    if (result != 0 && pCharacter->field_0x6 >= 0) {
        PipeSinglePedDismember(pCharacter->ped, (tU8)pBone_index, (tS8)old_value, pCharacter->field_0x6);
        actor_set = &pCharacter->personality->form->actor_sets[pCharacter->field_0x4];
        MakeActorRenderable(actor_set->actors[pBone_index], pBone_index, pCharacter);
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x004ca900
// FUNCTION: CARMA2_SW 0x004c7030
// FUNCTION: CARMA2_CHEAT 0x004d0440
void C2_HOOK_FASTCALL PedApplyDismember(tPedestrian* pPed, int pBone_index, int pNew_value) {
    tPed_form_actor_set* actor_set;

    pPed->character->field_0xc |= gPow2_array[pBone_index];
    pPed->character->field_0x6 = pNew_value;
    SetSeveredLimbObject(pPed->character, pBone_index, 1, 0);
    actor_set = &pPed->character->personality->form->actor_sets[pPed->character->field_0x4];
    MakeActorRenderable(actor_set->actors[pBone_index], pBone_index, pPed->character);
}

// FUNCTION: CARMA2_HW 0x004ca980
// FUNCTION: CARMA2_SW 0x004c70b0
// FUNCTION: CARMA2_CHEAT 0x004d04c0
void C2_HOOK_FASTCALL PedUndoDismember(tPedestrian* pPed, int pBone_index, tS8 pValue) {
    tPed_form_actor_set* actor_set;

    actor_set = &pPed->character->personality->form->actor_sets[pPed->character->field_0x4];
    pPed->character->field_0xc &= ~gPow2_array[pBone_index];
    pPed->character->field_0x10 &= ~gPow2_array[pBone_index];
    pPed->character->field_0x6 = pValue;
    SetCharacterBonePositions(pPed->character, 3, 0);
    StopActorBeingRenderable(actor_set->actors[pBone_index]);
}

// FUNCTION: CARMA2_HW 0x004ca9f0
// FUNCTION: CARMA2_SW 0x004c7120
// FUNCTION: CARMA2_CHEAT 0x004d0530
void C2_HOOK_FASTCALL ReadPedSpecs(FILE* pF) {
    int i;
    int j;
    int index;
    int len;
    int exclusions_ok_when_scared;
    char s[256];
    char s2[32];

    C2_HOOK_BUG_ON(sizeof(tRace_ped_spec) != 0x20);
    C2_HOOK_BUG_ON(sizeof(tRace_spec_exclusion_material) != 8);
    C2_HOOK_BUG_ON(sizeof(tPed_movement_spec) != 0x14);
    C2_HOOK_BUG_ON(sizeof(tPed_group_spec) != 8);
    C2_HOOK_BUG_ON(sizeof(tPedestrian) != 0x54);

    /* Number of ped spawn sets */
    gCount_race_pedestrian_specs = GetAnInt(pF);
    gRace_pedestrian_specs = BrMemAllocate(gCount_race_pedestrian_specs * sizeof(tRace_ped_spec), kMem_misc_poly_ped);
    for (i = 0; i < gCount_race_pedestrian_specs; i++) {
        /* Material name */
        GetAString(pF, s);
        gRace_pedestrian_specs[i].spawn_material = BrMaterialFind(s);
        if (gRace_pedestrian_specs[i].spawn_material == NULL) {
            FatalError(kFatalError_CannotFindPedSpawnMaterial_S, s);
        }

        /* Movement index */
        index = GetAnInt(pF);
        if (index < 0 || index >= gPed_movements_count) {
            FatalError(kFatalError_CannotMovePedIndexOutOfRangeForMaterial_S, s);
        }
        gRace_pedestrian_specs[i].movement = &gPed_movements[index];

        /* Group index */
        index = GetAnInt(pF);
        if (index < 0 || index >= gPed_groups_count) {
            FatalError(kFatalError_CannotGroupPedIndexOutOfRangeForMaterial_S, s);
        }
        gRace_pedestrian_specs[i].group = &gPed_groups[index];

        /* Peds per 100 square metres */
        gRace_pedestrian_specs[i].density = GetAScalar(pF);
        gRace_pedestrian_specs[i].field_0x10 = 0;

        /* Number of exclusion materials */
        gRace_pedestrian_specs[i].exclusion.count_exclusion_materials = (tU8)GetAnInt(pF);
        gRace_pedestrian_specs[i].exclusion.exclusion_materials = BrMemAllocate(gRace_pedestrian_specs[i].exclusion.count_exclusion_materials * sizeof(tRace_spec_exclusion_material), kMem_misc_poly_ped);
        exclusions_ok_when_scared = 0x1;
        for (j = 0; j < gRace_pedestrian_specs[i].exclusion.count_exclusion_materials; j++) {
            /* Exclusion flags (1 = OK when scared) */
            gRace_pedestrian_specs[i].exclusion.exclusion_materials[j].flags = (tU8)GetAnInt(pF);
            exclusions_ok_when_scared &= gRace_pedestrian_specs[i].exclusion.exclusion_materials[j].flags;

            /* Exclusion material #1 name */
            GetAString(pF, s2);
            gRace_pedestrian_specs[i].exclusion.exclusion_materials[j].material = BrMaterialFind(s2);
            if (gRace_pedestrian_specs[i].exclusion.exclusion_materials[j].material == NULL) {
                FatalError(kFatalError_CannotFindPedSpawnMaterial_S, s2);
            }
        }
        if (exclusions_ok_when_scared & 0x1) {
            gRace_pedestrian_specs[i].exclusion.exclusions_ok_when_scared = 1;
        }

        /* Number of exception materials */
        gRace_pedestrian_specs[i].exclusion.count_exception_materials = (tU8)GetAnInt(pF);
        gRace_pedestrian_specs[i].exclusion.exception_materials = BrMemAllocate(gRace_pedestrian_specs[i].exclusion.count_exception_materials * sizeof(br_material*), kMem_misc_poly_ped);
        for (j = 0; j < gRace_pedestrian_specs[i].exclusion.count_exception_materials; j++) {
            GetAString(pF, s2);
            gRace_pedestrian_specs[i].exclusion.exception_materials[j] = BrMaterialFind(s2);
            if (gRace_pedestrian_specs[i].exclusion.exception_materials[j] == NULL) {
                FatalError(kFatalError_CannotFindPedSpawnMaterial_S, s2);
            }
        }
    }
    for (i = 0; i < gCount_race_pedestrian_specs; i++) {
        len = strlen(gRace_pedestrian_specs[i].spawn_material->identifier);
        if (len < 4) {
            len = 4;
        }
        if (len - 4 <= 7) {
            strcpy(s2, gRace_pedestrian_specs[i].spawn_material->identifier);
            strcpy(&s2[len - 4], "xxxxxxxx.MAT");
            BrResFree(gRace_pedestrian_specs[i].spawn_material->identifier);
            gRace_pedestrian_specs[i].spawn_material->identifier = BrResStrDup(gRace_pedestrian_specs[i].spawn_material, s2);
        }
        gRace_pedestrian_specs[i].spawn_material->identifier[7] = '?';
    }
    gPedestrian_array = BrMemAllocate(PEDESTRIAN_MAX_COUNT * sizeof(tPedestrian), kMem_ped_array);
}

// FUNCTION: CARMA2_HW 0x004cadb0
// FUNCTION: CARMA2_SW 0x004c74e0
// FUNCTION: CARMA2_CHEAT 0x004d08f0
br_vector3* C2_HOOK_FASTCALL GetPedPos(tPedestrian* pPed) {

    return (br_vector3*)GetCharacterMatrixPtr(pPed->character)->m[3];
}

inline void C2_HOOK_FASTCALL SetUpGibSlicks(void) {

    gPed_slick_material = BrMaterialAllocate("GIBSLICK");
    BrMaterialAdd(gPed_slick_material);
    gPed_slick_material->flags |= BR_MATF_LIGHT;
    gPed_slick_material->flags |= BR_MATF_PERSPECTIVE;
    gPed_slick_material->flags |= BR_MATF_SMOOTH;
    gPed_slick_material->ka = 0.99f;
    gPed_slick_material->kd = 0.0f;
    gPed_slick_material->ks = 0.0f;
    gPed_slick_material->power = 0.0f;
    gPed_slick_material->index_base = 0;
    gPed_slick_material->index_range = 0;
    BrMatrix23Identity(&gPed_slick_material->map_transform);
    gPed_slick_material->index_shade = BrTableFind("IDENTITY.TAB");
    gPed_slick_material->colour_map = BrMapFind("GIBSLICK");
#ifdef REC2_HW
    GlorifyMaterial(&gPed_slick_material, 1, kRendererShadingType_Diffuse2);
#endif
    BrMaterialUpdate(gPed_slick_material, BR_MATU_ALL);
}

// FUNCTION: CARMA2_HW 0x004cb1e0
// FUNCTION: CARMA2_SW 0x004c7910
// FUNCTION: CARMA2_CHEAT 0x004d0d20
void C2_HOOK_FASTCALL ReadInGiblets(FILE* pFile) {
    tPath_name the_path;
    char model_name[256];
    float scaling_factor;
    int i;
    int j;
    int r;
    int g;
    int b;
    int index;
    tPed_giblet_size_spec* size;
    tU8* model_count;

    C2_HOOK_BUG_ON(sizeof(tPed_giblet_size_spec) != 0x18);

    PathCat(the_path, gApplication_path, gPedsFolder);
    PathCat(the_path, the_path, "GIBLETS");
    LoadAllStuffInDirectory(&gMisc_storage_space, the_path, kRendererShadingType_Diffuse1);
    gGiblet_scrape_start = (float)GetAnInt(pFile);
    ReadShrapnelInitialPosition(pFile, &gGiblet_initial_position);
    ReadShrapnelMovementSpec(pFile, &gGiblet_initial_speed);
    ReadShrapnelTimeInfo(pFile, &gGiblet_min_max_time);
    gGiblet_size_count = GetAnInt(pFile);
    gGiblet_sizes = BrMemAllocate(gGiblet_size_count * sizeof(tPed_giblet_size_spec), kMem_misc_poly_ped);
    size = gGiblet_sizes;
    for (i = 0; i < gGiblet_size_count; i++) {
        model_count = &size[i].model_count;
        size[i].flags = (tU8)GetAnInt(pFile);
        size[i].min_force = GetAScalar(pFile);
        size[i].instance_force = GetAScalar(pFile);
        size[i].max_count = (tU8)GetAnInt(pFile);
        *model_count = (tU8)GetAnInt(pFile);
        for (j = 0; j < *model_count; j++) {
            scaling_factor = GetAScalar(pFile);
            index = GetAnInt(pFile);
            GetThreeInts(pFile, &r, &g, &b);
            GetAString(pFile, model_name);
            size[i].models[j] = BrModelFind(model_name);
            if (size[i].models[j] == NULL) {
                FatalError(kFatalError_CannotFindGibletModel_S, model_name);
            }
#ifdef REC2_HW
            if (i == gGiblet_size_count - 1) {
                scaling_factor = (scaling_factor * 3.0f) / 4.0f;
            }
#endif
            ScaleModel(size[i].models[j], scaling_factor);
            size[i].models[j]->faces[0].material->index_base = (tU8)index;
            size[i].models[j]->faces[0].material->index_range = 1;
            size[i].models[j]->faces[0].material->colour = BR_COLOUR_RGB(r, g, b);
            BrMaterialUpdate(size[i].models[j]->faces[0].material, BR_MATU_ALL);
        }
    }
    ReadExplosion(pFile, &gPed_explosion_small_blood_cloud);
    ReadExplosion(pFile, &gPed_medium_blood_cloud);
    ReadExplosion(pFile, &gPed_large_blood_cloud);
    SetUpGibSlicks();
    gPed_smear_material = BrMaterialFind("PEDSMEAR");
    ReadSpillData(pFile, &gPed_slick);
    gPed_spurty_lumps_count = GetAnInt(pFile);
    gPed_spurting_period = GetAnInt(pFile);
    gPed_dismember_spurting_member_count = GetAnInt(pFile);
    ReadShrapnelInitialPosition(pFile, &gPed_spurt_initial_position);
    ReadShrapnelMovementSpec(pFile, &gPed_spurt_initial_speed);
    ReadShrapnelTimeInfo(pFile, &gPed_spurt_min_max_time);
    scaling_factor = GetAScalar(pFile);
    index = GetAnInt(pFile);
    GetThreeInts(pFile, &r, &g, &b);
    GetAString(pFile, model_name);
    gPed_spurt_model = BrModelFind(model_name);
    if (gPed_spurt_model == NULL) {
        FatalError(kFatalError_CannotFindGibletModel_S, model_name);
    }
    ScaleModel(gPed_spurt_model, scaling_factor);
    gPed_spurt_model->faces[0].material->index_base = (tU8)index;
    gPed_spurt_model->faces[0].material->index_range = 1;
    gPed_spurt_model->faces[0].material->colour = BR_COLOUR_RGB(r, g, b);
    BrMaterialUpdate(gPed_spurt_model->faces[0].material, BR_MATU_ALL);
}

// ReadSettingsFile

// InitOtherPedStuff

// FUNCTION: CARMA2_HW 0x004cb630
// FUNCTION: CARMA2_SW 0x004c7d30
// FUNCTION: CARMA2_CHEAT 0x004d1170
void C2_HOOK_FASTCALL InitNapalmNolts(void) {
    int i;
    int j;

    C2_HOOK_BUG_ON(REC2_ASIZE(gNapalm_bolt_texture_names) != 7);
    C2_HOOK_BUG_ON(REC2_ASIZE(gNapalm_bolt_materials) != REC2_ASIZE(gNapalm_bolt_texture_names));
    C2_HOOK_BUG_ON(REC2_ASIZE(gNapalm_bolt_models) != REC2_ASIZE(gNapalm_bolt_texture_names));
    C2_HOOK_BUG_ON(REC2_ASIZE(gNapalm_bolts[0].actors) != REC2_ASIZE(gNapalm_bolt_texture_names));
    C2_HOOK_BUG_ON(REC2_ASIZE(gNapalm_bolts) != 5);
    C2_HOOK_BUG_ON(sizeof(tNapalm_bolt) != 0x6c);

    for (i = 0; i < (int)REC2_ASIZE(gNapalm_bolt_materials); i++) {
        gNapalm_bolt_models[i] = BrModelAllocate(NULL, 4, 2);
        gNapalm_bolt_models[i]->faces[0].vertices[0] = 0;
        gNapalm_bolt_models[i]->faces[0].vertices[1] = 2;
        gNapalm_bolt_models[i]->faces[0].vertices[2] = 1;
        gNapalm_bolt_models[i]->faces[0].material = NULL;
        gNapalm_bolt_models[i]->faces[0].smoothing = 1;
        gNapalm_bolt_models[i]->faces[1].vertices[0] = 0;
        gNapalm_bolt_models[i]->faces[1].vertices[1] = 3;
        gNapalm_bolt_models[i]->faces[1].vertices[2] = 2;
        gNapalm_bolt_models[i]->faces[1].material = NULL;
        gNapalm_bolt_models[i]->faces[1].smoothing = 1;
        BrVector3Set(&gNapalm_bolt_models[i]->vertices[0].p, -0.5f, -0.5f, 0.0f);
        BrVector2Set(&gNapalm_bolt_models[i]->vertices[0].map, 0.0f, 1.0f);
        BrVector3Set(&gNapalm_bolt_models[i]->vertices[1].p, -0.5f, 0.5f, 0.0f);
        BrVector2Set(&gNapalm_bolt_models[i]->vertices[1].map, 0.0f, 0.0f);
        BrVector3Set(&gNapalm_bolt_models[i]->vertices[2].p, 0.5f, 0.5f, 0.0f);
        BrVector2Set(&gNapalm_bolt_models[i]->vertices[2].map, 1.0f, 0.0f);
        BrVector3Set(&gNapalm_bolt_models[i]->vertices[3].p, 0.5f, -0.5f, 0.0f);
        BrVector2Set(&gNapalm_bolt_models[i]->vertices[3].map, 1.0f, 1.0f);
        BrModelAdd(gNapalm_bolt_models[i]);
        gNapalm_bolt_materials[i] = BrMaterialAllocate("BURN!");
        gNapalm_bolt_materials[i]->flags &= ~BR_MATF_LIGHT;
        gNapalm_bolt_materials[i]->flags |= BR_MATF_ALWAYS_VISIBLE;
        gNapalm_bolt_materials[i]->colour_map = BrMapFind(gNapalm_bolt_texture_names[i]);
        if (gNapalm_bolt_materials[i]->colour_map == NULL) {
            FatalError(kFatalError_CantFindPedTexture_S, gNapalm_bolt_texture_names[i]);
        }
#ifdef REC2_HW
        GlorifyMaterial(&gNapalm_bolt_materials[i], 1, kRendererShadingType_Diffuse2);
#endif
        BrMaterialAdd(gNapalm_bolt_materials[i]);
    }
    for (i = 0; i < (int)REC2_ASIZE(gNapalm_bolts); i++) {
        gNapalm_bolts[i].ped = NULL;
        for (j = 0; j < (int)REC2_ASIZE(gNapalm_bolts[i].actors); j++) {
            gNapalm_bolts[i].actors[j] = BrActorAllocate(BR_ACTOR_MODEL, NULL);
            gNapalm_bolts[i].actors[j]->material = gNapalm_bolt_materials[j];
            gNapalm_bolts[i].actors[j]->model = gNapalm_bolt_models[j];
            gNapalm_bolts[i].actors[j]->render_style = BR_RSTYLE_NONE;
            BrActorAdd(gNon_track_actor, gNapalm_bolts[i].actors[j]);
        }
    }
}

// STUB: CARMA2_HW 0x004cadc0
// STUB: CARMA2_SW 0x004c74f0
// STUB: CARMA2_CHEAT 0x004d0900
void C2_HOOK_FASTCALL InitPolyPedSystem(void) {
    NOT_IMPLEMENTED();
}

inline void C2_HOOK_FASTCALL DisposePedSpawnSpec(void) {
    int i;

    for (i = 0; i < gCount_race_pedestrian_specs; i++) {
        if (gRace_pedestrian_specs[i].exclusion.exclusion_materials != NULL) {
            BrMemFree(gRace_pedestrian_specs[i].exclusion.exclusion_materials);
        }
        if (gRace_pedestrian_specs[i].exclusion.exception_materials != NULL) {
            BrMemFree(gRace_pedestrian_specs[i].exclusion.exception_materials);
        }
    }
    if (gRace_pedestrian_specs != NULL) {
        BrMemFree(gRace_pedestrian_specs);
    }
}

inline void C2_HOOK_FASTCALL DisposeCharacterInstances(void) {
    int i;

    for (i = 0; i < gPed_count; i++) {
        DisposeCharacterInstance(gPedestrian_array[i].character);
    }
}

// FUNCTION: CARMA2_HW 0x004cb8d0
// FUNCTION: CARMA2_SW 0x004c7fd0
// FUNCTION: CARMA2_CHEAT 0x004d1410
void C2_HOOK_FASTCALL DisposePedStuff(void) {

    DisposeAllBonerData();
    DisposeCharacterInstances();
    ClearOutStorageSpace(&gPedStorage);
    if (gPedestrian_array != NULL) {
        BrMemFree(gPedestrian_array);
    }
    DisposePedSpawnSpec();
}

// FUNCTION: CARMA2_HW 0x004cb980
// FUNCTION: CARMA2_SW 0x004c8080
// FUNCTION: CARMA2_CHEAT 0x004d14c0
FILE* C2_HOOK_FASTCALL BonerOpenCharacterForm(const char* pName) {
    tPath_name path;

    PathCat(path, gApplication_path, gPedsFolder);
    PathCat(path, path, "FORMS");
    PathCat(path, path, pName);
    strcat(path, ".TXT");
    return DRfopen(path, "rt");
}

// FUNCTION: CARMA2_HW 0x004cba10
// FUNCTION: CARMA2_SW 0x004c8110
// FUNCTION: CARMA2_CHEAT 0x004d1550
FILE* C2_HOOK_FASTCALL BonerOpenDefaultMoves(const char* pName) {
    tPath_name path;

    PathCat(path, gApplication_path, gPedsFolder);
    PathCat(path, path, "MOVES");
    PathCat(path, path, pName);
    strcat(path, ".TXT");
    return DRfopen(path, "rt");
}

// FUNCTION: CARMA2_HW 0x004cbaa0
// FUNCTION: CARMA2_SW 0x004c81a0
// FUNCTION: CARMA2_CHEAT 0x004d15e0
FILE* C2_HOOK_FASTCALL BonerOpenPersonality(const char* pName) {
    tPath_name path;

    PathCat(path, gApplication_path, gPedsFolder);
    PathCat(path, path, "PEEPS");
    PathCat(path, path, pName);
    gTwtPeds = OpenPackFileAndSetTiffLoading(path);
    PathCat(path, path, pName);
    strcat(path, ".TXT");
    return DRfopen(path, "rt");
}

// FUNCTION: CARMA2_HW 0x004cbb50
// FUNCTION: CARMA2_SW 0x004c8250
// FUNCTION: CARMA2_CHEAT 0x004d1690
FILE* C2_HOOK_FASTCALL BonerOpenMoves(const char* pName) {
    tPath_name path;

    PathCat(path, gApplication_path, gPedsFolder);
    PathCat(path, path, "MOVES");
    PathCat(path, path, pName);
    return DRfopen(path, "rb");
}

// FUNCTION: CARMA2_HW 0x004cbbb0
// FUNCTION: CARMA2_SW 0x004c82b0
// FUNCTION: CARMA2_CHEAT 0x004d16f0
FILE* C2_HOOK_FASTCALL BonerOpenRemaps(const char* pFile_name) {
    tPath_name path;

    PathCat(path, gApplication_path, gPedsFolder);
    PathCat(path, path, "REMAPS");
    PathCat(path, path, pFile_name);
    return DRfopen(path, "rb");
}

// FUNCTION: CARMA2_HW 0x004cbc10
// FUNCTION: CARMA2_SW 0x004c8310
// FUNCTION: CARMA2_CHEAT 0x004d1750
void C2_HOOK_FASTCALL BonerReadPersonalityModels(const char* pName) {
    tPath_name path;

    PathCat(path, gApplication_path, gPedsFolder);
    PathCat(path, path, "PEEPS");
    PathCat(path, path, pName);
    DisallowDuplicates();
    LoadAllStuffInDirectory(&gPedStorage, path, kRendererShadingType_Diffuse1);
    AllowDuplicates();
}

// FUNCTION: CARMA2_HW 0x004cbc70
// FUNCTION: CARMA2_SW 0x004c8370
// FUNCTION: CARMA2_CHEAT 0x004d17b0
void C2_HOOK_FASTCALL MakeActorRenderable(br_actor* pActor, int pBone_index, tPed_character_instance* pCharacter) {
    C2_HOOK_BUG_ON(REC2_ASIZE(gPow2_array) != 32);

    if (pActor->parent == NULL && (pBone_index == 0 || (pCharacter->field_0xc & gPow2_array[pBone_index]) != 0)) {
        BrActorAdd(gNon_track_actor, pActor);
    }
}

// FUNCTION: CARMA2_HW 0x004cbca0
// FUNCTION: CARMA2_SW 0x004c83a0
// FUNCTION: CARMA2_CHEAT 0x004d17e0
void C2_HOOK_FASTCALL StopActorBeingRenderable(br_actor* pActor) {

    if (pActor->parent != NULL) {
        BrActorRemove(pActor);
    }
}

// FUNCTION: CARMA2_HW 0x004cbcc0
// FUNCTION: CARMA2_SW 0x004c83c0
// FUNCTION: CARMA2_CHEAT 0x004d1800
int C2_HOOK_FASTCALL IsActorRenderworthy(br_actor* pActor) {
    if (pActor->parent != NULL) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x004cc2c0
// FUNCTION: CARMA2_SW 0x004c89c0
// FUNCTION: CARMA2_CHEAT 0x004d1e30
void C2_HOOK_FASTCALL SetPedXZDirection(tPedestrian* pPed, br_vector3* pDir, float pSpeed, tU32 pTime) {
    tPed_face_cache_0x34* face_cache;
    br_vector3 side;
    br_vector3 dir;
    br_scalar length;
    br_scalar turn_time;

    face_cache = pPed->field_0x0c->field_0xb0;
    if (face_cache == NULL || face_cache->field_0x30 == NULL) {
        return;
    }
    DRVector3SafeCross(&side, &y_unit_vector, pDir);
    DRVector3SafeCross(&dir, &side, &face_cache->field_0x30->normal);
    length = BrVector3Length(&dir);
    if (length > 2.3841858e-07f) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
        length = 1.0 / length;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        BrVector3Scale(&dir, &dir, length);
    } else {
        BrVector3Set(&dir, 1.0f, 0.0f, 0.0f);
    }
    if (pPed->field_0x0c->field_0x6c == 0 || BrVector3Dot(&pPed->field_0x0c->field_0x48, &dir) <= .95) {
        pPed->field_0x0c->field_0x48.v[0] = dir.v[0];
        pPed->field_0x0c->field_0x48.v[1] = dir.v[1];
        pPed->field_0x0c->field_0x48.v[2] = dir.v[2];
        if (pSpeed != 0.0f) {
            pPed->field_0x0c->field_0x54.v[0] = pPed->field_0x0c->field_0x48.v[0];
            pPed->field_0x0c->field_0x54.v[1] = pPed->field_0x0c->field_0x48.v[1];
            pPed->field_0x0c->field_0x54.v[2] = pPed->field_0x0c->field_0x48.v[2];
            turn_time = (tS16)pPed->character->field_0x1e * (pSpeed / BrVector3Length(&pPed->character->field_0xd8)) / 30.0f;
            if (turn_time > .5) {
                turn_time = 0.5f;
            }
            pPed->field_0x0c->field_0x6c = pTime;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'br_scalar ' to 'tU32 ', possible loss of data
#endif
            pPed->field_0x0c->field_0x70 = pTime - turn_time * -1000.0f;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
            pPed->field_0x0c->field_0x60.v[0] = pPed->character->field_0xc0.v[0];
            pPed->field_0x0c->field_0x60.v[1] = pPed->character->field_0xc0.v[1];
            pPed->field_0x0c->field_0x60.v[2] = pPed->character->field_0xc0.v[2];
        } else {
            pPed->field_0x0c->field_0x6c = 0;
            SetCharacterDirectionAR(pPed->character, &pPed->field_0x0c->field_0x48, &pPed->character->field_0xcc);
        }
    }
}

// StopPedNoise

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004cd880
// FUNCTION: CARMA2_SW 0x004c9f80
// FUNCTION: CARMA2_CHEAT 0x004d3410
void C2_HOOK_FASTCALL MakePedNoise(tPedestrian* pPed, int pArg2, int pArg3, tPhysics_object* pCollision_info) {
    tPed_personality_sound* sound;
    int sound_id;
    tS3_sound_tag tag;

    if (pPed->field_0x0c == NULL) {
        return;
    }
    if (pPed->field_0x0c->field_0x9c != 0 && pPed->field_0x0c->field_0xa0 >= 0 && DRS3SoundStillPlaying(pPed->field_0x0c->field_0x9c)) {
        if (pPed->field_0x0c->field_0xa0 == pArg2) {
            return;
        }
        if (gPed_noise_interruptible[pArg2]) {
            return;
        }
        if (!gPed_noise_interruptible[pPed->field_0x0c->field_0xa0]) {
            return;
        }
        DRS3StopSound(pPed->field_0x0c->field_0x9c);
        pPed->field_0x0c->field_0x9c = 0;
    }
    pPed->field_0x0c->field_0x20 = pArg3;
    pPed->field_0x0c->field_0xa0 = pArg2;
    sound = &pPed->character->personality->sounds->sounds[pArg2];
    sound_id = sound->sounds[IRandomBetween(0, sound->count_sounds - 1)];
    if (pCollision_info != NULL && pCollision_info->owner != NULL && pCollision_info->flags_0x238 == 1 && ((tCar_spec*)pCollision_info->owner)->driver == eDriver_local_human) {
        tag = DRS3StartSound2(gPedestrians_outlet, sound_id, pArg3 == 0, 255, 255, (int)(65536.0 / gAverage_ped_scale), 0x10000);
    } else {
        tag = DRS3StartSound3D(gPedestrians_outlet, sound_id, &pPed->pos, &gZero_v__car, pArg3 == 0, 255, (int)(65536.0 / gAverage_ped_scale), 0x10000);
    }
    pPed->field_0x0c->field_0x9c = tag;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004cbcd0
// FUNCTION: CARMA2_SW 0x004c83d0
// FUNCTION: CARMA2_CHEAT 0x004d1810
void C2_HOOK_FASTCALL SetPedMove(tPedestrian* pPed, int pMove_action, int pWalk_speed_factor, int pArg4, int pArg5, tU32 pTime, tPed_action pAction) {
    tPed_action original_action;
    int original_move_id;
    int original_field_0x1e;
    int original_field_0x1c;
    br_vector3 original_pos;
    br_matrix34* character_matrix;
    int new_move_lut_id;
    int i = 0;

    C2_HOOK_BUG_ON(REC2_ASIZE(gPed_move_fsm) != 118);
    C2_HOOK_BUG_ON(REC2_ASIZE(gPed_move_fsm[0]) != 7);

    original_action = pPed->action;
    original_move_id = GetCurrentPedMoveId(pPed->character);
    original_field_0x1e = (tS16)pPed->character->field_0x1e;
    original_field_0x1c = pPed->character->field_0x1c;
    character_matrix = GetCharacterMatrixPtr(pPed->character);
    BrVector3Copy(&original_pos, (br_vector3*)character_matrix->m[3]);
    if ((int)pAction >= 0 && pMove_action >= 0 && pPed->action != ePed_action_dead) {
        pPed->action = pAction;
    }
    if (gDrunk_pedestrians) {
        new_move_lut_id = 4;
    } else if (gDancing_peds) {
        new_move_lut_id = 3;
    } else if (gPanicking_peds) {
        new_move_lut_id = 5;
    } else if (pPed->character->field_0xc & gPow2_array[3]) {
        new_move_lut_id = 1;
    } else if (pPed->character->field_0xc & gPow2_array[5]) {
        new_move_lut_id = 2;
    } else {
        new_move_lut_id = 0;
    }
    if (new_move_lut_id != 0) {
        pMove_action = gPed_move_fsm[pMove_action][new_move_lut_id + 1];
    }
    if (pMove_action == 112 || pMove_action == 31 || pMove_action == 111) {
        pPed->action = ePed_action_running;
    }
    if (pPed->field_0x0c != NULL && pMove_action != 112 && pMove_action != 31
            && pMove_action != 40 && pMove_action != 41 && pMove_action != 42) {
        pPed->field_0x0c->field_0x80 = 0;
    }
    for (; i < 10; i++) {
        int move_result;
        float speed;

        if (gPedestrian_speed_factor != 0.f) {
            speed = (float)pWalk_speed_factor / gPedestrian_speed_factor;
        } else {
            speed = (float)pWalk_speed_factor;
        }
        move_result = SetCharacterMove(pPed->character, pMove_action, speed, pArg4, pArg5, pTime);
        if (move_result == 2) {
            pMove_action = gPed_move_fsm[pMove_action][1];
            if (pMove_action <= -2) {
                char buffer[256];

                sprintf(buffer, "%d", pMove_action);
                FatalError(pMove_action == -2 ? kFatalError_CoreMoveMissingFor_SS : kFatalError_BadMoveAttemptedFor_SS,
                    buffer, pPed->character->personality->name);
            }
        }
        if (pMove_action == -1 || move_result != 2) {
            break;
        }
    }
    if (i >= 10) {
        char buffer[256];

        sprintf(buffer, "%d", pMove_action);
        FatalError(kFatalError_CyclicMoveDefinitionFor_SS, buffer, pPed->character->personality->name);
    }
    PipeSinglePedMove(pPed, (tS16)original_field_0x1c, (tS16)original_move_id,
        (tS16)pMove_action, (float)original_field_0x1e, (float)pWalk_speed_factor, pArg5, pArg4,
        &original_pos, (br_vector3*)character_matrix->m[3], original_action, pPed->action, &pPed->character->field_0x8c);
#ifdef REC2_CHEAT
    if (pPed->action == ePed_action_impacting && GetCurrentPedMoveId(pPed->character) == 0x29) {
        PDFatalError("Earwig alert! (My uncle has some spam.)");
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004cc660
// FUNCTION: CARMA2_SW 0x004c8d60
// FUNCTION: CARMA2_CHEAT 0x004d21d0
void C2_HOOK_FASTCALL StartPedRunning(tPedestrian* pPed, tU32 pTime, int pArg3) {

    if (!(pPed->character->field_0xc & gPow2_array[3])
        && !(pPed->character->field_0xc & gPow2_array[5])
        && pPed->field_0x0c != NULL) {
        pPed->field_0x0c->field_0x80 = 100;
        pPed->field_0x0c->field_0xb8 = 0.09f;
        SetPedMove(pPed, pArg3 ? 40 : 41, pPed->field_0x0c->field_0x80, 0, 0, pTime, ePed_action_running);
    } else {
        SetPedMove(pPed, pArg3 ? 40 : 41, -1, 0, 0, pTime, ePed_action_running);
    }
}

// AcceleratePed

// MungePedHeadAnim

inline void C2_HOOK_FASTCALL SetPedHeadAnim(tPedestrian* pPed, const tPed_anim_seq* pSeq, tU32 pTime) {

    if (pPed->hit_points > 0 && pPed->field_0x0c != NULL) {
        pPed->field_0x0c->field_0x1c = pSeq;
        pPed->field_0x0c->field_0x78 = pTime;
        pPed->field_0x0c->field_0x1a = 0;
        SetCharacterBoneModelAR(pPed->character, pPed->character->personality->form->index_head_bone, pPed->field_0x0c->field_0x1c->poses[0], 0);
    }
}

inline void C2_HOOK_FASTCALL ClearPedHeadAnim(tPedestrian* pPed) {

    if (pPed->field_0x0c != NULL) {
        pPed->field_0x0c->field_0x1c = NULL;
    }
}

// ScarePedestrian

// PedAnimCausesMovement

inline void C2_HOOK_FASTCALL StopSmoothTurning(tPedestrian* pPed) {

    pPed->field_0x0c->field_0x6c = 0;
}

// SetKnockedOverMove

// DoPostElectricution

// CBMoveCompleted

// FUNCTION: CARMA2_HW 0x004cc900
// FUNCTION: CARMA2_SW 0x004c9000
// FUNCTION: CARMA2_CHEAT 0x004d2470
void C2_HOOK_FASTCALL CBLoadForm(tPed_form* pPed_form, FILE* pF) {

    C2_HOOK_BUG_ON(REC2_ASIZE(gForm_non_humanoid_names) != 1);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_form, non_humanoid, 0x4c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_form, index_head_bone, 0x4d);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_form, axis_when_lying_down_A, 0x4e);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_form, axis_when_lying_down_B, 0x4f);

    /* Other stuff */

    pPed_form->non_humanoid = GetALineAndInterpretCommand(pF, gForm_non_humanoid_names, REC2_ASIZE(gForm_non_humanoid_names)) == 0;

    /* Index of head bone */
    pPed_form->index_head_bone = (tS8)GetAnInt(pF);

    /* Direction axis when lying down (A) */
    pPed_form->axis_when_lying_down_A = (tS8)GetAnInt(pF);

    /* Direction axis when lying down (B) */
    pPed_form->axis_when_lying_down_B = (tS8)GetAnInt(pF);
}

// FUNCTION: CARMA2_HW 0x004cc940
// FUNCTION: CARMA2_SW 0x004c9040
// FUNCTION: CARMA2_CHEAT 0x004d24b0
void C2_HOOK_FASTCALL CBDisposeForm(tPed_form* pForm) {
}

// FUNCTION: CARMA2_HW 0x004cc950
// FUNCTION: CARMA2_SW 0x004c9050
// FUNCTION: CARMA2_CHEAT 0x004d24c0
void C2_HOOK_FASTCALL CBLoadPersonality(tPed_personality* pPersonality, FILE* pF) {
    char s[256];
    tPath_name path;
    FILE* sound_f;
    tPed_personality_sounds* sounds;
    int i;
    int j;

    C2_HOOK_BUG_ON(sizeof(tPed_personality_sounds) != 0x84);
    C2_HOOK_BUG_ON(REC2_ASIZE(sounds->sounds) != 11);

    GetAString(pF, s);
    PathCat(path, gApplication_path, gPedsFolder);
    PathCat(path, path, "SOUND");
    PathCat(path, path, s);
    sound_f = DRfopen(path, "rt");
    if (sound_f == NULL) {
        FatalError(kFatalError_CannotOpenPedFile_S, s);
    }

    sounds = BrMemAllocate(sizeof(*sounds), kMem_misc_poly_ped);
    pPersonality->sounds = sounds;
    for (i = 0; i < REC2_ASIZE(sounds->sounds); i++) {
        sounds->sounds[i].count_sounds = (tU16)GetAnInt(sound_f);
        for (j = 0; j < sounds->sounds[i].count_sounds; j++) {
            sounds->sounds[i].sounds[j] = (tU16)LoadSingleSound(&gPedStorage, GetAnInt(sound_f));
        }
    }
    PFfclose(sound_f);

    pPersonality->jump_height = 0.f;
    if (!PFfeof(pF)) {
        GetAString(pF, s);
        if (DRStricmp(s, "JUMPHEIGHT") == 0) {
            pPersonality->jump_height = GetAScalar(pF);
        }
    }
    ClosePackFileAndSetTiffLoading(gTwtPeds);
}

// FUNCTION: CARMA2_HW 0x004ccaa0
// FUNCTION: CARMA2_SW 0x004c91a0
// FUNCTION: CARMA2_CHEAT 0x004d2610
void C2_HOOK_FASTCALL CBDisposePersonality(tPed_personality* pPersonality) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_personality, sounds, 0x64);

    BrMemFree(pPersonality->sounds);
}

// FUNCTION: CARMA2_HW 0x004ccab0
// FUNCTION: CARMA2_SW 0x004c91b0
// FUNCTION: CARMA2_CHEAT 0x004d2620
void C2_HOOK_FASTCALL CBFillInObject(tPhysics_object* pObject, undefined4 pType) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x1a0, 0x1a0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x1a4, 0x1a4);

    if (pType == 5) {
        pObject->field_0x1a0 = 0x40000;
        pObject->field_0x1a4 = 0x50000;
    } else {
        pObject->field_0x1a0 = 0x10000;
        pObject->field_0x1a4 = 0x50000;
    }
}

// FUNCTION: CARMA2_HW 0x004ccb10
// FUNCTION: CARMA2_SW 0x004c9210
// FUNCTION: CARMA2_CHEAT 0x004d2680
void C2_HOOK_FASTCALL DoGibShower(tU32 pId, tU32 pTime, unsigned int pSeed, float pForce, int pStart_size, br_vector3* pPosition, br_vector3* pAlternate_position, br_vector3* pImpactee_velocity) {
    int seed;
    int count;
    int i;
    int j;
    tPed_giblet_size_spec* size;
    tSmash_vertex* fragment;
    br_scalar scale;

    seed = rand();
    srand(pSeed);
    for (j = pStart_size, size = &gGiblet_sizes[pStart_size]; j < gGiblet_size_count; j++, size++) {
        if (pForce >= size->min_force) {
            count = (int)((pForce - size->min_force) / size->instance_force + 1.f);
            if (count > size->max_count) {
                count = size->max_count;
            }
            for (i = 0; i < count; i++) {
                fragment = FindShrapnelFragment(size->models[IRandomBetween(0, size->model_count - 1)], pId, 2);
                if (fragment == NULL) {
                    break;
                }
                scale = SetInitPosition(fragment->actor, &gGiblet_initial_position, NULL, pPosition, pAlternate_position, NULL, NULL, NULL);
                SetShrapnelFragment(fragment, &gGiblet_initial_speed, pImpactee_velocity, scale, &gGiblet_min_max_time, pTime, &gZero_vector__smash, NULL, NULL);
            }
        }
    }
    srand(seed);
}

// FUNCTION: CARMA2_HW 0x004ccae0
// FUNCTION: CARMA2_SW 0x004c91e0
// FUNCTION: CARMA2_CHEAT 0x004d2650
void C2_HOOK_FASTCALL PedApplyGibShower(tU32 pId, tU32 pTime, unsigned int pSeed, float pForce, int pStart_size, br_vector3* pPosition, br_vector3* pAlternate_position, br_vector3* pImpactee_velocity) {

    DoGibShower(pId, pTime, pSeed, pForce, pStart_size, pPosition, pAlternate_position, pImpactee_velocity);
}

// FUNCTION: CARMA2_HW 0x004ccc40
// FUNCTION: CARMA2_SW 0x004c9340
// FUNCTION: CARMA2_CHEAT 0x004d27b0
void C2_HOOK_FASTCALL PedUndoGibShower(tU32 pCurrent_time, tU32 pId, tU32 pTime, unsigned int pSeed, float pForce, int pStart_size, br_vector3* pPosition, br_vector3* pAlternate_position, br_vector3* pImpactee_velocity) {
    int i;
    tSmash_vertex* fragment;
    float delta_time;

    DoGibShower(pId, pTime, pSeed, pForce, pStart_size, pPosition, pAlternate_position, pImpactee_velocity);
    delta_time = (float)(tS32)(pCurrent_time - pTime);
    for (i = 0, fragment = gSmash_glass_fragments; i < REC2_ASIZE(gSmash_glass_fragments); i++, fragment++) {
        if (fragment->end_time != 0 && fragment->field_0x18 == pId) {
            fragment->field_0x34 = 0;
            DoFragMovement(fragment, GetTotalTime(), delta_time);
            fragment->field_0x34 = 1;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ccff0
// FUNCTION: CARMA2_SW 0x004c96f0
// FUNCTION: CARMA2_CHEAT 0x004d2b60
void C2_HOOK_FASTCALL DoGiblets(tPedestrian* pPed, tPhysics_object* pObject, tPhysics_object* pOther_object, float pForce, br_vector3* pPos, int pStart_size) {
    tU32 time;
    unsigned int seed;
    tPhysics_object* object;
    br_vector3 v;

    if (gGoreLevel > 0) {
        time = GetTotalTime();
        if (pForce > .5) {
            Explode(&gPed_large_blood_cloud, GetCharacterActorPtr(pPed->character), &pPed->character->personality->bb, &pObject->cmpos);
        } else if (pForce > .25) {
            Explode(&gPed_medium_blood_cloud, GetCharacterActorPtr(pPed->character), &pPed->character->personality->bb, &pObject->cmpos);
        } else if (pForce > .05) {
            Explode(&gPed_explosion_small_blood_cloud, GetCharacterActorPtr(pPed->character), &pPed->character->personality->bb, &pObject->cmpos);
        }
        seed = (int)pPos->v[2] ^ (int)pPos->v[1] ^ time ^ (uintptr_t)pOther_object ^ (uintptr_t)pPed ^ (int)pPos->v[0];
        if (pOther_object != NULL) {
            object = pOther_object;
        } else {
            object = pObject;
        }
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
        BrVector3Scale(&v, &object->v, 6.9);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        DoGibShower(gNext_gib_shower_id, time, seed, pForce, pStart_size, &pPed->pos, pPos, &v);
        PipeSingleGibShower(gNext_gib_shower_id, time, seed, pForce, pStart_size, &pPed->pos, pPos, &v);
        gNext_gib_shower_id--;
    }
}

void C2_HOOK_FASTCALL DoBloodSpurt(tU32 pId, tU32 pTime, unsigned int pSeed, br_vector3* pPosition, br_vector3* pImpactee_velocity, br_vector3* pNormal) {
    int seed;
    int i;
    tSmash_vertex* fragment;
    br_scalar scale;

    seed = rand();
    srand(pSeed);
    for (i = 0; i < gPed_spurty_lumps_count; i++) {
        fragment = FindShrapnelFragment(gPed_spurt_model, pId, 1);
        if (fragment == NULL) {
            break;
        }
        scale = SetInitPosition(fragment->actor, &gPed_spurt_initial_position, NULL, pPosition, pPosition, NULL, NULL, NULL);
        SetShrapnelFragment(fragment, &gPed_spurt_initial_speed, pImpactee_velocity, scale, &gPed_spurt_min_max_time, pTime, pNormal, NULL, NULL);
    }
    srand(seed);
}

// FUNCTION: CARMA2_HW 0x004d5820
// FUNCTION: CARMA2_SW 0x004d1f10
// FUNCTION: CARMA2_CHEAT 0x004db3e0
void C2_HOOK_FASTCALL DoSpurt(br_matrix34* pMat, br_vector3* pPos, br_vector3* pNormal, br_vector3* pVelocity) {
    tU32 time;
    unsigned int seed;
    br_vector3 pos;
    br_vector3 normal;
    br_vector3 velocity;

    time = GetTotalTime();
    BrMatrix34ApplyP(&pos, pPos, pMat);
    BrMatrix34ApplyV(&normal, pNormal, pMat);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
    BrVector3Scale(&velocity, pVelocity, 6.9);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    seed = (int)pos.v[0] ^ (int)pos.v[1] ^ (int)pos.v[2] ^ time;
    DoBloodSpurt(gNext_blood_spurt_id, time, seed, &pos, &velocity, &normal);
    PipeSingleBloodSpurt(gNext_blood_spurt_id, time, seed, &pos, &velocity, &normal);
    gNext_blood_spurt_id--;
}

// FUNCTION: CARMA2_HW 0x004cccc0
// FUNCTION: CARMA2_SW 0x004c93c0
// FUNCTION: CARMA2_CHEAT 0x004d2830
void C2_HOOK_FASTCALL PedApplyBloodSpurt(tU32 pId, tU32 pTime, unsigned int pSeed, br_vector3* pPosition, br_vector3* pImpactee_velocity, br_vector3* pNormal) {

    DoBloodSpurt(pId, pTime, pSeed, pPosition, pImpactee_velocity, pNormal);
}

// FUNCTION: CARMA2_HW 0x004ccd70
// FUNCTION: CARMA2_SW 0x004c9470
// FUNCTION: CARMA2_CHEAT 0x004d28e0
void C2_HOOK_FASTCALL PedUndoBloodSpurt(tU32 pCurrent_time, tU32 pId, tU32 pTime, unsigned int pSeed, br_vector3* pPosition, br_vector3* pImpactee_velocity, br_vector3* pNormal) {
    int i;
    tSmash_vertex* fragment;
    float delta_time;

    DoBloodSpurt(pId, pTime, pSeed, pPosition, pImpactee_velocity, pNormal);
    delta_time = (float)(tS32)(pCurrent_time - pTime);
    for (i = 0, fragment = gSmash_glass_fragments; i < REC2_ASIZE(gSmash_glass_fragments); i++, fragment++) {
        if (fragment->end_time != 0 && fragment->field_0x18 == pId) {
            fragment->field_0x34 = 0;
            DoFragMovement(fragment, GetTotalTime(), delta_time);
            fragment->field_0x34 = 1;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004cd160
// FUNCTION: CARMA2_SW 0x004c9860
// FUNCTION: CARMA2_CHEAT 0x004d2cd0
void C2_HOOK_FASTCALL OneLessPed(tPedestrian* pPed) {
    tS16 flags;

    flags = pPed->flags & 0x100;
    if (flags == 0) {
        pPed->flags |= 0x100;
        if (gCurrent_race.race_spec->race_type == kRaceType_Carma1 && ++gCount_killed_peds >= gPed_count) {
            NewTextHeadupSlot(4, 0, 5000, -4, GetMiscString(eMiscString_every_pedestrian_killed));
            RaceCompleted(eRace_over_1);
            return;
        }
        if (gCurrent_race.race_spec->race_type == kRaceType_Peds) {
            flags = pPed->flags & 0x200;
            if (flags != 0 && ++gCount_killed_peds >= gTotal_count_smash_peds) {
                RaceCompleted(eRace_over_1);
                return;
            }
        }
        if (gCurrent_race.race_spec->race_type == kRaceType_SmashNPed) {
            flags = pPed->flags & 0x200;
            if (flags != 0) {
                AccumulateRuntimeVariable(gCurrent_race.race_spec->options.smash_and_peds.var_smash_number, 1);
                if (GetRuntimeVariable(gCurrent_race.race_spec->options.smash_and_peds.var_smash_number) >= gCurrent_race.race_spec->options.smash_and_peds.var_smash_target) {
                    RaceCompleted(eRace_over_3);
                }
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004cd260
// FUNCTION: CARMA2_SW 0x004c9960
// FUNCTION: CARMA2_CHEAT 0x004d2dd0
void C2_HOOK_FASTCALL ScoreForKilledPedestrian(tPedestrian* pPed, float pHeight) {
    tU32 the_time;
    tCar_spec* car;
    tPhysics_object* ped_object;
    br_vector3 offset;
    br_vector3 local_offset;
    tU16 flags;
    int amount;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPedestrian, field_0x30, 0x30);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x1b4, 0x1b4);
    C2_HOOK_STATIC_ASSERT_STRUCT_MEMBER_SIZE(tPhysics_object, field_0x1b4, 12);

    the_time = GetTotalTime();
    pPed->hit_points = 0;
    if (pPed->action != ePed_action_dead) {
        PipeSinglePedMove(pPed, -1, -1, -1, 0.0f, 0.0f, 0, 0, NULL, NULL, pPed->action, ePed_action_dead, NULL);
        pPed->action = ePed_action_dead;
    }
#ifdef REC2_CHEAT
    if (pPed->action == ePed_action_walking || pPed->action == ePed_action_running) {
        PDFatalError("*** PED SYNCH MISMATCH - TELL BATWICK NOW!!!! ***");
    }
#endif
    pPed->field_0x30 = the_time;
    if (pPed->field_0x0c == NULL) {
        return;
    }
    car = pPed->field_0x0c->field_0xc0;
    if (car == NULL || car->driver != eDriver_local_human) {
        return;
    }
    if (the_time - gDAT_006a0418 <= 1000) {
        if (gPed_score_multiplier < 10) {
            gPed_score_multiplier++;
        }
    } else {
        gPed_score_multiplier = 1;
    }
    gDAT_006a0418 = the_time;
    amount = gPed_points[gProgram_state.skill_level] * gPed_score_multiplier;
    ped_object = pPed->character->personality->form->simple_physicing[(tS8)pPed->character->field_0x5].collision_info;
    BrVector3Sub(&offset, &pPed->pos, &car->pos);
    BrMatrix34TApplyV(&local_offset, &offset, &car->collision_info->actor->t.t.mat);
    flags = pPed->field_0x0c->field_0x2e;
    if (flags & 0x10) {
        amount *= 20;
        PratcamEvent(30);
        DoFancyHeadup(32);
    } else if (flags & 0x8) {
        amount *= 5;
        PratcamEvent(30);
        DoFancyHeadup(31);
    } else if (flags & 0x40) {
        amount *= 2;
        PratcamEvent(30);
        DoFancyHeadup(2);
    } else if (flags & 0x1) {
        amount *= 4;
        PratcamEvent(30);
        DoFancyHeadup(17);
    } else if (flags & 0x20) {
        amount *= 2;
        PratcamEvent(30);
        DoFancyHeadup(30);
    } else if ((pHeight == 0.0f
                    && ((float)fabs(car->collision_info->omega.v[0]) > 5.0f
                        || (float)fabs(car->collision_info->omega.v[2]) > 5.0f
                        || car->collision_info->actor->t.t.mat.m[1][1] < 0.1f
                        || car->collision_info->actor->t.t.mat.m[3][1] - pPed->pos.v[1] > 0.05f))
            || pPed->field_0x0c->field_0x98 > 0) {
        amount *= 4;
        PratcamEvent(30);
        DoFancyHeadup(3);
    } else if (pHeight > 1.0) {
        amount *= 2;
        DoFancyHeadup(6);
        PratcamEvent(30);
    } else {
        if (ped_object == NULL
                || (BrVector3LengthSquared(&ped_object->v) < 2.0
                    && BrVector3LengthSquared(&ped_object->field_0x1b4) < 2.0)) {
            if (pHeight == 0.0f
                    && (((float)fabs(local_offset.v[0]) / (float)fabs(local_offset.v[2]) >= 0.5
                            && ((float)fabs(car->collision_info->velocity_car_space.v[0]) > (float)fabs(car->collision_info->velocity_car_space.v[2])
                                || (float)fabs(car->collision_info->omega.v[1] / car->collision_info->velocity_car_space.v[2]) > 600.0f))
                        || (local_offset.v[2] > 0.0f && car->collision_info->velocity_car_space.v[2] > 0.0f))) {
                amount *= 2;
                DoFancyHeadup(2);
            } else if (gPed_score_multiplier > 1) {
                DoFancyHeadup(gPed_score_multiplier + 6);
                PratcamEvent(30);
            } else if (flags & 0x2) {
                amount *= 2;
                DoFancyHeadup(0);
                PratcamEvent(30);
            }
        } else {
            amount *= 4;
            DoFancyHeadup(5);
            PratcamEvent(30);
        }
    }
    EarnCredits(amount);
    gPed_recent_points = amount;
    gPTR_00694120 = pPed;
    AwardTime(gPed_times[gProgram_state.skill_level]);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004cce70
// FUNCTION: CARMA2_SW 0x004c9570
// FUNCTION: CARMA2_CHEAT 0x004d29e0
void C2_HOOK_FASTCALL KillPedestrian(tPedestrian* pPed, tPhysics_object* pCollision_info) {

#define ROOT_OBJECT(C) (((C)->field_0x14 & 0x1) ? (C)->personality->form->simple_physicing[(tS8)(C)->field_0x5].collision_info : GetRootObject(C))
    if ((ROOT_OBJECT(pPed->character)->last_special_volume == NULL
            || ROOT_OBJECT(pPed->character)->last_special_volume->gravity_multiplier >= 1.0f)
        && gGoreLevel > 0) {
        SetCharacterBoneModelAR(pPed->character, -1, 0, 1);
        SetCharacterBoneModelAR(pPed->character, pPed->character->personality->form->index_head_bone, 2, 1);
        ClearPedHeadAnim(pPed);
        DoGiblets(pPed, ROOT_OBJECT(pPed->character), pCollision_info, 0.4f, &pPed->pos, 1);
    }
#undef ROOT_OBJECT
    OneLessPed(pPed);
    ScoreForKilledPedestrian(pPed, 0.0f);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004cd9e0
// FUNCTION: CARMA2_SW 0x004ca0e0
// FUNCTION: CARMA2_CHEAT 0x004d3570
int C2_HOOK_FASTCALL DismemberPed(tPedestrian* pPed, int pBone_index) {
    tPed_character_instance* character;
    br_vector3 velocity;
    br_vector3 angular_velocity;
    int count;
    int result;
    int i;

    character = pPed->character;
    count = 0;
    for (i = 0; i < character->personality->form->count_bones; i++) {
        if (character->personality->form->bones[i].indices[0] == pBone_index && !(character->field_0xc & gPow2_array[i])) {
            count += DismemberPed(pPed, i);
        }
    }
    pPed->field_0x0c->field_0x23[pBone_index] = (tU8)gPed_dismember_spurting_member_count;
    if (gExploding_pedestrians) {
        BrVector3Set(&velocity,
            SRandomPosNeg(3.0f),
            SRandomBetween(0.0f, 3.0f),
            SRandomPosNeg(3.0f));
        BrVector3Add(&velocity, &character->field_0xd8, &velocity);
        BrVector3Set(&angular_velocity,
            SRandomPosNeg(20.0f),
            SRandomPosNeg(20.0f),
            SRandomPosNeg(20.0f));
        result = DismemberCharacterAR(character, pBone_index, &velocity, &angular_velocity);
        return result + count;
    } else {
        result = DismemberCharacterAR(character, pBone_index, NULL, NULL);
        return result + count;
    }
}

// FUNCTION: CARMA2_HW 0x004cd640
// FUNCTION: CARMA2_SW 0x004c9d40
// FUNCTION: CARMA2_CHEAT 0x004d31d0
int C2_HOOK_FASTCALL DamagePedestrian(tPedestrian* pPed, int pDamage, int pArg3, int pArg4, tPhysics_object* pObject) {
    tPed_form* form;
    br_scalar mass_factor;
    br_scalar damage_left;
    int count;
    int severing_damage;

    count = 0;
    form = pPed->character->personality->form;
    mass_factor = (br_scalar)(0.068 / form->simple_physicing[(tS8)pPed->character->field_0x5].collision_info->M);
    pDamage = (int)(mass_factor * mass_factor * pDamage);
    if (form->non_humanoid && (gPed_dismemberfest || gExploding_pedestrians) && pDamage < 100) {
        pDamage = 100;
    }
    damage_left = (br_scalar)pDamage;
    if (pObject != NULL && !gImmortal_peds && gGoreLevel >= 2) {
        while (1) {
            if (gPed_dismemberfest) {
                severing_damage = 5;
            } else {
                severing_damage = gPed_severing_damage;
            }
            damage_left -= severing_damage;
            if (damage_left < 0.0f || count >= 5) {
                break;
            }
            if (gExploding_pedestrians || gPed_dismemberfest || PercentageChance(gPed_severing_chance)) {
                count += DismemberPed(pPed, IRandomBetween(1, pPed->character->personality->form->count_bones - 1));
            }
        }
    }
    if (count > 4) {
        pPed->field_0x0c->field_0x2e |= 0x2;
    }
    if (pPed->hit_points <= 0) {
        if (pDamage > 2) {
            MakePedNoise(pPed, 5, 0, pObject);
        }
        return 1;
    }
    if (pPed->character->personality->form->non_humanoid && pPed->character->field_0xc) {
        pPed->hit_points = 0;
        pDamage = 0;
    }
    if (pPed->character->field_0xc & gPow2_array[pPed->character->personality->form->index_head_bone]) {
        pPed->hit_points = 0;
    } else if (pDamage >= 100) {
        pPed->hit_points = 0;
    } else {
        pPed->hit_points -= pDamage;
    }
    if (gImmortal_peds && pPed->hit_points <= 0) {
        pPed->hit_points = 1;
    }
    if (pPed->hit_points > 0) {
        if (pArg3 >= 0) {
            SetPedMove(pPed, pArg3, -1, 0, 1, GetTotalTime(), ePed_action_impacting);
        }
        MakePedNoise(pPed, 4, 0, pObject);
        return 0;
    } else {
        if (pArg4 >= 0) {
            SetPedMove(pPed, pArg4, -1, 0, 1, GetTotalTime(), ePed_action_impacting);
        }
        MakePedNoise(pPed, 1, 0, pObject);
        KillPedestrian(pPed, pObject);
        return 1;
    }
}

// FUNCTION: CARMA2_HW 0x004cdeb0
// FUNCTION: CARMA2_SW 0x004ca5b0
// FUNCTION: CARMA2_CHEAT 0x004d3a40
void C2_HOOK_FASTCALL SetLastHitter(tPedestrian* pPed, tPhysics_object* pObject) {
    tCar_spec* car;

    if (pObject == NULL || pPed->field_0x0c == NULL) {
        return;
    }
    if (pObject->owner != NULL && pObject->flags_0x238 >= 2 && pObject->flags_0x238 <= 4 && pPed->field_0x0c->field_0xc0 == NULL
            && ((tPed_character_instance*)pObject->owner)->ped != NULL && ((tPed_character_instance*)pObject->owner)->ped->field_0x0c != NULL) {
        pPed->field_0x0c->field_0xc0 = ((tPed_character_instance*)pObject->owner)->ped->field_0x0c->field_0xc0;
    }
    if ((pObject->owner != NULL && pObject->flags_0x238 == 1)
            || (pObject->flags_0x238 == 0x20 && (gMutant_tail_state == 2 || GetTotalTime() - gMutant_tail_cut_off_time < 7500))
            || pObject->flags_0x238 == 0x40
            || pObject->flags_0x238 == 0x10) {
        if (pObject->flags_0x238 == 0x40) {
            car = ((tNon_car_spec*)pObject->owner)->field_0x30;
        } else if (pObject->flags_0x238 == 0x10) {
            car = ((tDrone_spec*)pObject->owner)->field_0x5d4;
        } else {
            car = pObject->owner;
        }
        if ((car != NULL && car->driver > 5) || pObject->parent != NULL) {
            pPed->field_0x0c->field_0xc0 = car;
            if (pObject->owner != NULL && pObject->flags_0x238 == 0x20) {
                pPed->field_0x0c->field_0x2e |= 0x8;
            }
            if (pObject->owner != NULL && pObject->flags_0x238 == 0x20 && gMutant_tail_state == 1) {
                pPed->field_0x0c->field_0x2e |= 0x10;
            }
            if (pObject->flags_0x238 == 0x40) {
                pPed->field_0x0c->field_0x2e = 0x40;
            }
            if (pObject->flags_0x238 == 0x10) {
                pPed->field_0x0c->field_0x2e = 0x1;
            }
        } else if (car != NULL && pPed->field_0x0c->field_0xc0 == NULL) {
            pPed->field_0x0c->field_0xc0 = car->field_0xc8;
            pPed->field_0x0c->field_0x2e |= 0x1;
        }
    }
}

// MakePedVanish

// FUNCTION: CARMA2_HW 0x004cdc00
// FUNCTION: CARMA2_SW 0x004ca300
// FUNCTION: CARMA2_CHEAT 0x004d3790
int C2_HOOK_FASTCALL CBPassiveCollision(tPed_character_instance* pCharacter, tPhysics_object* pObject, tPhysics_object* pOther_object) {
    tU32 time;
    tPedestrian* ped;
    int was_alive;
    br_scalar mass;
    br_scalar x;
    br_scalar y;
    br_scalar z;
    br_scalar energy;
    float damage;

    time = GetTotalTime();
    ped = pCharacter->ped;
    was_alive = ped->hit_points > 0;
    if (!(ped->flags & 0x40)) {
        return 0;
    }
    ped->field_0x06++;
    if (ped->field_0x0c != NULL) {
        ped->field_0x0c->field_0x19 = 0;
    }
    StopSmoothTurning(ped);
    SetLastHitter(ped, pOther_object);
    mass = -pCharacter->personality->M;
    x = pCharacter->field_0xd8.v[0] * mass;
    y = pCharacter->field_0xd8.v[1] * mass;
    z = pCharacter->field_0xd8.v[2] * mass;
    if (pOther_object != NULL) {
        x = pOther_object->v.v[0] * pOther_object->M + x;
        y = pOther_object->v.v[1] * pOther_object->M + y;
        z = pOther_object->v.v[2] * pOther_object->M + z;
    }
    energy = x * x + y * y + z * z;
    if (pOther_object != NULL && pOther_object->owner != NULL && pOther_object->flags_0x238 == 0x20 && pOther_object->M == gMass_mutant_tail_ball) {
        energy *= 10.0f;
    }
    if (gExploding_pedestrians) {
        damage = (float)(gPed_severing_damage * 5);
    } else {
        damage = energy / gPed_max_survivable_impact * 100.0f;
    }
    DamagePedestrian(ped, (int)damage, 0x5a, energy < 10.0 ? 0x5b : 0x5c, pOther_object);
    if (ped->hit_points <= 0) {
        MakePedNoise(ped, damage > 200.0f ? 2 : 1, 0, pOther_object);
        SetPedMove(ped, 0x5e, -1, 0, 0, time, ePed_action_dead);
    } else {
        MakePedNoise(ped, damage > 66.0f ? 1 : 0, 0, pOther_object);
    }
    if (pObject->flags_0x238 == 5) {
        pObject->field_0x1a0 = 0x40000;
        pObject->field_0x1a4 = 0x40000;
    } else {
        pObject->field_0x1a0 = 0x20000;
        pObject->field_0x1a4 = 0x40000;
    }
    PipeSinglePedStatus(pCharacter->ped, -1, -1, 1, 5, pCharacter->field_0x4, pCharacter->field_0x4, pCharacter->field_0x5, pCharacter->field_0x5,
        &pCharacter->field_0xc0, &pCharacter->field_0xcc, &pCharacter->field_0x8c);
    if (was_alive) {
        if ((pOther_object != NULL && pOther_object->owner != NULL && pOther_object->flags_0x238 == 1 && ((tCar_spec*)pOther_object->owner)->driver == eDriver_local_human)
                || (pOther_object->flags_0x238 == 0x20 && (gMutant_tail_state == 2 || GetTotalTime() - gMutant_tail_cut_off_time < 7500))) {
            PipeSinglePedIncident(ped, pOther_object->actor);
        }
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x004ce050
// FUNCTION: CARMA2_SW 0x004ca750
// FUNCTION: CARMA2_CHEAT 0x004d3be0
int C2_HOOK_FASTCALL BastardIt(tPedestrian* pPed, tCar_spec* pCar, float pDistance_squared, tU32 pTime, void* pContext) {
    int i;

    pPed->field_0x0c->field_0xc0 = pCar;
    if (pCar != NULL && pCar->driver == eDriver_local_human) {
        PipeSinglePedIncident(pPed, pCar->collision_info->actor);
    }
    if (!gImmortal_peds) {
        KillPedestrian(pPed, pCar->collision_info);
        SetPedMove(pPed, 0x71, -1, 0, 1, pTime, ePed_action_dead);
    }
    for (i = 0; i < (int)REC2_ASIZE(gProximity_rays); i++) {
        if (gProximity_rays[i].start_time == 0) {
            gProximity_rays[i].start_time = GetTotalTime();
            gProximity_rays[i].car = pCar;
            gProximity_rays[i].ped = pPed;
            if (pCar != NULL && pCar->driver == eDriver_local_human) {
                DRS3StartSound(gCar_outlet, 0x157c);
            } else {
                DRS3StartSound3D(gCar_outlet, 0x157c, &pCar->pos, &gZero_v__car, 1, 255, 0x10000, 0x10000);
            }
            return 0;
        }
    }
    return 0;
}

// MungeProxRay

// FUNCTION: CARMA2_HW 0x004ce140
// FUNCTION: CARMA2_SW 0x004ca840
// FUNCTION: CARMA2_CHEAT 0x004d3cd0
int C2_HOOK_FASTCALL DoToPeds(tCar_spec* pCar, int pOnly_alive, float pRange_squared, int pCheck_visible, void* pContext, int (C2_HOOK_FASTCALL* pCallback)(tPedestrian* pPed, tCar_spec* pCar, float pDistance_squared, tU32 pTime, void* pContext)) {
    int result;
    float distance_squared;
    br_scalar t;
    br_material* material;
    tU32 time;
    br_vector3 normal;
    br_vector3 dir;
    tPedestrian* ped;
    br_vector3* pos;

    result = 0;
    if (gGhost_pedestrians) {
        return 0;
    }
    pos = &pCar->pos;
    time = GetTotalTime();
    for (ped = gPedestrians_in_sight; ped != NULL; ped = ped->next) {
        distance_squared = (pos->v[0] - ped->pos.v[0]) * (pos->v[0] - ped->pos.v[0]) + (pos->v[1] - ped->pos.v[1]) * (pos->v[1] - ped->pos.v[1]) + (pos->v[2] - ped->pos.v[2]) * (pos->v[2] - ped->pos.v[2]);
        if (!pOnly_alive || ped->hit_points > 0) {
            if (pRange_squared == 0.0f || distance_squared < pRange_squared) {
                if (pCheck_visible) {
                    BrVector3Sub(&dir, &ped->pos, pos);
                    FindFace(pos, &dir, &normal, &t, &material);
                } else {
                    t = 100.0f;
                }
                if (t >= 1.0) {
                    pCallback(ped, pCar, distance_squared, time, pContext);
                    result = 1;
                }
            }
        }
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x004ce030
// FUNCTION: CARMA2_SW 0x004ca730
// FUNCTION: CARMA2_CHEAT 0x004d3bc0
int C2_HOOK_FASTCALL DoPedAnnihilator(tCar_spec* pCar, float pRange_squared) {

    return DoToPeds(pCar, 1, pRange_squared, 1, NULL, BastardIt);
}

// FUNCTION: CARMA2_HW 0x004ce330
// FUNCTION: CARMA2_SW 0x004caa30
// FUNCTION: CARMA2_CHEAT 0x004d3ec0
int C2_HOOK_FASTCALL RepulseIt(tPedestrian* pPed, tCar_spec* pCar, float pDistance_squared, tU32 pTime, void* pContext) {
    br_vector4* params;
    br_vector3 dir;
    br_scalar factor;
    tPhysics_object* root;

    params = pContext;
    pPed->field_0x0c->field_0xc0 = pCar;
    DamagePedestrian(pPed, IRandomBetween(75, 200), 0x5b, 0x5b, NULL);
    if (!(pPed->character->field_0x14 & 0x4)) {
        SetCharacterPhysicsLevelAR(pPed->character, 5);
    }
    BrVector3Sub(&dir, &pPed->pos, &pCar->pos);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
    factor = (params->v[3] - pDistance_squared) / params->v[3] * 0.068
        / pPed->character->personality->form->simple_physicing[(tS8)pPed->character->field_0x5].collision_info->M;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    BrVector3Normalise(&dir, &dir);
    if (fabs(dir.v[1]) < 0.1) {
        dir.v[1] = params->v[2];
    }
    BrVector3Scale(&dir, &dir, factor * params->v[0]);
    if (pPed->character->field_0x14 & 0x1) {
        root = pPed->character->personality->form->simple_physicing[(tS8)pPed->character->field_0x5].collision_info;
    } else {
        root = GetRootObject(pPed->character);
    }
    BrVector3Accumulate(&root->v, &dir);
    factor = params->v[1] * factor;
    dir.v[0] = FRandomPosNeg(factor);
    dir.v[1] = FRandomPosNeg(factor);
    dir.v[2] = FRandomPosNeg(factor);
    root->disable_move_rotate = 0;
    BrVector3Accumulate(&root->omega, &dir);
    root->field_0x49c = gPHIL_last_physics_tick + 40;
    NewRepulseRay(pTime, pCar, NULL, &pCar->pos, &pPed->pos, 0.03f, 0.05f);
    pPed->field_0x0c->field_0x8c = pTime;
    if (pCar != NULL && pCar->driver == eDriver_local_human) {
        PipeSinglePedIncident(pPed, pCar->collision_info->actor);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004ce280
// FUNCTION: CARMA2_SW 0x004ca980
// FUNCTION: CARMA2_CHEAT 0x004d3e10
int C2_HOOK_FASTCALL DoPedestrianRepulsifictor(tCar_spec* pCar, float pArg2, float pArg3, float pArg4, float pArg5) {
    br_vector4 params;

    params.v[0] = pArg2;
    params.v[1] = pArg3;
    params.v[2] = pArg4;
    params.v[3] = pArg5;
    if (DoToPeds(pCar, 1, pArg5, 1, &params, RepulseIt)) {
        if (pCar != NULL && pCar->driver == eDriver_local_human) {
            DRS3StartSound(gCar_outlet, 4900);
        } else {
            DRS3StartSound3D(gCar_outlet, 4900, &pCar->pos, &gZero_v__car, 1, 255, 0x10000, 0x10000);
        }
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x004ce770
// FUNCTION: CARMA2_SW 0x004cae70
// FUNCTION: CARMA2_CHEAT 0x004d4300
int C2_HOOK_FASTCALL CompileBurnableList(tPedestrian* pPed, tCar_spec* pCar, float pDistance_squared, tU32 pTime, void* pContext) {
    tPedestrian_distances* list;

    list = pContext;
    if (pPed->field_0x0c != NULL && pPed->field_0x0c->field_0x98 == 0) {
        list->items[list->count].ped = pPed;
        list->items[list->count].distance = pDistance_squared;
        list->count++;
        return 1;
    }
#ifdef REC2_FIX_BUGS
    return 0;
#endif
}

// FUNCTION: CARMA2_HW 0x004ce7b0
// FUNCTION: CARMA2_SW 0x004caeb0
// FUNCTION: CARMA2_CHEAT 0x004d4340
int C2_HOOK_CDECL SortPedListFunction(const void* pFirst, const void* pSecond) {

    return (int)(((const tPedestrian_distance*)pFirst)->distance - ((const tPedestrian_distance*)pSecond)->distance);
}

#define PED_ROOT_OBJECT(PED) (((PED)->character->field_0x14 & 0x1) ? (PED)->character->personality->form->simple_physicing[(tS8)(PED)->character->field_0x5].collision_info : GetRootObject((PED)->character))

inline tPedestrian* C2_HOOK_FASTCALL ChoosePedToNapalm(tCar_spec* pCar) {
    tPedestrian_distances list;
    int i;

    list.count = 0;
    if (DoToPeds(pCar, 1, 0.0f, 1, &list, CompileBurnableList)) {
        qsort(list.items, list.count, sizeof(tPedestrian_distance), SortPedListFunction);
        for (i = 0; i < list.count; i++) {
            if (PED_ROOT_OBJECT(list.items[i].ped)->last_special_volume == NULL
                || PED_ROOT_OBJECT(list.items[i].ped)->last_special_volume->gravity_multiplier >= 1.0f) {
                return list.items[i].ped;
            }
        }
    }
    return NULL;
}

#undef PED_ROOT_OBJECT

// FUNCTION: CARMA2_HW 0x004ce560
// FUNCTION: CARMA2_SW 0x004cac60
// FUNCTION: CARMA2_CHEAT 0x004d40f0
int C2_HOOK_FASTCALL DoPedNapalm(tCar_spec* pCar) {
    int i;
    tNapalm_bolt* bolt;
    tPedestrian* ped;

    if (pCar->collision_info->last_special_volume == NULL || pCar->collision_info->last_special_volume->gravity_multiplier >= 1.0f) {
        bolt = NULL;
        for (i = 0; i < (int)REC2_ASIZE(gNapalm_bolts); i++) {
            if (gNapalm_bolts[i].ped == NULL) {
                bolt = &gNapalm_bolts[i];
                break;
            }
        }
        if (bolt != NULL) {
            ped = ChoosePedToNapalm(pCar);
            if (ped != NULL) {
                ped->field_0x0c->field_0x98 = gNapalm_bolts - bolt - 1;
                bolt->field_0x28 = GetTotalTime();
                bolt->field_0x24 = 0;
                bolt->field_0x20 = 1;
                bolt->ped = ped;
                bolt->field_0x68 = pCar;
                BrVector3Set(&bolt->field_0x2c[0], 0.0f, 0.0f, 0.0f);
                BrVector3Copy(&bolt->actors[0]->t.t.translate.t, &pCar->pos);
                if (pCar != NULL && pCar->driver == eDriver_local_human) {
                    DRS3StartSound(gCar_outlet, 3701);
                } else {
                    DRS3StartSound3D(gCar_outlet, 3701, &pCar->pos, &gZero_v__car, 1, 255, 0x10000, 0x10000);
                }
                return 1;
            }
        }
    }
    return 0;
}

// KillNapalmBolt

// STUB: CARMA2_HW 0x004ce7d0
// STUB: CARMA2_SW 0x004caed0
// STUB: CARMA2_CHEAT 0x004d4360
void C2_HOOK_FASTCALL MungeNapalm(void) {

    NOT_IMPLEMENTED();
}

// PedHeadingTowardsCollisionObject

static inline int C2_HOOK_FASTCALL OutsideFaceXZ(const br_vector3* pPos, const tFace_ref* pFace) {
    int result;
    br_scalar dx1;
    br_scalar dz1;
    br_scalar dx2;
    br_scalar dz2;
    br_scalar px;
    br_scalar pz;

#ifdef REC2_FIX_BUGS
    result = 0;
#endif
    if (pFace != NULL) {
        dx1 = pFace->v[1].v[0] - pFace->v[0].v[0];
        dz1 = pFace->v[1].v[2] - pFace->v[0].v[2];
        dx2 = pFace->v[2].v[0] - pFace->v[0].v[0];
        dz2 = pFace->v[2].v[2] - pFace->v[0].v[2];
        px = pPos->v[0] - pFace->v[0].v[0];
        pz = pPos->v[2] - pFace->v[0].v[2];
        if ((dx1 * pz - dz1 * px) * (dx1 * dz2 - dz1 * dx2) >= 0.0f && (dx2 * pz - dz2 * px) * (dx2 * dz1 - dz2 * dx1) >= 0.0f) {
            dx1 = pFace->v[2].v[0] - pFace->v[1].v[0];
            dz1 = pFace->v[2].v[2] - pFace->v[1].v[2];
            if ((dx1 * (pPos->v[2] - pFace->v[1].v[2]) - dz1 * (pPos->v[0] - pFace->v[1].v[0])) * (dx1 * (pFace->v[0].v[2] - pFace->v[1].v[2]) - dz1 * (pFace->v[0].v[0] - pFace->v[1].v[0])) < 0.0f) {
                result = 1;
            } else {
                result = 0;
            }
        }
    }
    return result;
}

// RescanPedProximity

// FUNCTION: CARMA2_HW 0x004d1d70
// FUNCTION: CARMA2_SW 0x004ce470
// FUNCTION: CARMA2_CHEAT 0x004d7910
tPed_face_cache_0x34* C2_HOOK_FASTCALL RecacheAndSetFace(tPedestrian* pPed, int* pOn_face, int* pFace_changed, br_vector3* pPos, int pForce, tU32 pTime) {
    br_vector3* pos;
    tPed_face_cache_0x34* face_cache;
    tFace_ref* old_face;

    *pOn_face = 0;
    *pFace_changed = 0;
    pos = GetPedPos(pPed);
    face_cache = pPed->field_0x0c->field_0xb0;
    if (!pForce && face_cache != NULL
            && pos->v[0] - face_cache->field_0x18.max.v[0] <= -.21739130434782608
            && pos->v[1] - face_cache->field_0x18.max.v[1] <= -.21739130434782608
            && pos->v[2] - face_cache->field_0x18.max.v[2] <= -.21739130434782608
            && face_cache->field_0x18.min.v[0] - pos->v[0] <= -.21739130434782608
            && face_cache->field_0x18.min.v[1] - pos->v[1] <= -.21739130434782608
            && face_cache->field_0x18.min.v[2] - pos->v[2] <= -.21739130434782608) {
        if (OutsideFaceXZ(pos, face_cache->field_0x30)) {
            old_face = face_cache->field_0x30;
            SetPedCurrentFace(pPed, pPos);
            *pOn_face = 1;
            if (old_face == NULL || face_cache->field_0x30 == NULL || BrVector3Dot(&old_face->normal, &pPed->field_0x0c->field_0x00) < .99) {
                *pFace_changed = 1;
            }
        }
        return face_cache;
    }
    RecachePedestrian(pPed, pPos, pTime);
    face_cache = pPed->field_0x0c->field_0xb0;
    if (face_cache != NULL) {
        *pOn_face = 1;
    } else {
        *pOn_face = 0;
    }
    *pFace_changed = 1;
    return face_cache;
}

// PedScanForObjects

// CatAndMouseBonus

// StillifyCorpse

// StraightenOutPed

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004d1030
// STUB: CARMA2_SW 0x004cd730
// STUB: CARMA2_CHEAT 0x004d6bd0
int C2_HOOK_FASTCALL ActiveHalted(tPed_character_instance* pCharacter, tPhysics_object* pObject, tFace_ref* pFace) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004d1020
// FUNCTION: CARMA2_SW 0x004cd720
// FUNCTION: CARMA2_CHEAT 0x004d6bc0
int C2_HOOK_FASTCALL CBActiveHalted(tPed_character_instance* pCharacter, tPhysics_object* pObject) {
    return ActiveHalted(pCharacter, pObject, NULL);
}

// RecordPedSlide

// PedProcessForces

// FUNCTION: CARMA2_HW 0x004d2930
// FUNCTION: CARMA2_SW 0x004cf020
// FUNCTION: CARMA2_CHEAT 0x004d84f0
void C2_HOOK_FASTCALL CBMovedByPhysics(tPed_character_instance* pCharacter, tPhysics_object* pObject, tU32 pTime) {
    tPedestrian* ped;
    br_scalar speed;
    int frame_time;
    int move_id;

    ped = pCharacter->ped;
    BrVector3Copy(&ped->pos, (br_vector3*)pObject->actor->t.t.mat.m[3]);
    BrVector3Copy(&pCharacter->field_0xd8, &pObject->v);
    speed = BrVector3Length(&pObject->v);
    TumbleObjectWithV(pObject, &pObject->v, 1.39f, 0.1f);
    move_id = pCharacter->personality->form->moves[pCharacter->field_0x7].id;
    if (move_id == 0x5d || move_id == 0x5e || move_id == 0x61) {
        if (speed != 0.0f) {
            frame_time = (int)(25.0 / speed * FRandomBetween(0.6f, 1.4f));
            if (frame_time < 20) {
                frame_time = 20;
            } else if (frame_time > 150) {
                frame_time = 150;
            }
            if (GET_PED_COLLISION_OBJECT(ped)->last_special_volume != NULL && GET_PED_COLLISION_OBJECT(ped)->last_special_volume->gravity_multiplier < 1.0f) {
                frame_time = (int)(frame_time * 1.5);
            }
        } else {
            frame_time = 0;
        }
        SetCharacterMoveAR(pCharacter, -1, (float)frame_time, 0, 0, GetTotalTime());
    }
    if (GET_PED_COLLISION_OBJECT(ped)->last_special_volume != NULL && GET_PED_COLLISION_OBJECT(ped)->last_special_volume->gravity_multiplier < 1.0f && ped->hit_points > 0) {
        if (BrVector3Length(&pObject->omega) < 1.0) {
            pObject->omega.v[0] += SRandomPosNeg(5.0f);
            pObject->omega.v[1] += SRandomPosNeg(5.0f);
            pObject->omega.v[2] += SRandomPosNeg(5.0f);
        }
        if (pObject->water_depth_factor <= 1.0 && pObject->v.v[1] > -.02 && pObject->water_depth_factor < 1.0) {
            pObject->v.v[1] += FRandomBetween(0.0f, -0.3f);
        }
    }
    if (!gAction_replay_mode) {
        PipeSinglePedPhysics(((tS16)ped->field_0x06 << 16) | (ped - gPedestrian_array), GetCharacterMatrixPtr(pCharacter));
    }
}

// FUNCTION: CARMA2_HW 0x004d2c40
// FUNCTION: CARMA2_SW 0x004cf330
// FUNCTION: CARMA2_CHEAT 0x004d8800
int C2_HOOK_FASTCALL GetPedCount(void) {
    return gPed_count;
}

// FUNCTION: CARMA2_HW 0x004d2c50
// FUNCTION: CARMA2_SW 0x004cf340
// FUNCTION: CARMA2_CHEAT 0x004d8810
int C2_HOOK_FASTCALL GetPedPosition(int pIndex, br_vector3* pPos) {
    tPedestrian* ped;

    ped = &gPedestrian_array[pIndex];
    if (ped->hit_points > 0
            && ((ped->flags & 0x1) || gMap_view == 2)
            && (gCurrent_race.race_spec->race_type != kRaceType_Peds || ((tS16)ped->flags & 0x200) != 0)) {
        BrVector3Copy(pPos, &ped->pos);
        return 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004d34e0
// FUNCTION: CARMA2_SW 0x004cfbd0
// FUNCTION: CARMA2_CHEAT 0x004d90a0
void C2_HOOK_CDECL TurnLimbsOnAndOff(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pOrder_table, br_uint_8 pStyle, int pOn_screen) {
    C2_HOOK_BUG_ON(REC2_ASIZE(gPed_limbed_actors) != 30);

    if (gPed_count_limbed_actors < (int)REC2_ASIZE(gPed_limbed_actors)) {
        gPed_limbed_actors[gPed_count_limbed_actors] = pActor;
        gPed_count_limbed_actors++;
    }
    BrZsModelRender(pActor, pModel, pMaterial, pOrder_table, pStyle, pOn_screen, 0);
}

// SetModelCallBacks

// BuildPedestrian

// AreaOfTriangle

// MakeRandomPointInTriangle

// STUB: CARMA2_HW 0x004d2cc0
// STUB: CARMA2_SW 0x004cf3b0
// STUB: CARMA2_CHEAT 0x004d8880
void C2_HOOK_FASTCALL SpawnPedsOnFace(br_face* pFace, br_model* pModel) {
    NOT_IMPLEMENTED();
}

// FUNCTION: CARMA2_HW 0x004d3520
// FUNCTION: CARMA2_SW 0x004cfc10
// FUNCTION: CARMA2_CHEAT 0x004d90e0
void C2_HOOK_FASTCALL FinishUpLoadingPeds(void) {
    tPedestrian* new_pedestrians;
    int i;

    dr_dprintf("%d pedestrians, %d bytes each, total = %d bytes\n", gPed_count, sizeof(tRace_pedestrian), gPed_count * sizeof(tRace_pedestrian));
    C2_HOOK_BUG_ON(sizeof(tRace_pedestrian) != 0x140);

    new_pedestrians = BrMemAllocate(gPed_count * sizeof(tPedestrian), kMem_ped_array);
    C2_HOOK_BUG_ON(sizeof(tPedestrian) != 0x54);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPedestrian, character, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, ped, 0xe4);

    memcpy(new_pedestrians, gPedestrian_array, gPed_count * sizeof(tPedestrian));

    BrMemFree(gPedestrian_array);
    gPedestrian_array = new_pedestrians;

    for (i = 0; i < gPed_count; i++) {

        gPedestrian_array[i].character->ped = &gPedestrian_array[i];
        C2_HOOK_BUG_ON(offsetof(tRace_pedestrian, ped) != 0xe4);
    }
}

// FUNCTION: CARMA2_HW 0x004d35d0
// FUNCTION: CARMA2_SW 0x004cfcc0
// FUNCTION: CARMA2_CHEAT 0x004d9190
void C2_HOOK_FASTCALL MakeFlagWavingBastardWaveHisFlagWhichIsTheProbablyTheLastThingHeWillEverDo(void) {

}

// SetNextRandomTurn

// RandomWander

// ResetScanDirection

// CheckForAvoidingAction

// SmoothTurnPedestrian

// FUNCTION: CARMA2_HW 0x004d35e0
// FUNCTION: CARMA2_SW 0x004cfcd0
// FUNCTION: CARMA2_CHEAT 0x004d91a0
void C2_HOOK_FASTCALL SetThisPedPhysicing(tPedestrian* pPed) {
    pPed->field_0x0c->field_0x6c = 0;
    SetCharacterPhysicsLevelAR(pPed->character, 5);
}

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x004d3600
// FUNCTION: CARMA2_SW 0x004cfcf0
// FUNCTION: CARMA2_CHEAT 0x004d91c0
void C2_HOOK_FASTCALL FUN_004d3600(void) {
    /* Unused */
}
#endif

// InitProcessData

// PedFallingForever

// MakeEmBleed

// CheckPowerupMoveSubstitution

// SetRandomOmega

// FUNCTION: CARMA2_HW 0x004d3610
// FUNCTION: CARMA2_SW 0x004cfd00
// FUNCTION: CARMA2_CHEAT 0x004d91d0
void C2_HOOK_FASTCALL RenderLimbs(void) {
    int i;
    int j;

    if (gLimbs_actor == NULL) {
        gLimbs_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
        gLimbs_actor->identifier = "Limbs_actor";
        BrActorAdd(gUniverse_actor, gLimbs_actor);
    }
    for (i = 0; i < gPed_count_limbed_actors; i++) {
        br_actor* a = gPed_limbed_actors[i];
        tPed_character_instance* ped = a->type_data;
        tPed_form* form = ped->personality->form;
        br_actor** bone_actors = form->actor_sets[ped->field_0x4].actors;

        for (j = 1, bone_actors++; j < form->count_bones; j++, bone_actors++) {
            if (!(gPow2_array[j] & ped->field_0xc)) {
                BrActorAdd(gLimbs_actor, *bone_actors);
            }
        }
    }
    BrZsbSceneRenderAdd(gLimbs_actor);
    while (gLimbs_actor->children != NULL) {
        BrActorRemove(gLimbs_actor->children);
    }
    gPed_count_limbed_actors = 0;
}

// STUB: CARMA2_HW 0x004d3740
// STUB: CARMA2_SW 0x004cfe30
// STUB: CARMA2_CHEAT 0x004d9300
void C2_HOOK_FASTCALL MungePedestrians(tU32 pFrame_period) {

    NOT_IMPLEMENTED();
}

// FUN_1011cb0c

inline void C2_HOOK_FASTCALL PossiblePedSmear(tPedestrian* pPed) {
    tPed_cache_006944c0* cache;
    br_vector3 pos;

    cache = pPed->field_0x0c;
    if (cache != NULL) {
        if ((cache->field_0xc4 & 0x2) && cache->field_0xca >= 2) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
            BrVector3Scale(&pos, &cache->field_0xe4, 1.0 / cache->field_0xca);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
            if (!(cache->field_0xc4 & 0x1)) {
                cache->field_0xc4 |= 0x1;
                cache->field_0xc8 = -1;
            } else if (SkidSection(&cache->field_0xc8, &cache->field_0xcc, &cache->field_0xd8, gPed_smear_material, &pos, &cache->field_0xf0, &cache->field_0xfc, &cache->field_0x108, 0.0f, cache->field_0x124 - cache->field_0x128 + 0.01f)) {
                cache->field_0xc4 &= ~0x1;
            }
            cache->field_0xfc = pos;
            cache->field_0x108 = cache->field_0xf0;
        } else {
            cache->field_0xc4 &= ~0x1;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004d5970
// FUNCTION: CARMA2_SW 0x004d2060
// FUNCTION: CARMA2_CHEAT 0x004db530
void C2_HOOK_FASTCALL LastChanceForPedEffects(void) {
    int i;
    tPedestrian* ped;

    for (i = 0, ped = gPedestrian_array; i < gPed_count; i++, ped++) {
        if (ped->flags & 0x1) {
            PossiblePedSmear(ped);
        }
    }
}

inline void C2_HOOK_FASTCALL ResetPedSystem(void) {
    ResetPedFaceCache();
}

inline void C2_HOOK_FASTCALL ResetNapalmBolts(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gNapalm_bolts); i++) {
        int j;

        gNapalm_bolts[i].ped = NULL;
        for (j = 0; j < (int)REC2_ASIZE(gNapalm_bolts[i].actors); j++) {
            gNapalm_bolts[i].actors[j]->render_style = BR_RSTYLE_NONE;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004d5b10
// FUNCTION: CARMA2_SW 0x004d2200
// FUNCTION: CARMA2_CHEAT 0x004db6d0
void C2_HOOK_FASTCALL ARResetNapalmBolts(void) {
    int i;
    int j;

    for (i = 0; i < (int)REC2_ASIZE(gNapalm_bolts); i++) {
        gNapalm_bolts[i].ped = NULL;
        for (j = 0; j < (int)REC2_ASIZE(gNapalm_bolts[i].actors); j++) {
            gNapalm_bolts[i].actors[j]->render_style = BR_RSTYLE_NONE;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004d5b40
// FUNCTION: CARMA2_SW 0x004d2230
// FUNCTION: CARMA2_CHEAT 0x004db700
void C2_HOOK_FASTCALL AdjustNapalmBolt(int pIndex, tPedestrian* pPed, br_vector3* pPositions) {
    int i;

    gNapalm_bolts[pIndex].ped = pPed;
    for (i = 0; i < (int)REC2_ASIZE(gNapalm_bolts[pIndex].actors); i++) {
        if (Vector3IsZero(&pPositions[i])) {
            break;
        }
        BrVector3Copy(&gNapalm_bolts[pIndex].actors[i]->t.t.translate.t, &pPositions[i]);
        gNapalm_bolts[pIndex].actors[i]->render_style = BR_RSTYLE_FACES;
    }
}

// FUNCTION: CARMA2_HW 0x004d5bd0
// FUNCTION: CARMA2_SW 0x004d22c0
// FUNCTION: CARMA2_CHEAT 0x004db790
void C2_HOOK_FASTCALL InitPedsForRace(void) {

    C2_HOOK_BUG_ON(sizeof(gPed_cache_006944c0) != 30000);

    ResetPedSystem();
    gPed_count = 0;
    gCount_changed_points = 0;
    gTwtPeds = -1;
    gTotal_count_smash_peds = 0;
    gPed_score_multiplier = 0;
    gPed_recent_points = 0;
    gPipe_halted_ped_status = 0;
    gImmortal_peds = 0;
    gPeds_suicidal = 0;
    gMutant_speed = 0.f;
    gExploding_pedestrians = 0;
    gPed_dismemberfest = 0;
    gBlind_pedestrians = 0;
    gDancing_peds = 0;
    gPanicking_peds = 0;
    gDrunk_pedestrians = 0;
    gGhost_pedestrians = 0;
    gPedestrian_speed_factor = 1.0f;
    BrVector3Set(&gPed_scale, 1.0f, 1.0f, 1.0f);
    gAverage_ped_scale = 1.0f;
    gPed_head_scale = 1.0f;
    gPed_gravity_multiplier = 1.0f;
    gBOOL_00744804 = 0;
    gCount_killed_peds = 0;
    gPed_valium_left = 0;
    ResetNapalmBolts();
    memset(gPed_cache_006944c0, 0, sizeof(gPed_cache_006944c0));
}

// FUNCTION: CARMA2_HW 0x004d5d60
// FUNCTION: CARMA2_SW 0x004d2450
// FUNCTION: CARMA2_CHEAT 0x004db920
void C2_HOOK_FASTCALL RenderElectroBastardRays(br_pixelmap* pRender_screen, br_pixelmap* pDepth_buffer, br_actor* pCamera, br_matrix34* pCamera_to_world, tU32 pTime) {
    tU32 the_time;
    int i;
    union {
        float f;
        int i;
    } seed;
    br_vector3 car_pos;
    br_vector3 ped_pos;
    br_vector3 car_pos_cam;
    br_vector3 ped_pos_cam;
    br_vector3 car_add;
    br_vector3 car_add_c;
    br_vector3 r1;
    br_vector3 from_pos;
    br_vector3 to_pos;
    br_model* car_model;
    br_scalar distance;
    br_scalar t;
#ifdef REC2_HW
    int model_updated;
#endif

#ifdef REC2_HW
    model_updated = 0;
#endif
    the_time = GetTotalTime();
    ARStartPipingSession(ePipe_chunk_prox_ray);
    for (i = 0; i < (int)REC2_ASIZE(gProximity_rays); i++) {
        if (gProximity_rays[i].start_time == 0) {
            continue;
        }
        if (the_time - gProximity_rays[i].start_time >= 500) {
            gProximity_rays[i].start_time = 0;
            continue;
        }
#ifdef REC2_HW
        if (gNo_2d_effects && !model_updated) {
            BrActorRemove(gLine_actor);
            BrActorAdd(gCamera, gLine_actor);
            gLine_model->vertices[0].red = 0x80;
            gLine_model->vertices[0].grn = 0x80;
            gLine_model->vertices[0].blu = 0xff;
            gLine_model->vertices[1].red = 0xff;
            gLine_model->vertices[1].grn = 0xff;
            gLine_model->vertices[1].blu = 0xff;
            BrModelUpdate(gLine_model, BR_MODU_ALL);
            model_updated = 1;
        }
#endif
        AddProxRayToPipingSession(i, gProximity_rays[i].car, gProximity_rays[i].ped - gPedestrian_array, gProximity_rays[i].start_time);
        car_model = gProximity_rays[i].car->car_actor->model;
        BrVector3Set(&car_add_c, 0.0f, (car_model->bounds.max.v[1] - car_model->bounds.min.v[1]) * -0.2f, 0.0f);
        BrMatrix34ApplyV(&car_add, &car_add_c, &gProximity_rays[i].car->car_master_actor->t.t.mat);
        BrVector3Add(&car_pos, &gProximity_rays[i].car->pos, &car_add);
        BrVector3Copy(&ped_pos, &gProximity_rays[i].ped->pos);
        DRMatrix34TApplyP(&car_pos_cam, &car_pos, &gCamera_to_world);
        DRMatrix34TApplyP(&ped_pos_cam, &ped_pos, &gCamera_to_world);
        BrVector3Sub(&r1, &ped_pos_cam, &car_pos_cam);
        distance = BrVector3Length(&r1);
        BrVector3Normalise(&r1, &r1);
        BrVector3Copy(&from_pos, &car_pos_cam);
        seed.f = ped_pos.v[0] + ped_pos.v[1] + ped_pos.v[2] + car_pos.v[0] + car_pos.v[1] + car_pos.v[2];
        srand(the_time + seed.i);
        for (t = 0.0f; t < distance; t -= -0.05f) {
            to_pos.v[0] = r1.v[0] * t + car_pos_cam.v[0];
            to_pos.v[1] = r1.v[1] * t + car_pos_cam.v[1];
            to_pos.v[2] = r1.v[2] * t + car_pos_cam.v[2];
            to_pos.v[0] += SRandomPosNeg(0.1f);
            to_pos.v[1] += SRandomPosNeg(0.1f);
            to_pos.v[2] += SRandomPosNeg(0.1f);
            DrawLine3D(&to_pos, &from_pos, pRender_screen, pDepth_buffer, gProx_ray_shade_table);
            BrVector3Copy(&from_pos, &to_pos);
            t -= -0.05f;
        }
        DrawLine3D(&ped_pos_cam, &from_pos, pRender_screen, pDepth_buffer, gProx_ray_shade_table);
    }
    AREndPipingSession();
#ifdef REC2_HW
    if (gNo_2d_effects && model_updated) {
        BrActorRemove(gLine_actor);
        BrActorAdd(gDont_render_actor, gLine_actor);
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004d6180
// FUNCTION: CARMA2_SW 0x004d2780
// FUNCTION: CARMA2_CHEAT 0x004dbd40
void C2_HOOK_FASTCALL AdjustProxRay(int pRay_index, tU16 pCar_ID, tU16 pPed_index, tU32 pTime) {
    tCar_spec* car;

    if ((pCar_ID >> 8) == 0) {
        car = &gProgram_state.current_car;
    } else {
        car = GetCarSpec(pCar_ID >> 8, pCar_ID & 0xff);
    }
    gProximity_rays[pRay_index].car = car;
    gProximity_rays[pRay_index].ped = &gPedestrian_array[pPed_index];
    gProximity_rays[pRay_index].start_time = pTime;
}

// FUNCTION: CARMA2_HW 0x004d61f0
// FUNCTION: CARMA2_SW 0x004d27f0
// FUNCTION: CARMA2_CHEAT 0x004dbdb0
void C2_HOOK_FASTCALL ResetProxRay(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gProximity_rays); i++) {
        gProximity_rays[i].start_time = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004d6210
// FUNCTION: CARMA2_SW 0x004d2810
// FUNCTION: CARMA2_CHEAT 0x004dbdd0
tPed_character_instance* C2_HOOK_FASTCALL GetTestPed(void) {
    if (gPed_count != 0) {
        return gPedestrian_array[gSelected_ped].character;
    } else {
        return NULL;
    }
}

// FUNCTION: CARMA2_HW 0x004d6240
// FUNCTION: CARMA2_SW 0x004d2840
// FUNCTION: CARMA2_CHEAT 0x004dbe00
void C2_HOOK_FASTCALL NextPedCam(void) {
    int original_ped;

    if (gPed_count != 0) {
        original_ped = gSelected_ped;
        do {
            gSelected_ped++;
            if (gSelected_ped >= gPed_count) {
                gSelected_ped = 0;
            }
        } while (!(gPedestrian_array[gSelected_ped].flags & 0x1) && original_ped != gSelected_ped);
    }
}

// FUNCTION: CARMA2_HW 0x004d6290
// FUNCTION: CARMA2_SW 0x004d2890
// FUNCTION: CARMA2_CHEAT 0x004dbe50
void C2_HOOK_FASTCALL PrevPedCam(void) {
    int selected_ped;

    if (gPed_count != 0) {
        selected_ped = gSelected_ped;
        do {
            gSelected_ped--;
            if (gSelected_ped < 0) {
                gSelected_ped = gPed_count - 1;
            }
        } while (!(gPedestrian_array[gSelected_ped].flags & 0x1) && selected_ped != gSelected_ped);
    }
}

// FUNCTION: CARMA2_HW 0x004d62e0
// FUNCTION: CARMA2_SW 0x004d28e0
// FUNCTION: CARMA2_CHEAT 0x004dbea0
void C2_HOOK_FASTCALL FindNearestPed(void) {
    int i;
    int nearest;
    tPedestrian* ped;
    float d;
    float best;

    if (gPed_count == 0) {
        return;
    }
    best = 1e7f;
    for (i = 0; i < gPed_count; i++) {
        ped = &gPedestrian_array[i];
        d = Vector3DistanceSquared(&ped->pos, &gProgram_state.current_car.pos);
        if (d < best) {
            best = d;
            nearest = i;
        }
    }
    gSelected_ped = nearest;
    ResetPedNearness();
}

// FUNCTION: CARMA2_HW 0x004d6390
// FUNCTION: CARMA2_SW 0x004d2990
// FUNCTION: CARMA2_CHEAT 0x004dbf50
void C2_HOOK_FASTCALL ResetPedNearness(void) {

    gPed_nearness = 1;
}

// FUNCTION: CARMA2_HW 0x004d63a0
// FUNCTION: CARMA2_SW 0x004d29a0
// FUNCTION: CARMA2_CHEAT 0x004dbf60
void C2_HOOK_FASTCALL FUN_004d63a0(void) {
    tPedestrian* ped;

    ped = &gPedestrian_array[gSelected_ped];
    ped->field_0x0c->field_0x6c = 0;
    SetCharacterPhysicsLevelAR(ped->character, 5);
}

// FUNCTION: CARMA2_HW 0x004d63e0
// FUNCTION: CARMA2_SW 0x004d29e0
// FUNCTION: CARMA2_CHEAT 0x004dbfa0
void C2_HOOK_FASTCALL GetPedestrianDebugInfo(char* pBuffer, int pPed_index) {
    tPedestrian* ped;
    tPedestrian* candidate;
    br_scalar nearest_distance;
    br_scalar distance;
    char physics_mode[32];
    char action[32];
    int usage[4];
    int counts[4];
    char warnings[32];
    int i;
    int j;

    C2_HOOK_BUG_ON(REC2_ASIZE(gPed_cache_sizes_1) != 4);
    C2_HOOK_BUG_ON(sizeof(tPed_face_cache_0x34) != 0x34);
    C2_HOOK_BUG_ON(sizeof(tPedestrian) != 0x54);

    ped = NULL;
    if (PDKeyDown(4)) {
        for (i = 0; i < (int)REC2_ASIZE(gPed_cache_sizes_1); i++) {
            counts[i] = 0;
            for (j = 0; j < gPed_cache_sizes_1[i]; j++) {
                if (gPed_face_cache_heads[i][j].field_0x14 != NULL) {
                    counts[i]++;
                }
            }
            usage[i] = counts[i] * 100 / gPed_cache_sizes_1[i];
        }
        if (gPed_cache_notify_flags & 0x1) {
            strcpy(warnings, "SATURATION!!  ");
        } else {
            strcpy(warnings, "");
        }
        if (gPed_cache_notify_flags & 0x2) {
            strcat(warnings, "OVERFLOW!!  ");
        }
        sprintf(pBuffer, "Cache states: %d%%, %d%%, %d%%, %d%%   %s", usage[0], usage[1], usage[2], usage[3], warnings);
        gPed_cache_notify_flags = 0;
    } else {
        if (pPed_index < 0) {
            nearest_distance = 10000000.f;
            for (i = 0, candidate = gPedestrian_array; i < gPed_count; i++, candidate++) {
                if (candidate->flags & 0x1) {
                    distance = Vector3DistanceSquared((br_vector3*)gCar_to_view->collision_info->actor->t.t.mat.m[3], &candidate->pos);
                    if (distance < nearest_distance) {
                        ped = candidate;
                        nearest_distance = distance;
                    }
                }
            }
        } else {
            ped = &gPedestrian_array[pPed_index];
        }
        if (ped != NULL) {
            switch (ped->action) {
            case ePed_action_walking:
                strcpy(action, "walking");
                break;
            case ePed_action_running:
                strcpy(action, "running");
                break;
            case ePed_action_panicking:
                strcpy(action, "panicking");
                break;
            case ePed_action_falling:
                strcpy(action, "falling");
                break;
            case ePed_action_getting_up:
                strcpy(action, "getting up");
                break;
            case ePed_action_impacting:
                strcpy(action, "impacting");
                break;
            case ePed_action_dead:
                strcpy(action, "dead");
                break;
            }
            if (ped->character->field_0x4 < 0) {
                strcpy(physics_mode, "INACTIVE");
            } else {
                switch (ped->character->field_0x14) {
                case 0:
                    strcpy(physics_mode, "PHYSICS OFF");
                    break;
                case 1:
                    strcpy(physics_mode, "PASSIVE SIMPLE");
                    break;
                case 2:
                    strcpy(physics_mode, "PASSIVE BONED");
                    break;
                case 5:
                    strcpy(physics_mode, "ACTIVE SIMPLE");
                    break;
                case 6:
                    strcpy(physics_mode, "ACTIVE BONED");
                    break;
                }
            }
            sprintf(pBuffer, "Ped #%d: %s, %s, %s", (int)(ped - gPedestrian_array), ped->character->personality->name, action, physics_mode);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004d6820
// FUNCTION: CARMA2_SW 0x004d2e20
// FUNCTION: CARMA2_CHEAT 0x004dc3e0
void C2_HOOK_FASTCALL ShowActivePedCount(void) {
    char text[256];

    sprintf(text, "%d out of %d peds are active", gCount_active_peds, gPed_count);
    NewTextHeadupSlot2(4, 0, 1000, -4, text, 0);
}

// FUNCTION: CARMA2_HW 0x004d6870
// FUNCTION: CARMA2_SW 0x004d2e70
// FUNCTION: CARMA2_CHEAT 0x004dc430
void C2_HOOK_FASTCALL FUN_004d6870(void) {

}

// FUNCTION: CARMA2_HW 0x004d6880
// FUNCTION: CARMA2_SW 0x004d2e80
// FUNCTION: CARMA2_CHEAT 0x004dc440
void C2_HOOK_FASTCALL PedPreCollisionStuff(void) {
    tPhysics_object* object;
    br_vector3 torque;

    for (object = PHILGetFirstObject(); object != NULL; object = PHILGetNextObject(object)) {
        if (object->owner != NULL && object->flags_0x238 == 5) {
            // FIXME: BrVector3Scale(&torque, &object->omega, 0.04 * 0.0001 * BrVector3Length(&object->omega));
            torque.v[0] = (br_scalar)(object->omega.v[0] * (0.04 * 0.0001 * BrVector3Length(&object->omega)));
            torque.v[1] = (br_scalar)(object->omega.v[1] * (0.04 * 0.0001 * BrVector3Length(&object->omega)));
            torque.v[2] = object->omega.v[2] * (br_scalar)(0.04 * 0.0001 * BrVector3Length(&object->omega));
            ApplyDiminishingTorque(object, &torque);
        }
    }
}

inline void C2_HOOK_FASTCALL UpdateIfBackwardsAR(void) {
    int i;
    tPedestrian* ped;

    if (gAction_replay_mode && ARGetReplayRate() < 0.0f) {
        ped = gPedestrian_array;
        for (i = 0; i < gPed_count; i++, ped++) {
            if (ped->flags & 0x1) {
                SetCharacterBonePositions(ped->character, 3, 0);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004d69b0
// FUNCTION: CARMA2_SW 0x004d2fb0
// FUNCTION: CARMA2_CHEAT 0x004dc570
void C2_HOOK_FASTCALL ChangePedScaling(const br_vector3* pScale) {
    br_vector3 scale;

    Vector3Div(&scale, pScale, &gPed_scale);
    if (scale.v[0] != 1.0 || scale.v[1] != 1.0 || scale.v[2] != 1.0) {
        ScaleBone(-1, &scale, 1);
        BrVector3Copy(&gPed_scale, pScale);
        gAverage_ped_scale = (gPed_scale.v[0] + gPed_scale.v[1] + gPed_scale.v[2]) / 3.0f;
        UpdateIfBackwardsAR();
    }
}

// ChangeHeadScaling

// FUNCTION: CARMA2_HW 0x004d6b70
// FUNCTION: CARMA2_SW 0x004d3170
// FUNCTION: CARMA2_CHEAT 0x004dc730
void C2_HOOK_FASTCALL MakeMaterialBlendy(br_material* pMaterial) {
    BlendifyMaterial(pMaterial, 25);
    BrMaterialUpdate(pMaterial, BR_MATU_ALL);
}

// FUNCTION: CARMA2_HW 0x004d6be0
// FUNCTION: CARMA2_SW 0x004d31e0
// FUNCTION: CARMA2_CHEAT 0x004dc7a0
void C2_HOOK_FASTCALL UnmakeMaterialBlendy(br_material* pMaterial) {

  BlendifyMaterial(pMaterial, 100);
  BrMaterialUpdate(pMaterial, BR_MATU_ALL);
}

// FUNCTION: CARMA2_HW 0x004d6b90
// FUNCTION: CARMA2_SW 0x004d3190
// FUNCTION: CARMA2_CHEAT 0x004dc750
void C2_HOOK_FASTCALL TurnOffCollisions(tPhysics_object* pObject) {

    pObject->flags |= 0x4;
}

// FUNCTION: CARMA2_HW 0x004d6c00
// FUNCTION: CARMA2_SW 0x004d3200
// FUNCTION: CARMA2_CHEAT 0x004dc7c0
void C2_HOOK_FASTCALL TurnOnCollisions(tPhysics_object* pObject) {

    pObject->flags &= ~0x4;
}

// FUNCTION: CARMA2_HW 0x004d6ba0
// FUNCTION: CARMA2_SW 0x004d31a0
// FUNCTION: CARMA2_CHEAT 0x004dc760
void C2_HOOK_FASTCALL UpdateModels(br_model* pModel) {

    BrModelUpdate(pModel, BR_MODU_PRIMITIVE_MATERIALS);
}

// FUNCTION: CARMA2_HW 0x004d6b40
// FUNCTION: CARMA2_SW 0x004d3140
// FUNCTION: CARMA2_CHEAT 0x004dc700
void C2_HOOK_FASTCALL TurnOnGhostPeds(void) {

    MungeAllCharacterMaterials(MakeMaterialBlendy);
    MungeAllCharacterObjects(TurnOffCollisions);
    MungeAllCharacterModels(UpdateModels);
    gGhost_pedestrians = 1;
}

// FUNCTION: CARMA2_HW 0x004d6bb0
// FUNCTION: CARMA2_SW 0x004d31b0
// FUNCTION: CARMA2_CHEAT 0x004dc770
void C2_HOOK_FASTCALL TurnOffGhostPeds(void) {
    MungeAllCharacterMaterials(UnmakeMaterialBlendy);
    MungeAllCharacterObjects(TurnOnCollisions);
    MungeAllCharacterModels(UpdateModels);
    gGhost_pedestrians = 0;
}

// FUNCTION: CARMA2_HW 0x004d6c10
// FUNCTION: CARMA2_SW 0x004d3210
// FUNCTION: CARMA2_CHEAT 0x004dc7d0
void C2_HOOK_FASTCALL MutatePed(tPed_character_instance* pCharacter, void* pUnused, tU8* pAngle_x, tU8* pAngle_y, tU8* pAngle_z) {

    if (pCharacter->ped->hit_points <= 0
        && pCharacter->ped->action == ePed_action_dead
        && !gPeds_already_munged) {
        *pAngle_x = (tU8)(*pAngle_x + IRandomPosNeg(30));
        *pAngle_y = (tU8)(*pAngle_y + IRandomPosNeg(30));
        *pAngle_z = (tU8)(*pAngle_z + IRandomPosNeg(30));
    }
}

// FUNCTION: CARMA2_HW 0x004d6c70
// FUNCTION: CARMA2_SW 0x004d3270
// FUNCTION: CARMA2_CHEAT 0x004dc830
void C2_HOOK_FASTCALL FlushAllPedCaches(void) {
    int i;
    tPedestrian* ped;

    for (i = 0, ped = gPedestrian_array; i < gPed_count; i++, ped++) {
        if (ped->field_0x0c != NULL && ped->field_0x0c->field_0xb0 != NULL) {
            ped->field_0x0c->field_0xb0->field_0x14 = NULL;
            ped->field_0x0c->field_0xb0 = NULL;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004d6cc0
// FUNCTION: CARMA2_SW 0x004d32c0
// FUNCTION: CARMA2_CHEAT 0x004dc880
void C2_HOOK_FASTCALL FUN_004d6cc0(void) {
    tU32 the_time;

    the_time = GetTotalTime();
    SetPedHeadAnim(&gPedestrian_array[gSelected_ped], &gScare_ped_anim_sequence, the_time);
}

// FUNCTION: CARMA2_HW 0x004d6d90
// FUNCTION: CARMA2_SW 0x004d3390
// FUNCTION: CARMA2_CHEAT 0x004dc950
void C2_HOOK_FASTCALL SavePedStuff(void) {

}

// FUNCTION: CARMA2_HW 0x004d6da0
// FUNCTION: CARMA2_SW 0x004d33a0
// FUNCTION: CARMA2_CHEAT 0x004dc960
void C2_HOOK_FASTCALL ComparePedStuff(void) {
}

// FUNCTION: CARMA2_HW 0x004d6db0
// FUNCTION: CARMA2_SW 0x004d33b0
// FUNCTION: CARMA2_CHEAT 0x004dc970
void C2_HOOK_FASTCALL AdjustPedDiagnostics(tU32 pSubject_index, void* pUnused2, void* pUnused3, void* pUnused4) {
    (void)pSubject_index;
    (void)pUnused2;
    (void)pUnused3;
    (void)pUnused4;
}

// FUNCTION: CARMA2_HW 0x004d6dc0
// FUNCTION: CARMA2_SW 0x004d33c0
// FUNCTION: CARMA2_CHEAT 0x004dc980
int C2_HOOK_FASTCALL CalmDownAllPeds(void) {
    tU32 the_time;
    int i;
    tPedestrian* ped;

    the_time = GetTotalTime();
    ped = gPedestrian_array;
    for (i = 0; i < gPed_count; i++, ped++) {
        if (ped->field_0x0c != NULL && ped->hit_points > 0 && ped->action == ePed_action_running) {
            SetPedMove(ped, 30, IRandomBetween(ped->movement_spec->min_walk_speed_factor, ped->movement_spec->max_walk_speed_factor), 0, 1, the_time, ePed_action_walking);
            SetPedHeadAnim(ped, &gCalm_ped_anim_sequence, the_time);
        }
    }
    gPed_valium_left = 5000;
    return 1;
}

// FUNCTION: CARMA2_HW 0x004d6f10
// FUNCTION: CARMA2_SW 0x004d3510
// FUNCTION: CARMA2_CHEAT 0x004dcad0
void C2_HOOK_FASTCALL SetDefaultPedFolderNames(void) {
    gPedsFolder = "PEDS";
    SetDefaultSoundFolderName();
    SetDefaultPowerupFilename();
    SetDefaultTextFileName();
    SetDefaultPixelmapFolderName();
}

// FUNCTION: CARMA2_HW 0x004d6f50
// FUNCTION: CARMA2_SW 0x004d3550
// FUNCTION: CARMA2_CHEAT 0x004dcb10
void C2_HOOK_FASTCALL SetZombiePedFolderNames(void) {
    gPedsFolder = "ZOMBIES";
    ConfigureZombiePedSoundPath();
    ConfigureZombiePedPowerupTxtPath();
    ConfigureZombiePedTextTxtPath();
    ConfigureZombiePedTexturePath();
}

// FUNCTION: CARMA2_HW 0x004d6f30
// FUNCTION: CARMA2_SW 0x004d3530
// FUNCTION: CARMA2_CHEAT 0x004dcaf0
void C2_HOOK_FASTCALL SetBloodPedFolderNames(void) {
    gPedsFolder = "PEDS";
    ConfigureBloodPedSoundPath();
    ConfigureBloodPedPowerupTxtPath();
    ConfigureBloodPedTextTxtPath();
    ConfigureBloodPedTexturePath();
}

// FUNCTION: CARMA2_HW 0x004d6f70
// FUNCTION: CARMA2_SW 0x004d3570
// FUNCTION: CARMA2_CHEAT 0x004dcb30
void C2_HOOK_FASTCALL SetAlienPedFolderNames(void) {
    gPedsFolder = "ALIENS";
    ConfigureAlienPedSoundPath();
    ConfigureAlienPedPowerupTxtPath();
    ConfigureAlienPedTextTxtPath();
    ConfigureAlienPedTexturePath();
}

// FUNCTION: CARMA2_HW 0x004d6f90
// FUNCTION: CARMA2_SW 0x004d3590
// FUNCTION: CARMA2_CHEAT 0x004dcb50
void C2_HOOK_FASTCALL AddChangedPoint(br_vector3* pPoint) {
    C2_HOOK_ASSERT(gChanged_points < (int)REC2_ASIZE(gCount_changed_points));
    BrVector3Copy(&gChanged_points[gCount_changed_points], pPoint);
    gCount_changed_points++;
}

// FUNCTION: CARMA2_HW 0x004d6fc0
// FUNCTION: CARMA2_SW 0x004d35c0
// FUNCTION: CARMA2_CHEAT 0x004dcb80
int C2_HOOK_FASTCALL GetHowMuchBloodAndSnotToSmearAbout(void) {

    return 2 - gGoreLevel;
}

// FUNCTION: CARMA2_HW 0x004d6fd0
// FUNCTION: CARMA2_SW 0x004d35d0
// FUNCTION: CARMA2_CHEAT 0x004dcb90
int C2_HOOK_FASTCALL AreWeGoingToOutrageAnimalLoversAroundTheGlobe(void) {

    return gAnimalsOn;
}

// FUNCTION: CARMA2_HW 0x004d6fe0
// FUNCTION: CARMA2_SW 0x004d35e0
// FUNCTION: CARMA2_CHEAT 0x004dcba0
int C2_HOOK_FASTCALL IsItOkayToFireHorribleBallsOfNastyNapalmDeathAtPerfectlyInnocentPassersByAndByInnocentIDoMeanInTheBiblicalSense(void) {

    return gFlameThrowerOn;
}

// FUNCTION: CARMA2_HW 0x004d6ff0
// FUNCTION: CARMA2_SW 0x004d35f0
// FUNCTION: CARMA2_CHEAT 0x004dcbb0
int C2_HOOK_FASTCALL IsItReallyOKThatWeDontMakeAnyEffortToProtectAnySadFuckersOutThereThatDontWishToSeeInnocentPeopleBlownToBitsByHighExplosiveMinesAndShells(void) {

    return gExplosives_on;
}

// FUNCTION: CARMA2_HW 0x004d7000
// FUNCTION: CARMA2_SW 0x004d3600
// FUNCTION: CARMA2_CHEAT 0x004dcbc0
void C2_HOOK_FASTCALL SetAnimalsOn(int pNewAnimalsOn) {

    gAnimalsOn = pNewAnimalsOn;
}

// FUNCTION: CARMA2_HW 0x004d7010
// FUNCTION: CARMA2_SW 0x004d3610
// FUNCTION: CARMA2_CHEAT 0x004dcbd0
void C2_HOOK_FASTCALL SetFlameThrowerOn(int pNewFlameThrowerOn) {

    gFlameThrowerOn = pNewFlameThrowerOn;
}

// FUNCTION: CARMA2_HW 0x004d7020
// FUNCTION: CARMA2_SW 0x004d3620
// FUNCTION: CARMA2_CHEAT 0x004dcbe0
void C2_HOOK_FASTCALL SetExplosivesOn(int pExplosives_on) {

    gExplosives_on = pExplosives_on;
}

// FUNCTION: CARMA2_HW 0x004d7030
// FUNCTION: CARMA2_SW 0x004d3630
// FUNCTION: CARMA2_CHEAT 0x004dcbf0
void C2_HOOK_FASTCALL SetGoreLevel(int pNewLevel) {

    gGoreLevel = 2 - pNewLevel;
}
