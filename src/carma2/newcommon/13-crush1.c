/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "13-crush1.h"

#include "00-car.h"
#include "01-network.h"
#include "08-loading1.h"
#include "09-funks.h"
#include "15-displays.h"
#include "18-graphics2.h"
#include "23-piping.h"
#include "27-powerup.h"
#include "30-opponent.h"
#include "32-spark.h"
#include "37-brucetrk.h"
#include "32-spark.h"
#include "41-utility.h"
#include "49-physics.h"
#include "49-physics-support.h"
#include "51-smash.h"
#include "52-errors.h"
#include "53-controls.h"
#include "57-drone.h"
#include "58-crush2.h"
#include "60-phil.h"
#include "65-hull.h"
#include "69-sound.h"
#include "70-packfile.h"
#include "globvars.h"
#include "globvrkm.h"
#include "globvrpb.h"

#include "platform.h"
#include "rec2_macros.h"

#include "c2_math.h"
#include "c2_stdlib.h"
#include "c2_string.h"

#include <ctype.h>
#include <stdlib.h>
#include "26-oppoproc.h"
#include "25-grafdata.h"

// GLOBAL: CARMA2_HW 0x0058f808
// GLOBAL: CARMA2_SW 0x0058a808
// GLOBAL: CARMA2_CHEAT 0x00594898
const char* gSoftness_names[6] = {
    "very_soft",
    "soft",
    "normal",
    "hard",
    "very_hard",
    "uncrushable",
};

// GLOBAL: CARMA2_HW 0x0058f848
// GLOBAL: CARMA2_SW 0x0058a848
// GLOBAL: CARMA2_CHEAT 0x005948d8
const char* gCrush_type_names[3] = {
    "boring",
    "flap",
    "detach",
};

// GLOBAL: CARMA2_HW 0x0058f820
// GLOBAL: CARMA2_SW 0x0058a820
// GLOBAL: CARMA2_CHEAT 0x005948b0
const char* gEase_of_detachment_names[5] = {
    "very_easy",
    "easy",
    "normal",
    "difficult",
    "very_difficult",
};

// GLOBAL: CARMA2_HW 0x0058f858
// GLOBAL: CARMA2_SW 0x0058a858
// GLOBAL: CARMA2_CHEAT 0x005948e8
const char* gCar_crush_shape_names[2] = {
    "box",
    "poly",
};

// GLOBAL: CARMA2_HW 0x0058f838
// GLOBAL: CARMA2_SW 0x0058a838
// GLOBAL: CARMA2_CHEAT 0x005948c8
const char* gDetach_type_names[] = {
    "normal",
    "stubborn",
    "fully_detach",
    "joint_index",
};

// GLOBAL: CARMA2_HW 0x0058f860
// GLOBAL: CARMA2_SW 0x0058a860
// GLOBAL: CARMA2_CHEAT 0x005948f0
tU16 gUnique_id = 10000;
// GLOBAL: CARMA2_HW 0x0067a290
// GLOBAL: CARMA2_SW 0x00674a00
// GLOBAL: CARMA2_CHEAT 0x00681b40
tCrush_net_detach_list_item gNet_crush_detach_list[8];

// GLOBAL: CARMA2_HW 0x0067b840
// GLOBAL: CARMA2_SW 0x00675fb0
// GLOBAL: CARMA2_CHEAT 0x006830f0
tCrush_net_semi_detach_bit_list_item gNet_crush_semi_detach_bit_list[8];

// GLOBAL: CARMA2_HW 0x0067b7d8
// GLOBAL: CARMA2_SW 0x00675f48
// GLOBAL: CARMA2_CHEAT 0x00683088
tCrush_net_full_detach_bit_list_item gNet_crush_full_detach_bit_list[8];

// GLOBAL: CARMA2_HW 0x00679558
// GLOBAL: CARMA2_SW 0x00673cc8
// GLOBAL: CARMA2_CHEAT 0x00680e08
tCrush_detach_list_item gCrush_detach_list[16];

// GLOBAL: CARMA2_HW 0x0067bd18
// GLOBAL: CARMA2_SW 0x00676488
// GLOBAL: CARMA2_CHEAT 0x006835c8
tCar_damge_crush_list_item gCar_damage_crush_list[8];

// GLOBAL: CARMA2_HW 0x00679698
// GLOBAL: CARMA2_SW 0x00673e08
// GLOBAL: CARMA2_CHEAT 0x00680f48
br_scalar gDistortion_factor;

// GLOBAL: CARMA2_HW 0x006796b0
// GLOBAL: CARMA2_SW 0x00673e20
// GLOBAL: CARMA2_CHEAT 0x00680f60
br_scalar gForce_to_movement_factor;

// GLOBAL: CARMA2_HW 0x006796ac
// GLOBAL: CARMA2_SW 0x00673e1c
// GLOBAL: CARMA2_CHEAT 0x00680f5c
tDriver gDetached_bit_driver;

// GLOBAL: CARMA2_HW 0x0067b7c4
// GLOBAL: CARMA2_SW 0x00675f34
// GLOBAL: CARMA2_CHEAT 0x00683074
tDriver gSplit_car_driver;

// GLOBAL: CARMA2_HW 0x00679550
// GLOBAL: CARMA2_SW 0x00673cc0
// GLOBAL: CARMA2_CHEAT 0x00680e00
br_scalar gMax_detach_time_ms;

// GLOBAL: CARMA2_HW 0x006796c8
// GLOBAL: CARMA2_SW 0x00673e38
// GLOBAL: CARMA2_CHEAT 0x00680f78
tCrush_list_item gCrush_lists[8];

// GLOBAL: CARMA2_HW 0x006796bc
// GLOBAL: CARMA2_SW 0x00673e2c
// GLOBAL: CARMA2_CHEAT 0x00680f6c
int gCount_queued_drone_crushes;

// GLOBAL: CARMA2_HW 0x0067baa0
// GLOBAL: CARMA2_SW 0x00676210
// GLOBAL: CARMA2_CHEAT 0x00683350
int gFire_off_crush_ids[10];

// GLOBAL: CARMA2_HW 0x0067bad0
// GLOBAL: CARMA2_SW 0x00676240
// GLOBAL: CARMA2_CHEAT 0x00683380
int gCount_crush_detach_list;

// GLOBAL: CARMA2_HW 0x0067bad8
// GLOBAL: CARMA2_SW 0x00676248
// GLOBAL: CARMA2_CHEAT 0x00683388
tQueued_drone_crush gQueued_drone_crushes[4];

// GLOBAL: CARMA2_HW 0x0067bdfc
// GLOBAL: CARMA2_SW 0x0067656c
// GLOBAL: CARMA2_CHEAT 0x006836ac
int gINT_0067bdfc;

// GLOBAL: CARMA2_HW 0x0067be08
// GLOBAL: CARMA2_SW 0x00676578
// GLOBAL: CARMA2_CHEAT 0x006836b8
tU8 gCrush_data_entry_counter;

// GLOBAL: CARMA2_HW 0x0067bdf0
// GLOBAL: CARMA2_SW 0x00676560
// GLOBAL: CARMA2_CHEAT 0x006836a0
int gCount_net_crush_detach_list;

// GLOBAL: CARMA2_HW 0x0067b838
// GLOBAL: CARMA2_SW 0x00675fa8
// GLOBAL: CARMA2_CHEAT 0x006830e8
int gCount_net_crush_semi_detach_bit_list;

// GLOBAL: CARMA2_HW 0x0067b83c
// GLOBAL: CARMA2_SW 0x00675fac
// GLOBAL: CARMA2_CHEAT 0x006830ec
tU16 gBend_counter; /* FIXME: unknown name and purpose, BendActor resets it before bending the models */

// GLOBAL: CARMA2_HW 0x0067bd60
// GLOBAL: CARMA2_SW 0x006764d0
// GLOBAL: CARMA2_CHEAT 0x00683610
int gCount_net_crush_full_detach_bit_list;

// GLOBAL: CARMA2_HW 0x0067b7cc
// GLOBAL: CARMA2_SW 0x00675f3c
// GLOBAL: CARMA2_CHEAT 0x0068307c
int gCount_car_damage_crush_list;

// GLOBAL: CARMA2_HW 0x006796b8
// GLOBAL: CARMA2_SW 0x00673e28
// GLOBAL: CARMA2_CHEAT 0x00680f68
br_scalar gMin_crush_force;

// GLOBAL: CARMA2_HW 0x0067944c
// GLOBAL: CARMA2_SW 0x00673bbc
// GLOBAL: CARMA2_CHEAT 0x00680cfc
br_scalar gNormal_force_to_detach;

// GLOBAL: CARMA2_HW 0x0067a18c
// GLOBAL: CARMA2_SW 0x006748fc
// GLOBAL: CARMA2_CHEAT 0x00681a3c
br_scalar gMin_bend_angle;

// GLOBAL: CARMA2_HW 0x0067b7b0
// GLOBAL: CARMA2_SW 0x00675f20
// GLOBAL: CARMA2_CHEAT 0x00683060
int gMin_bend_damage;

// GLOBAL: CARMA2_HW 0x0067b7b4
// GLOBAL: CARMA2_SW 0x00675f24
// GLOBAL: CARMA2_CHEAT 0x00683064
br_scalar gFlap_inertia_fudge_biscuit;

// GLOBAL: CARMA2_HW 0x0067b7d0
// GLOBAL: CARMA2_SW 0x00675f40
// GLOBAL: CARMA2_CHEAT 0x00683080
int gMax_split_damage;

// GLOBAL: CARMA2_HW 0x0067bac8
// GLOBAL: CARMA2_SW 0x00676238
// GLOBAL: CARMA2_CHEAT 0x00683378
br_scalar gMin_force_to_split_XZ_per_tonne;

// GLOBAL: CARMA2_HW 0x0067bacc
// GLOBAL: CARMA2_SW 0x0067623c
// GLOBAL: CARMA2_CHEAT 0x0068337c
br_scalar gMax_crush_dist_sq;

// GLOBAL: CARMA2_HW 0x0067be84
// GLOBAL: CARMA2_SW 0x006765f4
// GLOBAL: CARMA2_CHEAT 0x00683734
tU32 gUINT_0067be84;

// GLOBAL: CARMA2_HW 0x0067be88
// GLOBAL: CARMA2_SW 0x006765f8
// GLOBAL: CARMA2_CHEAT 0x00683738
tU32 gLast_flap_bits;

// GLOBAL: CARMA2_HW 0x0067bd5c
// GLOBAL: CARMA2_SW 0x006764cc
// GLOBAL: CARMA2_CHEAT 0x0068360c
br_scalar gMin_force_to_split_Y_per_tonne;

// GLOBAL: CARMA2_HW 0x0067bd64
// GLOBAL: CARMA2_SW 0x006764d4
// GLOBAL: CARMA2_CHEAT 0x00683614
int gMin_split_damage;

// GLOBAL: CARMA2_HW 0x0067bdec
// GLOBAL: CARMA2_SW 0x0067655c
// GLOBAL: CARMA2_CHEAT 0x0068369c
br_scalar gMax_crush_force;

// GLOBAL: CARMA2_HW 0x0067bdf4
// GLOBAL: CARMA2_SW 0x00676564
// GLOBAL: CARMA2_CHEAT 0x006836a4
int gMax_bend_damage;

// GLOBAL: CARMA2_HW 0x0067bdf8
// GLOBAL: CARMA2_SW 0x00676568
// GLOBAL: CARMA2_CHEAT 0x006836a8
br_scalar gTorque_to_snap_per_tonne;

// GLOBAL: CARMA2_HW 0x0067be00
// GLOBAL: CARMA2_SW 0x00676570
// GLOBAL: CARMA2_CHEAT 0x006836b0
br_scalar gChance_of_bending;

// GLOBAL: CARMA2_HW 0x0067be04
// GLOBAL: CARMA2_SW 0x00676574
// GLOBAL: CARMA2_CHEAT 0x006836b4
br_scalar gChance_of_inverse_buckle;

// GLOBAL: CARMA2_HW 0x0067be78
// GLOBAL: CARMA2_SW 0x006765e8
// GLOBAL: CARMA2_CHEAT 0x00683728
br_vector3 gBatty_gravity;

// GLOBAL: CARMA2_HW 0x0067a190
// GLOBAL: CARMA2_SW 0x00674900
// GLOBAL: CARMA2_CHEAT 0x00681a40
undefined4 gCrush_array_0067a190[10];

// GLOBAL: CARMA2_HW 0x0067b7c8
// GLOBAL: CARMA2_SW 0x00675f38
// GLOBAL: CARMA2_CHEAT 0x00683078
int gCount_net_crush_reattach_bit_list;

// GLOBAL: CARMA2_HW 0x0067be10
// GLOBAL: CARMA2_SW 0x00676580
// GLOBAL: CARMA2_CHEAT 0x006836c0
tCrush_net_reattach_bit_list_item gNet_crush_reattach_bit_list[8];

// GLOBAL: CARMA2_HW 0x00679440
// GLOBAL: CARMA2_SW 0x00673bb0
// GLOBAL: CARMA2_CHEAT 0x00680cf0
undefined4 gDAT_00679440;

// GLOBAL: CARMA2_HW 0x00679444
// GLOBAL: CARMA2_SW 0x00673bb4
// GLOBAL: CARMA2_CHEAT 0x00680cf4
br_vertex* gDAT_00679444;

// GLOBAL: CARMA2_HW 0x006796c0
// GLOBAL: CARMA2_SW 0x00673e30
// GLOBAL: CARMA2_CHEAT 0x00680f70
br_vertex* gDAT_006796c0;

// GLOBAL: CARMA2_HW 0x006796c4
// GLOBAL: CARMA2_SW 0x00673e34
// GLOBAL: CARMA2_CHEAT 0x00680f74
br_vertex* gDAT_006796c4;

typedef struct {
    tU16 vertex1;
    tU16 vertex2;
    tU16 split_vertex1;
    tU16 split_vertex2;
    tU8 needs_update;
    undefined field_0x9;
} tSplit_vertex; /* FIXME: name is a guess */

// GLOBAL: CARMA2_HW 0x0067a3b0
// GLOBAL: CARMA2_SW 0x00674b20
// GLOBAL: CARMA2_CHEAT 0x00681c60
tSplit_vertex gSplit_vertices_0067a3b0[512]; /* FIXME: size is a guess (space up to the next known global) */

// GLOBAL: CARMA2_HW 0x0067be70
// GLOBAL: CARMA2_SW 0x006765e0
// GLOBAL: CARMA2_CHEAT 0x00683720
br_face* gDAT_0067be70;

// GLOBAL: CARMA2_HW 0x006796a0
// GLOBAL: CARMA2_SW 0x00673e10
// GLOBAL: CARMA2_CHEAT 0x00680f50
tCrush_info_buffer gDetached_bit_crush_info_buffer;

// GLOBAL: CARMA2_HW 0x00679448
// GLOBAL: CARMA2_SW 0x00673bb8
// GLOBAL: CARMA2_CHEAT 0x00680cf8
tPhysics_object* gDetached_bit_collision_infos;

// GLOBAL: CARMA2_HW 0x0067bd68
// GLOBAL: CARMA2_SW 0x006764d8
// GLOBAL: CARMA2_CHEAT 0x00683618
tPhysics_joint* gTrack_crush_joints[32] = { 0 };

// GLOBAL: CARMA2_HW 0x0067bde8
// GLOBAL: CARMA2_SW 0x00676558
// GLOBAL: CARMA2_CHEAT 0x00683698
br_scalar gMin_bend_force = 0.f;

// GLOBAL: CARMA2_HW 0x0067b7b8
// GLOBAL: CARMA2_SW 0x00675f28
// GLOBAL: CARMA2_CHEAT 0x00683068
tCrush_info_buffer gSplit_car_crush_info_buffer;

// GLOBAL: CARMA2_HW 0x0067a188
// GLOBAL: CARMA2_SW 0x006748f8
// GLOBAL: CARMA2_CHEAT 0x00681a38
tPhysics_object* gSplit_car_collision_infos;

// GLOBAL: CARMA2_HW 0x006796b4
// GLOBAL: CARMA2_SW 0x00673e24
// GLOBAL: CARMA2_CHEAT 0x00680f64
tPhysics_shape* gGonad_sphere_collision_shape;

// GLOBAL: CARMA2_HW 0x0067bd58
// GLOBAL: CARMA2_SW 0x006764c8
// GLOBAL: CARMA2_CHEAT 0x00683608
int gCount_toggled_doors;

// GLOBAL: CARMA2_HW 0x00679450
// GLOBAL: CARMA2_SW 0x00673bc0
// GLOBAL: CARMA2_CHEAT 0x00680d00
tToggled_door gToggled_doors[16];

// FUNCTION: CARMA2_HW 0x00429bb0
// FUNCTION: CARMA2_SW 0x00429c40
// FUNCTION: CARMA2_CHEAT 0x00429d40
void C2_HOOK_FASTCALL ReadCrushSettings(FILE* pF) {
    char s[256];
    char *result;

    while (1) {
        result = GetALineAndDontArgue(pF, s);
        if (result == NULL) {
            break;
        }
        if (strcmp("START OF CRUSH SETTINGS", s) == 0) {
            break;
        }
    }
    if (result == NULL) {
        PDFatalError("Can't find start of CRUSH SETTINGS in .TXT file");
    }
    if (GetAnInt(pF) != 4) {
        PDFatalError("Wrong version of CRUSH SETTINGS");
    }
    /* CRUSHING */
    gDistortion_factor = GetAScalar(pF);
    gMin_crush_force = GetAScalar(pF);
    gMax_crush_force = GetAScalar(pF);
    gForce_to_movement_factor = GetAScalar(pF);
    gMax_crush_dist_sq = GetAScalar(pF);

    /* SPLITTING */
    gMin_force_to_split_XZ_per_tonne = GetAScalar(pF);
    gMin_force_to_split_Y_per_tonne = GetAScalar(pF);
    gMin_split_damage = GetAnInt(pF);
    gMax_split_damage = GetAnInt(pF);

    /* BUCKLING */
    gChance_of_inverse_buckle = GetAScalar(pF);

    /* FLAPPING AND JOINT SNAPPING */
    gFlap_inertia_fudge_biscuit = GetAScalar(pF);
    gBatty_gravity.v[1] = GetAScalar(pF);
    gTorque_to_snap_per_tonne = GetAScalar(pF);

    /* DETACHING */
    gMax_detach_time_ms = GetAScalar(pF);
    gNormal_force_to_detach = GetAScalar(pF);

    /* BENDING */
    gMin_bend_force = GetAScalar(pF);
    gChance_of_bending = GetAScalar(pF);
    gMin_bend_angle = GetAScalar(pF);
    gMin_bend_damage = GetAnInt(pF);
    gMax_bend_damage = GetAnInt(pF);
    while (1) {
        result = GetALineAndDontArgue(pF, s);
        if (result == NULL) {
            break;
        }
        if (strcmp("END OF CRUSH SETTINGS", s) == 0) {
            break;
        }
    }
    if (result == NULL) {
        PDFatalError("Can't find end of CRUSH SETTINGS in .TXT file");
    }
}

void C2_HOOK_FASTCALL ClearCrushLists(void) {
    tCrush_list_item* list;

    for (list = gCrush_lists; list->car_spec != NULL; list++) {
        list->car_spec = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x00429d90
// FUNCTION: CARMA2_SW 0x00429e20
// FUNCTION: CARMA2_CHEAT 0x00429f20
void C2_HOOK_FASTCALL RemoveCarFromCrushLists(tCar_spec* pCar_spec) {
    int i;
    int new_count;

    C2_HOOK_BUG_ON(sizeof(tCrush_net_detach_list_item) != 0x24);
    C2_HOOK_BUG_ON(sizeof(tCrush_net_semi_detach_bit_list_item) != 0x4c);
    C2_HOOK_BUG_ON(sizeof(tCrush_net_full_detach_bit_list_item) != 0xc);
    C2_HOOK_BUG_ON(sizeof(tCrush_net_reattach_bit_list_item) != 0xc);
    C2_HOOK_BUG_ON(sizeof(tCrush_detach_list_item) != 0x14);
    C2_HOOK_BUG_ON(sizeof(tToggled_door) != 0x10);
    C2_HOOK_BUG_ON(sizeof(tCar_damge_crush_list_item) != 0x8);

    for (i = 0, new_count = 0; i < gCount_net_crush_detach_list; i++) {
        if (gNet_crush_detach_list[i].car != pCar_spec) {
            if (new_count != i) {
                gNet_crush_detach_list[new_count] = gNet_crush_detach_list[i];
            }
            new_count++;
        }
    }
    gCount_net_crush_detach_list = new_count;

    for (i = 0, new_count = 0; i < gCount_net_crush_semi_detach_bit_list; i++) {
        if (gNet_crush_semi_detach_bit_list[i].car != pCar_spec) {
            if (new_count != i) {
                gNet_crush_semi_detach_bit_list[new_count] = gNet_crush_semi_detach_bit_list[i];
            }
            new_count++;
        }
    }
    gCount_net_crush_semi_detach_bit_list = new_count;

    for (i = 0, new_count = 0; i < gCount_net_crush_full_detach_bit_list; i++) {
        if (gNet_crush_full_detach_bit_list[i].car != pCar_spec) {
            if (new_count != i) {
                gNet_crush_full_detach_bit_list[new_count] = gNet_crush_full_detach_bit_list[i];
            }
            new_count++;
        }
    }
    gCount_net_crush_full_detach_bit_list = new_count;

    for (i = 0, new_count = 0; i < gCount_net_crush_reattach_bit_list; i++) {
        if (gNet_crush_reattach_bit_list[i].car != pCar_spec) {
            if (new_count != i) {
                gNet_crush_reattach_bit_list[new_count] = gNet_crush_reattach_bit_list[i];
            }
            new_count++;
        }
    }
    gCount_net_crush_reattach_bit_list = new_count;

    for (i = 0, new_count = 0; i < gCount_crush_detach_list; i++) {
        if (gCrush_detach_list[i].car != pCar_spec) {
            if (new_count != i) {
                gCrush_detach_list[new_count] = gCrush_detach_list[i];
            }
            new_count++;
        }
    }
    gCount_crush_detach_list = new_count;

    for (i = 0, new_count = 0; i < gCount_toggled_doors; i++) {
        if (gToggled_doors[i].car != pCar_spec) {
            if (new_count != i) {
                gToggled_doors[new_count] = gToggled_doors[i];
            }
            new_count++;
        }
    }
    gCount_toggled_doors = new_count;

    for (i = 0, new_count = 0; i < gCount_car_damage_crush_list; i++) {
        if (gCar_damage_crush_list[i].car != pCar_spec) {
            if (new_count != i) {
                gCar_damage_crush_list[new_count] = gCar_damage_crush_list[i];
            }
            new_count++;
        }
    }
    gCount_car_damage_crush_list = new_count;
}

// FUNCTION: CARMA2_HW 0x00429fa0
// FUNCTION: CARMA2_SW 0x0042a030
// FUNCTION: CARMA2_CHEAT 0x0042a130
void C2_HOOK_FASTCALL InitCrushSystems(void) {
    int i;

    memset(gCrush_array_0067a190, 0, sizeof(gCrush_array_0067a190));
    gDAT_00679440 = 0;
    gDetached_bit_crush_info_buffer.capacity = 16;
    gDetached_bit_crush_info_buffer.crush_infos = BrMemAllocate(gDetached_bit_crush_info_buffer.capacity * sizeof(tNon_car_spec), kMem_crush_data);
    gDetached_bit_collision_infos = BrMemAllocate(gDetached_bit_crush_info_buffer.capacity * sizeof(tPhysics_object), kMem_crush_data);
    for (i = 0; i < gDetached_bit_crush_info_buffer.capacity; i++) {
        gDetached_bit_crush_info_buffer.crush_infos[i].tumble_factor = 1.0f;
        gDetached_bit_crush_info_buffer.crush_infos[i].tumble_threshold = 0.28985506f;
        gDetached_bit_crush_info_buffer.crush_infos[i].collision_info = &gDetached_bit_collision_infos[i];
        gDetached_bit_collision_infos[i].shape = (tPhysics_shape*)AllocateShapePolyhedron(16, kMem_crush_data);
    }
    gDetached_bit_crush_info_buffer.driver = eDriver_detached_bit;
    for (i = 0; i < (int)REC2_ASIZE(gTrack_crush_joints); i++) {
        gTrack_crush_joints[i] = AllocatePhysicsJoint(3, kMem_crush_data);
    }
    gSplit_car_crush_info_buffer.capacity = 3;
    gSplit_car_crush_info_buffer.crush_infos = BrMemAllocate(gSplit_car_crush_info_buffer.capacity * sizeof(tNon_car_spec), kMem_crush_data);
    gSplit_car_collision_infos = BrMemAllocate(gSplit_car_crush_info_buffer.capacity * sizeof(tPhysics_object), kMem_crush_data);
    for (i = 0; i < gSplit_car_crush_info_buffer.capacity; i++) {
        int j;
        tPhysics_shape* shape = NULL;

        gSplit_car_crush_info_buffer.crush_infos[i].tumble_factor = 0.0f;
        gSplit_car_crush_info_buffer.crush_infos[i].collision_info = &gSplit_car_collision_infos[i];
        for (j = 0; j < 4; j++) {
            tPhysics_shape* polyhedron = (tPhysics_shape*)AllocateShapePolyhedron(16, kMem_crush_data);

            if (shape != NULL) {
                shape->common.next = polyhedron;
            } else {
                gSplit_car_collision_infos[i].shape = polyhedron;
            }
            shape = polyhedron;
        }
        if (shape != NULL) {
            shape->common.next = NULL;
        }
    }
    gSplit_car_crush_info_buffer.driver = eDriver_split_car;
    gGonad_sphere_collision_shape = (tPhysics_shape*)AllocateShapeSphere(kMem_crush_data);
}

// FUNCTION: CARMA2_HW 0x0042a190
// FUNCTION: CARMA2_SW 0x0042a220
// FUNCTION: CARMA2_CHEAT 0x0042a320
void C2_HOOK_FASTCALL ResetCrushSystems(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gTrack_crush_joints); i++) {
        gTrack_crush_joints[i]->type = eJoint_none;
    }
    gDetached_bit_crush_info_buffer.field_0x8 = 0;
    gSplit_car_crush_info_buffer.field_0x8 = 0;
    ClearCrushLists();
    gCount_queued_drone_crushes = 0;
    gCount_crush_detach_list = 0;
    gINT_0067bdfc = 0;
    gCount_toggled_doors = 0;
    gCrush_data_entry_counter = 0;
    gCount_net_crush_detach_list = 0;
    gCount_net_crush_semi_detach_bit_list = 0;
    gCount_net_crush_full_detach_bit_list = 0;
    gCount_net_crush_reattach_bit_list = 0;
    gCount_car_damage_crush_list = 0;
}

// FUNCTION: CARMA2_HW 0x0042a550
// FUNCTION: CARMA2_SW 0x0042a5e0
// FUNCTION: CARMA2_CHEAT 0x0042a6e0
void C2_HOOK_FASTCALL ReadCrushData(FILE* pF, tCar_crush_buffer_entry* pCar_crush_buffer_entry, tBrender_storage* pBrender_storage) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gSoftness_names) != 6);
    C2_HOOK_BUG_ON(REC2_ASIZE(gCrush_type_names) != 3);
    C2_HOOK_BUG_ON(REC2_ASIZE(gEase_of_detachment_names) != 5);
    C2_HOOK_BUG_ON(REC2_ASIZE(gCar_crush_shape_names) != 2);
    C2_HOOK_BUG_ON(REC2_ASIZE(gDetach_type_names) != 4);
    C2_HOOK_STATIC_ASSERT_STRUCT_MEMBER_SIZE(tCar_crush_detach_data, shape_points, 16 * sizeof(int));

    GetAString(pF, pCar_crush_buffer_entry->actor_name);
    if (strlen(pCar_crush_buffer_entry->actor_name) < 4) {
        PDFatalError("Less than 4 chars in car actor identifier");
    }
    DRstrlwr(pCar_crush_buffer_entry->actor_name);
    switch (GetALineAndInterpretCommand(pF, gSoftness_names, REC2_ASIZE(gSoftness_names))) {
    case eSoftness_VerySoft:
        pCar_crush_buffer_entry->softness_factor = 4.0f;
        break;
    case eSoftness_Soft:
        pCar_crush_buffer_entry->softness_factor = 2.0f;
        break;
    default:
        pCar_crush_buffer_entry->softness_factor = 1.0f;
        break;
    case eSoftness_Hard:
        pCar_crush_buffer_entry->softness_factor = 0.5f;
        break;
    case eSoftness_VeryHard:
        pCar_crush_buffer_entry->softness_factor = 0.25f;
        break;
    case eSoftness_Uncrushable:
        pCar_crush_buffer_entry->softness_factor = 0.0f;
        break;
    }
    pCar_crush_buffer_entry->id = gCrush_data_entry_counter;
    gCrush_data_entry_counter++;

    switch (GetALineAndInterpretCommand(pF, gCrush_type_names, REC2_ASIZE(gCrush_type_names))) {
    case eCrushType_Flap:
        C2_HOOK_BUG_ON(sizeof(tCar_crush_flap_data) != 0x2c);
        pCar_crush_buffer_entry->flap_data = BrMemAllocate(sizeof(tCar_crush_flap_data), kMem_crush_data);
        pCar_crush_buffer_entry->flap_data->hinge0 = GetAnInt(pF);
        pCar_crush_buffer_entry->flap_data->hinge1 = GetAnInt(pF);
        pCar_crush_buffer_entry->flap_data->hinge2 = GetAnInt(pF);
        pCar_crush_buffer_entry->flap_data->field_0x4 = 0;
        pCar_crush_buffer_entry->flap_data->field_0x2 = 0;
        pCar_crush_buffer_entry->flap_data->field_0x6 = BR_ANGLE_DEG(90);
        pCar_crush_buffer_entry->flap_data->field_0x8 = BR_ANGLE_DEG(90);
        pCar_crush_buffer_entry->flap_data->kev_o_flap = GetAnInt(pF);
        pCar_crush_buffer_entry->flap_data->field_0x14 = 1;
        pCar_crush_buffer_entry->flap_data->field_0x15 = 0;
        pCar_crush_buffer_entry->flap_data->field_0x18 = 0;
        if (strstr(pCar_crush_buffer_entry->actor_name, "door") != NULL || strstr(pCar_crush_buffer_entry->actor_name, "dor") != NULL) {
            pCar_crush_buffer_entry->flap_data->is_door = 1;
        } else {
            pCar_crush_buffer_entry->flap_data->is_door = 0;
        }
        C2_HOOK_BUG_ON(sizeof(tCar_crush_detach_data) != 0x88);
        pCar_crush_buffer_entry->detach_data = BrMemAllocate(sizeof(tCar_crush_detach_data), kMem_crush_data);
        pCar_crush_buffer_entry->detach_data->field_0x0 = 0.f;
        switch (GetALineAndInterpretCommand(pF, gEase_of_detachment_names, REC2_ASIZE(gEase_of_detachment_names))) {
        case eEaseOfDetachment_VeryEasy:
            pCar_crush_buffer_entry->detach_data->force = gNormal_force_to_detach * 0.25f;
            break;
        case eEaseOfDetachment_Easy:
            pCar_crush_buffer_entry->detach_data->force = gNormal_force_to_detach * 0.5f;
            break;
        case eEaseOfDetachment_Normal:
        default:
            pCar_crush_buffer_entry->detach_data->force = gNormal_force_to_detach;
            break;
        case eEaseOfDetachment_Hard:
            pCar_crush_buffer_entry->detach_data->force = gNormal_force_to_detach * 2.0f;
            break;
        case eEaseOfDetachment_VeryHard:
            pCar_crush_buffer_entry->detach_data->force = gNormal_force_to_detach * 4.0f;
            break;
        }
        if (pCar_crush_buffer_entry->flap_data->kev_o_flap) {
            pCar_crush_buffer_entry->detach_data->type = eDetachType_kev_o_flap;
        } else {
            pCar_crush_buffer_entry->detach_data->type = eDetachType_fully_detachable;
        }
        switch (GetALineAndInterpretCommand(pF, gCar_crush_shape_names, REC2_ASIZE(gCar_crush_shape_names))) {
        case eCarCrushShape_poly:
            pCar_crush_buffer_entry->detach_data->count_shape_points = GetAnInt(pF);
            for (i = 0; i < pCar_crush_buffer_entry->detach_data->count_shape_points; i++) {
                pCar_crush_buffer_entry->detach_data->shape_points[i] = GetAnInt(pF);
            }
            break;
        case eCarCrushShape_box:
        default:
            pCar_crush_buffer_entry->detach_data->count_shape_points = 0;
            break;
        }
        pCar_crush_buffer_entry->detach_data->field_0x28 = 0;
        break;
    case eCrushType_Detach:
        C2_HOOK_BUG_ON(sizeof(tCar_crush_detach_data) != 0x88);
        pCar_crush_buffer_entry->detach_data = BrMemAllocate(sizeof(tCar_crush_detach_data), kMem_crush_data);
        pCar_crush_buffer_entry->detach_data->field_0x0 = 0.f;
        switch (GetALineAndInterpretCommand(pF, gEase_of_detachment_names, REC2_ASIZE(gEase_of_detachment_names))) {
        case eEaseOfDetachment_VeryEasy:
            pCar_crush_buffer_entry->detach_data->force = gNormal_force_to_detach * 0.25f;
            break;
        case eEaseOfDetachment_Easy:
            pCar_crush_buffer_entry->detach_data->force = gNormal_force_to_detach * 0.5f;
            break;
        case eEaseOfDetachment_Normal:
        default:
            pCar_crush_buffer_entry->detach_data->force = gNormal_force_to_detach;
            break;
        case eEaseOfDetachment_Hard:
            pCar_crush_buffer_entry->detach_data->force = gNormal_force_to_detach * 2.0f;
            break;
        case eEaseOfDetachment_VeryHard:
            pCar_crush_buffer_entry->detach_data->force = gNormal_force_to_detach * 4.0f;
            break;
        }
        pCar_crush_buffer_entry->detach_data->type = GetALineAndInterpretCommand(pF, gDetach_type_names, REC2_ASIZE(gDetach_type_names));
        if (pCar_crush_buffer_entry->detach_data->type == eDetachType_joint_index) {
            pCar_crush_buffer_entry->detach_data->field_0x30 = GetAnInt(pF);
        }
        switch (GetALineAndInterpretCommand(pF, gCar_crush_shape_names, REC2_ASIZE(gCar_crush_shape_names))) {
        case eCarCrushShape_poly:
            pCar_crush_buffer_entry->detach_data->count_shape_points = GetAnInt(pF);
            if (pCar_crush_buffer_entry->detach_data->count_shape_points > (int)REC2_ASIZE(pCar_crush_buffer_entry->detach_data->shape_points)) {
                PDFatalError("Too many sample points in crush data");
            }
            for (i = 0; i < pCar_crush_buffer_entry->detach_data->count_shape_points; i++) {
                pCar_crush_buffer_entry->detach_data->shape_points[i] = GetAnInt(pF);
            }
            break;
        case eCarCrushShape_box:
        default:
            pCar_crush_buffer_entry->detach_data->count_shape_points = 0;
            break;
        }
        pCar_crush_buffer_entry->detach_data->field_0x28 = 0;
        break;
    }
    if (gNet_mode != eNet_mode_none && pCar_crush_buffer_entry->detach_data != NULL) {
        pCar_crush_buffer_entry->detach_data->count_shape_points = 0;
    }
    pCar_crush_buffer_entry->field_0x2c = 0;
    ReadSmashableData(pF, pCar_crush_buffer_entry, pBrender_storage);
}

// FUNCTION: CARMA2_HW 0x0042a220
// FUNCTION: CARMA2_SW 0x0042a2b0
// FUNCTION: CARMA2_CHEAT 0x0042a3b0
intptr_t C2_HOOK_CDECL CreateDefaultCrushDataCB(br_actor* pActor, void* pData) {
    tUser_crush_data* user_crush;

    C2_HOOK_BUG_ON(sizeof(tCar_crush_buffer_entry) != 0x40);
    C2_HOOK_STATIC_ASSERT_STRUCT_MEMBER_SIZE(tCar_crush_buffer_entry, actor_name, 0x10);

    if (pActor->type != BR_ACTOR_MODEL) {
        return 0;
    }
    user_crush = pActor->user;
    if (user_crush == NULL || user_crush->crush_data != NULL || user_crush->groove != NULL) {
        return 0;
    }
    user_crush->crush_data = BrMemAllocate(sizeof(tCar_crush_buffer_entry), kMem_crush_data);
    strncpy(user_crush->crush_data->actor_name, pActor->identifier, sizeof(user_crush->crush_data->actor_name) - 1);
    user_crush->crush_data->id = 0xe9;
    user_crush->crush_data->softness_factor = 1.f;
    user_crush->crush_data->field_0x2c = 0;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0042a210
// FUNCTION: CARMA2_SW 0x0042a2a0
// FUNCTION: CARMA2_CHEAT 0x0042a3a0
void C2_HOOK_FASTCALL CreateDefaultCrushData(br_actor* pActor, tCar_spec* pCar_spec) {
    DRActorEnumRecurse(pActor, CreateDefaultCrushDataCB, pCar_spec);
}

// ReadMasterCrushData

// FUNCTION: CARMA2_HW 0x0042a280
// FUNCTION: CARMA2_SW 0x0042a310
// FUNCTION: CARMA2_CHEAT 0x0042a410
int C2_HOOK_FASTCALL LoadCrushDataFile(tCar_crush_buffer* pCar_crush_buffer, const char* pPath, tBrender_storage* pBrender_storage, tCar_crush_spec** pCar_crush_spec) {
    int i;
    int j;
    int k;
    FILE* f;
    char s[256];
    int count;
    int version;
    int version_le_100;
    tCar_crush_spec* car_crush;

    *pCar_crush_spec = NULL;
    pCar_crush_buffer->count_entries = 0;
    f = DRfopen(pPath, "rt");
    if (f == NULL) {
        return 1;
    }
    GetALineAndDontArgue(f, s);
    if (sscanf(s, "VERSION %d", &version) != 1) {
        FatalError(kFatalError_WrongCrushDataFileVersion_SDD, pPath, 0, 4);
    }
    if (version > 100) {
        version_le_100 = 0;
        version -= 100;
    } else {
        version_le_100 = 1;
    }
    if (version != 4) {
        FatalError(kFatalError_WrongCrushDataFileVersion_SDD, pPath, version, 4);
    }
    car_crush = BrMemAllocate(sizeof(tCar_crush_spec), kMem_crush_data);
    *pCar_crush_spec = car_crush;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            car_crush->count_limits.counts[i][j] = GetAnInt(f);
            if (car_crush->count_limits.counts[i][j] == 0) {
                continue;
            }
            if (car_crush->count_limits.counts[i][j] > 2) {
                FatalError(kFatalError_TooManyCrushLimits);
            }
            for (k = 0; k < car_crush->count_limits.counts[i][j]; k++) {
                car_crush->limits.limits[i][j].values[k] = GetAScalar(f);
            }
        }
    }
    car_crush->field_0x134 = 0;
    car_crush->field_0x144 = 0;
    car_crush->bendability_factor = GetAScalar(f);
    car_crush->bend_z_min = GetAScalar(f);
    car_crush->bend_z_max = GetAScalar(f);
    car_crush->field_0x270 = 0;
    car_crush->field_0x2b0 = 0;
    car_crush->field_0x4b8 = 0;
    car_crush->snappability_factor = GetAScalar(f);
    car_crush->split_y_pos = GetAScalar(f);
    {
        float x;
        float y;
        float z;

        GetThreeFloats(f, &x, &y, &z);
        BrVector3Set(&car_crush->driver_position, x, y, z);
    }
    car_crush->model_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    car_crush->actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrActorAdd(car_crush->actor, car_crush->model_actor);
    car_crush->actor->identifier = BrResStrDup(car_crush->actor, "Sx?!");
    (*pCar_crush_spec)->version_le_100 = version_le_100;
    count = GetAnInt(f);
    pCar_crush_buffer->count_entries = count;
    (*pCar_crush_spec)->nb_entries = count;
    if (pCar_crush_buffer->count_entries != 0) {
        if (pCar_crush_buffer->count_entries > kMax_crush_datas) {
            FatalError(kFatalError_TooManyCrushDatas);
        }
        gCrush_data_entry_counter = 1;
        for (i = 0; i < pCar_crush_buffer->count_entries; i++) {
            pCar_crush_buffer->entries[i] = BrMemAllocate(sizeof(tCar_crush_buffer_entry), kMem_crush_data);
            ReadCrushData(f, pCar_crush_buffer->entries[i], pBrender_storage);
        }
    }
    PFfclose(f);
    return 0;
}

// LinkCrushDataToActor

// LinkCrushDataToActors

// FUNCTION: CARMA2_HW 0x0042a940
// FUNCTION: CARMA2_SW 0x0042a9d0
// FUNCTION: CARMA2_CHEAT 0x0042aad0
void C2_HOOK_FASTCALL LinkCarCrushDatas(br_actor* pActor, tCar_crush_buffer* pBuffer) {
    DRActorEnumRecurse(pActor, LinkCarCrushData, pBuffer);
}

// FUNCTION: CARMA2_HW 0x0042a950
// FUNCTION: CARMA2_SW 0x0042a9e0
// FUNCTION: CARMA2_CHEAT 0x0042aae0
intptr_t C2_HOOK_CDECL LinkCarCrushData(br_actor* pActor, void* pData) {
    int i;
    tUser_crush_data* user_crush;
    tCar_crush_buffer* car_crush_buffer;

    car_crush_buffer = pData;
    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 0;
    }
    user_crush->crush_data = NULL;
    for (i = 0; i < car_crush_buffer->count_entries; i++) {
        if (car_crush_buffer->entries[i] != NULL && DRStricmp(car_crush_buffer->entries[i]->actor_name, pActor->identifier) == 0) {
            user_crush->crush_data = car_crush_buffer->entries[i];
            return 0;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0042ac70
// FUNCTION: CARMA2_SW 0x0042ad00
// FUNCTION: CARMA2_CHEAT 0x0042ae00
intptr_t C2_HOOK_CDECL AccumulateSquashVertices(br_actor* pActor, void* pData) {
    tAccumulateSquashVertices_UserData* context = pData;
    tUser_crush_data* crush_data = pActor->user;

    if (crush_data != NULL && crush_data->crush_data != NULL) {
        int i;

        for (i = 0; i < REC2_ASIZE(crush_data->models); i++) {
            if (crush_data->models[i] != NULL) {
                context->count_vertices += crush_data->models[i]->nvertices;
            }
        }
    }
    return 0;
}

inline void C2_HOOK_FASTCALL InitModelMasterCrushData(tCar_spec* pCar_spec) {
    tCar_crush_spec* car_crush;
    tAccumulateSquashVertices_UserData context;

    car_crush = pCar_spec->car_crush_spec;
    if (car_crush != NULL) {
        context.count_vertices = 0;
        context.bens_z_min = car_crush->bend_z_min;
        context.bens_z_max = car_crush->bend_z_max;
        DRActorEnumRecurse(pCar_spec->car_model_actor, AccumulateSquashVertices, &context);
        car_crush->field_0x154.field_0x78 = BrMemAllocate(context.count_vertices * sizeof(tCar_crush_vertex_data), kMem_crush_data);
        BrMatrix34Copy(&car_crush->model_actor->t.t.mat, &pCar_spec->car_model_actor->t.t.mat);
    }
}

// FUNCTION: CARMA2_HW 0x0042a9b0
// FUNCTION: CARMA2_SW 0x0042aa40
// FUNCTION: CARMA2_CHEAT 0x0042ab40
void C2_HOOK_FASTCALL InitNetworkShapesStuff(tCar_crush_spec* pCar_crush) {
    int i;

    C2_HOOK_BUG_ON(sizeof(tCar_crush_network_shapes) != 0x60);

    pCar_crush->field_0x24 = 0;
    pCar_crush->field_0x26 = 0;
    if (gNet_mode == eNet_mode_host) {
        pCar_crush->network_stuff = BrMemAllocate(sizeof(tCar_crush_network_shapes), kMem_crush_data);
        for (i = 1; i < gNumber_of_net_players; i++) {
            pCar_crush->network_stuff->items[i - 1].network_id = gNet_players[i].ID;
            pCar_crush->network_stuff->items[i - 1].field_0x4 = 0;
        }
    }
}

// FUNCTION: CARMA2_HW 0x0042acb0
// FUNCTION: CARMA2_SW 0x0042ad40
// FUNCTION: CARMA2_CHEAT 0x0042ae40
int C2_HOOK_CDECL IncreasingCompare(const void* pValue1, const void* pValue2) {
    if (*(const float*)pValue1 < *(const float*)pValue2) {
        return -1;
    } else if (*(const float*)pValue1 == *(const float*)pValue2) {
        return 0;
    } else {
        return 1;
    }
}

// FUNCTION: CARMA2_HW 0x0042ace0
// FUNCTION: CARMA2_SW 0x0042ad70
// FUNCTION: CARMA2_CHEAT 0x0042ae70
int C2_HOOK_CDECL DecreasingCompare(const void* pValue1, const void* pValue2) {
    if (*(const float*)pValue1 > *(const float*)pValue2) {
        return -1;
    } else if (*(const float*)pValue1 == *(const float*)pValue2) {
        return 0;
    } else {
        return 1;
    }
}

// FUNCTION: CARMA2_HW 0x0042b4c0
// FUNCTION: CARMA2_SW 0x0042b550
// FUNCTION: CARMA2_CHEAT 0x0042b650
tU16 C2_HOOK_FASTCALL CrushLimitNumber(const br_vector3* pPoint, const tCar_crush_limits* pLimits, const tCar_crush_count_limits* pCount_limits, int* pInvalid) {
    int number;
    int i;
    int mi;
    int ma;

    *pInvalid = 1;
    number = 0;
    for (i = REC2_ASIZE(pPoint->v) - 1; i >= 0; i--) {
        for (mi = 0; mi < pCount_limits->counts[i][1] - 1; mi++) {
            if (pPoint->v[i] < pLimits->limits[i][1].values[mi]) {
                *pInvalid = 0;
                break;
            }
        }
        number = (number << 2) | mi;
        for (ma = 0; ma < pCount_limits->counts[i][0] - 1; ma++) {
            if (pLimits->limits[i][0].values[ma] < pPoint->v[i]) {
                *pInvalid = 0;
                break;
            }
        }
        number = (number << 2) | ma;
    }
    return (tU16)number;
}

// FUNCTION: CARMA2_HW 0x0042b590
// FUNCTION: CARMA2_SW 0x0042b620
// FUNCTION: CARMA2_CHEAT 0x0042b720
intptr_t C2_HOOK_FASTCALL SoftnessOfNearestPointCB(br_actor* pActor, br_vector3* pPoint, void* pContext) {
    tSoftnessOfNearestPointCB_Context* context;
    float d_max;
    tCar_crush_buffer_entry* crush_data;
    br_model* model;
    br_vector3 delta;
    br_vector3 size;
    float d_min;
    tUser_crush_data* user_crush;
    float d;
    float size_sq;
    tU16 i;

    context = pContext;
    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 0;
    }
    crush_data = user_crush->crush_data;
    if (crush_data == NULL) {
        return 0;
    }
    model = user_crush->models[0];
    if (model == NULL) {
        return 0;
    }
    BrVector3Sub(&delta, context->point, pPoint);
    BrVector3Sub(&size, &model->bounds.max, &model->bounds.min);
    size_sq = BrVector3LengthSquared(&size);
    d_min = Vector3DistanceSquared(&model->bounds.min, &delta);
    d_max = Vector3DistanceSquared(&model->bounds.max, &delta);
    if (d_min > d_max) {
        d_max = d_min;
    }
    if (d_max - size_sq <= context->distance) {
        for (i = 0; i < model->nvertices; i++) {
            d = Vector3DistanceSquared(&model->vertices[i].p, &delta);
            if (d < context->distance) {
                context->distance = d;
                context->softness_factor = crush_data->softness_factor;
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0042b760
// FUNCTION: CARMA2_SW 0x0042b7f0
// FUNCTION: CARMA2_CHEAT 0x0042b8f0
intptr_t C2_HOOK_FASTCALL DRActorEnumRecurseWithTranslation(br_actor* pActor, br_vector3* pDelta, tDRActorEnumRecurseWithTranslation_cbfn* pCallback, void* pContext) {
    br_vector3 delta;
    intptr_t result;
    br_actor* a;

    if (pDelta != NULL) {
        BrVector3Copy(&delta, &pActor->t.t.translate.t);
        BrVector3Accumulate(&delta, pDelta);
    } else {
        BrVector3Set(&delta, 0.0f, 0.0f, 0.0f);
    }
    result = pCallback(pActor, &delta, pContext);
    if (result != 0) {
        return result;
    }
    for (a = pActor->children; a != NULL; a = a->next) {
        result = DRActorEnumRecurseWithTranslation(a, &delta, pCallback, pContext);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

inline float C2_HOOK_FASTCALL SoftnessOfNearestPoint(tCar_spec* pCar_spec, br_vector3* pPoint) {
    tSoftnessOfNearestPointCB_Context context;

    context.point = pPoint;
    context.distance = BR_SCALAR_MAX;
    context.softness_factor = 1.0f;
    DRActorEnumRecurseWithTranslation(pCar_spec->car_model_actor, NULL, SoftnessOfNearestPointCB, &context);
    return context.softness_factor;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0042b0e0
// FUNCTION: CARMA2_SW 0x0042b170
// FUNCTION: CARMA2_CHEAT 0x0042b270
void C2_HOOK_FASTCALL SetUpShapeLimitingStuff(tCar_crush_spec* pCar_crush, tCar_spec* pCar_spec) {
    br_bounds3 wheel_bounds;
    br_bounds3 bounds;
    br_matrix34 wheel_to_car;
    br_actor* wheel_actor;
    tUser_crush_data* user_crush;
    br_model* wheel_model;
    tCar_crush_shape_info* shape_info;
    int failed;
    tCar_crush_limits* limits;
    tCar_crush_count_limits* counts;
    int i;
    int j;

    BrVector3Copy(&wheel_bounds.min, &pCar_spec->wpos[0]);
    BrVector3Copy(&wheel_bounds.max, &pCar_spec->wpos[0]);
    for (i = 1; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            if (pCar_spec->wpos[i].v[j] < wheel_bounds.min.v[j]) {
                wheel_bounds.min.v[j] = pCar_spec->wpos[i].v[j];
            } else if (pCar_spec->wpos[i].v[j] > wheel_bounds.max.v[j]) {
                wheel_bounds.max.v[j] = pCar_spec->wpos[i].v[j];
            }
        }
    }
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
    wheel_bounds.min.v[1] = wheel_bounds.min.v[1] / WORLD_SCALE_D;
    wheel_bounds.min.v[0] = wheel_bounds.min.v[0] / WORLD_SCALE_D;
    wheel_bounds.min.v[2] = wheel_bounds.min.v[2] / WORLD_SCALE_D;
    wheel_bounds.max.v[0] = wheel_bounds.max.v[0] / WORLD_SCALE_D;
    wheel_bounds.max.v[1] = wheel_bounds.max.v[1] / WORLD_SCALE_D;
    wheel_bounds.max.v[2] = wheel_bounds.max.v[2] / WORLD_SCALE_D;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->wheel_actors); i++) {
        wheel_actor = pCar_spec->wheel_actors[i];
        if (wheel_actor == NULL || (user_crush = wheel_actor->user) == NULL || (wheel_model = user_crush->models[0]) == NULL) {
            continue;
        }
        BrActorToActorMatrix34(&wheel_to_car, wheel_actor, pCar_spec->car_model_actor);
        BrVector3Add(&bounds.min, &wheel_model->bounds.min, (br_vector3*)wheel_to_car.m[3]);
        BrVector3Add(&bounds.max, &wheel_model->bounds.max, (br_vector3*)wheel_to_car.m[3]);
        for (j = 0; j < 3; j++) {
            if (bounds.min.v[j] < wheel_bounds.min.v[j]) {
                wheel_bounds.min.v[j] = bounds.min.v[j];
            } else if (bounds.max.v[j] > wheel_bounds.max.v[j]) {
                wheel_bounds.max.v[j] = bounds.max.v[j];
            }
        }
    }
    limits = &pCar_crush->field_0xbc;
    counts = counts;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < pCar_crush->count_limits.counts[i][0]; j++) {
            limits->limits[i][0].values[j] = pCar_crush->limits.limits[i][0].values[j];
        }
        limits->limits[i][0].values[j] = wheel_bounds.max.v[i];
        counts->counts[i][0] = j + 1;
        for (j = 0; j < pCar_crush->count_limits.counts[i][1]; j++) {
            limits->limits[i][1].values[j] = pCar_crush->limits.limits[i][1].values[j];
        }
        limits->limits[i][1].values[j] = wheel_bounds.min.v[i];
        counts->counts[i][1] = j + 1;
    }
    for (i = 0; i < 3; i++) {
        qsort(limits->limits[i][0].values, counts->counts[i][0], sizeof(float), DecreasingCompare);
        qsort(limits->limits[i][1].values, counts->counts[i][1], sizeof(float), IncreasingCompare);
    }
    for (i = 0; i < pCar_crush->count_shapes; i++) {
        shape_info = &pCar_crush->field_0x4[i];
        for (j = 0; j < shape_info->count_points; j++) {
            shape_info->field_0x18[j].field_0x28 = CrushLimitNumber(&shape_info->field_0x18[j].field_0x0, limits, counts, &failed);
            if (failed == 0) {
                shape_info->field_0x18[j].field_0x24 = SoftnessOfNearestPoint(pCar_spec, &shape_info->field_0x18[j].field_0x0);
            } else {
                shape_info->field_0x18[j].field_0x24 = 0.0f;
            }
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL CopyShapePolyhedron(tCollision_shape_polyhedron* pDest, const tCollision_shape_polyhedron* pSource) {
    int i;

    pDest->common.type = kCollisionShapeType_Polyhedron;
    pDest->polyhedron.count_points = pSource->polyhedron.count_points;
    for (i = 0; i < pSource->polyhedron.count_points; i++) {
        BrVector3Copy(&pDest->polyhedron.points[i], &pSource->polyhedron.points[i]);
    }
    FillInShape((tPhysics_shape*)pDest);
}

inline void C2_HOOK_FASTCALL InitShapeStuff(tCar_crush_spec* pCar_crush, tPhysics_object* pCollision_info, tCar_spec* pCar_spec) {
    tPhysics_shape* shape;
    tCar_crush_shape_info* shape_info;
    int i;

    pCar_crush->count_shapes = 0;
    for (shape = pCollision_info->shape; shape != NULL; shape = shape->common.next) {
        pCar_crush->count_shapes += 1;
    }
    pCar_crush->field_0x4 = BrMemAllocate(pCar_crush->count_shapes * sizeof(tCar_crush_shape_info), kMem_crush_data);
    shape_info = pCar_crush->field_0x4;
    for (shape = pCollision_info->shape; shape != NULL; shape = shape->common.next) {
        shape_info->count_points = shape->polyhedron.polyhedron.count_points;
        shape_info->count_points_add_8 = shape_info->count_points + 8;
        shape_info->field_0x0 = AllocateShapePolyhedron(shape_info->count_points_add_8, kMem_crush_data);
        CopyShapePolyhedron(shape_info->field_0x0, &shape->polyhedron);
        shape_info->field_0x4 = AllocateShapePolyhedron(shape_info->count_points_add_8, kMem_crush_data);
        shape_info->field_0x18 = BrMemAllocate(shape_info->count_points_add_8 * sizeof(tCar_crush_reordered_shape_info), kMem_crush_data);
        for (i = 0; i < shape_info->count_points; i++) {
            BrVector3Copy(&shape_info->field_0x18[i].field_0x0, &shape->polyhedron.polyhedron.points[i]);
            BrVector3Copy(&shape_info->field_0x18[i].field_0xc, &shape_info->field_0x18[i].field_0x0);
            BrVector3Copy(&shape_info->field_0x18[i].field_0x18, &shape_info->field_0x18[i].field_0x0);
        }
        shape_info->field_0x8 = 0;
        shape_info++;
    }
    pCar_crush->field_0xc = pCollision_info->shape;
    pCollision_info->shape = (tPhysics_shape*)pCar_crush->field_0x4[0].field_0x0;
    for (i = 0; i < pCar_crush->count_shapes - 1; i++) {
        pCar_crush->field_0x4[i].field_0x0->common.next = (tPhysics_shape*)pCar_crush->field_0x4[i + 1].field_0x0;
    }
    pCar_crush->field_0x4[pCar_crush->count_shapes - 1].field_0x0->common.next = NULL;
    pCar_crush->expand_bounding_box = 0;
    SetUpShapeLimitingStuff(pCar_crush, pCar_spec);
    if (gNet_mode != eNet_mode_none) {
        InitNetworkShapesStuff(pCar_crush);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0042ad10
// FUNCTION: CARMA2_SW 0x0042ada0
// FUNCTION: CARMA2_CHEAT 0x0042aea0
void C2_HOOK_FASTCALL InitPhysMasterCrushData(tCar_spec* pCar_spec) {
    tCar_crush_spec* car_crush;
    tPhysics_object* collision_info;
    int i;

    car_crush = pCar_spec->car_crush_spec;
    if (car_crush == NULL) {
        return;
    }
    collision_info = pCar_spec->collision_info;
    if (collision_info == NULL) {
        return;
    }
    for (i = 0; i < 3; i++) {
        car_crush->limits.limits[i][0].values[car_crush->count_limits.counts[i][0]] = collision_info->bb1.min.v[i] - 0.028985508f;
        car_crush->limits.limits[i][1].values[car_crush->count_limits.counts[i][1]] = collision_info->bb1.max.v[i] + 0.028985508f;
        car_crush->count_limits.counts[i][0] += 1;
        car_crush->count_limits.counts[i][1] += 1;
    }
    InitShapeStuff(car_crush, collision_info, pCar_spec);
    for (i = 0; i < REC2_ASIZE(car_crush->field_0x564); i++) {
        car_crush->field_0x564[i] = AllocateShapeWireFrame(2, 1, kMem_crush_data);
        BrVector3InvScale(&car_crush->field_0x564[i]->wireframe.points[0], &pCar_spec->wpos[i], WORLD_SCALE);
        BrVector3InvScale(&car_crush->field_0x564[i]->wireframe.points[1], &pCar_spec->wpos[i], WORLD_SCALE);
        car_crush->field_0x564[i]->wireframe.points[1].v[1] = 0.0f;
        car_crush->field_0x564[i]->wireframe.lines[0].index1 = 0;
        car_crush->field_0x564[i]->wireframe.lines[0].index2 = 1;
        FillInShape((tPhysics_shape*)car_crush->field_0x564[i]);
    }
    car_crush->actor->user = pCar_spec;
    car_crush->field_0x574 = 0;
    for (i = 0; ; i++) {
        int c;

        c = tolower(pCar_spec->name[i]);
        if (c == 0) {
            break;
        }
        car_crush->field_0x574 = (car_crush->field_0x574 * 2 + c) & 0xffff;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL CheckHingePointOrder(tCar_crush_flap_data* pFlap_data, const br_model* pModel, const br_vector3* pCentre) {
    br_vector3 hinge01;
    br_vector3 hinge02;
    br_vector3 normal;
    br_vector3 offset;
    tU16 hinge;

    BrVector3Sub(&hinge01, &pModel->vertices[pFlap_data->hinge1].p, &pModel->vertices[pFlap_data->hinge0].p);
    BrVector3Sub(&hinge02, &pModel->vertices[pFlap_data->hinge2].p, &pModel->vertices[pFlap_data->hinge0].p);
    BrVector3Cross(&normal, &hinge02, &hinge01);
    Vector3Average(&offset, &pModel->bounds.min, &pModel->bounds.max);
    BrVector3Sub(&offset, &offset, pCentre);
    if (BrVector3Dot(&offset, &normal) > 0.0f) {
        hinge = pFlap_data->hinge1;
        pFlap_data->hinge1 = pFlap_data->hinge0;
        pFlap_data->hinge0 = hinge;
    }
}

// FUNCTION: CARMA2_HW 0x0042bb00
// FUNCTION: CARMA2_SW 0x0042bb90
// FUNCTION: CARMA2_CHEAT 0x0042bca0
tU16 C2_HOOK_FASTCALL FindNearestVertex(const br_vector3* pPoint, const br_model* pModel) {
    tU16 closest_vertex;
    tU16 i;
    float closest_distance;
    float distance;

    closest_vertex = 0;
    closest_distance = BR_SCALAR_MAX;
    for (i = 0; i < pModel->nvertices; i++) {
        distance = Vector3DistanceSquared(pPoint, &pModel->vertices[i].p);
        if (distance < closest_distance) {
            closest_vertex = i;
            closest_distance = distance;
        }
    }
    return closest_vertex;
}

inline float C2_HOOK_FASTCALL DistanceToBounds(const br_vector3* pPoint, const br_bounds3* pBounds) {
    float closest;
    float d;
    int i;

    closest = BR_SCALAR_MAX;
    for (i = 0; i < 3; i++) {
        d = (float)fabs(pPoint->v[i] - pBounds->min.v[i]);
        if (d < closest) {
            closest = d;
        }
        d = (float)fabs(pPoint->v[i] - pBounds->max.v[i]);
        if (d < closest) {
            closest = d;
        }
    }
    return closest;
}

inline tU16 C2_HOOK_FASTCALL FindNearestParentVertex(br_actor* pActor, const br_vector3* pPoint) {
    tUser_crush_data* parent_user;
    br_vector3 point;

    if (pActor->parent == NULL || (parent_user = pActor->parent->user) == NULL || parent_user->models[0] == NULL) {
        PDFatalError("I can't cope flapping bit doesn't have a valid parent");
    }
    BrMatrix34ApplyP(&point, pPoint, &pActor->t.t.mat);
    return FindNearestVertex(&point, parent_user->models[0]);
}

// FUNCTION: CARMA2_HW 0x0042bb90
// FUNCTION: CARMA2_SW 0x0042bc20
// FUNCTION: CARMA2_CHEAT 0x0042bd30
void C2_HOOK_FASTCALL SetUpSemiDetachJointStuff(tCar_crush_detach_data* pDetach_data, const br_model* pModel, const br_bounds3* pBounds) {
    const br_vector3* bounds[2];
    tU8 closest_index;
    br_vector3 point;
    float closest;
    int i;
    br_vector3 corner;
    float d;

    bounds[1] = &pModel->bounds.max;
    bounds[0] = &pModel->bounds.min;
    if (pDetach_data->type == eDetachType_joint_index) {
        closest = BR_SCALAR_MAX;
        BrVector3Copy(&point, &pModel->vertices[pDetach_data->field_0x30].p);
        for (i = 0; i < 8; i++) {
            BrVector3Set(&corner, bounds[i & 1]->v[0], bounds[(i >> 1) & 1]->v[1], bounds[(i >> 2) & 1]->v[2]);
            d = Vector3DistanceSquared(&corner, &point);
            if (d < closest) {
                closest_index = i;
                closest = d;
            }
        }
    } else {
        closest = BR_SCALAR_MAX;
        for (i = 0; i < 8; i++) {
            BrVector3Set(&corner, bounds[i & 1]->v[0], bounds[(i >> 1) & 1]->v[1], bounds[(i >> 2) & 1]->v[2]);
            d = DistanceToBounds(&corner, pBounds);
            if (d < closest) {
                BrVector3Copy(&point, &corner);
                closest_index = i;
                closest = d;
            }
        }
        pDetach_data->field_0x30 = FindNearestVertex(&point, pModel);
    }
    pDetach_data->field_0x32 = closest_index;
    Vector3Average(&corner, &pModel->bounds.min, &pModel->bounds.max);
    closest_index = 0;
    bounds[0] = &pBounds->min;
    bounds[1] = &pBounds->max;
    closest = BR_SCALAR_MAX;
    for (i = 0; i < 6; i++) {
        if (i != 2) {
            d = (float)fabs(corner.v[i >> 1] - bounds[i & 1]->v[i >> 1]);
            if (d < closest) {
                closest_index = i;
                closest = d;
            }
        }
    }
    pDetach_data->field_0x33 = closest_index;
}

typedef struct {
    tCar_spec* car;
    float density;
} tInitPhysCrushDataCB_Context;

// FUNCTION: CARMA2_HW 0x0042b7f0
// FUNCTION: CARMA2_SW 0x0042b880
// FUNCTION: CARMA2_CHEAT 0x0042b980
intptr_t C2_HOOK_CDECL InitPhysCrushDataCB(br_actor* pActor, void* pContext) {
    tInitPhysCrushDataCB_Context* context;
    tUser_crush_data* user_crush;
    tCar_crush_buffer_entry* crush_data;
    tCar_crush_flap_data* flap_data;
    tCar_crush_detach_data* detach_data;
    br_model* model;
    br_vector3 hinge;

    context = pContext;
    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 0;
    }
    crush_data = user_crush->crush_data;
    if (crush_data == NULL) {
        return 0;
    }
    model = user_crush->models[0];
    if (model == NULL) {
        return 0;
    }
    crush_data->field_0x24 = (model->bounds.max.v[2] - model->bounds.min.v[2])
        * (model->bounds.max.v[1] - model->bounds.min.v[1])
        * (model->bounds.max.v[0] - model->bounds.min.v[0])
        * context->density;
    if (crush_data->field_0x24 < 0.01f) {
        crush_data->field_0x24 = 0.01f;
    }
    flap_data = crush_data->flap_data;
    if (flap_data != NULL) {
        if ((flap_data->kev_o_flap & 0x2) == 0) {
            CheckHingePointOrder(flap_data, model, &context->car->collision_info->cmpos);
        }
        crush_data->flap_data->field_0xc = FindNearestParentVertex(pActor, &model->vertices[crush_data->flap_data->hinge0].p);
        crush_data->flap_data->field_0x12 = FindNearestParentVertex(pActor, &model->vertices[crush_data->flap_data->hinge2].p);
        BrVector3Sub(&hinge, &model->vertices[flap_data->hinge2].p, &model->vertices[flap_data->hinge1].p);
        crush_data->flap_data->field_0x1c = BrVector3Length(&hinge) * 0.5f;
    }
    detach_data = crush_data->detach_data;
    if (detach_data != NULL) {
        detach_data->field_0x2c = context->car;
        SetUpSemiDetachJointStuff(detach_data, model, &context->car->collision_info->bb1);
    }
    return 0;
}

inline void C2_HOOK_FASTCALL InitPhysCrushData(tCar_spec* pCar_spec) {
    tPhysics_object* collision_info;
    tInitPhysCrushDataCB_Context context;
    br_vector3 size;

    collision_info = pCar_spec->collision_info;
    context.car = pCar_spec;
    BrVector3Sub(&size, &collision_info->bb2.max, &collision_info->bb2.min);
    context.density = collision_info->M / (size.v[0] * size.v[1] * size.v[2]);
    DRActorEnumRecurse(pCar_spec->car_model_actor, InitPhysCrushDataCB, &context);
}

// CalculateReferencePoints

// FUNCTION: CARMA2_HW 0x0042be20
// FUNCTION: CARMA2_SW 0x0042beb0
// FUNCTION: CARMA2_CHEAT 0x0042bfc0
intptr_t C2_HOOK_CDECL InitModelCrushDataCB(br_actor* pActor, void* pData) {
    tUser_crush_data* user_crush_data;
    tCar_crush_detach_data* detach_data;

    user_crush_data = pActor->user;
    if (user_crush_data != NULL && user_crush_data->models[0] != NULL
            && user_crush_data->crush_data != NULL && (detach_data = user_crush_data->crush_data->detach_data) != NULL) {
        tUser_crush_data* parent_user_crush_data;
        br_model* model;
        br_model* parent_model;
        tU16 i;
        float d_min, d_max;
        br_vector3 min_v, max_v;

        model = user_crush_data->models[0];
        parent_user_crush_data = pActor->parent->user;
        parent_model = parent_user_crush_data->models[0];
        d_max = d_min = BR_SCALAR_MAX;
        BrMatrix34ApplyP(&min_v, &model->bounds.min, &pActor->t.t.mat);
        BrMatrix34ApplyP(&max_v, &model->bounds.max, &pActor->t.t.mat);

        for (i = 0; i < parent_model->nvertices; i++) {
            float d;
            br_vector3 delta;

            BrVector3Sub(&delta, &min_v, &parent_model->vertices[i].p);
            d = BrVector3LengthSquared(&delta);
            if (d < d_min) {
                detach_data->min_vertex = i;
                d_min = d;
            }
            BrVector3Sub(&delta, &max_v, &parent_model->vertices[i].p);
            d = BrVector3LengthSquared(&delta);
            if (d < d_max) {
                detach_data->max_vertex = i;
                d_max = d;
            }
        }
    }
    return 0;
}

inline void C2_HOOK_FASTCALL InitModelCrushData(tCar_spec* pCar_spec) {

    DRActorEnumRecurse(pCar_spec->car_model_actor, InitModelCrushDataCB, pCar_spec);
}

// FUNCTION: CARMA2_HW 0x0042c300
// FUNCTION: CARMA2_SW 0x0042c390
// FUNCTION: CARMA2_CHEAT 0x0042c4a0
float C2_HOOK_FASTCALL PointEdgeDistSq(const br_vector3* pP, const br_vector3* pA, const br_vector3* pB) {
    br_vector3 pAB;
    br_vector3 pAP;
    br_vector3 pProj;
    float proj;

    BrVector3Sub(&pAB, pB, pA);
    BrVector3Sub(&pAP, pP, pA);
    proj = BrVector3Dot(&pAP, &pAB) / BrVector3Dot(&pAB, &pAB);
    if (!(proj >= 0.0f)) {
        proj = 0.0f;
    } else if (proj > 1.0f) {
        proj = 1.0f;
    }
    BrVector3Scale(&pProj, &pAB, proj);
    BrVector3Add(&pProj, &pProj, pA);
    return Vector3DistanceSquared(pP, &pProj);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0042c0e0
// FUNCTION: CARMA2_SW 0x0042c170
// FUNCTION: CARMA2_CHEAT 0x0042c280
void C2_HOOK_FASTCALL SetFlapCheckVertices(tCar_crush_flap_data* pFlap_data, const br_model* pModel, tModel_detail_vertex_data* pVertex_data) {
    float d;
    float dist;
    tU16 i;
    float side;
    br_vector3 hinge_normal;
    br_vector3 hinge01;
    br_vector3 hinge02;

    BrVector3Sub(&hinge01, &pModel->vertices[pFlap_data->hinge1].p, &pModel->vertices[pFlap_data->hinge0].p);
    BrVector3Sub(&hinge02, &pModel->vertices[pFlap_data->hinge2].p, &pModel->vertices[pFlap_data->hinge0].p);
    BrVector3Cross(&hinge_normal, &hinge01, &hinge02);
    BrVector3Normalise(&hinge_normal, &hinge_normal);
    d = BrVector3Dot(&hinge_normal, &pModel->vertices[pFlap_data->hinge0].p);
    for (i = 0; i < pModel->nvertices; i++) {
        dist = PointEdgeDistSq(&pModel->vertices[i].p, &pModel->vertices[pFlap_data->hinge0].p, &pModel->vertices[pFlap_data->hinge1].p);
        side = BrVector3Dot(&hinge_normal, &pModel->vertices[i].p) - d;
        if (dist > REC2_SQR((1.0f / WORLD_SCALE) * 0.1f) /*0.0002100399f*/ /*REC2_SQR(1 / (10.0f * WORLD_SCALE))*/ && side > -0.0014492754f /*-1 / (100.0f * WORLD_SCALE)*/) {
            pVertex_data[i].flags |= 0x2;
        } else {
            pVertex_data[i].flags &= ~0x2;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

void C2_HOOK_FASTCALL InitModelVertexData(tModel_detail_vertex_data* pVertex_data, br_model* pModel, int pDetail_level, tCar_crush_buffer_entry* pCrush_data, tCar_crush_spec* pCar_crush_spec) {
    int invalid;
    int i;

    for (i = 0; i < pModel->nvertices; i++) {
        CompressVector3(&pVertex_data[i].p, &pModel->vertices[i].p, -10.0f, 10.0f);
        pVertex_data[i].limit_number = CrushLimitNumber(&pModel->vertices[i].p, &pCar_crush_spec->limits, &pCar_crush_spec->count_limits, &invalid);
    }
    if (pDetail_level == 0) {
        if (pCrush_data->flap_data != NULL) {
            SetFlapCheckVertices(pCrush_data->flap_data, pModel, pVertex_data);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0042bf80
// FUNCTION: CARMA2_SW 0x0042c010
// FUNCTION: CARMA2_CHEAT 0x0042c120
intptr_t C2_HOOK_CDECL InitVertexDataCB(br_actor* pActor, void* pData) {
    tUser_crush_data* user_crush_data;
    tCar_crush_buffer_entry* crush_data;
    tCar_spec* car_spec;
    tCar_crush_spec* car_crush_spec;
    tUser_detail_level_model* model_user_data;
    br_model* model;
    int i;

    C2_HOOK_BUG_ON(sizeof(tModel_detail_vertex_data) != 10);

    user_crush_data = pActor->user;
    car_spec = pData;
    if (user_crush_data == NULL || (crush_data = user_crush_data->crush_data) == NULL || (car_crush_spec = car_spec->car_crush_spec) == NULL) {
        return 0;
    }
    for (i = 0; i < car_spec->count_detail_levels; i++) {
        model = user_crush_data->models[i];
        if (model != NULL && model->nvertices != 0 && (model_user_data = model->user) != NULL) {
            model_user_data->field_0x4 = BrMemAllocate(model->nvertices * sizeof(tModel_detail_vertex_data), kMem_crush_data);
            InitModelVertexData(model_user_data->field_0x4, model, i, crush_data, car_crush_spec);
            if (i == 0) {
                LinkSmashies(pActor, crush_data, model_user_data->field_0x4);
            }
        }
    }
    return 0;
}

inline void C2_HOOK_FASTCALL InitVertexData(tCar_spec* pCar_spec) {
    tCar_crush_spec* car_crush_spec;
    int i;
    int* counts;

    car_crush_spec = pCar_spec->car_crush_spec;
    if (car_crush_spec != NULL) {
        for (i = 0; i < 3; i++) {
            counts = car_crush_spec->count_limits.counts[i];
            qsort(car_crush_spec->limits.limits[i][0].values, counts[0], sizeof(float), DecreasingCompare);
            qsort(car_crush_spec->limits.limits[i][1].values, counts[1], sizeof(float), IncreasingCompare);
        }
        DRActorEnumRecurse(pCar_spec->car_model_actor, InitVertexDataCB, pCar_spec);
    }
}

inline void C2_HOOK_FASTCALL CheckWheelPositions(tCar_spec* pCar_spec) {
    int i;
    int j;
    int wheel_outside_all_shapes;
    int wheel_outside_shape;
    tPhysics_shape* shape;
    br_vector3 wpos;

    for (i = 0; i < REC2_ASIZE(pCar_spec->wpos); i++) {
        wheel_outside_all_shapes = 1;
        for (shape = pCar_spec->collision_info->shape; shape != NULL; shape = shape->common.next) {
            if (shape->common.type == kCollisionShapeType_Polyhedron) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
                wpos.v[0] = pCar_spec->wpos[i].v[0] / WORLD_SCALE_D;
                wpos.v[1] = pCar_spec->wpos[i].v[1] / WORLD_SCALE_D;
                wpos.v[2] = pCar_spec->wpos[i].v[2] / WORLD_SCALE_D;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
                wheel_outside_shape = 1;
                for (j = 0; j < shape->polyhedron.polyhedron.count_planes; j++) {
                    if (((shape->polyhedron.polyhedron.planes[j].v[0]) * (wpos.v[0]) + ((shape->polyhedron.polyhedron.planes[j].v[1]) * (wpos.v[1]) + (shape->polyhedron.polyhedron.planes[j].v[2]) * (wpos.v[2]))) + shape->polyhedron.polyhedron.planes[j].v[3] < 0.0f) {
                        wheel_outside_shape = 0;
                        break;
                    }
                }
                if (wheel_outside_shape) {
                    wheel_outside_all_shapes = 0;
                    break;
                }
            }
        }
        if (wheel_outside_all_shapes) {
            PDFatalError("Wheels outside all shapes");
        }
    }
}

// FUNCTION: CARMA2_HW 0x0042aa20
// FUNCTION: CARMA2_SW 0x0042aab0
// FUNCTION: CARMA2_CHEAT 0x0042abb0
void C2_HOOK_FASTCALL InitPhysModCrushData(tCar_spec* pCar_spec) {

    CheckWheelPositions(pCar_spec);
    if (pCar_spec->car_crush_spec != NULL) {
        SwitchCarModels(pCar_spec, 0);
        InitModelMasterCrushData(pCar_spec);
        InitModelCrushData(pCar_spec);
        InitPhysMasterCrushData(pCar_spec);
        InitPhysCrushData(pCar_spec);
        InitVertexData(pCar_spec);
    }
}

// FUNCTION: CARMA2_HW 0x0042c420
// FUNCTION: CARMA2_SW 0x0042c4b0
// FUNCTION: CARMA2_CHEAT 0x0042c5c0
void C2_HOOK_FASTCALL DisposeMasterCrushData(tCar_crush_spec* pCar_crush, tCar_spec* pCar) {
    int i;

    if (pCar_crush != NULL) {
        BrActorFree(pCar_crush->actor);
        if (pCar_crush->field_0x154.field_0x78 != NULL) {
            BrMemFree(pCar_crush->field_0x154.field_0x78);
        }
        for (i = 0; i < pCar_crush->count_shapes; i++) {
            BrMemFree(pCar_crush->field_0x4[i].field_0x18);
            BrMemFree(pCar_crush->field_0x4[i].field_0x0);
            BrMemFree(pCar_crush->field_0x4[i].field_0x4);
        }
        BrMemFree(pCar_crush->field_0x4);
        pCar->collision_info->shape = pCar_crush->field_0xc;
        if (pCar_crush->network_stuff != NULL) {
            BrMemFree(pCar_crush->network_stuff);
        }
        for (i = 0; i < (int)REC2_ASIZE(pCar_crush->field_0x564); i++) {
            BrMemFree(pCar_crush->field_0x564[i]);
        }
        BrMemFree(pCar_crush);
    }
}

// FUNCTION: CARMA2_HW 0x0042c4f0
// FUNCTION: CARMA2_SW 0x0042c580
// FUNCTION: CARMA2_CHEAT 0x0042c690
void C2_HOOK_FASTCALL DisposeCrushData(tCar_crush_buffer_entry* pCrush_data) {

    if (pCrush_data != NULL) {
        if (pCrush_data->flap_data != NULL) {
            BrMemFree(pCrush_data->flap_data);
        }
        if (pCrush_data->detach_data != NULL) {
            BrMemFree(pCrush_data->detach_data);
        }
        DisposeSmashData(pCrush_data);
        BrMemFree(pCrush_data);
    }
}

// FUNCTION: CARMA2_HW 0x0042c530
// FUNCTION: CARMA2_SW 0x0042c5c0
// FUNCTION: CARMA2_CHEAT 0x0042c6d0
void C2_HOOK_FASTCALL DisposeVertexData(tModel_detail_vertex_data* pVertex_data) {

    if (pVertex_data != NULL) {
        BrMemFree(pVertex_data);
    }
}

// FUNCTION: CARMA2_HW 0x004321d0
// FUNCTION: CARMA2_SW 0x00432200
// FUNCTION: CARMA2_CHEAT 0x004323a0
void C2_HOOK_FASTCALL BuckleTheBugger(tCar_spec* pCar, br_actor* pActor, const br_vector3* pDirection, br_scalar pForce, tU16 pVertex, int pSeed) {
    tUser_crush_data* user_crush;
    tUser_crush_data* parent_user_crush;
    br_vector3* hinge;
    br_model* model;
    br_angle max_angle;
    tModel_detail_vertex_data* vertex_data;
    br_vector3 tv;
    br_scalar e;
    br_scalar d;
    br_vector3* origin;
    tCar_crush_flap_data* flap_data;
    br_vector3 other_axis;
    br_vector3 up;
    br_scalar buckle;
    br_vector3 hinge_axis;
    br_scalar proj;
    br_scalar dist;
    br_angle a;
    br_scalar overshoot;
    br_scalar range;
    tUser_detail_level_model* detail_model;
    br_vertex* vertices;
    br_scalar x;
    br_angle angle;
    tU8 rotated;
    br_angle min_angle;
    br_model* parent_model;
    tU16 i;
    br_vector3 side;
    float scales[1024];

    user_crush = pActor->user;
    if (user_crush == NULL || user_crush->models[0] == NULL) {
        return;
    }
    model = user_crush->models[0];
    detail_model = model->user;
    if (detail_model == NULL) {
        return;
    }
    vertex_data = detail_model->field_0x4;
    if (vertex_data == NULL || user_crush->crush_data == NULL) {
        return;
    }
    flap_data = user_crush->crush_data->flap_data;
    if (flap_data == NULL || !flap_data->field_0x14) {
        return;
    }
    if (model->nvertices > REC2_ASIZE(scales)) {
        PDFatalError("Oh my goodness, there's a lot of vertices on that model.");
    }
    vertices = model->vertices;
    hinge = &vertices[flap_data->hinge0].p;
    BrVector3Sub(&hinge_axis, &vertices[flap_data->hinge1].p, hinge);
    BrVector3Normalise(&hinge_axis, &hinge_axis);
    BrVector3Sub(&other_axis, &vertices[flap_data->hinge2].p, hinge);
    BrVector3Normalise(&other_axis, &other_axis);
    BrVector3Cross(&up, &hinge_axis, &other_axis);
    BrVector3Normalise(&up, &up);
    d = BrVector3Dot(&other_axis, &hinge_axis);
    BrVector3Scale(&side, &hinge_axis, d);
    BrVector3Sub(&side, &side, &other_axis);
    BrVector3Normalise(&side, &side);
    parent_user_crush = pActor->parent->user;
    parent_model = parent_user_crush->models[0];
    DrMatrix34ApplyLPInverse(&tv, &parent_model->vertices[flap_data->field_0x12].p, &pActor->t.t.mat);
    BrVector3Sub(&tv, &tv, hinge);
    x = -BrVector3Dot(&tv, &side);
    if (x == 0.0f) {
        angle = 0;
    } else {
        angle = BrRadianToAngle(atan2(BrVector3Dot(&tv, &up), x));
    }
    proj = BrVector3Dot(pDirection, &side);
    if (proj <= 0.2f) {
        return;
    }
    origin = &vertices[pVertex].p;
    BrVector3Sub(&tv, hinge, origin);
    dist = BrVector3Dot(&tv, &side) / proj;
    if (dist <= 0.0f || pForce <= 0.0f) {
        return;
    }
    buckle = (br_scalar)sqrt((dist + pForce) * (dist + pForce) - dist * dist) * 0.5f;
    srand(pSeed);
    if (PercentageChance((int)gChance_of_inverse_buckle)) {
        buckle = -buckle;
    }
    flap_data->field_0x18 = flap_data->field_0x18 + buckle;
    overshoot = (br_scalar)fabs(flap_data->field_0x18) - flap_data->field_0x1c;
    if (0.0f < overshoot) {
        flap_data->field_0x14 = 0;
        if (buckle > 0.0f) {
            buckle -= overshoot;
        } else {
            buckle = buckle + overshoot;
        }
    }
    range = SRandomBetween(0.3f, 0.7f) * dist;
    max_angle = 0x3ffc;
    min_angle = 0xc004;
    for (i = 0; i < model->nvertices; i++) {
        BrVector3Sub(&tv, &vertices[i].p, origin);
        d = BrVector3Dot(&tv, pDirection);
        if (d <= 0.0f) {
            scales[i] = 0.0f;
        } else {
            e = d - range;
            if (e <= 0.0f) {
                scales[i] = d * buckle / range;
            } else {
                BrVector3Sub(&tv, hinge, &vertices[i].p);
                d = BrVector3Dot(&tv, &side) / proj;
                if (d <= 0.0f) {
                    scales[i] = 0.0f;
                } else if (d + e == 0.0f) {
                    scales[i] = 0.0f;
                } else {
                    scales[i] = d * buckle / (d + e);
                }
            }
            BrVector3Scale(&tv, &up, scales[i]);
            BrVector3Accumulate(&vertices[i].p, &tv);
        }
        if (vertex_data[i].flags & 0x2) {
            BrVector3Sub(&tv, &vertices[i].p, hinge);
            x = -BrVector3Dot(&tv, &side);
            if (x != 0.0f) {
                a = BrRadianToAngle(atan2(BrVector3Dot(&tv, &up), x));
                if ((br_angle)(a - min_angle) < 0x7ff8) {
                    min_angle = a;
                }
                if ((br_angle)(max_angle - a) < 0x7ff8) {
                    max_angle = a;
                }
            }
        }
    }
    flap_data->field_0x2 = flap_data->field_0x4 + angle - max_angle;
    flap_data->field_0x6 = flap_data->field_0x4 + angle + 0x3ffc - min_angle;
    rotated = 0;
    flap_data->field_0x8 = flap_data->field_0x6 - flap_data->field_0x2;
    if ((br_angle)(flap_data->field_0x4 - flap_data->field_0x2) > flap_data->field_0x8) {
        if ((br_angle)(flap_data->field_0x4 - flap_data->field_0x6) < 0x7ff8) {
            PipeSingleFlap(pActor, flap_data->field_0x6 - flap_data->field_0x4);
            flap_data->field_0x4 = flap_data->field_0x6;
        } else {
            PipeSingleFlap(pActor, flap_data->field_0x2 - flap_data->field_0x4);
            flap_data->field_0x4 = flap_data->field_0x2;
        }
        rotated = 1;
    }
    if (rotated) {
        BrMatrix34Translate(&pActor->t.t.mat, -hinge->v[0], -hinge->v[1], -hinge->v[2]);
        BrMatrix34PostRotate(&pActor->t.t.mat, flap_data->field_0x4, &hinge_axis);
        parent_user_crush = pActor->parent->user;
        parent_model = parent_user_crush->models[0];
        BrMatrix34PostTranslate(&pActor->t.t.mat,
            parent_model->vertices[flap_data->field_0xc].p.v[0],
            parent_model->vertices[flap_data->field_0xc].p.v[1],
            parent_model->vertices[flap_data->field_0xc].p.v[2]);
    }
    flap_data->field_0x15 = 1;
    if (!flap_data->field_0x0) {
        SetFlappage(pActor, pCar, 0x1, 0.0f);
    }
    AddCrushToPipingSession(model, &up, scales);
}

// FUNCTION: CARMA2_HW 0x0042cc40
// FUNCTION: CARMA2_SW 0x0042ccc0
// FUNCTION: CARMA2_CHEAT 0x0042cde0
int C2_HOOK_FASTCALL OutsideEdgeLine(const br_vector3* pPoint, const br_vector3* pA, const br_vector3* pDirection, const br_vector3* pInside) {
    br_vector3 offset;
    br_vector3 inside_offset;
    br_vector3 direction;

    BrVector3Normalise(&direction, pDirection);
    BrVector3Sub(&offset, pPoint, pA);
    /* FIXME: The original recomputes the dot product after each component changes, using a modified direction. */
    BrVector3Scale(&direction, &direction, BrVector3Dot(&offset, &direction));
    BrVector3Sub(&offset, &offset, &direction);
    BrVector3Sub(&inside_offset, pInside, pA);
    return !(BrVector3Dot(&offset, &inside_offset) >= 0.0f);
}

// FUNCTION: CARMA2_HW 0x0042ca30
// FUNCTION: CARMA2_SW 0x0042cab0
// FUNCTION: CARMA2_CHEAT 0x0042cbd0
float C2_HOOK_FASTCALL PointTriangleDistSq(const br_vector3* pP, const br_vector3* pA, const br_vector3* pB, const br_vector3* pC) {
    br_vector3 ab;
    br_vector3 bc;
    br_vector3 ca;
    br_vector3 normal;
    br_vector3 offset;
    br_vector3 projected;
    float distance;

    BrVector3Sub(&ab, pB, pA);
    BrVector3Sub(&bc, pC, pB);
    BrVector3Sub(&ca, pA, pC);
    BrVector3Cross(&normal, &ab, &bc);
    BrVector3Normalise(&normal, &normal);
    BrVector3Sub(&offset, pP, pA);
    distance = BrVector3Dot(&offset, &normal);
    BrVector3Scale(&projected, &normal, distance);
    BrVector3Sub(&projected, pP, &projected);
    if (OutsideEdgeLine(&projected, pA, &ab, pC)) {
        return PointEdgeDistSq(pP, pA, pB);
    }
    if (OutsideEdgeLine(&projected, pB, &bc, pA)) {
        return PointEdgeDistSq(pP, pB, pC);
    }
    if (OutsideEdgeLine(&projected, pA, &ca, pB)) {
        return PointEdgeDistSq(pP, pA, pC);
    }
    return REC2_SQR(distance);
}

// FUNCTION: CARMA2_HW 0x0042ce00
// FUNCTION: CARMA2_SW 0x0042ce70
// FUNCTION: CARMA2_CHEAT 0x0042cfa0
float C2_HOOK_FASTCALL PointRectDistSq(const br_vector3* pP, const br_vector3* pA, const br_vector3* pB, const br_vector3* pC) {
    const br_vector3* origin;
    br_vector3 u;
    br_vector3 v;
    br_vector3 offset;
    br_vector3 closest;
    float u_scale;
    float v_scale;

    origin = pA;
    BrVector3Sub(&u, pC, pA);
    BrVector3Sub(&v, pB, pA);
    if (fabs(BrVector3Dot(&u, &v)) > 0.001f) {
        origin = pB;
        BrVector3Sub(&u, pC, pB);
        BrVector3Sub(&v, pA, pB);
        if (fabs(BrVector3Dot(&u, &v)) > 0.001f) {
            origin = pC;
            BrVector3Sub(&u, pB, pC);
            BrVector3Sub(&v, pA, pC);
        }
    }
    BrVector3Sub(&offset, pP, origin);
    v_scale = BrVector3Dot(&offset, &v) / BrVector3LengthSquared(&v);
    u_scale = BrVector3Dot(&offset, &u) / BrVector3LengthSquared(&u);
    if (!(v_scale >= 0.0f)) {
        v_scale = 0.0f;
    } else if (v_scale > 1.0f) {
        v_scale = 1.0f;
    }
    if (!(u_scale >= 0.0f)) {
        u_scale = 0.0f;
    } else if (u_scale > 1.0f) {
        u_scale = 1.0f;
    }
    closest.v[0] = u_scale * u.v[0] + v_scale * v.v[0] + origin->v[0];
    closest.v[1] = u_scale * u.v[1] + v_scale * v.v[1] + origin->v[1];
    closest.v[2] = u_scale * u.v[2] + v_scale * v.v[2] + origin->v[2];
    BrVector3Sub(&offset, &closest, pP);
    return BrVector3LengthSquared(&offset);
}

// PointSimplexDistSq

// FUNCTION: CARMA2_HW 0x0042c8b0
// FUNCTION: CARMA2_SW 0x0042c930
// FUNCTION: CARMA2_CHEAT 0x0042ca50
float C2_HOOK_FASTCALL DistSq(const br_vector3* pP, int pCount, const br_vector3* pVertices) {
    float closest_distance;
    int i;

    switch (pCount) {
    case 0:
        return 0.0f;
    case 1:
        return Vector3DistanceSquared(pP, &pVertices[0]);
    case 2:
        return PointEdgeDistSq(pP, &pVertices[0], &pVertices[1]);
    case 3:
        return PointTriangleDistSq(pP, &pVertices[0], &pVertices[1], &pVertices[2]);
    case 4:
        return PointRectDistSq(pP, &pVertices[0], &pVertices[1], &pVertices[2]);
    default:
        break;
    }

    closest_distance = BR_SCALAR_MAX;
    for (i = 0; i < pCount; i++) {
        int j;

        for (j = i + 1; j < pCount; j++) {
            int k;

            for (k = j + 1; k < pCount; k++) {
                float distance;

                if ((distance = PointTriangleDistSq(pP, &pVertices[i], &pVertices[j], &pVertices[k])) < closest_distance) {
                    closest_distance = distance;
                }
            }
        }
    }
    return closest_distance;
}

// FUNCTION: CARMA2_HW 0x004367a0
// FUNCTION: CARMA2_SW 0x004367d0
// FUNCTION: CARMA2_CHEAT 0x004369a0
void C2_HOOK_FASTCALL LimitImpactScale(float* pScale, int pAxis, float pPos, float pDirection, tU16 pLimit_number, const tCar_crush_limits* pLimits, int pMax_index) {
    int index;
    int shift;
    float scale;

    shift = ((pDirection > 0.0f) + pAxis * 2) * 2;
    index = (pLimit_number >> shift) & 0x3;
    if (index > pMax_index) {
        *pScale = 0.0f;
    } else {
        scale = (pLimits->limits[pAxis][pDirection > 0.0f].values[index] - pPos) / pDirection;
        if (scale < 0.0f) {
            *pScale = 0.0f;
        } else if (*pScale > scale) {
            *pScale = scale;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00436850
// FUNCTION: CARMA2_SW 0x00436880
// FUNCTION: CARMA2_CHEAT 0x00436a50
float C2_HOOK_FASTCALL GetImpactScale(const br_vector3* pP, int pCount, const br_vector3* pVertices, float pMax_dist_sq) {
    float dist_sq;

    dist_sq = DistSq(pP, pCount, pVertices);
    if (dist_sq > gMax_crush_dist_sq) {
        return 0.0f;
    } else {
        return 1.0f - (float)sqrt(dist_sq / pMax_dist_sq);
    }
}

// FUNCTION: CARMA2_HW 0x0042d0e0
// FUNCTION: CARMA2_SW 0x0042d150
// FUNCTION: CARMA2_CHEAT 0x0042d280
int C2_HOOK_FASTCALL TooFarToCrush(const br_model* pModel, int pCount, const br_vector3* pVertices, float pMax_dist_sq) {
    br_vector3 diagonal;
    float threshold;

    BrVector3Sub(&diagonal, &pModel->bounds.max, &pModel->bounds.min);
    threshold = BrVector3LengthSquared(&diagonal) + pMax_dist_sq;
    if (DistSq(&pModel->bounds.min, pCount, pVertices) > threshold
        || DistSq(&pModel->bounds.max, pCount, pVertices) > threshold) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00436890
// FUNCTION: CARMA2_SW 0x004368c0
// FUNCTION: CARMA2_CHEAT 0x00436a90
int C2_HOOK_FASTCALL NearestAxis(const br_vector3* pVector) {

    if ((float)fabs(pVector->v[0]) > 0.707107f) {
        return 0;
    } else if ((float)fabs(pVector->v[1]) > 0.707107f) {
        return 1;
    } else {
        return 2;
    }
}

// FUNCTION: CARMA2_HW 0x00432b80
// FUNCTION: CARMA2_SW 0x00432bb0
// FUNCTION: CARMA2_CHEAT 0x00432d50
void C2_HOOK_FASTCALL CrushModel(br_model* pModel, int pCount, const br_vector3* pVertices, br_vector3* pEnergy, br_scalar pForce, const tCar_crush_limits* pLimits, int pAxis, int pMax_level, br_scalar* pMax_scale, br_scalar* pScale, tU16* pIndex) {
    tU16 j;
    br_vector3* vertex;
    float scales[1024];
    tUser_detail_level_model* user_detail_model;
    br_vector3 movement;
    tModel_detail_vertex_data* vertex_data;
    tU16 i;
    br_scalar force;

    *pMax_scale = 0.0f;
    *pScale = 0.0f;
    *pIndex = 0;
    if (pModel == NULL) {
        return;
    }
    user_detail_model = pModel->user;
    if (user_detail_model == NULL) {
        return;
    }
    vertex_data = user_detail_model->field_0x4;
    if (vertex_data == NULL) {
        return;
    }
    if (pModel->nvertices > REC2_ASIZE(scales)) {
        PDFatalError("Well stone the crows, there's a lot of vertices on that model.");
    }
    for (i = 0; i < pModel->nvertices; i++) {
        scales[i] = GetImpactScale(&pModel->vertices[i].p, pCount, pVertices, gMax_crush_dist_sq);
        if (scales[i] > *pMax_scale) {
            *pMax_scale = scales[i];
            *pIndex = i;
        }
    }
    if (pForce == 0.0f || *pMax_scale == 0.0f) {
        return;
    }
    force = gForce_to_movement_factor * pForce;
    for (j = 0; j < pModel->nvertices; j++) {
        vertex = &pModel->vertices[j].p;
        if (scales[j] != 0.0f) {
            scales[j] *= force;
            LimitImpactScale(&scales[j], pAxis, vertex->v[pAxis], pEnergy->v[pAxis], vertex_data[j].limit_number, pLimits, pMax_level);
            BrVector3Scale(&movement, pEnergy, scales[j]);
            BrVector3Accumulate(vertex, &movement);
        }
    }
    *pScale = scales[*pIndex];
    AddCrushToPipingSession(pModel, pEnergy, scales);
    SetModelForUpdate(pModel);
}

inline void C2_HOOK_FASTCALL PossibleShockSmash(tCar_spec* pCar, br_actor* pActor, int pCount, tCar_crush_smashable_part* pSmashables, const br_vector3* pPoint, br_scalar pForce) {
    br_scalar dist_sq;
    int i;

    for (i = 0; i < pCount; i++) {
        dist_sq = Vector3DistanceSquared(&pSmashables[i].field_0x54, pPoint);
        if (dist_sq < 0.0014492754f) {
            dist_sq = 0.0014492754f;
        }
        QueueSmashIfNecessary2(pCar, pCar->collision_info, &pCar->pos, NULL, pActor, 0, &pSmashables[i], pForce * gDistortion_factor / (br_scalar)sqrt(dist_sq), 0);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00431e20
// FUNCTION: CARMA2_SW 0x00431e50
// FUNCTION: CARMA2_CHEAT 0x00431ff0
intptr_t C2_HOOK_FASTCALL CrushModels(br_actor* pActor, br_matrix34* pMat, void* pContext) {
    tSpam_userdata* context;
    tUser_crush_data* user_crush;
    tCar_crush_buffer_entry* crush_data;
    tCar_crush_spec* car_crush;
    br_vector3 vertices[4];
    br_vector3 centre;
    br_vector3 direction;
    br_scalar force;
    br_scalar max_scale;
    br_scalar scale;
    tU16 index;
    int axis;
    int positive;
    int count;
    int max_level;
    int i;
    tCar_crush_limits* limits;

    if (pActor->type != BR_ACTOR_MODEL) {
        return 0;
    }
    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 0;
    }
    crush_data = user_crush->crush_data;
    if (crush_data == NULL) {
        return 0;
    }
    context = pContext;
    if (context->crush->count > (int)REC2_ASIZE(vertices)) {
        context->crush->count = REC2_ASIZE(vertices);
    }
    BrVector3Set(&centre, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < context->crush->count; i++) {
        DrMatrix34ApplyLPInverse(&vertices[i], &context->crush->vectors[i], pMat);
        BrVector3Accumulate(&centre, &vertices[i]);
    }
    DrMatrix34ApplyLPInverse(&centre, &context->crush->field_0x34, pMat);
    BrMatrix34TApplyV(&direction, &context->crush->field_0x44, pMat);
    force = crush_data->softness_factor * context->scale;
    if (TooFarToCrush(user_crush->models[0], context->crush->count, vertices, gMax_crush_dist_sq)) {
        return 0;
    }
    axis = NearestAxis(&direction);
    if (direction.v[axis] > 0.0f) {
        positive = 1;
    } else {
        positive = 0;
    }
    car_crush = context->car->car_crush_spec;
    max_level = 0;
    count = car_crush->count_limits.counts[axis][positive];
    limits = &car_crush->limits;
    for (i = 0; i < count; i++) {
        if (positive) {
            if (limits->limits[axis][1].values[i] > centre.v[axis]) {
                max_level = i;
                break;
            }
        } else {
            if (limits->limits[axis][0].values[i] < centre.v[axis]) {
                max_level = i;
                break;
            }
        }
    }
    CrushModel(user_crush->models[0], context->crush->count, vertices, &direction, force, limits, axis, max_level, &max_scale, &scale, &index);
    PossibleShockSmash(context->car, pActor, crush_data->count_smashables, crush_data->smashables, &context->crush->field_0x34, force);
    if (crush_data->detach_data != NULL) {
        crush_data->detach_data->field_0x0 += context->scale * max_scale;
        if (crush_data->detach_data->field_0x0 > crush_data->detach_data->force) {
            SetBitForDetachment(pActor, context->car, 0.0f, 0);
        }
    }
    if (crush_data->flap_data != NULL && !crush_data->flap_data->kev_o_flap && scale > 0.0f) {
        BuckleTheBugger(context->car, pActor, &direction, scale, index, context->crush->field_0x50);
    }
    if (max_scale != 0.0f) {
        crush_data->field_0x2c = 1;
    }
    for (i = 1; i < context->car->count_detail_levels; i++) {
        CrushModel(user_crush->models[i], context->crush->count, vertices, &direction, force, limits, axis, max_level, &max_scale, &scale, &index);
    }
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0043c7a0
// FUNCTION: CARMA2_SW 0x0043c7f0
// FUNCTION: CARMA2_CHEAT 0x0043ca00
inline void C2_HOOK_FASTCALL CrushPoint(br_vector3* pPoint, int pCount, const br_vector3* pVertices, const br_vector3* pDirection, br_scalar pForce, tU16 pLimit_number, const tCar_crush_limits* pLimits, int pMax_index) {
    br_scalar scale;
    int axis;
    br_vector3 tv;
    br_scalar force;

    scale = GetImpactScale(pPoint, pCount, pVertices, gMax_crush_dist_sq);
    force = pForce * gForce_to_movement_factor;
    if (scale != 0.0f) {
        scale *= force;
        axis = NearestAxis(pDirection);
        LimitImpactScale(&scale, axis, pPoint->v[axis], pDirection->v[axis], pLimit_number, pLimits, pMax_index);
        if (scale != 0.0f) {
            BrVector3Scale(&tv, pDirection, scale);
            BrVector3Accumulate(pPoint, &tv);
        }
    }
    if (DRVector3TestForNan(pPoint)) {
        PDEnterDebugger("NaN");
    }
}

// FUNCTION: CARMA2_HW 0x004368d0
// FUNCTION: CARMA2_SW 0x00436900
// FUNCTION: CARMA2_CHEAT 0x00436ad0
inline void C2_HOOK_FASTCALL ClipPointToLimits(br_vector3* pPoint, tU16 pLimit_bits, const tCar_crush_limits* pLimits) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(pPoint->v); i++) {
        if (pPoint->v[i] < pLimits->limits[i][0].values[pLimit_bits & 0x3]) {
            pPoint->v[i] = pLimits->limits[i][0].values[pLimit_bits & 0x3];
            pLimit_bits >>= 4;
        } else {
            pLimit_bits >>= 2;
            if (pPoint->v[i] > pLimits->limits[i][1].values[pLimit_bits & 0x3]) {
                pPoint->v[i] = pLimits->limits[i][1].values[pLimit_bits & 0x3];
            }
            pLimit_bits >>= 2;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00432e70
// FUNCTION: CARMA2_SW 0x00432ea0
// FUNCTION: CARMA2_CHEAT 0x00433040
inline void C2_HOOK_FASTCALL CrushCollisionShapes(tCar_spec* pCar, tSpam_userdata* pContext) {
    tCar_crush_spec* crush_spec;
    tCar_crush_shape_info* shape_info;
    br_vector3 direction;
    br_scalar length;
    int axis;
    int positive;
    int max_index;
    const tCar_crush_limits* limits;
    int i;
    int j;

    BrVector3Scale(&direction, &pContext->crush->field_0x44, pContext->scale);
    direction.v[0] = 0.0f;
    if (direction.v[1] > 0.0f) {
        direction.v[1] = 0.0f;
    }
    length = BrVector3Length(&direction);
    if (length < 1e-5f) {
        return;
    }
    direction.v[0] /= length;
    direction.v[1] /= length;
    direction.v[2] /= length;
    crush_spec = pCar->car_crush_spec;
    axis = NearestAxis(&direction);
    if (direction.v[axis] > 0.0f) {
        positive = 1;
    } else {
        positive = 0;
    }
    limits = &crush_spec->field_0xbc;
    max_index = 0;
    for (i = 0; i < crush_spec->field_0xa4.counts[axis][positive]; i++) {
        if (positive) {
            if (limits->limits[axis][1].values[i] > pContext->crush->field_0x34.v[axis]) {
                max_index = i;
                break;
            }
        } else {
            if (limits->limits[axis][0].values[i] < pContext->crush->field_0x34.v[axis]) {
                max_index = i;
                break;
            }
        }
    }
    for (i = 0; i < crush_spec->count_shapes; i++) {
        shape_info = &crush_spec->field_0x4[i];
        if (shape_info->field_0x8 == 0) {
            for (j = 0; j < shape_info->count_points; j++) {
                CrushPoint(&shape_info->field_0x18[j].field_0x18, pContext->crush->count, pContext->crush->vectors, &direction,
                    length * shape_info->field_0x18[j].field_0x24, shape_info->field_0x18[j].field_0x28, &crush_spec->field_0xbc, max_index);
                ClipPointToLimits(&shape_info->field_0x18[j].field_0x18, shape_info->field_0x18[j].field_0x28, &crush_spec->field_0xbc);
            }
        }
    }
    crush_spec->expand_bounding_box = 7;
}

// FUNCTION: CARMA2_HW 0x00433260
// FUNCTION: CARMA2_SW 0x00433290
// FUNCTION: CARMA2_CHEAT 0x00433430
intptr_t C2_HOOK_FASTCALL SimpleCrushCarModelsCB(br_actor* pActor, br_matrix34* pMat, void* pContext) {
    tSpam_userdata* context;
    tUser_crush_data* user_crush;
    tCar_crush_buffer_entry* crush_data;
    br_vector3 points[4];
    br_vector3 direction;
    float scale;
    int i;

    context = pContext;
    if (pActor->type != BR_ACTOR_MODEL) {
        return 0;
    }
    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 0;
    }
    crush_data = user_crush->crush_data;
    if (crush_data == NULL) {
        return 0;
    }
    for (i = 0; i < context->crush->count; i++) {
        DrMatrix34ApplyLPInverse(&points[i], &context->crush->vectors[i], pMat);
    }
    BrMatrix34TApplyV(&direction, &context->crush->field_0x44, pMat);
    scale = context->scale * crush_data->softness_factor;
    BrVector3Scale(&direction, &direction, scale);
    for (i = 0; i < context->car->count_detail_levels; i++) {
        SimpleCrushModel(user_crush->models[i], context->crush->count, points, &direction, &context->car->car_crush_spec->field_0x11c);
    }
    return 0;
}

inline void C2_HOOK_FASTCALL SimpleCrushCar(tCar_spec* pCar, tSpam_userdata* pContext) {

    ARStartPipingSession(ePipe_chunk_crush);
    DRActorEnumRecurseWithSnart(pCar->car_model_actor, NULL, SimpleCrushCarModelsCB, pContext);
    AREndPipingSession();
}

// FUNCTION: CARMA2_HW 0x004363f0
// FUNCTION: CARMA2_SW 0x00436420
// FUNCTION: CARMA2_CHEAT 0x004365e0
void C2_HOOK_FASTCALL CrushCar(tCar_spec* pCar, br_actor* pActor, tCar_crush* pCrush) {
    tSpam_userdata context;
    br_scalar force;

#ifdef REC2_CHEAT
    if (gArrow_mode) {
        return;
    }
#endif
    if (pCar->car_crush_spec == NULL || pCar->invulnerable_no_crushage || pCar->car_crush_spec->field_0x4b8) {
        return;
    }
    context.car = pCar;
    context.crush = pCrush;
    force = pCrush->field_0x40;
    if (force > gMax_crush_force) {
        force = gMax_crush_force;
    }
    context.scale = force / pCrush->count;
    if (pCar->car_crush_spec->field_0x144) {
        SimpleCrushCar(pCar, &context);
        return;
    }
    if (pActor == pCar->car_master_actor) {
        CrushCollisionShapes(pCar, &context);
    }
    ARStartPipingSession(ePipe_chunk_crush);
    DRActorEnumRecurseWithSnart(pActor, NULL, CrushModels, &context);
    AREndPipingSession();
    pCar->use_shell_model = 0;
}

inline void C2_HOOK_FASTCALL SendCrush(tCar_spec* pCar, const tCompressed_car_crush* pCrush) {
    tNet_message_chunk* message;

    message = NetStartBroadcastContents(eNet_message_chunk_type_car_crush, 0);
    if (message != NULL) {
        message->car_crush.car_id = NetPlayerFromCar(pCar)->ID;
        message->car_crush.car_crush = *pCrush;
        NetBroadcastContents(message);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00436940
// FUNCTION: CARMA2_SW 0x00436970
// FUNCTION: CARMA2_CHEAT 0x00436b40
void C2_HOOK_FASTCALL CompressCrush(tCompressed_car_crush* pDest, const tCar_crush* pSrc) {
    int i;

    pDest->count = (tU8)pSrc->count;
    for (i = 0; i < pSrc->count; i++) {
        CompressVector3(&pDest->vectors[i], &pSrc->vectors[i], -2.5f, 2.5f);
    }
    pDest->field_0x1a = DRScalarToU16(pSrc->field_0x40, 0.0f, 10.0f);
    CompressVector3(&pDest->field_0x1c, &pSrc->field_0x44, -1.0f, 1.0f);
    pDest->field_0x24 = pSrc->field_0x50;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004369c0
// FUNCTION: CARMA2_SW 0x004369f0
// FUNCTION: CARMA2_CHEAT 0x00436bc0
void C2_HOOK_FASTCALL ExpandCrush(tCar_crush* pDest, const tCompressed_car_crush* pSrc) {
    tU8 i;

    pDest->count = pSrc->count;
    ExpandVector3(&pDest->vectors[0], &pSrc->vectors[0], -2.5f, 2.5f);
    BrVector3Copy(&pDest->field_0x34, &pDest->vectors[0]);
    for (i = 1; i < pSrc->count; i++) {
        ExpandVector3(&pDest->vectors[i], &pSrc->vectors[i], -2.5f, 2.5f);
        BrVector3Accumulate(&pDest->field_0x34, &pDest->vectors[i]);
    }
    BrVector3Set(&pDest->field_0x34, pDest->field_0x34.v[0] / pDest->count, pDest->field_0x34.v[1] / pDest->count, pDest->field_0x34.v[2] / pDest->count);
    pDest->field_0x40 = DRU16ToScalar(pSrc->field_0x1a, 0.0f, 10.0f);
    ExpandVector3(&pDest->field_0x44, &pSrc->field_0x1c, -1.0f, 1.0f);
    pDest->field_0x50 = pSrc->field_0x24;
}

inline void C2_HOOK_FASTCALL RemoveDuplicatePoints(int* pUnique_count, br_vector3* pUnique, int pCount, const br_vector3* pPoints) {
    int i;
    int j;
    int unique;

    BrVector3Copy(&pUnique[0], &pPoints[0]);
    *pUnique_count = 1;
    for (i = 1; i < pCount; i++) {
        unique = 1;
        for (j = 0; j < *pUnique_count; j++) {
            if ((float)fabs(pUnique[j].v[0] - pPoints[i].v[0]) < 0.005f
                && (float)fabs(pUnique[j].v[1] - pPoints[i].v[1]) < 0.005f
                && (float)fabs(pUnique[j].v[2] - pPoints[i].v[2]) < 0.005f) {
                unique = 0;
                break;
            }
        }
        if (unique) {
            BrVector3Copy(&pUnique[*pUnique_count], &pPoints[i]);
            *pUnique_count += 1;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0042c540
// FUNCTION: CARMA2_SW 0x0042c5d0
// FUNCTION: CARMA2_CHEAT 0x0042c6e0
void C2_HOOK_FASTCALL SimpleCrushModel(br_model* pModel, int pCount, const br_vector3* pPoints, const br_vector3* pForce, const br_bounds3* pBounds) {
    int count;
    br_vector3 points[4];
    br_vector3 direction;
    br_vector3 tv;
    br_vertex* vertex;
    br_scalar scale;
    br_scalar limit;
    br_scalar limit_max;
    int axis;
    tU16 i;
    float scales[1024];

    if (pModel == NULL) {
        return;
    }
    if (pModel->nvertices > REC2_ASIZE(scales)) {
        PDFatalError("SimpleCrushModel can't cope with that many vertices");
    }
    if (pCount < 1) {
        return;
    }
    if (pCount > (int)REC2_ASIZE(points)) {
        pCount = REC2_ASIZE(points);
    }
    RemoveDuplicatePoints(&count, points, pCount, pPoints);
    if (TooFarToCrush(pModel, count, points, gMax_crush_dist_sq)) {
        return;
    }
    BrVector3Normalise(&direction, pForce);
    axis = NearestAxis(&direction);
    for (i = 0; i < pModel->nvertices; i++) {
        vertex = &pModel->vertices[i];
        scale = GetImpactScale(&vertex->p, count, points, (1.0f / WORLD_SCALE) * (1.0f / WORLD_SCALE));
        scales[i] = scale;
        if (scales[i] != 0.0f) {
            limit = (pBounds->min.v[axis] - vertex->p.v[axis]) / pForce->v[axis];
            limit_max = (pBounds->max.v[axis] - vertex->p.v[axis]) / pForce->v[axis];
            if (limit > limit_max) {
                limit = limit_max;
            }
            if (limit > 0.0f) {
                if (limit < scale) {
                    scales[i] = limit;
                }
            } else {
                scales[i] = 0.0f;
            }
            if (scales[i] != 0.0f) {
                BrVector3Scale(&tv, pForce, scales[i]);
                BrVector3Accumulate(&vertex->p, &tv);
            }
        }
    }
    PipeSingleCrush(pModel, pForce, scales);
    SetModelForUpdate(pModel);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL CrushDrone(tDrone_crush_data* pCrush_data, int pCount, const br_vector3* pPoints, const br_vector3* pForce) {
    br_vector3 force;

    if (pCount >= 1) {
        BrVector3Scale(&force, pForce, pCrush_data->crushability);
        SimpleCrushModel(pCrush_data->model, pCount, pPoints, &force, &pCrush_data->bounds);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0042d180
// FUNCTION: CARMA2_SW 0x0042d1f0
// FUNCTION: CARMA2_CHEAT 0x0042d320
void C2_HOOK_FASTCALL CrushDroneObject(tPhysics_object* pObject, int pCount, const br_vector3* pPoints, const br_vector3* pForce) {
    tDrone_crush_data* crush_data;

    crush_data = GetDroneCrushData(pObject);
    if (crush_data != NULL) {
        CrushDrone(crush_data, pCount, pPoints, pForce);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL DoDroneCrushing(void) {
    br_vector3 force;
    int i;
    int j;

    for (i = 0; i < gCount_queued_drone_crushes; i++) {
        for (j = 0; j < gQueued_drone_crushes[i].count; j++) {
            if (gQueued_drone_crushes[i].items[j].field_0x34 > 5.0f) {
                gQueued_drone_crushes[i].items[j].field_0x34 = 5.0f;
            }
            BrVector3Scale(&force, &gQueued_drone_crushes[i].items[j].field_0x38, gQueued_drone_crushes[i].items[j].field_0x34);
            CrushDroneObject(gQueued_drone_crushes[i].object, gQueued_drone_crushes[i].items[j].count, gQueued_drone_crushes[i].items[j].points, &force);
        }
    }
    gCount_queued_drone_crushes = 0;
}

// FUNCTION: CARMA2_HW 0x0042d390
// FUNCTION: CARMA2_SW 0x0042d400
// FUNCTION: CARMA2_CHEAT 0x0042d530
void C2_HOOK_FASTCALL AddDroneCrush(tQueued_drone_crush_item* pCrush, const br_vector3* pVector, float pScale, int pCount, const br_vector3* pPoints) {
    int i;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tQueued_drone_crush_item, points, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_MEMBER_SIZE(tQueued_drone_crush_item, points, 0x30);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tQueued_drone_crush_item, field_0x34, 0x34);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tQueued_drone_crush_item, field_0x38, 0x38);

    if (pCount > (int)REC2_ASIZE(pCrush->points)) {
        pCount = REC2_ASIZE(pCrush->points);
    }
    BrVector3Copy(&pCrush->field_0x38, pVector);
    pCrush->field_0x34 = pScale;
    pCrush->count = pCount;
    for (i = 0; i < pCrush->count; i++) {
        BrVector3Copy(&pCrush->points[i], &pPoints[i]);
    }
}

// FUNCTION: CARMA2_HW 0x0042d1e0
// FUNCTION: CARMA2_SW 0x0042d250
// FUNCTION: CARMA2_CHEAT 0x0042d380
void C2_HOOK_FASTCALL QueueDroneCrush(tPhysics_object* pObject, int pCount, const br_vector3* pPoints, const br_vector3* pForce) {
    br_scalar force;
    int j;
    int i;
    br_vector3 direction;

    force = BrVector3Length(pForce);
    BrVector3Set(&direction, pForce->v[0] / force, pForce->v[1] / force, pForce->v[2] / force);
    for (i = 0; i < gCount_queued_drone_crushes; i++) {
        if (gQueued_drone_crushes[i].object == pObject) {
            for (j = 0; j < gQueued_drone_crushes[i].count; j++) {
                if (BrVector3Dot(&direction, &gQueued_drone_crushes[i].items[j].field_0x38) > 0.707107f) {
                    gQueued_drone_crushes[i].items[j].field_0x34 += force;
                    return;
                }
            }
            if (gQueued_drone_crushes[i].count < (int)REC2_ASIZE(gQueued_drone_crushes[i].items)) {
                AddDroneCrush(&gQueued_drone_crushes[i].items[gQueued_drone_crushes[i].count], &direction, force, pCount, pPoints);
                gQueued_drone_crushes[i].count++;
            }
        }
    }
    if (gCount_queued_drone_crushes < (int)REC2_ASIZE(gQueued_drone_crushes)) {
        gQueued_drone_crushes[gCount_queued_drone_crushes].object = pObject;
        gQueued_drone_crushes[gCount_queued_drone_crushes].count = 0;
        AddDroneCrush(&gQueued_drone_crushes[gCount_queued_drone_crushes].items[0], &direction, force, pCount, pPoints);
        gCount_queued_drone_crushes++;
    }
}

inline void C2_HOOK_FASTCALL DoCrushing(void) {
    tCrush_list_item* list;
    tCompressed_car_crush compressed;
    br_scalar force;
    int i;

    for (list = gCrush_lists; list->car_spec != NULL; list++) {
        for (i = 0; i < list->count; i++) {
            force = list->items[i].field_0x40 * list->car_spec->car_crush_spec->bendability_factor;
            if (list->car_spec == NULL || list->car_spec->driver != eDriver_local_human) {
                force = (br_scalar)(force * (1.0 + ((1.0 - (double)gCurrent_race.index / gNumber_of_races) * 99.0) / 20.0));
            }
            if (force > gMin_bend_force) {
                if (PercentageChance((int)gChance_of_bending)) {
                    list->items[i].field_0x40 = -list->items[i].field_0x40;
                }
            } else {
                if (gNet_mode != eNet_mode_none) {
                    CompressCrush(&compressed, &list->items[i]);
                    SendCrush(list->car_spec, &compressed);
                    ExpandCrush(&list->items[i], &compressed);
                }
                CrushCar(list->car_spec, list->car_spec->car_master_actor, &list->items[i]);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x0042d770
// FUNCTION: CARMA2_SW 0x0042d7e0
// FUNCTION: CARMA2_CHEAT 0x0042d910
void C2_HOOK_FASTCALL SetCrush(tCar_crush* pCrush, int pCount_vectors, br_vector3* pVectors, br_vector3* pVector1, br_vector3* pVector2, float pScalar, tU32 pValue) {
    int i;

    pCrush->count = pCount_vectors;
    for (i = 0; i < pCount_vectors; i++) {
        BrVector3Copy(&pCrush->vectors[i], &pVectors[i]);
    }
    BrVector3Copy(&pCrush->field_0x34, pVector1);
    BrVector3Copy(&pCrush->field_0x44, pVector2);
    pCrush->field_0x40 = pScalar;
    pCrush->field_0x50 = pValue;
}

// FUNCTION: CARMA2_HW 0x0042d400
// FUNCTION: CARMA2_SW 0x0042d470
// FUNCTION: CARMA2_CHEAT 0x0042d5a0
void C2_HOOK_FASTCALL QueueCarCrush(tCar_spec* pCar_spec, int pCount_points, const br_vector3* pPoints, const br_vector3* pForce, tU32 pValue) {
    br_vector3 points[4];
    br_vector3 centre;
    br_vector3 direction;
    float force;
    float magnitude;
    float smallest_force;
    int count;
    int i;
    int j;
    int list_index;
    int smallest_index;

    if (pCar_spec->car_crush_spec == NULL || pCar_spec->invulnerable_no_crushage || pCar_spec->car_crush_spec->field_0x4b8) {
        return;
    }
    magnitude = (float)sqrt(BrVector3LengthSquared(pForce));
    force = magnitude * pCar_spec->softness_factor;
    if (force <= gMin_crush_force) {
        return;
    }
    if (force > 10.0f) {
        force = 10.0f;
    }
    magnitude = (br_scalar)(1.0 / magnitude);
    BrVector3Scale(&direction, pForce, magnitude);
    BrVector3Copy(&centre, &pPoints[0]);
    BrVector3Copy(&points[0], &pPoints[0]);
    count = 1;
    if (pCount_points > (int)REC2_ASIZE(points)) {
        pCount_points = REC2_ASIZE(points);
    }
    for (i = 1; i < pCount_points; i++) {
        tU8 unique;

        unique = 1;
        for (j = 0; j < count; j++) {
            if (fabs(pPoints[i].v[0] - points[j].v[0]) < 0.005
                    && fabs(pPoints[i].v[1] - points[j].v[1]) < 0.005
                    && fabs(pPoints[i].v[2] - points[j].v[2]) < 0.005) {
                unique = 0;
                break;
            }
        }
        if (unique) {
            BrVector3Copy(&points[count], &pPoints[i]);
            count++;
            BrVector3Accumulate(&centre, &pPoints[i]);
        }
    }
    BrVector3Set(&centre, centre.v[0] / (float)count, centre.v[1] / (float)count, centre.v[2] / (float)count);
    for (list_index = 0; gCrush_lists[list_index].car_spec != NULL
            && gCrush_lists[list_index].car_spec != pCar_spec
            && list_index < (int)REC2_ASIZE(gCrush_lists); list_index++) {
    }
    if (gCrush_lists[list_index].car_spec != NULL) {
        if (gCrush_lists[list_index].count < (int)REC2_ASIZE(gCrush_lists[list_index].items)) {
            SetCrush(&gCrush_lists[list_index].items[gCrush_lists[list_index].count], count, points, &centre, &direction, force, pValue);
            gCrush_lists[list_index].count++;
        } else {
            smallest_force = gCrush_lists[list_index].items[0].field_0x40;
            smallest_index = 0;
            for (i = 1; i < gCrush_lists[list_index].count; i++) {
                if (gCrush_lists[list_index].items[i].field_0x40 < smallest_force) {
                    smallest_force = gCrush_lists[list_index].items[i].field_0x40;
                    smallest_index = i;
                }
            }
            if (smallest_force < force) {
                SetCrush(&gCrush_lists[list_index].items[smallest_index], count, points, &centre, &direction, force, pValue);
            }
        }
    } else if (list_index < (int)REC2_ASIZE(gCrush_lists)) {
        gCrush_lists[list_index].car_spec = pCar_spec;
        gCrush_lists[list_index].count = 1;
        SetCrush(&gCrush_lists[list_index].items[0], count, points, &centre, &direction, force, pValue);
    }
}

// FUNCTION: CARMA2_HW 0x0042d7e0
// FUNCTION: CARMA2_SW 0x0042d850
// FUNCTION: CARMA2_CHEAT 0x0042d980
void C2_HOOK_FASTCALL SetBitForDetachment(br_actor* pActor, tCar_spec* pCar, float pArg3, int pArg4) {
    tUser_crush_data* user_crush;
    tCar_crush_detach_data* detach_data;
    int i;
    tU32 time;

    C2_HOOK_BUG_ON(REC2_ASIZE(gCrush_detach_list) != 16);

    if (gCount_crush_detach_list != REC2_ASIZE(gCrush_detach_list)
            && (gNet_mode == eNet_mode_none || gNet_mode == eNet_mode_host)
            && pActor != NULL
            && (user_crush = pActor->user) != NULL
            && user_crush->crush_data != NULL
            && (detach_data = user_crush->crush_data->detach_data) != NULL) {
        for (i = 0; i < gCount_crush_detach_list; i++) {
            if (gCrush_detach_list[i].actor == pActor) {
                return;
            }
        }
        for (i = 0; i < pCar->car_crush_spec->field_0x270; i++) {
            if (pCar->car_crush_spec->field_0x274[i].field_0x0 == pActor) {
                return;
            }
        }
        gCrush_detach_list[gCount_crush_detach_list].actor = pActor;
        gCrush_detach_list[gCount_crush_detach_list].car = pCar;
        gCrush_detach_list[gCount_crush_detach_list].field_0x8 = pArg3;
        if (pArg4) {
            gCrush_detach_list[gCount_crush_detach_list].time = gPHIL_last_physics_tick;
        } else {
            time = gUINT_0067be84 + 1000;
            if (gPHIL_last_physics_tick > time) {
                time = gPHIL_last_physics_tick;
            }
            gCrush_detach_list[gCount_crush_detach_list].time = time;
        }
        if (gCrush_detach_list[gCount_crush_detach_list].time > gUINT_0067be84) {
            gUINT_0067be84 = gCrush_detach_list[gCount_crush_detach_list].time;
        }
        gCrush_detach_list[gCount_crush_detach_list].field_0x10 = detach_data->type == eDetachType_fully_detachable;
        gCount_crush_detach_list++;
    }
}

// FUNCTION: CARMA2_HW 0x0042d8f0
// FUNCTION: CARMA2_SW 0x0042d960
// FUNCTION: CARMA2_CHEAT 0x0042da90
void C2_HOOK_FASTCALL SetFlappage(br_actor* pActor, tCar_spec* pCar, int pFlags, float pScalar) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gToggled_doors) != 16);

    if (gCount_toggled_doors != REC2_ASIZE(gToggled_doors)) {
        for (i = 0; i < gCount_toggled_doors; i++) {
            if (gToggled_doors[i].actor == pActor) {
                return;
            }
        }
        gToggled_doors[gCount_toggled_doors].actor = pActor;
        gToggled_doors[gCount_toggled_doors].car = pCar;
        gToggled_doors[gCount_toggled_doors].field_0x8 = pFlags;
        gToggled_doors[gCount_toggled_doors].field_0xc = pScalar;
        gCount_toggled_doors += 1;
    }
}

inline tU16 C2_HOOK_FASTCALL GetUniqueID(void) {

    if (gUnique_id == 20000) {
        gUnique_id = 10000;
    }
    return gUnique_id++;
}

inline void C2_HOOK_FASTCALL InitializeCollisionInfo(tNon_car_spec* pNon_car, br_actor* pActor, tCar_spec* pCar) {

    pNon_car->collision_info->actor = pActor;
    pNon_car->car_master_actor = pActor;
    pNon_car->disabled = 0;
    pNon_car->field_0xc4 = -1.0f;
    if (gNet_mode != eNet_mode_none) {
        pNon_car->car_ID = pCar->car_ID;
    } else {
        pNon_car->car_ID = GetUniqueID();
    }
    pNon_car->field_0xc8 = pCar;
}

inline void C2_HOOK_FASTCALL RemoveBit(br_actor* pActor, tCar_spec* pCar) {

    if (pCar->car_crush_spec->field_0x494 != REC2_ASIZE(pCar->car_crush_spec->field_0x498)) {
        PipeSingleRelink(NULL, pActor);
        BrActorRemove(pActor);
        pCar->car_crush_spec->field_0x498[pCar->car_crush_spec->field_0x494] = pActor;
        pCar->car_crush_spec->field_0x494++;
    }
}

inline void C2_HOOK_FASTCALL RemoveNonCarChildren(tNon_car_spec* pNon_car) {
    tPhysics_object* child;
    tPhysics_object* next;
    tNon_car_spec* non_car;
    tUser_crush_data* user_crush;

    for (child = pNon_car->collision_info->child; child != NULL; child = next) {
        next = child->next;
        non_car = child->actor->type_data;
        child->actor->type_data = NULL;
        user_crush = child->actor->user;
        RemoveBit(child->actor, user_crush->crush_data->detach_data->field_0x2c);
        non_car->driver = eDriver_non_car_unused_slot;
        PhysicsRemoveObject(child);
    }
}

inline void C2_HOOK_FASTCALL RemoveNonCar(tNon_car_spec* pNon_car) {
    int i;

    for (i = 0; i < gNum_active_non_cars; i++) {
        if (gActive_non_car_list[i] == pNon_car) {
            break;
        }
    }
    if (i == gNum_active_non_cars) {
#ifdef REC2_CHEAT
        PDEnterDebugger("Trying to remove non_car which isn't on any list known to man");
#endif
    } else {
        gNum_active_non_cars--;
        for (; i < gNum_active_non_cars; i++) {
            gActive_non_car_list[i] = gActive_non_car_list[i + 1];
        }
    }
    pNon_car->driver = eDriver_non_car_unused_slot;
    pNon_car->car_master_actor->type_data = NULL;
    PHILRemoveObject(pNon_car->collision_info);
}

// FUNCTION: CARMA2_HW 0x0042f170
// FUNCTION: CARMA2_SW 0x0042f1c0
// FUNCTION: CARMA2_CHEAT 0x0042f320
tNon_car_spec* C2_HOOK_FASTCALL GetNonCar(tCrush_info_buffer* pBuffer, br_actor* pActor, tCar_spec* pCar) {
    int i;
    int index;
    tNon_car_spec* non_car;

    for (i = 0; i < pBuffer->capacity; i++) {
        if (pBuffer->crush_infos[i].driver == eDriver_non_car_unused_slot) {
            break;
        }
    }
    if (i == pBuffer->capacity) {
        if (gPHIL_doing_physics) {
            return NULL;
        }
        index = pBuffer->field_0x8;
        for (i = 0; i < pBuffer->capacity; i++) {
            if (pBuffer->crush_infos[index].driver != eDriver_non_car) {
                break;
            }
            index = (index + 1) % pBuffer->capacity;
        }
        if (i == pBuffer->capacity) {
            return NULL;
        }
        non_car = &pBuffer->crush_infos[index];
        pBuffer->field_0x8 = (pBuffer->field_0x8 + 1) % pBuffer->capacity;
        non_car->car_master_actor->type_data = NULL;
        PipeSingleNonCar((tU16)non_car->car_ID, non_car->car_master_actor);
        PipeSingleRelink(NULL, non_car->car_master_actor);
        BrActorRemove(non_car->car_master_actor);
        RemoveNonCarChildren(non_car);
        RemoveNonCar(non_car);
    } else {
        non_car = &pBuffer->crush_infos[i];
    }
    pActor->type_data = non_car;
    non_car->driver = pBuffer->driver;
    InitializeCollisionInfo(non_car, pActor, pCar);
    non_car->collision_info->owner = non_car;
    non_car->collision_info->flags_0x238 = 1;
    non_car->collision_info->field_0x1a0 = 0xffff;
    non_car->collision_info->field_0x1a4 = 0;
    return non_car;
}

inline tPhysics_object* C2_HOOK_FASTCALL GetNonCarObject(tCrush_info_buffer* pBuffer, br_actor* pActor, tCar_spec* pCar) {
    int i;
    int index;
    tNon_car_spec* non_car;

    for (i = 0; i < pBuffer->capacity; i++) {
        if (pBuffer->crush_infos[i].driver == eDriver_non_car_unused_slot) {
            break;
        }
    }
    if (i == pBuffer->capacity) {
        if (gPHIL_doing_physics) {
            return NULL;
        }
        index = pBuffer->field_0x8;
        for (i = 0; i < pBuffer->capacity; i++) {
            if (pBuffer->crush_infos[index].driver != eDriver_non_car) {
                break;
            }
            index = (index + 1) % pBuffer->capacity;
        }
        if (i == pBuffer->capacity) {
            return NULL;
        }
        non_car = &pBuffer->crush_infos[index];
        pBuffer->field_0x8 = (pBuffer->field_0x8 + 1) % pBuffer->capacity;
        non_car->car_master_actor->type_data = NULL;
        PipeSingleNonCar((tU16)non_car->car_ID, non_car->car_master_actor);
        PipeSingleRelink(NULL, non_car->car_master_actor);
        BrActorRemove(non_car->car_master_actor);
        RemoveNonCarChildren(non_car);
        RemoveNonCar(non_car);
    } else {
        non_car = &pBuffer->crush_infos[i];
    }
    pActor->type_data = non_car;
    non_car->driver = eDriver_non_car;
    InitializeCollisionInfo(non_car, pActor, pCar);
    non_car->collision_info->owner = non_car;
    non_car->collision_info->flags_0x238 = 1;
    non_car->collision_info->field_0x1a0 = 0xffff;
    non_car->collision_info->field_0x1a4 = 0;
    return non_car->collision_info;
}

inline void C2_HOOK_FASTCALL SetRelationsDoingNothingFlags(tPhysics_object* pObject, int pFlag) {

    while (pObject->parent != NULL) {
        pObject = pObject->parent;
    }
    SetHierarchyDoingNothingFlag(pObject, pFlag);
}

// FUNCTION: CARMA2_HW 0x004336f0
// FUNCTION: CARMA2_SW 0x00433720
// FUNCTION: CARMA2_CHEAT 0x004338d0
void C2_HOOK_FASTCALL SetUpDetachedBitObject(tPhysics_object* pObject, br_actor* pActor, br_model* pModel, tCar_crush_detach_data* pDetach_data, tCar_crush_spec* pCar_crush, br_bounds3* pBounds, tPhysics_object* pCar_object) {
    br_scalar min_dist;
    tUser_crush_data* user_crush;
    br_vector3* car_bounds[2];
    br_vector3 bb_min;
    br_vector3 bb_max;
    br_vector3 pos;
    br_vector3 tv;
    br_scalar dist;
    tPhysics_shape* shape;
    br_scalar dx2;
    br_scalar dy2;
    br_scalar dz2;
    int i;
    int nearest;

    pObject->actor = pActor;
    if (pBounds != NULL) {
        pObject->shape->common.type = kCollisionShapeType_Box;
        DRBoundsCopy(&pObject->shape->common.bb, pBounds);
    } else if (pDetach_data->type == 4) {
        shape = pObject->shape;
        pObject->shape = (tPhysics_shape*)pCar_crush->field_0x4[pDetach_data->field_0x78].field_0x0;
        pCar_crush->field_0x4[pDetach_data->field_0x78].field_0x0 = &shape->polyhedron;
        pCar_crush->field_0x4[pDetach_data->field_0x78].field_0x8 = 1;
        pCar_crush->expand_bounding_box |= 0x1;
    } else if (pDetach_data->count_shape_points > 0) {
        switch (NPointConvexHullUsingSample(&pObject->shape->polyhedron.polyhedron, pModel, 8, pDetach_data->count_shape_points, pDetach_data->shape_points)) {
        case 0:
            pObject->shape->common.type = kCollisionShapeType_Polyhedron;
            GetBoundsFromPointList(pObject->shape->polyhedron.polyhedron.points, pObject->shape->polyhedron.polyhedron.count_points, &pObject->shape->common.bb);
            break;
        case 2:
            pObject->shape->common.type = kCollisionShapeType_Wireframe_Polyhedron;
            GetBoundsFromPointList(pObject->shape->polyhedron.polyhedron.points, pObject->shape->polyhedron.polyhedron.count_points, &pObject->shape->common.bb);
            break;
        default:
            pObject->shape->common.type = kCollisionShapeType_Box;
            DRBoundsCopy(&pObject->shape->common.bb, &pModel->bounds);
            break;
        }
    } else {
        pObject->shape->common.type = kCollisionShapeType_Box;
        DRBoundsCopy(&pObject->shape->common.bb, &pModel->bounds);
    }
    DRBoundsCopy(&pObject->bb1, &pObject->shape->common.bb);
    DRBoundsCopy(&pObject->bb2, &pObject->shape->common.bb);
    car_bounds[0] = &pCar_object->bb1.min;
    car_bounds[1] = &pCar_object->bb1.max;
    user_crush = pActor->user;
    pObject->M = user_crush->crush_data->field_0x24;
    BrVector3Scale(&bb_min, &pObject->bb1.min, 0.5f);
    BrVector3Scale(&bb_max, &pObject->bb1.max, 0.5f);
    BrVector3Add(&pObject->cmpos, &bb_min, &bb_max);
    BrMatrix34ApplyP(&pos, &pObject->cmpos, &pObject->actor->t.t.mat);
    DrMatrix34ApplyLPInverse(&tv, &pos, &pCar_object->actor->t.t.mat);
    nearest = 0;
    min_dist = BR_SCALAR_MAX;
    for (i = 0; i < 6; i++) {
        if (2 != i) {
            dist = (br_scalar)fabs(tv.v[i >> 1] - car_bounds[i & 1]->v[i >> 1]);
            if (dist < min_dist) {
                min_dist = dist;
                nearest = i;
            }
        }
    }
    if (nearest & 1) {
        pObject->cmpos.v[nearest >> 1] = (pObject->cmpos.v[nearest >> 1] + pObject->bb1.max.v[nearest >> 1]) * 0.5f;
    } else {
        pObject->cmpos.v[nearest >> 1] = (pObject->cmpos.v[nearest >> 1] + pObject->bb1.min.v[nearest >> 1]) * 0.5f;
    }
    dx2 = REC2_SQR(pObject->bb1.max.v[0] - pObject->bb1.min.v[0]);
    dy2 = REC2_SQR(pObject->bb1.max.v[1] - pObject->bb1.min.v[1]);
    dz2 = REC2_SQR(pObject->bb1.max.v[2] - pObject->bb1.min.v[2]);
    pObject->I.v[2] = pObject->M * (dx2 + dy2) / 12.0f;
    pObject->I.v[0] = pObject->M * (dy2 + dz2) / 12.0f;
    pObject->I.v[1] = pObject->M * (dz2 + dx2) / 12.0f;
    BrMatrix34ApplyV(&pos, &pCar_object->omega, &pCar_object->actor->t.t.mat);
    BrMatrix34TApplyV(&pObject->omega, &pos, &pObject->actor->t.t.mat);
    BrMatrix34ApplyP(&pos, &pCar_object->cmpos, &pCar_object->actor->t.t.mat);
    DrMatrix34ApplyLPInverse(&tv, &pos, &pObject->actor->t.t.mat);
    BrVector3Sub(&pos, &pObject->cmpos, &tv);
    BrVector3Cross(&pObject->v, &pObject->omega, &pos);
    BrMatrix34ApplyV(&pos, &pObject->v, &pObject->actor->t.t.mat);
    BrVector3Add(&pObject->v, &pos, &pCar_object->v);
    BrVector3SetFloat(&pObject->field_0x54, 0.0f, -0.4f / WORLD_SCALE, 0.0f);
    pObject->box_face_ref = gFace_num__car - 2;
    SetRelationsDoingNothingFlags(pObject, 0);
    pObject->flags |= 0x100;
    pObject->field_0x261 = 0;
    pObject->message_time = 0;
    pObject->field_0x49c = 1;
    pObject->last_special_volume = pCar_object->last_special_volume;
    pObject->uid = user_crush->crush_data->id;
    pObject->auto_special_volume = pCar_object->auto_special_volume;
    pObject->water_d = pCar_object->water_d;
}

// FUNCTION: CARMA2_HW 0x00437480
// FUNCTION: CARMA2_SW 0x004374b0
// FUNCTION: CARMA2_CHEAT 0x00437690
void C2_HOOK_FASTCALL SetUpSemiDetachedBitJoint(tPhysics_joint* pJoint, tCar_crush_detach_data* pDetach_data, tCar_crush_flap_data* pFlap_data, br_model* pModel, tPhysics_object* pObject, const br_vector3* pPoint) {
    br_vector3 tv;
    int i;
    int axis;
    int axis1;
    int axis2;
    int flags;
    int signs;

    pJoint->type = eJoint_ball_n_socket;
    if (pPoint != NULL) {
        BrVector3Copy(&pJoint->field_0x08, pPoint);
    } else if (pFlap_data != NULL) {
        BrVector3Copy(&pJoint->field_0x08, &pModel->vertices[pFlap_data->hinge0].p);
    } else {
        BrVector3Copy(&pJoint->field_0x08, &pModel->vertices[pDetach_data->field_0x30].p);
    }
    BrMatrix34ApplyP(&tv, &pJoint->field_0x08, &pObject->actor->t.t.mat);
    DrMatrix34ApplyLPInverse(&pJoint->field_0x14, &tv, &pObject->parent->actor->t.t.mat);
    pJoint->count_limits = 2;
    for (i = 0; i < pJoint->count_limits; i++) {
        pJoint->limits[i].type = eJoint_limit_plane;
        pJoint->limits[i].value = 0.0f;
    }
    if (pFlap_data != NULL) {
        BrVector3Sub(&pJoint->limits[0].child, &pModel->vertices[pFlap_data->hinge1].p, &pModel->vertices[pFlap_data->hinge0].p);
        BrVector3Normalise(&pJoint->limits[0].child, &pJoint->limits[0].child);
        BrVector3Sub(&pJoint->limits[1].child, &pModel->vertices[pFlap_data->hinge2].p, &pModel->vertices[pFlap_data->hinge0].p);
        BrVector3Normalise(&pJoint->limits[1].child, &pJoint->limits[1].child);
        BrVector3Cross(&pJoint->limits[0].parent, &pJoint->limits[0].child, &pJoint->limits[1].child);
        BrVector3Scale(&tv, &pJoint->limits[0].child, 0.01f);
        BrVector3Accumulate(&pJoint->limits[0].parent, &tv);
        BrVector3Scale(&tv, &pJoint->limits[1].child, 0.01f);
        BrVector3Accumulate(&pJoint->limits[0].parent, &tv);
        BrVector3Normalise(&pJoint->limits[0].parent, &pJoint->limits[0].parent);
        BrVector3Copy(&pJoint->limits[1].parent, &pJoint->limits[0].parent);
    } else {
        flags = pDetach_data->field_0x33;
        signs = pDetach_data->field_0x32;
        axis = flags >> 1;
        BrVector3Set(&pJoint->limits[0].parent, 0.0f, 0.0f, 0.0f);
        if (flags & 0x1) {
            pJoint->limits[0].parent.v[axis] = 1.0f;
        } else {
            pJoint->limits[0].parent.v[axis] = -1.0f;
        }
        BrVector3Copy(&pJoint->limits[1].parent, &pJoint->limits[0].parent);
        axis1 = (axis + 1) % 3;
        if ((signs >> axis1) & 0x1) {
            pJoint->limits[0].child.v[axis1] = -1.0f;
        } else {
            pJoint->limits[0].child.v[axis1] = 1.0f;
        }
        axis2 = (axis + 2) % 3;
        pJoint->limits[0].child.v[axis2] = 0.0f;
        if (flags & 0x1) {
            pJoint->limits[0].child.v[axis] = 0.01f;
        } else {
            pJoint->limits[0].child.v[axis] = -0.01f;
        }
        BrVector3Normalise(&pJoint->limits[0].child, &pJoint->limits[0].child);
        pJoint->limits[1].child.v[axis1] = 0.0f;
        if ((signs >> axis2) & 0x1) {
            pJoint->limits[1].child.v[axis2] = -1.0f;
        } else {
            pJoint->limits[1].child.v[axis2] = 1.0f;
        }
        if (flags & 0x1) {
            pJoint->limits[1].child.v[axis] = 0.01f;
        } else {
            pJoint->limits[1].child.v[axis] = -0.01f;
        }
        BrVector3Normalise(&pJoint->limits[1].child, &pJoint->limits[1].child);
    }
}

inline int C2_HOOK_FASTCALL BitIsInBentPartOfCar(br_actor* pActor, br_scalar pBend_z, br_scalar pPivot_z) {
    tUser_crush_data* user;
    br_model* model;
    br_scalar delta;

    user = pActor->user;
    if (user == NULL) {
        return 1;
    }
    model = user->models[0];
    if (model == NULL) {
        return 1;
    }
    delta = (pBend_z - pPivot_z) * 0.4f;
    if (delta < 0.0f) {
        if (model->bounds.min.v[2] < pPivot_z + delta) {
            return 1;
        } else {
            return 0;
        }
    } else {
        if (model->bounds.max.v[2] > pPivot_z + delta) {
            return 1;
        } else {
            return 0;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00437ac0
// FUNCTION: CARMA2_SW 0x00437af0
// FUNCTION: CARMA2_CHEAT 0x00437cd0
void C2_HOOK_FASTCALL SetUpFlapJoint(tPhysics_joint* pJoint, tCar_crush_flap_data* pFlap_data, br_model* pModel, tPhysics_object* pObject, const br_vector3* pP1, const br_vector3* pP2, const br_vector3* pP3) {
    br_vector3 tv;
    br_matrix34 mat;
    br_scalar dot;

    pJoint->type = eJoint_quick_hinge;
    if (pP1 == NULL) {
        pP1 = &pModel->vertices[pFlap_data->hinge0].p;
    }
    if (pP2 == NULL) {
        pP2 = &pModel->vertices[pFlap_data->hinge1].p;
    }
    if (pP3 == NULL) {
        pP3 = &pModel->vertices[pFlap_data->hinge2].p;
    }
    BrVector3Copy(&pJoint->field_0x08, pP1);
    BrMatrix34ApplyP(&tv, &pJoint->field_0x08, &pObject->actor->t.t.mat);
    DrMatrix34ApplyLPInverse(&pJoint->field_0x14, &tv, &pObject->parent->actor->t.t.mat);
    BrVector3Sub(&pJoint->hinge_axis, pP2, pP1);
    BrVector3Normalise(&pJoint->hinge_axis, &pJoint->hinge_axis);
    BrVector3Copy(&pJoint->parent_bone_axis, &pJoint->hinge_axis);
    if (pJoint->hinge_axis.v[0] == 0.0f && pJoint->hinge_axis.v[2] == 0.0f) {
        BrVector3Set(&pJoint->hinge_axis2, 1.0f, 0.0f, 0.0f);
    } else {
        BrVector3Set(&pJoint->hinge_axis2, -pJoint->hinge_axis.v[2], 0.0f, pJoint->hinge_axis.v[0]);
    }
    BrVector3Normalise(&pJoint->hinge_axis2, &pJoint->hinge_axis2);
    BrVector3Cross(&pJoint->hinge_axis3, &pJoint->hinge_axis, &pJoint->hinge_axis2);
    BrVector3Normalise(&pJoint->hinge_axis3, &pJoint->hinge_axis3);
    pJoint->count_limits = 2;
    BrVector3Sub(&pJoint->limits[0].child, pP3, pP1);
    dot = BrVector3Dot(&pJoint->hinge_axis, &pJoint->limits[0].child);
    BrVector3Scale(&tv, &pJoint->hinge_axis, dot);
    BrVector3Sub(&pJoint->limits[0].child, &pJoint->limits[0].child, &tv);
    BrVector3Normalise(&pJoint->limits[0].child, &pJoint->limits[0].child);
    BrVector3Copy(&pJoint->limits[1].child, &pJoint->limits[0].child);
    BrVector3Cross(&pJoint->limits[0].parent, &pJoint->hinge_axis, &pJoint->limits[0].child);
    BrVector3Normalise(&pJoint->limits[0].parent, &pJoint->limits[0].parent);
    BrMatrix34Rotate(&mat, pFlap_data->field_0x6 - BR_ANGLE_DEG(90), &pJoint->hinge_axis);
    BrMatrix34ApplyV(&pJoint->limits[1].parent, &pJoint->limits[1].child, &mat);
    BrVector3Scale(&tv, &pJoint->limits[0].parent, 0.01f);
    BrVector3Accumulate(&pJoint->limits[0].child, &tv);
    BrVector3Normalise(&pJoint->limits[0].child, &pJoint->limits[0].child);
    BrVector3Scale(&tv, &pJoint->limits[1].parent, 0.01f);
    BrVector3Accumulate(&pJoint->limits[1].child, &tv);
    BrVector3Normalise(&pJoint->limits[1].child, &pJoint->limits[1].child);
}

// FUNCTION: CARMA2_HW 0x0042d950
// FUNCTION: CARMA2_SW 0x0042d9c0
// FUNCTION: CARMA2_CHEAT 0x0042daf0
void C2_HOOK_FASTCALL MakeModelMaterialsDoubleSided(br_model* pModel) {
    int g;

    if (pModel == NULL) {
        return;
    }
    for (g = 0; g < pModel->prepared->ngroups; g++) {
        br_material* material = pModel->faces[*pModel->prepared->groups[g].face_user].material;

        if (material != NULL && !(material->flags & BR_MATF_TWO_SIDED)) {
            material->flags |= BR_MATF_TWO_SIDED;
            BrMaterialUpdate(material, BR_MATU_RENDERING);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00434320
// FUNCTION: CARMA2_SW 0x00434350
// FUNCTION: CARMA2_CHEAT 0x00434510
intptr_t C2_HOOK_CDECL CheckFlapAngles(br_actor* pActor, void* pContext) {
    tUser_crush_data* user_crush;
    tUser_crush_data* parent_user_crush;
    tUser_detail_level_model* detail_model;
    tModel_detail_vertex_data* vertex_data;
    tCar_crush_flap_data* flap_data;
    br_model* model;
    br_model* parent_model;
    br_vertex* vertices;
    br_vector3* hinge;
    br_angle max_angle;
    br_vector3 up;
    br_vector3 side;
    br_vector3 tv;
    br_scalar d;
    br_scalar x;
    br_angle angle;
    br_angle a;
    br_angle min_angle;
    br_vector3 hinge_axis;
    tU16 i;

    user_crush = pActor->user;
    if (user_crush == NULL || user_crush->crush_data == NULL) {
        return 0;
    }
    flap_data = user_crush->crush_data->flap_data;
    if (flap_data == NULL || flap_data->kev_o_flap || !flap_data->field_0x0 || !flap_data->field_0x15) {
        return 0;
    }
    model = user_crush->models[0];
    if (model == NULL) {
        return 0;
    }
    detail_model = model->user;
    if (detail_model == NULL) {
        return 0;
    }
    vertex_data = detail_model->field_0x4;
    if (vertex_data == NULL) {
        return 0;
    }
    vertices = model->vertices;
    hinge = &vertices[flap_data->hinge0].p;
    BrVector3Sub(&hinge_axis, &vertices[flap_data->hinge1].p, hinge);
    BrVector3Normalise(&hinge_axis, &hinge_axis);
    BrVector3Sub(&side, &vertices[flap_data->hinge2].p, hinge);
    BrVector3Normalise(&side, &side);
    BrVector3Cross(&up, &hinge_axis, &side);
    BrVector3Normalise(&up, &up);
    d = BrVector3Dot(&side, &hinge_axis);
    BrVector3Scale(&tv, &hinge_axis, d);
    BrVector3Sub(&side, &side, &tv);
    BrVector3Normalise(&side, &side);
    parent_user_crush = pActor->parent->user;
    parent_model = parent_user_crush->models[0];
    DrMatrix34ApplyLPInverse(&tv, &parent_model->vertices[flap_data->field_0x12].p, &pActor->t.t.mat);
    BrVector3Sub(&tv, &tv, hinge);
    x = BrVector3Dot(&tv, &side);
    if (x == 0.0f) {
        angle = 0;
    } else {
        angle = BrRadianToAngle(atan2(BrVector3Dot(&tv, &up), x));
    }
    min_angle = 0xc004;
    max_angle = 0x3ffc;
    for (i = 0; i < model->nvertices; i++) {
        if (vertex_data[i].flags & 0x2) {
            BrVector3Sub(&tv, &vertices[i].p, hinge);
            x = BrVector3Dot(&tv, &side);
            if (x != 0.0f) {
                a = BrRadianToAngle(atan2(BrVector3Dot(&tv, &up), x));
                if ((br_angle)(a - min_angle) < 0x7ff8) {
                    min_angle = a;
                }
                if ((br_angle)(max_angle - a) < 0x7ff8) {
                    max_angle = a;
                }
            }
        }
    }
    flap_data->field_0x2 = flap_data->field_0x4 + angle - max_angle;
    flap_data->field_0x6 = flap_data->field_0x4 + angle + 0x3ffc - min_angle;
    flap_data->field_0x8 = flap_data->field_0x6 - flap_data->field_0x2;
    if ((br_angle)(flap_data->field_0x4 - flap_data->field_0x2) > flap_data->field_0x8) {
        if ((br_angle)(flap_data->field_0x4 - flap_data->field_0x6) < 0x7ff8) {
            PipeSingleFlap(pActor, flap_data->field_0x6 - flap_data->field_0x4);
            flap_data->field_0x4 = flap_data->field_0x6;
        } else {
            PipeSingleFlap(pActor, flap_data->field_0x2 - flap_data->field_0x4);
            flap_data->field_0x4 = flap_data->field_0x2;
        }
    }
    BrMatrix34Translate(&pActor->t.t.mat, -hinge->v[0], -hinge->v[1], -hinge->v[2]);
    BrMatrix34PostRotate(&pActor->t.t.mat, flap_data->field_0x4, &hinge_axis);
    parent_user_crush = pActor->parent->user;
    parent_model = parent_user_crush->models[0];
    BrMatrix34PostTranslate(&pActor->t.t.mat,
        parent_model->vertices[flap_data->field_0xc].p.v[0],
        parent_model->vertices[flap_data->field_0xc].p.v[1],
        parent_model->vertices[flap_data->field_0xc].p.v[2]);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0042d9b0
// FUNCTION: CARMA2_SW 0x0042da20
// FUNCTION: CARMA2_CHEAT 0x0042db50
void C2_HOOK_FASTCALL MakeModelMaterialsSingleSided(br_model* pModel) {
    int g;

    if (pModel == NULL) {
        return;
    }
    for (g = 0; g < pModel->prepared->ngroups; g++) {
        br_material* mat = pModel->faces[*pModel->prepared->groups[g].face_user].material;

        if (mat != NULL && (mat->flags & BR_MATF_TWO_SIDED) && mat->identifier != NULL && mat->identifier[0] == 'S') {
            mat->flags &= ~BR_MATF_TWO_SIDED;
            BrMaterialUpdate(mat, BR_MATU_RENDERING);
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00434010
// FUNCTION: CARMA2_SW 0x00434040
// FUNCTION: CARMA2_CHEAT 0x004341f0
void C2_HOOK_FASTCALL ReAttachBit(tCar_spec* pCar_spec, br_actor* pActor_arg2, br_actor* pActor_arg3, tPhysics_object* pObject) {
    tUser_crush_data* user_crush;
    tCar_crush_buffer_entry* crush_data;
    tCar_crush_detach_data* detach_data;
    tCar_crush_flap_data* flap_data;
    tCar_crush_spec* car_crush;
    tNon_car_spec* non_car;
    tPhysics_shape* shape;
    br_model* model;
    br_vector3 neg;

    user_crush = pActor_arg3->user;
    if (user_crush == NULL) {
        return;
    }
    crush_data = user_crush->crush_data;
    if (crush_data == NULL) {
        return;
    }
    detach_data = crush_data->detach_data;
    if (detach_data == NULL) {
        return;
    }
    if (detach_data->field_0x28 == 0) {
        return;
    }
    car_crush = pCar_spec->car_crush_spec;
    non_car = pActor_arg3->type_data;
    if (non_car != NULL) {
        pActor_arg3->type_data = NULL;
        non_car->driver = eDriver_non_car_unused_slot;
        if (pObject != NULL) {
            PhysicsRemoveObject(pObject);
            if (pObject->physics_joint1 != NULL) {
                pObject->physics_joint1->type = eJoint_none;
                pObject->physics_joint1 = NULL;
            }
            if (detach_data->type == 4) {
                shape = pObject->shape;
                pObject->shape = (tPhysics_shape*)car_crush->field_0x4[detach_data->field_0x78].field_0x0;
                car_crush->field_0x4[detach_data->field_0x78].field_0x0 = &shape->polyhedron;
                car_crush->field_0x4[detach_data->field_0x78].field_0x8 = 0;
                car_crush->expand_bounding_box |= 0x1;
            }
        } else {
            PipeSingleNonCar((tU16)non_car->car_ID, pActor_arg3);
            RemoveNonCar(non_car);
        }
    }
    PipeSingleRelink(pActor_arg2, pActor_arg3);
    if (pActor_arg3->parent != NULL) {
        ActorRelink(pActor_arg2, pActor_arg3);
    } else {
        BrActorAdd(pActor_arg2, pActor_arg3);
    }
    flap_data = crush_data->flap_data;
    if (flap_data != NULL && !flap_data->kev_o_flap) {
        BrVector3Negate(&neg, &((tUser_crush_data*)pActor_arg3->user)->models[0]->vertices[flap_data->hinge0].p);
        BrMatrix34Translate(&pActor_arg3->t.t.mat, neg.v[0], neg.v[1], neg.v[2]);
        model = ((tUser_crush_data*)pActor_arg2->user)->models[0];
        BrMatrix34PostTranslate(&pActor_arg3->t.t.mat, model->vertices[flap_data->field_0xc].p.v[0], model->vertices[flap_data->field_0xc].p.v[1], model->vertices[flap_data->field_0xc].p.v[2]);
        PipeSingleFlap(pActor_arg3, -flap_data->field_0x4);
        flap_data->field_0x4 = 0;
        SetFlappage(pActor_arg3, pCar_spec, 0x1, 0.0f);
        CheckFlapAngles(pActor_arg3, NULL);
    } else {
        BrMatrix34Identity(&pActor_arg3->t.t.mat);
        PipeSingleIdentity(pActor_arg3);
        if (flap_data != NULL) {
            flap_data->field_0x0 = 0;
        }
    }
    PipeSingleDSModel(1, user_crush->models[0]);
    pActor_arg3->model = user_crush->models[0];
    if (gProgram_state.racing && pObject == NULL) {
        DRS3StartSound3D(gCar_outlet, 5251,
            &pCar_spec->collision_info->actor->t.t.translate.t, &gZero_v__car,
            1, 255, IRandomBetween(S3_FIXED_INT(0.875f), S3_FIXED_INT(1.125f)), S3_FIXED_INT(1));
    }
    if (user_crush->groove != NULL) {
        PipeSingleGrooveOnOff(1, pActor_arg3, 3);
        EnableGroovidelic(pActor_arg3, 3);
        PipeSingleTransformType(pActor_arg3, BR_TRANSFORM_MATRIX34_LP);
        pActor_arg3->t.type = BR_TRANSFORM_MATRIX34_LP;
    }
    detach_data->field_0x28 = 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00433b90
// FUNCTION: CARMA2_SW 0x00433bc0
// FUNCTION: CARMA2_CHEAT 0x00433d70
void C2_HOOK_FASTCALL CentreModelOnPoint(br_model* pModel, const br_vector3* pPoint) {
    br_vector3 centre;
    br_vector3 offset;
    tU16 i;

    BrVector3Add(&centre, &pModel->bounds.max, &pModel->bounds.min);
    BrVector3Scale(&centre, &centre, 0.5f);
    BrVector3Sub(&offset, pPoint, &centre);
    for (i = 0; i < pModel->nvertices; i++) {
        BrVector3Accumulate(&pModel->vertices[i].p, &offset);
    }
    SetModelForUpdate(pModel);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00436d60
// FUNCTION: CARMA2_SW 0x00436d90
// FUNCTION: CARMA2_CHEAT 0x00436f60
tPhysics_object* C2_HOOK_FASTCALL SemiDetachBit(tCar_spec* pCar, br_actor* pActor, float pArg3, int* pArg4, br_vector3* pP1, br_bounds3* pBounds, br_vector3* pP2, br_vector3* pP3) {
    tUser_crush_data* user_crush;
    tCar_crush_buffer_entry* crush_data;
    tCar_crush_detach_data* detach_data;
    tPhysics_object* object;
    tCar_bit_spec* bit;
    br_vector3 tv;
    int model_index;
    int i;

    *pArg4 = 0;
    if (pCar->invulnerable_no_crushage || pCar->car_crush_spec == NULL || pCar->car_crush_spec->field_0x4b8) {
        return NULL;
    }
    user_crush = pActor->user;
    if (user_crush == NULL) {
        return NULL;
    }
    crush_data = user_crush->crush_data;
    if (crush_data == NULL) {
        return NULL;
    }
    detach_data = crush_data->detach_data;
    if (detach_data == NULL || detach_data->field_0x28 != 0 || pCar->car_crush_spec->field_0x270 == REC2_ASIZE(pCar->car_crush_spec->field_0x274)) {
        return NULL;
    }
    for (i = 0; i < (int)REC2_ASIZE(gTrack_crush_joints); i++) {
        if (gTrack_crush_joints[i]->type == eJoint_none) {
            break;
        }
    }
    if (i == (int)REC2_ASIZE(gTrack_crush_joints)) {
        return NULL;
    }
    object = GetNonCarObject(&gDetached_bit_crush_info_buffer, pActor, pCar);
    if (object == NULL) {
        return NULL;
    }
    object->physics_joint1 = gTrack_crush_joints[i];
    BrVector3Copy(&detach_data->field_0xc, &((tUser_crush_data*)pActor->parent->user)->models[0]->vertices[detach_data->min_vertex].p);
    BrVector3Copy(&detach_data->field_0x18, &((tUser_crush_data*)pActor->parent->user)->models[0]->vertices[detach_data->max_vertex].p);
    PhysicsAddObject(pCar->collision_info, object);
    detach_data->field_0x28 = 1;
    bit = &pCar->car_crush_spec->field_0x274[pCar->car_crush_spec->field_0x270];
    bit->field_0x0 = pActor;
    bit->field_0x4 = pActor->parent;
    bit->field_0x8 = object;
    bit->field_0xc = (undefined4*)detach_data; /* FIXME: field_0xc is a tCar_crush_detach_data* */
    bit->field_0x10 = PDGetTotalTime();
    pCar->car_crush_spec->field_0x270 += 1;
    PipeSingleIdentity(pActor);
    PipeSingleRelink(gNon_track_actor, pActor);
    ActorRelink(gNon_track_actor, pActor);
    BrMatrix34Copy(&object->transform_matrix, &pActor->t.t.mat);
    PipeSingleNonCar((tU16)((tNon_car_spec*)pActor->type_data)->car_ID, object->actor);
    SetUpDetachedBitObject(object, pActor, user_crush->models[0], detach_data, pCar->car_crush_spec, pBounds, pCar->collision_info);
    if (crush_data->flap_data != NULL) {
        SetUpFlapJoint(object->physics_joint1, crush_data->flap_data, user_crush->models[0], object, pP1, pP2, pP3);
        crush_data->flap_data->field_0x24 = object;
    } else {
        SetUpSemiDetachedBitJoint(object->physics_joint1, detach_data, NULL, user_crush->models[0], object, pP1);
    }
    if (pArg3 != 0.0f) {
        BrVector3Scale(&tv, &object->physics_joint1->hinge_axis, pArg3);
        BrVector3Accumulate(&object->omega, &tv);
    }
    if (user_crush->groove == NULL) {
        MakeModelMaterialsDoubleSided(user_crush->models[0]);
        PipeSingleDSModel(1, user_crush->models[0]);
    }
    model_index = 0;
    SwitchCarModel(pActor, &model_index);
    if (!TestForObjectInSensiblePlace(object, gPHIL_list_collision_infos, &tv, &gWorld_callbacks)) {
        ReAttachBit(pCar, bit->field_0x4, pActor, object);
        pCar->car_crush_spec->field_0x270 -= 1;
        *pArg4 = 1;
        return NULL;
    }
    if (pBounds != NULL) {
        BrVector3Add(&tv, &pBounds->max, &pBounds->min);
        BrVector3Scale(&tv, &tv, 0.5f);
        CentreModelOnPoint(user_crush->models[0], &tv);
    }
    pCar->use_shell_model = 0;
    if (crush_data->flap_data != NULL) {
        crush_data->flap_data->field_0x0 = 1;
    }
    if (gNet_mode != eNet_mode_none) {
        CompressVector3(&detach_data->bounds_min, &object->bb1.min, -10.0f, 10.0f);
        CompressVector3(&detach_data->bounds_max, &object->bb1.max, -10.0f, 10.0f);
    }
    if (user_crush->groove != NULL) {
        DisableGroovidelic(pActor, 3);
        PipeSingleGrooveOnOff(0, pActor, 3);
    }
    return object;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0042dbd0
// FUNCTION: CARMA2_SW 0x0042dc40
// FUNCTION: CARMA2_CHEAT 0x0042dd70
int C2_HOOK_FASTCALL GetSDBJointPosAndBounds(br_vector3* pP1, br_vector3* pP2, br_vector3* pP3, br_bounds3* pBounds, br_actor* pActor) {
    tUser_crush_data* user_crush;
    br_model* model;
    tCar_crush_buffer_entry* crush_data;
    tCar_crush_detach_data* detach_data;
    tCar_crush_flap_data* flap_data;

    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 1;
    }
    model = user_crush->models[0];
    if (model == NULL) {
        return 1;
    }
    crush_data = user_crush->crush_data;
    if (crush_data == NULL) {
        return 1;
    }
    detach_data = crush_data->detach_data;
    if (detach_data == NULL) {
        return 1;
    }
    DRBoundsCopy(pBounds, &model->bounds);
    flap_data = crush_data->flap_data;
    if (flap_data != NULL) {
        BrVector3Copy(pP1, &model->vertices[flap_data->hinge0].p);
        BrVector3Copy(pP2, &model->vertices[flap_data->hinge1].p);
        BrVector3Copy(pP3, &model->vertices[flap_data->hinge2].p);
    } else {
        BrVector3Copy(pP1, &model->vertices[detach_data->field_0x30].p);
        BrVector3Set(pP2, 0.f, 0.f, 0.f);
        BrVector3Set(pP3, 0.f, 0.f, 0.f);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0042dab0
// FUNCTION: CARMA2_SW 0x0042db20
// FUNCTION: CARMA2_CHEAT 0x0042dc50
void C2_HOOK_FASTCALL SendSemiDetachBit(tCar_spec* pCar, br_actor* pActor, float pArg3, tNet_game_player_info* pPlayer) {
    tNet_message* message;
    tUser_crush_data* user_crush;
    br_vector3 p1;
    br_vector3 p2;
    br_vector3 p3;
    br_bounds3 bounds;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_semi_detach_bit, player, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_semi_detach_bit, id, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_semi_detach_bit, time, 0xc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_semi_detach_bit, point_1, 0x10);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_semi_detach_bit, point_2, 0x16);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_semi_detach_bit, point_3, 0x1c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_semi_detach_bit, bounds_min, 0x22);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_semi_detach_bit, bounds_max, 0x28);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_semi_detach_bit, value, 0x2e);
    C2_HOOK_BUG_ON(sizeof(tNet_message_chunk_semi_detach_bit) != 0x30);

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_semi_detach_bit, 0);
    message->contents.semi_detach_bit.player = NetPlayerFromCar(pCar)->ID;
    user_crush = pActor->user;
    message->contents.semi_detach_bit.id = user_crush->crush_data->id;
    message->contents.semi_detach_bit.time = gPHIL_last_physics_tick + 120;
    if (GetSDBJointPosAndBounds(&p1, &p2, &p3, &bounds, pActor) == 0) {
        CompressVector3(&message->contents.semi_detach_bit.point_1, &p1, -10.0f, 10.0f);
        CompressVector3(&message->contents.semi_detach_bit.point_2, &p2, -10.0f, 10.0f);
        CompressVector3(&message->contents.semi_detach_bit.point_3, &p3, -10.0f, 10.0f);
        CompressVector3(&message->contents.semi_detach_bit.bounds_min, &bounds.min, -10.0f, 10.0f);
        CompressVector3(&message->contents.semi_detach_bit.bounds_max, &bounds.max, -10.0f, 10.0f);
        message->contents.semi_detach_bit.value = DRScalarToU16(pArg3, 0.0f, 40.0f);
        if (pPlayer != NULL) {
            NetGuaranteedSendMessageToPlayer(gCurrent_net_game, message, pPlayer->ID, NULL);
        } else {
            NetGuaranteedSendMessageToEverybody(gCurrent_net_game, message, NULL);
        }
    }
}

inline void C2_HOOK_FASTCALL SendDetachBit(tCar_spec* pCar, br_actor* pActor) {
    tNet_message* message;
    tUser_crush_data* user;
    br_vector3 p1;
    br_vector3 p2;
    br_vector3 p3;
    br_bounds3 bounds;

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_detach_bit, 0);
    message->contents.detach_bit.player = NetPlayerFromCar(pCar)->ID;
    user = pActor->user;
    message->contents.detach_bit.id = user->crush_data->id;
    message->contents.detach_bit.time = gPHIL_last_physics_tick + 120;
    if (GetSDBJointPosAndBounds(&p1, &p2, &p3, &bounds, pActor)) {
        return;
    }
    CompressVector3(&message->contents.detach_bit.bounds_min, &bounds.min, -10.0f, 10.0f);
    CompressVector3(&message->contents.detach_bit.bounds_max, &bounds.max, -10.0f, 10.0f);
    NetGuaranteedSendMessageToEverybody(gCurrent_net_game, message, NULL);
}

// FUNCTION: CARMA2_HW 0x0042da20
// FUNCTION: CARMA2_SW 0x0042da90
// FUNCTION: CARMA2_CHEAT 0x0042dbc0
void C2_HOOK_FASTCALL SendAllSemiDetachedBits(tNet_game_player_info* pPlayer) {
    int i;
    int j;
    tCar_spec* car;
    tCar_crush_spec* crush_spec;

    for (i = 0; i < gNum_active_cars; i++) {
        car = gActive_car_list[i];
        if (car != NULL && car->driver > eDriver_oppo - 1) {
            crush_spec = car->car_crush_spec;
            if (crush_spec != NULL) {
                for (j = 0; j < crush_spec->field_0x270; j++) {
                    SendSemiDetachBit(gActive_car_list[i], crush_spec->field_0x274[j].field_0x0, 0.f, pPlayer);
                }
            }
        }
    }
}

void C2_HOOK_FASTCALL AddNonCar(tNon_car_spec* pNon_car, const tDriver* pDriver) {
#ifdef REC2_CHEAT
    tDriver driver;
#endif

    C2_HOOK_BUG_ON(REC2_ASIZE(gActive_non_car_list) != 99);
    // FIXME: pDriver should be passed by argument, not pointer

#ifdef REC2_CHEAT
    driver = *pDriver;
    if (gNum_active_non_cars == REC2_ASIZE(gActive_non_car_list)) {
        PDEnterDebugger("gActive_non_car_list full up");
    }
    pNon_car->driver = driver;
    gActive_non_car_list[gNum_active_non_cars++] = pNon_car;
    PHILAddActiveObjectImmediately(pNon_car->collision_info, NULL, NULL, NULL);
#else
    if (gNum_active_non_cars == REC2_ASIZE(gActive_non_car_list)) {
    } else {
        pNon_car->driver = *pDriver;
        gActive_non_car_list[gNum_active_non_cars++] = pNon_car;
        PHILAddActiveObjectImmediately(pNon_car->collision_info, NULL, NULL, NULL);
    }
#endif
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00433350
// FUNCTION: CARMA2_SW 0x00433380
// FUNCTION: CARMA2_CHEAT 0x00433520
tPhysics_object* C2_HOOK_FASTCALL DetachBit(tCar_spec* pCar, br_actor* pActor, br_bounds3* pBounds) {
    tUser_crush_data* user_crush;
    tUser_crush_data* parent_user_crush;
    tCar_crush_detach_data* detach_data;
    tNon_car_spec* non_car;
    tPhysics_object* object;
    tCar_bit_spec* bit;
    br_vector3 centre;
    int model_index;

    if (pCar->invulnerable_no_crushage || pCar->car_crush_spec == NULL || pCar->car_crush_spec->field_0x4b8) {
        return NULL;
    }
    user_crush = pActor->user;
    if (user_crush == NULL || user_crush->crush_data == NULL) {
        return NULL;
    }
    detach_data = user_crush->crush_data->detach_data;
    if (detach_data == NULL || detach_data->field_0x28 != 0 || pCar->car_crush_spec->field_0x2b0 == REC2_ASIZE(pCar->car_crush_spec->field_0x2b4)) {
        return NULL;
    }
    non_car = GetNonCar(&gDetached_bit_crush_info_buffer, pActor, pCar);
    if (non_car == NULL) {
        return NULL;
    }
    object = non_car->collision_info;
    parent_user_crush = pActor->parent->user;
    BrVector3Copy(&detach_data->field_0xc, &parent_user_crush->models[0]->vertices[detach_data->min_vertex].p);
    BrVector3Copy(&detach_data->field_0x18, &parent_user_crush->models[0]->vertices[detach_data->max_vertex].p);
    detach_data->field_0x28 = 2;
    bit = &pCar->car_crush_spec->field_0x2b4[pCar->car_crush_spec->field_0x2b0];
    bit->field_0x0 = pActor;
    bit->field_0x4 = pActor->parent;
    bit->field_0x8 = object;
    bit->field_0xc = (undefined4*)detach_data; /* FIXME: field_0xc is a tCar_crush_detach_data* */
    bit->field_0x10 = PDGetTotalTime();
    pCar->car_crush_spec->field_0x2b0 += 1;
    PipeSingleIdentity(pActor);
    PipeSingleRelink(gNon_track_actor, pActor);
    ActorRelink(gNon_track_actor, pActor);
    BrMatrix34Copy(&object->transform_matrix, &pActor->t.t.mat);
    PipeSingleNonCar((tU16)non_car->car_ID, pActor);
    pActor->identifier[3] = '!';
    SetUpDetachedBitObject(object, pActor, user_crush->models[0], detach_data, pCar->car_crush_spec, pBounds, pCar->collision_info);
    object->flags |= 0x100;
    AddNonCar(non_car, &gDetached_bit_crush_info_buffer.driver);
    if (user_crush->groove == NULL) {
        MakeModelMaterialsDoubleSided(user_crush->models[0]);
        PipeSingleDSModel(1, user_crush->models[0]);
    }
    model_index = 0;
    SwitchCarModel(pActor, &model_index);
    if (pBounds != NULL) {
        BrVector3Add(&centre, &pBounds->max, &pBounds->min);
        BrVector3Scale(&centre, &centre, 0.5f);
        CentreModelOnPoint(user_crush->models[0], &centre);
    }
    pCar->use_shell_model = 0;
    if (user_crush->groove != NULL) {
        DisableGroovidelic(pActor, 3);
        PipeSingleGrooveOnOff(0, pActor, 3);
    }
    CompressVector3(&detach_data->bounds_min, &object->bb1.min, -10.0f, 10.0f);
    CompressVector3(&detach_data->bounds_max, &object->bb1.max, -10.0f, 10.0f);
    return object;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00436ad0
// FUNCTION: CARMA2_SW 0x00436b00
// FUNCTION: CARMA2_CHEAT 0x00436cd0
void C2_HOOK_FASTCALL DoDetaching(void) {
    int i;
    int j;
    int new_count;
    int keep;
    int synced;

    if (gNet_mode != eNet_mode_none && gNet_mode != eNet_mode_host) {
        return;
    }
    for (i = 0, new_count = 0; i < gCount_crush_detach_list; i++) {
        keep = 1;
        if (gCrush_detach_list[i].time <= gPHIL_last_physics_tick) {
            keep = 0;
            if (gCrush_detach_list[i].car->car_crush_spec->field_0x144
                && BitIsInBentPartOfCar(gCrush_detach_list[i].actor,
                    gCrush_detach_list[i].car->car_crush_spec->field_0x154.field_0x20,
                    gCrush_detach_list[i].car->car_crush_spec->field_0x154.field_0x24.v[2])) {
                continue;
            }
            if (gCrush_detach_list[i].car->car_crush_spec->field_0x4b8) {
                continue;
            }
            if (gNet_mode != eNet_mode_none) {
                if (gCrush_detach_list[i].field_0x10) {
                    synced = 0;
                    for (j = 0; j < gCount_net_crush_detach_list; j++) {
                        if (gNet_crush_detach_list[j].actor == gCrush_detach_list[i].actor) {
                            synced = 1;
                            break;
                        }
                    }
                    if (!synced) {
                        SendDetachBit(gCrush_detach_list[i].car, gCrush_detach_list[i].actor);
                    }
                } else {
                    synced = 0;
                    for (j = 0; j < gCount_net_crush_semi_detach_bit_list; j++) {
                        if (gNet_crush_semi_detach_bit_list[j].actor == gCrush_detach_list[i].actor) {
                            synced = 1;
                            break;
                        }
                    }
                    if (!synced) {
                        SendSemiDetachBit(gCrush_detach_list[i].car, gCrush_detach_list[i].actor, gCrush_detach_list[i].field_0x8, NULL);
                    }
                }
            } else if (gCrush_detach_list[i].field_0x10) {
                DetachBit(gCrush_detach_list[i].car, gCrush_detach_list[i].actor, NULL);
            } else {
                SemiDetachBit(gCrush_detach_list[i].car, gCrush_detach_list[i].actor, gCrush_detach_list[i].field_0x8, &keep, NULL, NULL, NULL, NULL);
            }
        }
        if (keep) {
            if (new_count != i) {
                gCrush_detach_list[new_count] = gCrush_detach_list[i];
            }
            new_count++;
        }
    }
    gCount_crush_detach_list = new_count;
}

// FUNCTION: CARMA2_HW 0x004384c0
// FUNCTION: CARMA2_SW 0x004384f0
// FUNCTION: CARMA2_CHEAT 0x004386d0
intptr_t C2_HOOK_FASTCALL FlapBit(br_actor* pActor, br_matrix34* pMat, void* pContext) {
    tCar_crush_buffer_entry* crush_data;
    tFlapBit_arg* arg;
    tCar_crush_flap_data* flap_data;
    br_vector3* hinge;
    br_vector3* pivot;
    br_angle old_angle;
    br_vector3 arm;
    br_vector3 arm_world;
    tUser_crush_data* user_crush;
    br_angle angle;
    br_vector3 axis;
    br_vector3 tv;

    arg = pContext;
    user_crush = pActor->user;
    if (user_crush != NULL) {
        crush_data = user_crush->crush_data;
        if (crush_data != NULL) {
            flap_data = crush_data->flap_data;
            if (flap_data != NULL && !flap_data->kev_o_flap && flap_data->field_0x0) {
                hinge = &user_crush->models[0]->vertices[flap_data->hinge0].p;
                BrVector3Sub(&axis, &user_crush->models[0]->vertices[flap_data->hinge1].p, hinge);
                BrVector3Normalise(&axis, &axis);
                BrVector3Sub(&arm, &user_crush->models[0]->vertices[flap_data->hinge2].p, hinge);
                BrVector3Normalise(&arm, &arm);
                BrMatrix34ApplyV(&arm_world, &arm, pMat);
                BrVector3Cross(&tv, &arm_world, &axis);
                angle = BrRadianToAngle(atan2(BrVector3Dot(&arg->force, &tv) * gFlap_inertia_fudge_biscuit, crush_data->field_0x24));
                if (angle != 0) {
                    old_angle = flap_data->field_0x4;
                    flap_data->field_0x4 += angle;
                    if ((br_angle)(flap_data->field_0x4 - flap_data->field_0x2) > flap_data->field_0x8) {
                        if ((br_angle)(flap_data->field_0x4 - flap_data->field_0x6) < 0x3ffc) {
                            flap_data->field_0x4 = flap_data->field_0x6;
                        } else {
                            flap_data->field_0x4 = flap_data->field_0x2;
                        }
                    }
                    BrVector3Negate(&tv, hinge);
                    BrMatrix34Translate(&pActor->t.t.mat, tv.v[0], tv.v[1], tv.v[2]);
                    BrMatrix34PostRotate(&pActor->t.t.mat, flap_data->field_0x4, &axis);
                    pivot = &((tUser_crush_data*)pActor->parent->user)->models[0]->vertices[flap_data->field_0xc].p;
                    BrMatrix34PostTranslate(&pActor->t.t.mat, pivot->v[0], pivot->v[1], pivot->v[2]);
                    if (old_angle != flap_data->field_0x4) {
                        AddFlapToPipingSession(pActor, flap_data->field_0x4 - old_angle);
                    }
                }
            }
        }
    }
    return 0;
}

inline void C2_HOOK_FASTCALL FlapBits(tCar_spec* pCar) {
    tCar_crush_spec* car_crush_spec;
    br_scalar dt;
    br_vector3 force;
    tFlapBit_arg flapbit_arg;

    car_crush_spec = pCar->car_crush_spec;
    if (car_crush_spec != NULL) {
        if (car_crush_spec->field_0x134) {
            dt = (gPHIL_last_physics_tick - gLast_flap_bits) * 0.001f;
            BrVector3Sub(&force, &pCar->collision_info->v, &car_crush_spec->field_0x138);
            force.v[0] /= dt;
            force.v[1] /= dt;
            force.v[2] /= dt;
            BrVector3Add(&force, &gBatty_gravity, &force);
            BrMatrix34TApplyV(&flapbit_arg.force, &force, &pCar->car_master_actor->t.t.mat);
            flapbit_arg.car = pCar;
            ARStartPipingSession(ePipe_chunk_flap);
            DRActorEnumRecurseWithSnart(pCar->car_model_actor, NULL, FlapBit, &flapbit_arg);
            AREndPipingSession();
        }
        BrVector3Copy(&car_crush_spec->field_0x138, &pCar->collision_info->v);
        gLast_flap_bits = gPHIL_last_physics_tick;
    }
}

inline void C2_HOOK_FASTCALL StartFlapping(br_actor* pActor, tCar_spec* pCar, tU8 pBits, float pForce) {
    tUser_crush_data* user_crush;
    tCar_crush_flap_data* flap_data;

    user_crush = pActor->user;
    if (user_crush != NULL && user_crush->crush_data != NULL && user_crush->crush_data->flap_data != NULL) {
        flap_data = user_crush->crush_data->flap_data;
        if (flap_data->kev_o_flap) {
            SetBitForDetachment(pActor, pCar, pForce, 1);
        } else {
            MakeModelMaterialsDoubleSided(user_crush->models[0]);
            PipeSingleDSModel(1, user_crush->models[0]);
            pCar->car_crush_spec->field_0x134 += 1;
            flap_data->field_0x0 = 1;
        }
        pCar->use_shell_model = 0;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0042f3d0
// FUNCTION: CARMA2_SW 0x0042f420
// FUNCTION: CARMA2_CHEAT 0x0042f590
void C2_HOOK_FASTCALL MungeDetachLists(tCar_crush_spec* pCar_crush) {
    int i;
    int new_count;
    tCar_bit_spec* bit;

    new_count = 0;
    for (i = 0; i < pCar_crush->field_0x270; i++) {
        bit = &pCar_crush->field_0x274[i];
        switch (bit->field_0xc[10]) {
        case 1:
            if (new_count != i) {
                pCar_crush->field_0x274[new_count] = *bit;
            }
            new_count++;
            break;
        case 2:
            pCar_crush->field_0x2b4[pCar_crush->field_0x2b0] = *bit;
            pCar_crush->field_0x2b0++;
            break;
        }
    }
    pCar_crush->field_0x270 = new_count;

    new_count = 0;
    for (i = 0; i < pCar_crush->field_0x2b0; i++) {
        switch (pCar_crush->field_0x2b4[i].field_0xc[10]) {
        case 1:
            pCar_crush->field_0x274[pCar_crush->field_0x270] = pCar_crush->field_0x2b4[i];
            pCar_crush->field_0x270++;
            break;
        case 2:
            if (new_count != i) {
                pCar_crush->field_0x2b4[new_count] = pCar_crush->field_0x2b4[i];
            }
            new_count++;
            break;
        }
    }
    pCar_crush->field_0x2b0 = new_count;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0043b250
// FUNCTION: CARMA2_SW 0x0043b2a0
// FUNCTION: CARMA2_CHEAT 0x0043b480
void C2_HOOK_FASTCALL SendReAttachBit(tCar_spec* pCar, tPhysics_object* pObject) {
    tNet_message* message;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_reattach_bit, player, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_reattach_bit, uid, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_reattach_bit, time, 0xc);
    C2_HOOK_BUG_ON(sizeof(tNet_message_chunk_reattach_bit) != 0x10);

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_reattach_bit, 0);
    message->contents.reattach_bit.player = NetPlayerFromCar(pCar)->ID;
    message->contents.reattach_bit.uid = pObject->uid;
    message->contents.reattach_bit.time = gPHIL_last_physics_tick + 120;
    NetGuaranteedSendMessageToEverybody(gCurrent_net_game, message, NULL);
}

// FUNCTION: CARMA2_HW 0x004387d0
// FUNCTION: CARMA2_SW 0x00438800
// FUNCTION: CARMA2_CHEAT 0x004389e0
void C2_HOOK_FASTCALL StopFlapping(br_actor* pActor, tCar_spec* pCar_spec) {
    tUser_crush_data* user_crush;
    tCar_crush_buffer_entry* crush_data;
    tCar_crush_flap_data* flap_data;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_crush_flap_data, field_0x2, 0x2);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_crush_flap_data, field_0x4, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_crush_flap_data, field_0x6, 0x6);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_crush_flap_data, field_0x8, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_crush_flap_data, kev_o_flap, 0x20);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_crush_flap_data, field_0x24, 0x24);

    user_crush = pActor->user;
    if (user_crush != NULL) {
        crush_data = user_crush->crush_data;
        if (crush_data != NULL) {
            flap_data = crush_data->flap_data;
            if (flap_data != NULL) {
                if (flap_data->kev_o_flap) {
                    if (gNet_mode != eNet_mode_none) {
                        if (gNet_mode == eNet_mode_host) {
                            SendReAttachBit(pCar_spec, flap_data->field_0x24);
                        }
                    } else {
                        ReAttachBit(pCar_spec, pCar_spec->car_model_actor, pActor, flap_data->field_0x24);
                        MungeDetachLists(pCar_spec->car_crush_spec);
                    }
                } else {
                    pCar_spec->car_crush_spec->field_0x134--;
                    BrMatrix34Identity(&pActor->t.t.mat);
                    PipeSingleFlap(pActor, -flap_data->field_0x4);
                    flap_data->field_0x4 = 0;
                    flap_data->field_0x2 = 0;
                    flap_data->field_0x6 = BR_ANGLE_DEG(90);
                    flap_data->field_0x8 = BR_ANGLE_DEG(90);
                    flap_data->field_0x0 = 0;
                }
                DRS3StartSound3D(gCar_outlet, eSoundId_DoorSlam,
                    &pCar_spec->car_master_actor->t.t.translate.t, &gZero_v__car,
                    1, 255, IRandomBetween(S3_FIXED_INT(0.875f), S3_FIXED_INT(1.125f)), S3_FIXED_INT(1));
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004381b0
// FUNCTION: CARMA2_SW 0x004381e0
// FUNCTION: CARMA2_CHEAT 0x004383c0
void C2_HOOK_FASTCALL DoFlapping(void) {
    int i;
    tToggled_door* door;
    tUser_crush_data* user_crush;
    tCar_spec* car;
    br_actor* actor;

    for (i = 0; i < gCount_toggled_doors; i++) {
        door = &gToggled_doors[i];
        actor = door->actor;
        if (actor != NULL) {
            user_crush = actor->user;
            if (user_crush != NULL && user_crush->crush_data != NULL && user_crush->crush_data->flap_data != NULL) {
                if (!user_crush->crush_data->flap_data->field_0x0 && (door->field_0x8 & 0x1)) {
                    StartFlapping(actor, door->car, 0, door->field_0xc);
                } else if (user_crush->crush_data->flap_data->field_0x0 && !(door->field_0x8 & 0x1)) {
                    StopFlapping(actor, door->car);
                }
            }
        }
    }
    gCount_toggled_doors = 0;
    for (i = 0; i < gNum_active_cars; i++) {
        car = gActive_car_list[i];
        if (car != NULL && car->driver > eDriver_5) {
            FlapBits(car);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0042ddc0
// FUNCTION: CARMA2_SW 0x0042de30
// FUNCTION: CARMA2_CHEAT 0x0042df60
intptr_t C2_HOOK_CDECL ToggleFlapsCB2(br_actor* pActor, void* pCar) {
    tUser_crush_data* user_crush;
    tCar_crush_buffer_entry* crush_data;
    tCar_crush_flap_data* flap_data;

    user_crush = pActor->user;
    if (user_crush != NULL) {
        crush_data = user_crush->crush_data;
        if (crush_data != NULL) {
            flap_data = crush_data->flap_data;
            if (flap_data != NULL && flap_data->kev_o_flap != 0) {
                if (flap_data->field_0x0 != 0) {
                    SetFlappage(pActor, pCar, 0, 0.f);
                } else {
                    SetFlappage(pActor, pCar, 0x1, 20.f);
                }
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0042ddb0
// FUNCTION: CARMA2_SW 0x0042de20
// FUNCTION: CARMA2_CHEAT 0x0042df50
int C2_HOOK_FASTCALL ToggleFlapsCB(tPhysics_object* pCollision_info, void* pCar) {
    DRActorEnumRecurse(pCollision_info->actor, ToggleFlapsCB2, pCar);
    return 0;
}

void C2_HOOK_FASTCALL SendToggleFlaps(tCar_spec* pCar) {
    tNet_message_chunk* chunk;
    tNet_game_player_info* player;

    chunk = NetGetToHostContents(eNet_message_chunk_type_toggle_doors, 0);
    player = NetPlayerFromCar(pCar);
    if (player != NULL) {
        chunk->toggle_doors.id = player->ID;
    }
}

// FUNCTION: CARMA2_HW 0x0042dd50
// FUNCTION: CARMA2_SW 0x0042ddc0
// FUNCTION: CARMA2_CHEAT 0x0042def0
void C2_HOOK_FASTCALL ToggleFlaps(void) {

    if (gCountdown || gToo_poor_for_recovery_timeout) {
        return;
    }
    if (gNet_mode == eNet_mode_none || gNet_mode == eNet_mode_host) {
        PhysicsObjectRecurse(gProgram_state.current_car.collision_info, ToggleFlapsCB, &gProgram_state.current_car);
    } else {
        SendToggleFlaps(&gProgram_state.current_car);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00434910
// FUNCTION: CARMA2_SW 0x00434940
// FUNCTION: CARMA2_CHEAT 0x00434b00
int C2_HOOK_FASTCALL BitObjectIsSufficientlyOutsideCarObjectToDetach(tPhysics_object* pObject) {
    br_vector3 world_direction;
    int i;
    const br_vector3* limit_direction;
    br_scalar alignment;
    br_vector3 parent_direction;

    for (i = 0; i < pObject->physics_joint1->count_limits; i++) {
        BrMatrix34ApplyV(&world_direction, &pObject->physics_joint1->limits[i].child, &pObject->actor->t.t.mat);
        BrMatrix34TApplyV(&parent_direction, &world_direction, &pObject->parent->actor->t.t.mat);
        limit_direction = &pObject->physics_joint1->limits[i].parent;
        alignment = BrVector3Dot(limit_direction, &parent_direction);
        if (alignment > 0.707107f) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0042f4e0
// FUNCTION: CARMA2_SW 0x0042f530
// FUNCTION: CARMA2_CHEAT 0x0042f6a0
void C2_HOOK_FASTCALL FullyDetachBit(tCar_spec* pCar, tPhysics_object* pObject) {
    br_actor* actor;
    tUser_crush_data* user_crush;
    tCar_crush_detach_data* detach_data;
    tNon_car_spec* non_car;

    actor = pObject->actor;
    if (actor != NULL && (user_crush = actor->user) != NULL && user_crush->crush_data != NULL
            && (detach_data = user_crush->crush_data->detach_data) != NULL && detach_data->field_0x28 == 1) {
        PhysicsRemoveObject(pObject);
        if (pObject->physics_joint1 != NULL) {
            pObject->physics_joint1->type = eJoint_none;
            pObject->physics_joint1 = NULL;
        }
        if (gPHIL_doing_physics) {
            TellPhysicsJointsHaveChanged(pCar->collision_info);
        }
        pObject->flags |= 0x100;
        non_car = actor->type_data;
        AddNonCar(non_car, &gDetached_bit_crush_info_buffer.driver);
        PipeSingleNonCar((tU16)non_car->car_ID, actor);
        actor->identifier[3] = '!';
        detach_data->field_0x28 = 2;
        pCar->use_shell_model = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004314b0
// FUNCTION: CARMA2_SW 0x004314e0
// FUNCTION: CARMA2_CHEAT 0x00431680
void C2_HOOK_FASTCALL SendFullyDetachBit(tCar_spec* pCar, tPhysics_object* pObject) {
    tNet_message* message;
    br_vector3 p1;
    br_vector3 p2;
    br_vector3 p3;
    br_bounds3 bounds;

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_fully_detach_bit, 0);
    message->contents.fully_detach_bit.player = NetPlayerFromCar(pCar)->ID;
    message->contents.fully_detach_bit.id = pObject->uid;
    message->contents.fully_detach_bit.time = gPHIL_last_physics_tick + 120;
    if (GetSDBJointPosAndBounds(&p1, &p2, &p3, &bounds, pObject->actor) == 0) {
        CompressVector3(&message->contents.fully_detach_bit.point_1, &p1, -10.0f, 10.0f);
        CompressVector3(&message->contents.fully_detach_bit.point_2, &p2, -10.0f, 10.0f);
        CompressVector3(&message->contents.fully_detach_bit.point_3, &p3, -10.0f, 10.0f);
        CompressVector3(&message->contents.fully_detach_bit.bounds_min, &bounds.min, -10.0f, 10.0f);
        CompressVector3(&message->contents.fully_detach_bit.bounds_max, &bounds.max, -10.0f, 10.0f);
        NetGuaranteedSendMessageToEverybody(gCurrent_net_game, message, NULL);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00438900
// FUNCTION: CARMA2_SW 0x00438930
// FUNCTION: CARMA2_CHEAT 0x00438b10
void C2_HOOK_FASTCALL DoFullyDetaching(void) {
    int i;
    int j;
    int k;
    int detach;
    int found;
    int elapsed;
    tCar_spec* car;
    tCar_crush_spec* car_crush;
    tCar_bit_spec* bit;

    if (gNet_mode != eNet_mode_none && gNet_mode != eNet_mode_host) {
        return;
    }
    for (i = 0; i < gNum_active_cars; i++) {
        car = gActive_car_list[i];
        if (car == NULL || car->driver <= eDriver_oppo - 1) {
            continue;
        }
        car_crush = car->car_crush_spec;
        if (car_crush == NULL) {
            continue;
        }
        for (j = 0; j < car_crush->field_0x270; j++) {
            bit = &car_crush->field_0x274[j];
            switch (bit->field_0xc[9]) {
            case 2:
            case 4:
                detach = 1;
                break;
            case 0:
            case 1:
                detach = BitObjectIsSufficientlyOutsideCarObjectToDetach(bit->field_0x8);
                elapsed = PDGetTotalTime() - bit->field_0x10;
                if ((float)elapsed < gMax_detach_time_ms) {
                    detach &= PercentageChance((int)((float)(elapsed * 100) / gMax_detach_time_ms));
                }
                break;
            default:
                detach = 0;
                break;
            }
            if (detach) {
                if (gNet_mode != eNet_mode_none) {
                    found = 0;
                    for (k = 0; k < gCount_net_crush_full_detach_bit_list; k++) {
                        if (gNet_crush_full_detach_bit_list[k].object == bit->field_0x8) {
                            found = 1;
                            break;
                        }
                    }
                    if (!found) {
                        SendFullyDetachBit(gActive_car_list[i], bit->field_0x8);
                    }
                } else {
                    FullyDetachBit(gActive_car_list[i], bit->field_0x8);
                }
            }
        }
        MungeDetachLists(car_crush);
    }
}

inline void C2_HOOK_FASTCALL CalculateCollisionObjectStuffForSplitHalves(br_scalar pSplit_pos, const tCar_vital_bits* pVital_bits, tPhysics_object* pObject1, tPhysics_object* pObject2, int pAxis, int pSwap) {
    br_scalar below;
    br_scalar above;
    br_scalar cm_offset;
    br_scalar cm_below;
    br_scalar mass_term;
    br_scalar mass1;
    br_scalar mass2;
    br_scalar pos_below;
    br_scalar pos_above;
    br_scalar d1;
    br_scalar d2;
    br_scalar inertia;
    br_vector3 I;
    br_vector3 tv;
    int axis1;
    int axis2;

    below = pSplit_pos - pVital_bits->bb1.min.v[pAxis];
    above = pVital_bits->bb1.max.v[pAxis] - pSplit_pos;
    cm_offset = pVital_bits->cmpos.v[pAxis] - pVital_bits->bb1.min.v[pAxis];
    BrVector3Copy(&pObject1->cmpos, &pVital_bits->cmpos);
    cm_below = cm_offset * below / (below + above);
    BrVector3Copy(&pObject2->cmpos, &pVital_bits->cmpos);
    mass_term = below * (below - cm_below);
    pos_below = cm_below + pVital_bits->bb1.min.v[pAxis];
    pos_above = below + cm_offset * above / (below + above) + pVital_bits->bb1.min.v[pAxis];
    mass2 = pVital_bits->M * mass_term / (above * cm_below + mass_term);
    mass1 = pVital_bits->M - mass2;
    if (pos_below > pSplit_pos - 0.1f / WORLD_SCALE) {
        pos_below = pSplit_pos - 0.1f / WORLD_SCALE;
    }
    if (pos_above < pSplit_pos + 0.1f / WORLD_SCALE) {
        pos_above = pSplit_pos + 0.1f / WORLD_SCALE;
    }
    if (!pSwap) {
        pObject1->M = mass1;
        pObject2->M = mass2;
        pObject1->cmpos.v[pAxis] = pos_above;
        pObject2->cmpos.v[pAxis] = pos_below;
    } else {
        pObject1->M = mass2;
        pObject2->M = mass1;
        pObject1->cmpos.v[pAxis] = pos_below;
        pObject2->cmpos.v[pAxis] = pos_above;
    }
    BrVector3Copy(&pObject1->omega, &pVital_bits->omega);
    BrVector3Copy(&pObject2->omega, &pVital_bits->omega);

    BrVector3Sub(&tv, &pObject1->cmpos, &pVital_bits->cmpos);
    BrVector3Cross(&pObject1->v, &pVital_bits->omega, &tv);
    BrMatrix34ApplyV(&tv, &pObject1->v, &pVital_bits->actor->t.t.mat);
    BrVector3Add(&pObject1->v, &tv, &pVital_bits->v);
    BrMatrix34TApplyV(&pObject1->velocity_car_space, &pObject1->v, &pObject1->actor->t.t.mat);

    BrVector3Sub(&tv, &pObject2->cmpos, &pVital_bits->cmpos);
    BrVector3Cross(&pObject2->v, &pVital_bits->omega, &tv);
    BrMatrix34ApplyV(&tv, &pObject2->v, &pVital_bits->actor->t.t.mat);
    BrVector3Add(&pObject2->v, &tv, &pVital_bits->v);
    BrMatrix34TApplyV(&pObject2->velocity_car_space, &pObject2->v, &pObject2->actor->t.t.mat);

    pObject1->I.v[pAxis] = pVital_bits->I.v[pAxis] * pObject1->M / pVital_bits->M;
    axis1 = (pAxis + 1) % 3;
    axis2 = (pAxis + 2) % 3;
    pObject2->I.v[pAxis] = pVital_bits->I.v[pAxis] * pObject2->M / pVital_bits->M;
    d2 = pObject2->cmpos.v[pAxis] - pVital_bits->cmpos.v[pAxis];
    d1 = pObject1->cmpos.v[pAxis] - pVital_bits->cmpos.v[pAxis];
    inertia = pObject1->M * d1 * d1 + pObject2->M * d2 * d2;
    I.v[axis1] = pVital_bits->I.v[axis1] - inertia;
    pObject1->I.v[axis1] = pObject1->M * I.v[axis1] / pVital_bits->M;
    pObject2->I.v[axis1] = pObject2->M * I.v[axis1] / pVital_bits->M;
    I.v[axis2] = pVital_bits->I.v[axis2] - inertia;
    pObject1->I.v[axis2] = pObject1->M * I.v[axis2] / pVital_bits->M;
    pObject2->I.v[axis2] = pObject2->M * I.v[axis2] / pVital_bits->M;
    pObject1->field_0xed = 1;
    pObject2->field_0xed = 1;
    pObject1->disable_move_rotate = 0;
    pObject2->disable_move_rotate = 0;
}

inline void C2_HOOK_FASTCALL SetUpCollisionInfoStuffForSplitHalf(tNon_car_spec* pNon_car, const tCar_spec* pCar) {

    BrMatrix34Copy(&pNon_car->collision_info->transform_matrix, &pCar->collision_info->transform_matrix);
    pNon_car->collision_info->last_special_volume = pCar->collision_info->last_special_volume;
    pNon_car->collision_info->auto_special_volume = pCar->collision_info->auto_special_volume;
    BrVector3Copy(&pNon_car->collision_info->water_normal, &pCar->collision_info->water_normal);
    pNon_car->collision_info->water_d = pCar->collision_info->water_d;
    pNon_car->collision_info->water_depth_factor = pCar->collision_info->water_depth_factor;
}

inline void C2_HOOK_FASTCALL SetFace(br_face* pFace, tU16 pVertex1, tU16 pVertex2, tU16 pVertex3) {

    pFace->vertices[0] = pVertex1;
    pFace->vertices[1] = pVertex2;
    pFace->vertices[2] = pVertex3;
    pFace->material = gDAT_0067be70->material;
    pFace->smoothing = gDAT_0067be70->smoothing;
}

inline int C2_HOOK_FASTCALL AddSplitVertexIndex(tU16 pVertex1, tU16 pVertex2, tU16 pSplit_vertex1, tU16 pSplit_vertex2) {
    tSplit_vertex* split;

    for (split = gSplit_vertices_0067a3b0; split->split_vertex1 != 0; split++) {
        if (split->vertex1 == pVertex1 && split->vertex2 == pVertex2) {
            return 0;
        }
    }
    split->vertex1 = pVertex1;
    split->vertex2 = pVertex2;
    split->split_vertex1 = pSplit_vertex1;
    split->split_vertex2 = pSplit_vertex2;
    split->needs_update = 1;
    return 1;
}

// CreateSplitVertex

// FUNCTION: CARMA2_HW 0x00430150
// FUNCTION: CARMA2_SW 0x00430180
// FUNCTION: CARMA2_CHEAT 0x00430320
void C2_HOOK_FASTCALL GetSplitVertex(tU16 pVertex1, tU16 pVertex2, tU16* pSplit_vertex1, tU16* pSplit_vertex2, const float* pDistances) {
    tSplit_vertex* split;
    br_vertex* v;
    float t;
    float s;

    for (split = gSplit_vertices_0067a3b0; split->split_vertex1 != 0; split++) {
        if (split->vertex1 == pVertex1 && split->vertex2 == pVertex2) {
            *pSplit_vertex1 = split->split_vertex1;
            *pSplit_vertex2 = split->split_vertex2;
            if (split->needs_update) {
                v = &gDAT_006796c0[*pSplit_vertex1];
                t = (float)fabs((pDistances[pVertex2] + SRandomBetween(-0.028985508f, 0.028985508f)) / (pDistances[pVertex1] - pDistances[pVertex2]));
                if (t <= 0.0f) {
                    t = 0.0001f;
                } else if (t >= 1.0f) {
                    t = 0.9999f;
                }
                s = 1.0f - t;
                v->p.v[1] = gDAT_00679444[pVertex2].p.v[1] * s + gDAT_00679444[pVertex1].p.v[1] * t;
                v->p.v[2] = s * gDAT_00679444[pVertex2].p.v[2] + t * gDAT_00679444[pVertex1].p.v[2];
                v->p.v[0] = gDAT_00679444[pVertex2].p.v[0] * s + gDAT_00679444[pVertex1].p.v[0] * t;
                v->map.v[1] = gDAT_00679444[pVertex2].map.v[1] * s + gDAT_00679444[pVertex1].map.v[1] * t;
                v->map.v[0] = gDAT_00679444[pVertex2].map.v[0] * s + gDAT_00679444[pVertex1].map.v[0] * t;
                BrVector3Copy(&gDAT_006796c4[*pSplit_vertex2].p, &gDAT_006796c0[*pSplit_vertex1].p);
                gDAT_006796c4[*pSplit_vertex2].map.v[0] = gDAT_006796c0[*pSplit_vertex1].map.v[0];
                gDAT_006796c4[*pSplit_vertex2].map.v[1] = gDAT_006796c0[*pSplit_vertex1].map.v[1];
                split->needs_update = 0;
            }
            return;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0042f5d0
// FUNCTION: CARMA2_SW 0x0042f620
// FUNCTION: CARMA2_CHEAT 0x0042f7a0
void C2_HOOK_FASTCALL SplitModel(br_model* pModel, br_model** pModel_1, br_model** pModel_2, const br_vector4* pPlane, int pFlags) {
    tU16 count_faces_1;
    tU16 nfaces;
    tU16 split_01_0;
    tU16 count_vertices_2;
    tU16 count_vertices_1;
    tU16 split_12_1;
    tU16 count_faces_2;
    br_vertex* vertex_1;
    tU16 split_12_2;
    tU16 split_02_0;
    br_vertex* vertex_2;
    tU16 split_02_2;
    br_face* face_2;
    tU16 n2;
    tU8 sides[1024];
    tU16 i;
    tU16 v0;
    tU16 split_01_1;
    tU16 v2;
    br_vertex* vertex;
    tS8 face_types[1024];
    tU16 v1;
    tU16 vertex_indices[1024];
    br_scalar distances[1024];
    tU16 n1;
    tU16 n0;
    tU16 nvertices;
    br_face* face_1;

    if (pModel->nvertices > 1024) {
        PDFatalError("By the death spanners of Mars, there's a lot of vertices on that model.");
    }
    nvertices = pModel->nvertices;
    nfaces = pModel->nfaces;
    count_vertices_1 = 0;
    count_vertices_2 = 0;
    gDAT_00679444 = pModel->vertices;
    vertex = pModel->vertices;
    for (i = 0; i < nvertices; i++, vertex++) {
        distances[i] = BrVector3Dot(&vertex->p, (const br_vector3*)pPlane) - pPlane->v[3];
        if (distances[i] > 0.0f) {
            sides[i] = 0;
            count_vertices_1++;
        } else {
            sides[i] = 1;
            count_vertices_2++;
        }
    }
    for (i = 0; i < REC2_ASIZE(gSplit_vertices_0067a3b0); i++) {
        gSplit_vertices_0067a3b0[i].split_vertex1 = 0;
    }
    count_faces_1 = 0;
    count_faces_2 = 0;
    gDAT_0067be70 = pModel->faces;
    for (i = 0; i < nfaces; i++) {
        v0 = gDAT_0067be70->vertices[0];
        v2 = gDAT_0067be70->vertices[2];
        v1 = gDAT_0067be70->vertices[1];
        face_types[i] = sides[v0] | (sides[v1] << 1) | (sides[v2] << 2);
        switch (face_types[i]) {
        case 0:
            count_faces_1++;
            break;
        case 1:
            if (AddSplitVertexIndex(v1, v0, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            if (AddSplitVertexIndex(v2, v0, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            count_faces_1 += 2;
            count_faces_2++;
            break;
        case 2:
            if (AddSplitVertexIndex(v0, v1, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            if (AddSplitVertexIndex(v2, v1, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            count_faces_1 += 2;
            count_faces_2++;
            break;
        case 3:
            if (AddSplitVertexIndex(v2, v0, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            if (AddSplitVertexIndex(v2, v1, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            count_faces_1++;
            count_faces_2 += 2;
            break;
        case 4:
            if (AddSplitVertexIndex(v0, v2, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            if (AddSplitVertexIndex(v1, v2, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            count_faces_1 += 2;
            count_faces_2++;
            break;
        case 5:
            if (AddSplitVertexIndex(v1, v0, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            if (AddSplitVertexIndex(v1, v2, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            count_faces_1++;
            count_faces_2 += 2;
            break;
        case 6:
            if (AddSplitVertexIndex(v0, v1, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            if (AddSplitVertexIndex(v0, v2, count_vertices_1, count_vertices_2)) {
                count_vertices_1++;
                count_vertices_2++;
            }
            count_faces_1++;
            count_faces_2 += 2;
            break;
        case 7:
            count_faces_2++;
            break;
        }
        gDAT_0067be70++;
    }
    *pModel_1 = BrModelAllocate(pModel->identifier, count_vertices_1, count_faces_1);
    *pModel_2 = BrModelAllocate(pModel->identifier, count_vertices_2, count_faces_2);
    (*pModel_1)->flags |= BR_MODF_UPDATEABLE | BR_MODF_FACES_ONLY;
    (*pModel_2)->flags |= BR_MODF_UPDATEABLE | BR_MODF_FACES_ONLY;
    gDAT_006796c0 = (*pModel_1)->vertices;
    count_vertices_1 = 0;
    count_vertices_2 = 0;
    vertex_1 = gDAT_006796c0;
    gDAT_006796c4 = (*pModel_2)->vertices;
    vertex_2 = gDAT_006796c4;
    vertex = pModel->vertices;
    for (i = 0; i < nvertices; i++, vertex++) {
        if (sides[i] != 0) {
            BrVector3Copy(&vertex_2->p, &vertex->p);
            BrVector2Copy(&vertex_2->map, &vertex->map);
            vertex_indices[i] = count_vertices_2;
            count_vertices_2++;
            vertex_2++;
        } else {
            BrVector3Copy(&vertex_1->p, &vertex->p);
            BrVector2Copy(&vertex_1->map, &vertex->map);
            vertex_indices[i] = count_vertices_1;
            count_vertices_1++;
            vertex_1++;
        }
    }
    face_2 = (*pModel_2)->faces;
    gDAT_0067be70 = pModel->faces;
    face_1 = (*pModel_1)->faces;
    for (i = 0; i < nfaces; i++) {
        v0 = gDAT_0067be70->vertices[0];
        v1 = gDAT_0067be70->vertices[1];
        v2 = gDAT_0067be70->vertices[2];
        n0 = vertex_indices[v0];
        n1 = vertex_indices[v1];
        n2 = vertex_indices[v2];
        switch (face_types[i]) {
        case 0:
            SetFace(face_1++, n0, n1, n2);
            break;
        case 1:
            GetSplitVertex(v1, v0, &split_01_1, &split_01_0, distances);
            GetSplitVertex(v2, v0, &split_02_2, &split_02_0, distances);
            SetFace(face_2++, n0, split_01_0, split_02_0);
            SetFace(face_1++, n1, n2, split_01_1);
            SetFace(face_1++, n2, split_02_2, split_01_1);
            break;
        case 2:
            GetSplitVertex(v0, v1, &split_01_0, &split_01_1, distances);
            GetSplitVertex(v2, v1, &split_12_2, &split_12_1, distances);
            SetFace(face_1++, n0, split_01_0, split_12_2);
            SetFace(face_2++, n1, split_12_1, split_01_1);
            SetFace(face_1++, n2, n0, split_12_2);
            break;
        case 3:
            GetSplitVertex(v2, v0, &split_02_2, &split_02_0, distances);
            GetSplitVertex(v2, v1, &split_12_2, &split_12_1, distances);
            SetFace(face_2++, n0, split_12_1, split_02_0);
            SetFace(face_2++, n1, split_12_1, n0);
            SetFace(face_1++, n2, split_02_2, split_12_2);
            break;
        case 4:
            GetSplitVertex(v0, v2, &split_02_0, &split_02_2, distances);
            GetSplitVertex(v1, v2, &split_12_1, &split_12_2, distances);
            SetFace(face_1++, n0, split_12_1, split_02_0);
            SetFace(face_1++, n1, split_12_1, n0);
            SetFace(face_2++, n2, split_02_2, split_12_2);
            break;
        case 5:
            GetSplitVertex(v1, v0, &split_01_1, &split_01_0, distances);
            GetSplitVertex(v1, v2, &split_12_1, &split_12_2, distances);
            SetFace(face_2++, n0, split_01_0, split_12_2);
            SetFace(face_1++, n1, split_12_1, split_01_1);
            SetFace(face_2++, n2, n0, split_12_2);
            break;
        case 6:
            GetSplitVertex(v0, v1, &split_01_0, &split_01_1, distances);
            GetSplitVertex(v0, v2, &split_02_0, &split_02_2, distances);
            SetFace(face_1++, n0, split_01_0, split_02_0);
            SetFace(face_2++, n1, n2, split_01_1);
            SetFace(face_2++, n2, split_02_2, split_01_1);
            break;
        case 7:
            SetFace(face_2++, n0, n1, n2);
            break;
        }
        gDAT_0067be70++;
    }
#ifdef REC2_HW
    WhitenVertexRGB(pModel_1, 1);
#endif
    BrModelAdd(*pModel_1);
    if (pFlags != 0) {
        BrModelFree(*pModel_2);
    } else {
#ifdef REC2_HW
        WhitenVertexRGB(pModel_2, 1);
#endif
        BrModelAdd(*pModel_2);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00430600
// FUNCTION: CARMA2_SW 0x00430630
// FUNCTION: CARMA2_CHEAT 0x004307d0
void C2_HOOK_FASTCALL CreateSplitPoints(br_vector3* pDest1, br_vector3* pDest2, const br_vector3* pV1, const br_vector3* pV2, float pMin, float pMax) {
    float t;
    br_vector3 a;
    br_vector3 b;

    t = -((pMin - 0.007246377f) / (pMax - pMin));
    BrVector3Scale(&a, pV1, 1.0f - t);
    BrVector3Scale(&b, pV2, t);
    BrVector3Add(pDest1, &a, &b);
    t = -((pMin + 0.007246377f) / (pMax - pMin));
    BrVector3Scale(&a, pV1, 1.0f - t);
    BrVector3Scale(&b, pV2, t);
    BrVector3Add(pDest2, &a, &b);

}

// FUNCTION: CARMA2_HW 0x004303c0
// FUNCTION: CARMA2_SW 0x004303f0
// FUNCTION: CARMA2_CHEAT 0x00430590
void C2_HOOK_FASTCALL SplitCollisionShape(tPhysics_shape* pShape, tCollision_shape_polyhedron* pPositive, tCollision_shape_polyhedron* pNegative, const br_vector4* pPlane) {
    br_vector3* positive;
    br_vector3* negative;
    int count_positive;
    int count_negative;
    int i;
    int a;
    int b;
    float distances[16];
    int sides[16];

    if (pShape->common.type != kCollisionShapeType_Polyhedron) {
        PDFatalError("Oooh no. I can't split that sort of shape, Mrs Jabberwok.");
    }
    positive = pPositive->polyhedron.points;
    negative = pNegative->polyhedron.points;
    count_positive = 0;
    count_negative = 0;
    for (i = 0; i < pShape->polyhedron.polyhedron.count_points && i < (int)REC2_ASIZE(distances); i++) {
        distances[i] = BrVector3Dot(&pShape->polyhedron.polyhedron.points[i], pPlane) - pPlane->v[3];
        if (distances[i] > 0.0f) {
            BrVector3Copy(positive, &pShape->polyhedron.polyhedron.points[i]);
            positive++;
            count_positive++;
            sides[i] = 1;
        } else {
            BrVector3Copy(negative, &pShape->polyhedron.polyhedron.points[i]);
            negative++;
            count_negative++;
            sides[i] = 2;
        }
    }
    for (i = 0; i < pShape->polyhedron.polyhedron.count_edges; i++) {
        if (count_positive >= 16 || count_negative >= 16) {
            break;
        }
        a = pShape->polyhedron.polyhedron.edges[i].index1;
        b = pShape->polyhedron.polyhedron.edges[i].index2;
        if (sides[a] != sides[b]) {
            if (sides[a] == 1) {
                CreateSplitPoints(positive, negative, &pShape->polyhedron.polyhedron.points[a], &pShape->polyhedron.polyhedron.points[b], distances[a], distances[b]);
            } else {
                CreateSplitPoints(positive, negative, &pShape->polyhedron.polyhedron.points[b], &pShape->polyhedron.polyhedron.points[a], distances[b], distances[a]);
            }
            positive++;
            negative++;
            count_positive++;
            count_negative++;
        }
    }
    pPositive->polyhedron.count_points = count_positive;
    pNegative->polyhedron.count_points = count_negative;
    if (count_positive >= 4) {
        FillInShape((tPhysics_shape*)pPositive);
    } else {
        pPositive->polyhedron.count_points = 0;
        pPositive->polyhedron.count_edges = 0;
        pPositive->polyhedron.count_planes = 0;
    }
    if (count_negative >= 4) {
        FillInShape((tPhysics_shape*)pNegative);
    } else {
        pNegative->polyhedron.count_points = 0;
        pNegative->polyhedron.count_edges = 0;
        pNegative->polyhedron.count_planes = 0;
    }
}

inline void C2_HOOK_FASTCALL SplitCarCollisionShapes(tCar_spec* pCar, tPhysics_object* pNon_car_object, const tSplit_info* pSplit_info) {
    tCar_crush_spec* crush_spec;
    tPhysics_shape* shape;
    tPhysics_shape* last_shape;
    tPhysics_shape* next;
    int i;

    last_shape = NULL;
    crush_spec = pCar->car_crush_spec;
    shape = pNon_car_object->shape;
    for (i = 0; i < crush_spec->count_shapes; i++) {
        if (!crush_spec->field_0x4[i].field_0x8) {
            /* FIXME: SplitCollisionShape takes the plane as a br_vector4 */
            SplitCollisionShape((tPhysics_shape*)crush_spec->field_0x4[i].field_0x0, crush_spec->field_0x4[i].field_0x4, &shape->polyhedron, (const br_vector4*)pSplit_info);
            shape = shape->common.next;
            if (last_shape != NULL) {
                last_shape->common.next = (tPhysics_shape*)crush_spec->field_0x4[i].field_0x4;
            } else {
                pCar->collision_info->shape = (tPhysics_shape*)crush_spec->field_0x4[i].field_0x4;
            }
            last_shape = (tPhysics_shape*)crush_spec->field_0x4[i].field_0x4;
        }
    }
    if (last_shape != NULL) {
        last_shape->common.next = NULL;
    }
    for (; i < 4; i++) {
        shape->polyhedron.polyhedron.count_points = 0;
        shape->polyhedron.polyhedron.count_edges = 0;
        shape->polyhedron.polyhedron.count_planes = 0;
        shape = shape->common.next;
    }
    for (i = 0; i < (int)REC2_ASIZE(crush_spec->field_0x564); i++) {
        if (BrVector3Dot(&crush_spec->field_0x564[i]->wireframe.points[0], &pSplit_info->normal) - pSplit_info->d <= 0.0f) {
            next = pNon_car_object->shape;
            pNon_car_object->shape = (tPhysics_shape*)crush_spec->field_0x564[i];
            crush_spec->field_0x564[i]->common.next = next;
        } else {
            next = pCar->collision_info->shape;
            pCar->collision_info->shape = (tPhysics_shape*)crush_spec->field_0x564[i];
            crush_spec->field_0x564[i]->common.next = next;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00430d80
// FUNCTION: CARMA2_SW 0x00430db0
// FUNCTION: CARMA2_CHEAT 0x00430f50
int C2_HOOK_FASTCALL QuantizeWithinBounds(br_scalar pQuant, br_scalar pMin, br_scalar pMax, br_scalar* pValue) {
    br_scalar range;
    br_scalar rounded;
    tS32 count;
    tS32 index;

    range = pMax - pMin;
    rounded = range / pQuant;
    if (rounded > 0.0f) {
        rounded += 0.5f;
    } else {
        rounded -= 0.5f;
    }
    count = (tS32)rounded;
    if (count == 0) {
        count = 1;
    }
    pQuant = range / (br_scalar)count;
    rounded = (*pValue - pMin) / pQuant;
    if (rounded > 0.0f) {
        rounded += 0.5f;
    } else {
        rounded -= 0.5f;
    }
    index = (tS32)rounded;
    if (index < 0 || index > count) {
        return 0;
    }
    *pValue = (br_scalar)index * pQuant + pMin;
    return 1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL SaveVitalBitsOfObject(tCar_vital_bits* pVital_bits, const tPhysics_object* pObject, const tCar_spec* pCar) {

    pVital_bits->actor = pObject->actor;
    pVital_bits->M = pObject->M / pCar->field_0x4c8;
    pVital_bits->I.v[0] = pObject->I.v[0] / pCar->field_0x4c8;
    pVital_bits->I.v[1] = pObject->I.v[1] / pCar->field_0x4c8;
    pVital_bits->I.v[2] = pObject->I.v[2] / pCar->field_0x4c8;
    BrVector3Copy(&pVital_bits->cmpos, &pObject->cmpos);
    DRBoundsCopy(&pVital_bits->bb1, &pObject->bb1);
    DRBoundsCopy(&pVital_bits->bb2, &pObject->bb2);
    BrVector3Copy(&pVital_bits->field_0x50, &pObject->field_0x54);
    BrVector3Copy(&pVital_bits->v, &pObject->v);
    BrVector3Copy(&pVital_bits->omega, &pObject->omega);
}

// FUNCTION: CARMA2_HW 0x00430730
// FUNCTION: CARMA2_SW 0x00430760
// FUNCTION: CARMA2_CHEAT 0x00430900
intptr_t C2_HOOK_CDECL MakeCarModelsMaterialsDoubleSided(br_actor* pActor, void* pArg) {
    tUser_crush_data* user_crush = pActor->user;
    tCar_spec* car_spec = pArg;
    int i;

    if (user_crush != NULL) {
        for (i = 0; i < car_spec->count_detail_levels; i++) {
            if (user_crush->models[i] != NULL) {
                MakeModelMaterialsDoubleSided(user_crush->models[i]);
            }
        }
    }
    return 0;
}

inline void C2_HOOK_FASTCALL SwapCarShapes(tCar_spec* pCar, tPhysics_shape* pShape) {

    pCar->collision_info->shape = pShape;
    UpdateCollisionObject(pCar->collision_info);
    pCar->collision_info->bb2.min.v[1] = GetCarOverallBoundsMinY(pCar);
}

inline int C2_HOOK_FASTCALL IsAWheelOrPivotActor(br_actor* pActor, tCar_spec* pCar) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(pCar->wheel_actors); i++) {
        if (pActor == pCar->pivot_actors[i] || pActor == pCar->wheel_actors[i]) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0042deb0
// FUNCTION: CARMA2_SW 0x0042df20
// FUNCTION: CARMA2_CHEAT 0x0042e050
intptr_t C2_HOOK_CDECL MakeCarModelsMaterialsSingleSided(br_actor* pActor, void* pArg) {
    tUser_crush_data* user_crush = pActor->user;
    tCar_spec* car_spec = pArg;
    int i;

    if (user_crush != NULL) {
        for (i = 0; i < car_spec->count_detail_levels; i++) {
            if (user_crush->models[i] != NULL) {
                MakeModelMaterialsSingleSided(user_crush->models[i]);
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0042df70
// FUNCTION: CARMA2_SW 0x0042dfe0
// FUNCTION: CARMA2_CHEAT 0x0042e110
int C2_HOOK_FASTCALL IsOnNonCarHalf(tCar_spec* pCar, const br_vector3* pPos) {
    tCar_crush_spec* crush;

    crush = pCar->car_crush_spec;
    if (crush != NULL && crush->field_0x4b8 != 0 && BrVector3Dot(&crush->field_0x548, pPos) - crush->field_0x548.v[3] < 0.0f) {
        return 1;
    } else {
        return 0;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0042e2e0
// FUNCTION: CARMA2_SW 0x0042e350
// FUNCTION: CARMA2_CHEAT 0x0042e480
void C2_HOOK_FASTCALL SplitCar(tCar_spec* pCar, const tSplit_info* pSplit_info, int pArg3) {
    tCar_crush_spec* crush_spec;
    br_bounds3* bounds;
    tUser_crush_data* user_crush;
    tUser_crush_data* child_user;
    tNon_car_spec* non_car;
    br_model* model;
    tPhysics_object* next_object;
    br_actor* non_car_actor;
    br_actor* model_actor;
    br_actor* child;
    br_actor* next_child;
    br_model** split_models;
    br_model* dummy;
    br_model* temp;
    tPhysics_object* object;
    br_vector3 point;
    br_vector4 plane;
    br_scalar split_pos;
    int axis;
    int swap;
    int min_positive;
    int max_positive;
    int i;

    if (pCar->invulnerable_no_crushage && !pCar->knackered) {
        return;
    }
    if (pCar->field_0x4c8 != 1.0) {
        return;
    }
    bounds = &pCar->collision_info->bb1;
    crush_spec = pCar->car_crush_spec;
    point.v[0] = 0.25f * (bounds->max.v[0] - bounds->min.v[0]);
    point.v[1] = 0.25f * (bounds->max.v[1] - bounds->min.v[1]);
    point.v[2] = 0.25f * (bounds->max.v[2] - bounds->min.v[2]);
    axis = NearestAxis(&pSplit_info->normal);
    point.v[axis] = 0.0f;
    point.v[(axis + 1) % 3] = 0.5f * (bounds->max.v[(axis + 1) % 3] + bounds->min.v[(axis + 1) % 3]);
    point.v[(axis + 2) % 3] = 0.5f * (bounds->max.v[(axis + 2) % 3] + bounds->min.v[(axis + 2) % 3]);
    split_pos = -((BrVector3Dot(&point, &pSplit_info->normal) - pSplit_info->d) / pSplit_info->normal.v[axis]);
    if (pSplit_info->normal.v[axis] < 0.0f) {
        swap = 1;
    } else {
        swap = 0;
    }
    DRActorEnumRecurse(pCar->car_model_actor, MakeCarModelsMaterialsDoubleSided, pCar);
    split_models = crush_spec->field_0x4c4;
    model_actor = crush_spec->model_actor;
    user_crush = pCar->car_model_actor->user;
    non_car_actor = crush_spec->actor;
    plane.v[0] = pSplit_info->normal.v[0];
    plane.v[1] = pSplit_info->normal.v[1];
    plane.v[2] = pSplit_info->normal.v[2];
    plane.v[3] = pSplit_info->d - (plane.v[0] * pCar->car_model_actor->t.t.mat.m[3][0] + plane.v[1] * pCar->car_model_actor->t.t.mat.m[3][1] + plane.v[2] * pCar->car_model_actor->t.t.mat.m[3][2]);
    SplitModel(user_crush->models[0], &split_models[0], &model_actor->model, &plane, 0);
    for (i = 1; i < pCar->count_detail_levels; i++) {
        if (user_crush->models[i] != NULL) {
            SplitModel(user_crush->models[i], &split_models[i], &dummy, &plane, 1);
        }
    }
    non_car = GetNonCar(&gSplit_car_crush_info_buffer, non_car_actor, pCar);
    if (non_car == NULL) {
        for (i = 0; i < pCar->count_detail_levels; i++) {
            BrModelFree(BrModelRemove(split_models[i]));
        }
        BrModelFree(model_actor->model);
        DRActorEnumRecurse(pCar->car_model_actor, MakeCarModelsMaterialsSingleSided, pCar);
        return;
    }
    LoseAllLocalPowerups(pCar);
    while (non_car->collision_info->shape->common.type == kCollisionShapeType_Wireframe) {
        non_car->collision_info->shape = non_car->collision_info->shape->common.next;
    }
    for (i = 0; i < pCar->count_detail_levels; i++) {
        temp = user_crush->models[i];
        user_crush->models[i] = split_models[i];
        split_models[i] = temp;
    }
    pCar->car_model_actor->model = user_crush->models[0];
    SmashEverything(pCar);
    if (eNet_mode_none != gNet_mode) {
        for (i = 0; i < crush_spec->field_0x270; i++) {
            FullyDetachBit(pCar, crush_spec->field_0x274[i].field_0x8);
        }
        MungeDetachLists(crush_spec);
    }
    PipeSingleRelink(gNon_track_actor, non_car_actor);
    BrActorAdd(gNon_track_actor, non_car_actor);
    BrMatrix34Copy(&non_car_actor->t.t.mat, &pCar->car_master_actor->t.t.mat);
    PipeSingleNonCar((tU16)non_car->car_ID, non_car_actor);
    for (child = pCar->car_model_actor->children; child != NULL; child = next_child) {
        next_child = child->next;
        child_user = child->user;
        if ((child_user != NULL && child_user->groove != NULL) || IsAWheelOrPivotActor(child, pCar)) {
            if (BrVector3Dot(&child->t.t.translate.t, &pSplit_info->normal) - pSplit_info->d < 0.0f) {
                PipeSingleRelink(NULL, child);
                BrActorRemove(child);
                PipeSingleRelink(model_actor, child);
                BrActorAdd(model_actor, child);
            }
        } else {
            if (child_user != NULL && child_user->models[0] != NULL) {
                model = child_user->models[0];
                if (model->bounds.min.v[0] * plane.v[0] + model->bounds.min.v[1] * plane.v[1] + model->bounds.min.v[2] * plane.v[2] - plane.v[3] > 0.0f) {
                    min_positive = 1;
                } else {
                    min_positive = 0;
                }
                if (model->bounds.max.v[0] * plane.v[0] + model->bounds.max.v[1] * plane.v[1] + model->bounds.max.v[2] * plane.v[2] - plane.v[3] > 0.0f) {
                    max_positive = 1;
                } else {
                    max_positive = 0;
                }
                if (min_positive == max_positive) {
                    if (!min_positive) {
                        PipeSingleRelink(NULL, child);
                        BrActorRemove(child);
                        PipeSingleRelink(model_actor, child);
                        BrActorAdd(model_actor, child);
                        child->model = model;
                    }
                } else {
                    RemoveBit(child, pCar);
                }
            }
        }
    }
    gCount_crush_detach_list = 0;
    SaveVitalBitsOfObject(&crush_spec->field_0x4d4, pCar->collision_info, pCar);
    SetUpCollisionInfoStuffForSplitHalf(non_car, pCar);
    CalculateCollisionObjectStuffForSplitHalves(split_pos, &crush_spec->field_0x4d4, pCar->collision_info, non_car->collision_info, axis, swap);
    SplitCarCollisionShapes(pCar, non_car->collision_info, pSplit_info);
    crush_spec->field_0x28 = 1;
    for (i = 0; i < (int)REC2_ASIZE(pCar->oldd); i++) {
        pCar->oldd[i] = pCar->ride_height;
    }
    UpdateCollisionObject(non_car->collision_info);
    UpdateCollisionObject(pCar->collision_info);
    pCar->collision_info->bb2.min.v[1] = GetCarOverallBoundsMinY(pCar);
    pCar->number_of_wheels_on_ground = 0;
    for (object = pCar->collision_info->child; object != NULL; object = next_object) {
        if (BrVector3Dot(&object->physics_joint1->field_0x14, &pSplit_info->normal) - pSplit_info->d < 0.0f) {
            PipeSingleNonCar((tU16)((tNon_car_spec*)object->actor->type_data)->car_ID, object->actor);
            next_object = object->next;
            PhysicsRemoveObject(object);
            TellPhysicsJointsHaveChanged(pCar->collision_info);
            PhysicsAddObject(non_car->collision_info, object);
            TellPhysicsJointsHaveChanged(non_car->collision_info);
        } else {
            next_object = object->next;
        }
    }
    AddNonCar(non_car, &gSplit_car_crush_info_buffer.driver);
    crush_spec->field_0x4b8 = 1;
    pCar->use_shell_model = 0;
    crush_spec->field_0x548.v[0] = pSplit_info->normal.v[0];
    crush_spec->field_0x548.v[1] = pSplit_info->normal.v[1];
    crush_spec->field_0x548.v[2] = pSplit_info->normal.v[2];
    crush_spec->field_0x548.v[3] = pSplit_info->d;
    if (axis != 1) {
        pCar->field_0x18c8 = 1;
        pCar->revs = 0.0f;
        if ((pCar != NULL && pCar->driver == eDriver_oppo) || gNet_mode == eNet_mode_host) {
            KnackerThisCar(pCar);
        }
    }
    if (pArg3) {
        ChristmasLights(pCar, gMin_split_damage, gMax_split_damage);
    }
    /* FIXME: PipeSingleSplitWeld takes the plane as a br_vector4 */
    PipeSingleSplitWeld((tU16)pCar->car_ID, (const br_vector4*)pSplit_info, 1);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL QuantizePlane(tSplit_info* pPlane) {
    tCompressed_vector4 compressed;

    CompressVector3((tCompressed_vector3*)&compressed, &pPlane->normal, -1.0f, 1.0f);
    compressed.v[3] = DRScalarToU16(pPlane->d, -2.5f, 2.5f);
    ExpandVector3(&pPlane->normal, (tCompressed_vector3*)&compressed, -1.0f, 1.0f);
    pPlane->d = DRU16ToScalar(compressed.v[3], -2.5f, 2.5f);
}

inline int C2_HOOK_FASTCALL WithinBounds(br_scalar pValue, br_scalar pMin, br_scalar pMax) {

    if (pValue < pMin || pValue > pMax) {
        return 0;
    } else {
        return 1;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004307e0
// FUNCTION: CARMA2_SW 0x00430810
// FUNCTION: CARMA2_CHEAT 0x004309b0
int C2_HOOK_FASTCALL SplitCheck(tCar_spec* pCar, int pArg2, const br_vector3* pPlane, float pArg4, tSplit_info* pSplit_info) {
    tCar_crush_spec* crush_spec;
    br_bounds3* bounds;
    br_bounds3* model_bounds;
    br_vector3 size;
    br_vector3 margin;
    int axis1;
    br_scalar min_x;
    br_scalar max_x;
    br_scalar min_z;
    br_scalar max_z;
    br_scalar a;
    br_scalar b;
    br_scalar t;
    int axis;
    br_vector3 p;
    int axis2;
    int found;

    if (pCar->invulnerable_no_crushage && !pCar->knackered) {
        return 0;
    }
    if (pCar->field_0x4c8 != 1.0) {
        return 0;
    }
    crush_spec = pCar->car_crush_spec;
    if (crush_spec == NULL || crush_spec->field_0x144 || crush_spec->field_0x4b8) {
        return 0;
    }
    bounds = &pCar->collision_info->bb1;
    BrVector3Sub(&size, &bounds->max, &bounds->min);
    BrVector3Scale(&margin, &size, 0.25f);
    min_x = bounds->min.v[0] + margin.v[0];
    min_z = bounds->min.v[2] + margin.v[2];
    max_x = bounds->max.v[0] - margin.v[0];
    max_z = bounds->max.v[2] - margin.v[2];
    switch (pArg2) {
    case 0:
            found = 0;
            if ((br_scalar)fabs(pPlane->v[0]) > 0.001f) {
                a = (pPlane->v[2] - bounds->min.v[1] * pPlane->v[1]) / pPlane->v[0];
                b = (pPlane->v[2] - bounds->max.v[1] * pPlane->v[1]) / pPlane->v[0];
                if (QuantizeWithinBounds(0.02f, bounds->min.v[0], bounds->max.v[0], &a)
                    && QuantizeWithinBounds(0.02f, bounds->min.v[0], bounds->max.v[0], &b)
                    && WithinBounds((a + b) * 0.5f, min_x, max_x)) {
                    BrVector3Set(&pSplit_info->normal, -size.v[1], 0.0f, b - a);
                    BrVector3Normalise(&pSplit_info->normal, &pSplit_info->normal);
                    BrVector3Set(&p, a, 0.0f, bounds->min.v[1]);
                    pSplit_info->d = BrVector3Dot(&pSplit_info->normal, &p);
                    found = 1;
                }
            }
            if (!found) {
                if ((br_scalar)fabs(pPlane->v[1]) <= 0.001f) {
                    return 0;
                }
                a = (pPlane->v[2] - bounds->min.v[0] * pPlane->v[0]) / pPlane->v[1];
                b = (pPlane->v[2] - bounds->max.v[0] * pPlane->v[0]) / pPlane->v[1];
                if (!QuantizeWithinBounds(0.02f, bounds->min.v[2], bounds->max.v[2], &a)
                    || !QuantizeWithinBounds(0.02f, bounds->min.v[2], bounds->max.v[2], &b)
                    || !WithinBounds((a + b) * 0.5f, min_z, max_z)) {
                    return 0;
                }
                BrVector3Set(&pSplit_info->normal, b - a, 0.0f, -size.v[0]);
                BrVector3Normalise(&pSplit_info->normal, &pSplit_info->normal);
                BrVector3Set(&p, bounds->min.v[0], 0.0f, a);
                pSplit_info->d = BrVector3Dot(&pSplit_info->normal, &p);
            }
        break;
    case 1:
            BrVector3Set(&pSplit_info->normal, 0.0f, 1.0f, 0.0f);
            pSplit_info->d = pArg4;
            if (!QuantizeWithinBounds(0.02f, bounds->min.v[1], bounds->max.v[1], &pSplit_info->d)) {
                return 0;
            }
        break;
    default:
        return 0;
    }
    model_bounds = &pCar->car_actor->model->bounds;
    axis = NearestAxis(&pSplit_info->normal);
    p.v[axis] = 0.0f;
    axis2 = (axis + 2) % 3;
    axis1 = (axis + 1) % 3;
    p.v[axis1] = (model_bounds->min.v[axis1] + model_bounds->max.v[axis1]) * 0.5f;
    p.v[axis2] = (model_bounds->min.v[axis2] + model_bounds->max.v[axis2]) * 0.5f;
    t = -((BrVector3Dot(&pSplit_info->normal, &p) - pSplit_info->d) / pSplit_info->normal.v[axis]);
    if (t < model_bounds->min.v[axis] + 0.4f / WORLD_SCALE || t > model_bounds->max.v[axis] - 0.4f / WORLD_SCALE) {
        return 0;
    }
    if (BrVector3Dot(&crush_spec->driver_position, &pSplit_info->normal) - pSplit_info->d < 0.0f) {
        BrVector3Negate(&pSplit_info->normal, &pSplit_info->normal);
        pSplit_info->d = -pSplit_info->d;
    }
    QuantizePlane(pSplit_info);
    return 1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline int C2_HOOK_FASTCALL FindForceEdge(const br_vector3* pPoint, const tPhysics_object* pObject, br_vector3* pEdge, br_scalar* pDot) {
    int i;
    int j;
    int count;
    int faces[2];
    tFace_ref* face;

    count = 0;
    for (i = pObject->box_face_start; i < pObject->box_face_end && count < 2; i++) {
        face = &gFace_list__car[i];
        for (j = 0; j < 3; j++) {
            if (PointEdgeDistSq(pPoint, &face->v[j], &face->v[(j + 1) % 3]) < 1.1920929e-7f) {
                faces[count] = i;
                count++;
                BrVector3Sub(pEdge, &face->v[j], &face->v[(j + 1) % 3]);
                break;
            }
        }
    }
    if (count < 2) {
        return 0;
    }
    *pDot = BrVector3Dot(&gFace_list__car[faces[0]].normal, &gFace_list__car[faces[1]].normal);
    return 1;
}


#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00430e30
// FUNCTION: CARMA2_SW 0x00430e60
// FUNCTION: CARMA2_CHEAT 0x00431000
int C2_HOOK_FASTCALL DoXZSplitting(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount) {
    tSplit_info split_info;
    tCar_spec* car;
    br_scalar threshold;
    br_scalar dot;
    br_scalar length;
    br_vector3 edge;
    br_vector3 edge_car;
    br_vector3 point;
    br_vector3 line;
    int i;
    int index;

    if (pCount > 40) {
        pCount = 40;
    }
    for (i = 0; i < pCount; i++) {
        if (pImpulses[i] < 0.01f || pForces[i].object_b != NULL || pForces[i].type != 0 || pForces[i].object_a == NULL) {
            continue;
        }
        car = pForces[i].object_a->owner;
        if (car == NULL || pForces[i].object_a->flags_0x238 != 1 || car == NULL || car->driver <= eDriver_5
                || car->car_crush_spec == NULL || car->car_crush_spec->field_0x4b8 || car->invulnerable_no_crushage) {
            continue;
        }
        threshold = car->collision_info->M * gMin_force_to_split_XZ_per_tonne / (car->softness_factor * car->car_crush_spec->snappability_factor);
        if (pImpulses[i] < threshold) {
            continue;
        }
        if (!FindForceEdge(&pForces[i].point_b, car->collision_info, &edge, &dot)) {
            continue;
        }
        if (!(dot <= (br_scalar)cos(0.1744903177022934))) {
            continue;
        }
        BrMatrix34TApplyV(&edge_car, &edge, &car->collision_info->actor->t.t.mat);
        BrVector3Cross(&split_info.normal, &edge_car, &pForces[i].direction_a);
        BrVector3Normalise(&split_info.normal, &split_info.normal);
        if (fabs(split_info.normal.v[0]) <= 0.707107f && fabs(split_info.normal.v[2]) <= 0.707107f) {
            continue;
        }
        BrVector3Add(&point, &pForces[i].point_a, &car->collision_info->cmpos);
        split_info.d = BrVector3Dot(&split_info.normal, &point);
        line.v[0] = split_info.normal.v[0];
        line.v[1] = split_info.normal.v[2];
        length = BR_LENGTH2(line.v[0], line.v[1]);
        if (length > BR_SCALAR_EPSILON * 2) {
            length = (br_scalar)(1.0 / length);
            line.v[0] *= length;
            line.v[1] *= length;
        } else {
            line.v[0] = 1.0f;
            line.v[1] = 0.0f;
        }
        line.v[2] = line.v[0] * point.v[0] + line.v[1] * point.v[2];
        if (SplitCheck(car, 0, &line, 0.0f, &split_info)) {
            index = i;
            ReduceEffectOfForces(pForces, pImpulses, pCount, &index, 1, threshold);
            SplitCar(car, &split_info, 1);
            return 1;
        }
    }
    return 0;
}


#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline int C2_HOOK_FASTCALL DoYSplitting(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount) {
    int i;
    int j;
    int split_ok;
    int count_indices;
    tCar_spec* car;
    br_scalar split_y;
    br_scalar total;
    br_scalar threshold;
    int used[40];
    int indices[40];
    tSplit_info split_info;

    if (pCount > 40) {
        pCount = 40;
    }
    for (i = 0; i < pCount; i++) {
        used[i] = 0;
    }
    for (i = 0; i < pCount; i++) {
        if (pImpulses[i] < 0.01f || used[i] || pForces[i].object_b != NULL || pForces[i].object_a == NULL) {
            continue;
        }
        car = pForces[i].object_a->owner;
        if (car == NULL || pForces[i].object_a->flags_0x238 != 1 || car == NULL || car->driver <= eDriver_5
                || car->car_crush_spec == NULL || car->car_crush_spec->field_0x4b8 || car->invulnerable_no_crushage) {
            continue;
        }
        split_ok = 1;
        split_y = car->car_crush_spec->split_y_pos - car->collision_info->cmpos.v[1];
        if (pForces[i].point_a.v[1] < split_y) {
            split_ok = 0;
        } else {
            indices[0] = i;
            count_indices = 1;
            total = pImpulses[i];
        }
        used[i] = 1;
        for (j = i + 1; j < pCount; j++) {
            if (pImpulses[j] < 0.01f || used[j] || pForces[j].object_b != NULL || pForces[j].object_a->owner != car) {
                continue;
            }
            if (split_ok) {
                if (pForces[j].point_a.v[1] < split_y) {
                    split_ok = 0;
                } else {
                    indices[count_indices] = j;
                    total += pImpulses[j];
                    count_indices++;
                }
            }
            used[j] = 1;
        }
        if (split_ok) {
            threshold = car->collision_info->M * gMin_force_to_split_Y_per_tonne / (car->softness_factor * car->car_crush_spec->snappability_factor);
            if (total > threshold && SplitCheck(car, 1, NULL, car->car_crush_spec->split_y_pos, &split_info)) {
                ReduceEffectOfForces(pForces, pImpulses, pCount, indices, count_indices, threshold);
                SplitCar(car, &split_info, 1);
                return 1;
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0042dfd0
// FUNCTION: CARMA2_SW 0x0042e040
// FUNCTION: CARMA2_CHEAT 0x0042e170
int C2_HOOK_FASTCALL DoSplitting(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount) {

    if (DoXZSplitting(pForces, pImpulses, pCount)) {
        return 1;
    }
    if (DoYSplitting(pForces, pImpulses, pCount)) {
        return 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00431310
// FUNCTION: CARMA2_SW 0x00431340
// FUNCTION: CARMA2_CHEAT 0x004314e0
int C2_HOOK_FASTCALL DoJointSnapping(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount) {
    int i;
    tPhysics_joint_force* force;
    br_scalar* impulse;
    tPhysics_object* object;
    tPhysics_object* parent;
    tCar_spec* car;
    tUser_crush_data* user_crush;
    br_scalar threshold;
    int index;

    force = pForces;
    impulse = pImpulses;
    for (i = 0; i < pCount; i++, force++, impulse++) {
        if (force->type != 11) {
            continue;
        }
        object = force->object_a;
        if (object == NULL || object->owner == NULL || object->flags_0x238 != 1) {
            continue;
        }
        parent = object->parent;
        if (parent == NULL) {
            continue;
        }
        car = parent->owner;
        if (car == NULL || parent->flags_0x238 != 1 || car == NULL || car->driver <= eDriver_oppo - 1 || car->invulnerable_no_crushage) {
            continue;
        }
        user_crush = object->actor->user;
        if (user_crush == NULL || user_crush->crush_data == NULL || user_crush->crush_data->flap_data == NULL || !user_crush->crush_data->flap_data->kev_o_flap) {
            continue;
        }
        threshold = object->M * gTorque_to_snap_per_tonne;
        if (*impulse > threshold && BrVector3Dot(&force->direction_a, &object->physics_joint1->hinge_axis) < 0.0f) {
            if (gNet_mode == eNet_mode_none) {
                index = i;
                ReduceEffectOfForces(pForces, pImpulses, pCount, &index, 1, threshold);
                FullyDetachBit(car, object);
                MungeDetachLists(car->car_crush_spec);
                return 1;
            }
            if (gNet_mode == eNet_mode_host) {
                SendFullyDetachBit(car, object);
            }
        }
    }
    return 0;
}

inline int C2_HOOK_FASTCALL PointIsOutsideShape(const br_vector3* pPoint, const tCollision_shape_polyhedron_data* pPolyhedron) {
    int i;

    for (i = 0; i < pPolyhedron->count_planes; i++) {
        if (BrVector3Dot(&pPolyhedron->planes[i], pPoint) + pPolyhedron->planes[i].v[3] < -1e-5) {
            return 1;
        }
    }
    return 0;
}

inline int C2_HOOK_FASTCALL PointIsOutsideLimits(const tCar_crush_shape_info* pShape, int pPoint_index, const tCar_crush_limits* pLimits) {
    int i;
    int bits;

    bits = pShape->field_0x18[pPoint_index].field_0x28;
    for (i = 0; i < 3; i++) {
        if (pShape->field_0x18[pPoint_index].field_0x18.v[i] < pLimits->limits[i][0].values[bits & 0x3]) {
            return 1;
        }
        bits >>= 2;
        if (pShape->field_0x18[pPoint_index].field_0x18.v[i] > pLimits->limits[i][1].values[bits & 0x3]) {
            return 1;
        }
        bits >>= 2;
    }
    return 0;
}

inline void C2_HOOK_FASTCALL ClipPointToPolyhedron(br_vector3* pPoint, const tCollision_shape_polyhedron_data* pPolyhedron) {
    int i;
    br_scalar distance;
    br_vector3 offset;

    for (i = 0; i < pPolyhedron->count_planes; i++) {
        distance = BrVector3Dot(&pPolyhedron->planes[i], pPoint) + pPolyhedron->planes[i].v[3];
        if (distance < 0.0f) {
            BrVector3Scale(&offset, &pPolyhedron->planes[i], -distance);
            BrVector3Accumulate(pPoint, &offset);
        }
    }
}

inline void C2_HOOK_FASTCALL QuantizeVector3(br_vector3* pV) {
    tCompressed_vector3 compressed;

    CompressVector3(&compressed, pV, -2.5f, 2.5f);
    ExpandVector3(pV, &compressed, -2.5f, 2.5f);
}

inline int C2_HOOK_FASTCALL MoveCarToSensiblePlace(tCar_spec* pCar) {
    br_vector3 original_pos;
    br_vector3 last_direction;
    br_vector3 direction;
    br_scalar step;
    int i;

    step = 0.007246377f;
    BrVector3Set(&last_direction, 0.0f, 0.0f, 0.0f);
    BrVector3Copy(&original_pos, (br_vector3*)pCar->collision_info->transform_matrix.m[3]);
    for (i = 0; i < 10; i++) {
        if (TestForCarInSensiblePlace(pCar, &direction)) {
            return 1;
        }
        if (BrVector3Dot(&direction, &last_direction) > 0.707107f) {
            step *= 2.0f;
        } else {
            BrVector3Copy(&last_direction, &direction);
            step = 0.007246377f;
        }
        BrVector3Scale(&direction, &direction, step);
        BrVector3Accumulate((br_vector3*)pCar->collision_info->transform_matrix.m[3], &direction);
    }
    BrVector3Copy((br_vector3*)pCar->collision_info->transform_matrix.m[3], &original_pos);
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004349c0
// FUNCTION: CARMA2_SW 0x004349f0
// FUNCTION: CARMA2_CHEAT 0x00434bb0
int C2_HOOK_FASTCALL SwapShapesIfPossible(tCar_spec* pCar_spec) {
    tCar_crush_spec* car_crush;
    tCar_crush_shape_info* shape;
    tCollision_shape_polyhedron* first_poly;
    tCollision_shape_polyhedron* last_poly;
    tCollision_shape_polyhedron* poly;
    tPhysics_shape* original_shape;
    int i;
    int j;

    car_crush = pCar_spec->car_crush_spec;
    if (car_crush == NULL || car_crush->count_shapes == 0 || car_crush->field_0x4 == NULL) {
        return 0;
    }
    if (!car_crush->version_le_100) {
        car_crush->expand_bounding_box = 0;
        return 0;
    }
    first_poly = NULL;
    last_poly = NULL;
    for (i = 0; i < car_crush->count_shapes; i++) {
        shape = &car_crush->field_0x4[i];
        if (shape->field_0x8) {
            continue;
        }
        if (car_crush->expand_bounding_box & 0x4) {
            for (j = 0; j < shape->count_points; j++) {
                ClipPointToPolyhedron(&shape->field_0x18[j].field_0x18, &shape->field_0x0->polyhedron);
                if (PointIsOutsideShape(&shape->field_0x18[j].field_0x18, &shape->field_0x0->polyhedron)
                    || PointIsOutsideLimits(shape, j, &car_crush->field_0xbc)) {
                    BrVector3Copy(&shape->field_0x18[j].field_0x18, &shape->field_0x18[j].field_0xc);
                }
                if (DRVector3TestForNan(&shape->field_0x18[j].field_0x18)) {
                    PDEnterDebugger("NaN");
                }
            }
        }
        if (car_crush->expand_bounding_box & 0x2) {
            shape->field_0x4->polyhedron.count_points = shape->count_points;
            for (j = 0; j < shape->count_points; j++) {
                if (gNet_mode != eNet_mode_none) {
                    QuantizeVector3(&shape->field_0x18[j].field_0x18);
                }
                BrVector3Copy(&shape->field_0x4->polyhedron.points[j], &shape->field_0x18[j].field_0x18);
            }
            FillInShape((tPhysics_shape*)shape->field_0x4);
        }
        if (first_poly == NULL) {
            first_poly = shape->field_0x4;
        }
        if (last_poly != NULL) {
            last_poly->common.next = (tPhysics_shape*)shape->field_0x4;
        }
        last_poly = shape->field_0x4;
    }
    if (first_poly == NULL) {
        return 0;
    }
    original_shape = pCar_spec->collision_info->shape;
    SwapCarShapes(pCar_spec, (tPhysics_shape*)first_poly);
    if (!(car_crush->expand_bounding_box & 0x4) && !MoveCarToSensiblePlace(pCar_spec)) {
        SwapCarShapes(pCar_spec, original_shape);
        return 1;
    }
    if (car_crush->expand_bounding_box & 0x8) {
        BrVector3Copy(&pCar_spec->collision_info->cmpos, &car_crush->field_0x10);
    }
    car_crush->expand_bounding_box = 0;
    for (i = 0; i < car_crush->count_shapes; i++) {
        shape = &car_crush->field_0x4[i];
        if (!shape->field_0x8) {
            poly = shape->field_0x0;
            shape->field_0x0 = shape->field_0x4;
            shape->field_0x4 = poly;
            for (j = 0; j < shape->count_points; j++) {
                BrVector3Copy(&shape->field_0x18[j].field_0xc, &shape->field_0x18[j].field_0x18);
            }
        }
    }
    car_crush->field_0x28 = 1;
    SetHierarchyDoingNothingFlag(pCar_spec->collision_info, 0);
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL DoShapeSwapping(void) {
    int i;

    for (i = 0; i < gNum_active_cars; i++) {
        if (gActive_car_list[i] != NULL && gActive_car_list[i]->driver > eDriver_5) {
            if (gActive_car_list[i]->car_crush_spec != NULL && (gActive_car_list[i]->car_crush_spec->expand_bounding_box & 0x1)) {
                SwapShapesIfPossible(gActive_car_list[i]);
            }
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00434f60
// FUNCTION: CARMA2_SW 0x00434f90
// FUNCTION: CARMA2_CHEAT 0x00435150
void C2_HOOK_FASTCALL BendPoint(br_vector3* pPoint, const tBend_point_context* pContext) {
    br_vector3 tv;
    br_scalar x;
    br_scalar y;
    br_scalar z;
    br_scalar xy;
    br_scalar sx;
    br_scalar sy;
    br_scalar sz;
    int flag;

    flag = pContext->field_0x34->field_0x74;
    z = pPoint->v[2] - pContext->field_0x34->field_0x20;
    if ((flag && z <= 0.0f) || (!flag && z >= 0.0f)) {
        BrMatrix34ApplyP(&tv, pPoint, &pContext->field_0x4);
        BrVector3Copy(pPoint, &tv);
        return;
    }
    BrVector3Sub(&tv, pPoint, &pContext->field_0x34->field_0x24);
    if ((flag && tv.v[2] <= 0.0f) || (!flag && tv.v[2] >= 0.0f)) {
        sx = pContext->field_0x34->field_0x30.v[0];
        sy = pContext->field_0x34->field_0x30.v[1];
        sz = pContext->field_0x34->field_0x30.v[2];
        x = tv.v[0] / sx;
        y = tv.v[1] / sy;
        z = tv.v[2] / sz;
        xy = y * x;
        tv.v[1] = pContext->field_0x34->field_0x44.v[1] * xy + pContext->field_0x34->field_0x50.v[1] * x + pContext->field_0x34->field_0x5c.v[1] * y;
        tv.v[0] = pContext->field_0x34->field_0x44.v[0] * xy + pContext->field_0x34->field_0x50.v[0] * x + pContext->field_0x34->field_0x5c.v[0] * y;
        tv.v[2] = pContext->field_0x34->field_0x44.v[2] * xy + pContext->field_0x34->field_0x50.v[2] * x + pContext->field_0x34->field_0x5c.v[2] * y;
        BrVector3Accumulate(&tv, &pContext->field_0x34->field_0x68);
        tv.v[0] = z * tv.v[0];
        tv.v[1] = z * tv.v[1];
        tv.v[2] = z * tv.v[2];
        BrVector3Accumulate(pPoint, &tv);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline int C2_HOOK_FASTCALL EdgeCrossesZPlane(br_scalar pZ, const br_vector3* pP1, const br_vector3* pP2) {

    if (pP1->v[2] < pZ) {
        return pP2->v[2] > pZ;
    } else {
        return pP2->v[2] < pZ;
    }
}

// FUNCTION: CARMA2_HW 0x00435110
// FUNCTION: CARMA2_SW 0x00435140
// FUNCTION: CARMA2_CHEAT 0x00435300
void C2_HOOK_FASTCALL BendCollisionShape(tCar_crush_shape_info* pShape, const tBend_point_context* pContext) {
    int i;
    int count;
    int j;
    tCollision_shape_polyhedron_data* data;
    br_scalar z;
    br_scalar t;
    br_vector3* p1;
    br_vector3* p2;
    br_vector3 new_points[8];

    if (pShape->count_points == pShape->count_points_add_8) {
        return;
    }
    count = 0;
    data = &pShape->field_0x0->polyhedron;
    z = pContext->field_0x34->field_0x20;
    for (i = 0; i < data->count_edges; i++) {
        if (EdgeCrossesZPlane(z, &data->points[data->edges[i].index2], &data->points[data->edges[i].index1])) {
            p1 = &data->points[data->edges[i].index1];
            p2 = &data->points[data->edges[i].index2];
            if ((br_scalar)fabs(p1->v[2] - z) >= 0.2f / WORLD_SCALE && (br_scalar)fabs(p2->v[2] - z) >= 0.2f / WORLD_SCALE) {
                t = (z - p1->v[2]) / (p1->v[2] - p2->v[2]);
                new_points[count].v[0] = t * (p1->v[0] - p2->v[0]) + p1->v[0];
                new_points[count].v[1] = t * (p1->v[1] - p2->v[1]) + p1->v[1];
                new_points[count].v[2] = z;
                count++;
                if (count == REC2_ASIZE(new_points)) {
                    break;
                }
            }
        }
    }
    if (pShape->count_points + count > pShape->count_points_add_8) {
        count = pShape->count_points_add_8 - pShape->count_points;
    }
    for (i = 0, j = pShape->count_points; i < count; i++, j++) {
        BrVector3Copy(&pShape->field_0x18[j].field_0x18, &new_points[i]);
    }
    pShape->original_count_points = pShape->count_points;
    pShape->count_points += count;
    for (i = 0; i < pShape->count_points; i++) {
        BrVector3Copy(&pShape->field_0x18[i].field_0x2c, &pShape->field_0x18[i].field_0x18);
    }
    for (i = 0; i < pShape->count_points; i++) {
        BendPoint(&pShape->field_0x18[i].field_0x18, pContext);
    }
}

inline void C2_HOOK_FASTCALL BendCollisionShapes(tCar_spec* pCar, const tBend_point_context* pContext) {
    int i;

    if (pCar->car_crush_spec->expand_bounding_box) {
        SwapShapesIfPossible(pCar);
    }
    for (i = 0; i < pCar->car_crush_spec->count_shapes; i++) {
        BendCollisionShape(&pCar->car_crush_spec->field_0x4[i], pContext);
    }
    BrVector3Copy(&pCar->car_crush_spec->field_0x264, &pCar->collision_info->cmpos);
    BrVector3Copy(&pCar->car_crush_spec->field_0x10, &pCar->collision_info->cmpos);
    BendPoint(&pCar->car_crush_spec->field_0x10, pContext);
    pCar->car_crush_spec->expand_bounding_box = 0xb;
    SwapShapesIfPossible(pCar);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00435960
// FUNCTION: CARMA2_SW 0x00435990
// FUNCTION: CARMA2_CHEAT 0x00435b50
void C2_HOOK_FASTCALL BendModel(br_model* pModel, br_vector3* pTranslation, tBend_point_context* pContext, br_actor* pActor) {
    tUser_detail_level_model* user_detail_model;
    br_vector3 tv;
    tBend_point_spec* spec;
    tU16 i;
    int changed;
    br_vector3* v;
    br_scalar xy;
    tModel_detail_vertex_data* vertex_detail_data;
    br_vector3 d;
    br_scalar z;
    br_scalar y;
    br_scalar x;
    br_vector3 p;
    br_scalar sx;
    br_scalar sy;
    br_scalar sz;
    br_vector3 vector_mash[1024];

    if (pModel == NULL) {
        return;
    }
    user_detail_model = pModel->user;
    if (user_detail_model == NULL) {
        return;
    }
    vertex_detail_data = user_detail_model->field_0x4;
    if (vertex_detail_data == NULL) {
        return;
    }
    if (pModel->nvertices > REC2_ASIZE(vector_mash)) {
        PDFatalError("Alas, there's a lot of vertices on that model.");
    }
    spec = pContext->field_0x34;
    changed = 0;
    user_detail_model->field_0x8 = gBend_counter;
    for (i = 0; i < pModel->nvertices; i++) {
        v = &pModel->vertices[i].p;
        BrVector3Add(&p, v, pTranslation);
        z = p.v[2] - spec->field_0x20;
        if ((spec->field_0x74 && z <= 0.0f) || (!spec->field_0x74 && z >= 0.0f)) {
            BrMatrix34ApplyP(&tv, &p, &pContext->field_0x4);
            changed = 1;
            BrVector3Negate(&vector_mash[i], v);
            BrVector3Sub(v, &tv, pTranslation);
            BrVector3Accumulate(&vector_mash[i], v);
            vertex_detail_data[i].flags |= 0x8 | 0x10;
        } else {
            BrVector3Sub(&d, &p, &spec->field_0x24);
            if ((spec->field_0x74 && d.v[2] <= 0.0f) || (!spec->field_0x74 && d.v[2] >= 0.0f)) {
                vertex_detail_data[i].flags &= ~0x10;
                vertex_detail_data[i].flags |= 0x8;
                CompressVector3(&spec->field_0x78[gBend_counter], &p, -10.0f, 10.0f);
                changed = 1;
                gBend_counter++;
                sy = spec->field_0x30.v[1];
                sx = spec->field_0x30.v[0];
                sz = spec->field_0x30.v[2];
                x = d.v[0] / sx;
                y = d.v[1] / sy;
                xy = y * x;
                z = d.v[2] / sz;
                d.v[0] = spec->field_0x44.v[0] * xy + spec->field_0x50.v[0] * x + spec->field_0x5c.v[0] * y;
                d.v[1] = spec->field_0x44.v[1] * xy + spec->field_0x50.v[1] * x + spec->field_0x5c.v[1] * y;
                d.v[2] = spec->field_0x44.v[2] * xy + spec->field_0x50.v[2] * x + spec->field_0x5c.v[2] * y;
                BrVector3Accumulate(&d, &spec->field_0x68);
                BrVector3Scale(&d, &d, z);
                BrVector3Accumulate(&p, &d);
                BrVector3Copy(&vector_mash[i], &d);
                BrVector3Sub(v, &p, pTranslation);
            } else {
                BrVector3Set(&vector_mash[i], 0.0f, 0.0f, 0.0f);
                vertex_detail_data[i].flags &= ~0x8;
            }
        }
    }
    if (changed) {
        SetModelForUpdate(pModel);
        AddModelMashToPipingSession(pModel, vector_mash);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004358a0
// FUNCTION: CARMA2_SW 0x004358d0
// FUNCTION: CARMA2_CHEAT 0x00435a90
intptr_t C2_HOOK_FASTCALL BendModels(br_actor* pActor, br_vector3* pTranslation, void* pContext) {
    tBend_point_context* context;
    tUser_crush_data* user_crush;
    int i;

    context = pContext;
    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 0;
    }
    if (IsAWheelOrPivotActor(pActor, context->car)) {
        return 0;
    }
    if (user_crush->groove != NULL) {
        PipeSingleGrooveOnOff(0, pActor, 3);
        DisableGroovidelic(pActor, 3);
        PipeSingleTransformType(pActor, BR_TRANSFORM_TRANSLATION);
        pActor->t.type = BR_TRANSFORM_TRANSLATION;
    }
    if (user_crush->crush_data != NULL) {
        for (i = 0; i < context->car->count_detail_levels; i++) {
            BendModel(user_crush->models[i], pTranslation, context, pActor);
        }
        user_crush->crush_data->field_0x2c = 1;
    }
    return 0;
}

inline br_scalar C2_HOOK_FASTCALL BrAngleToSignedDegree(br_angle pAngle) {
    br_scalar degrees;

    degrees = (br_scalar)(pAngle * (360.0 / 65536.0));
    if (degrees >= 180.0f) {
        degrees -= 360.0f;
    }
    return degrees;
}

// FUNCTION: CARMA2_HW 0x00435310
// FUNCTION: CARMA2_SW 0x00435340
// FUNCTION: CARMA2_CHEAT 0x00435500
void C2_HOOK_FASTCALL BendWheels(tCar_spec* pCar, const tBend_point_context* pContext) {
    int i;
    br_actor* actor;
    tGroovidelic_spec* groove;
    br_vector3* centre;
    br_vector3 delta;
    br_vector3 p;

    for (i = 0; i < (int)REC2_ASIZE(pCar->pivot_actors); i++) {
        actor = pCar->pivot_actors[i];
        if (actor == NULL) {
            actor = pCar->wheel_actors[i];
            if (actor == NULL) {
                continue;
            }
        }
        groove = ActorsGroove(actor);
        if (groove != NULL && groove->path_type == eGroove_path_straight) {
            centre = &groove->path_data.straight_info.centre;
            BrVector3Copy(&pCar->car_crush_spec->field_0x1ec[i], centre);
            BrVector3Negate(&delta, centre);
            BendPoint(centre, pContext);
            centre->v[1] = pCar->car_crush_spec->field_0x1ec[i].v[1];
            BrVector3Accumulate(&delta, centre);
            PipeSingleVector3(centre, &delta);
        }
    }
    for (i = 0; i < (int)REC2_ASIZE(pCar->wpos); i++) {
        BrVector3Copy(&pCar->car_crush_spec->field_0x234[i], &pCar->wpos[i]);
        p.v[0] = (br_scalar)(pCar->wpos[i].v[0] / WORLD_SCALE_D);
        p.v[1] = (br_scalar)(pCar->wpos[i].v[1] / WORLD_SCALE_D);
        p.v[2] = (br_scalar)(pCar->wpos[i].v[2] / WORLD_SCALE_D);
        BendPoint(&p, pContext);
        pCar->wpos[i].v[0] = (br_scalar)(p.v[0] * WORLD_SCALE_D);
        pCar->wpos[i].v[1] = (br_scalar)(p.v[1] * WORLD_SCALE_D);
        pCar->wpos[i].v[2] = (br_scalar)(p.v[2] * WORLD_SCALE_D);
    }
    SetCarSuspGiveAndHeight(pCar, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    if (pContext->field_0x34->field_0x20 == pCar->car_crush_spec->bend_z_min) {
        pCar->field_0x1260 = BrAngleToSignedDegree(pContext->field_0x34->field_0x3c[1]) * 0.03f;
    }
    CalcGraphicalWheelStuff(pCar);
}

// FUNCTION: CARMA2_HW 0x00435550
// FUNCTION: CARMA2_SW 0x00435580
// FUNCTION: CARMA2_CHEAT 0x00435740
void C2_HOOK_FASTCALL BendActor(tCar_spec* pCar, br_actor* pActor, br_angle pAngle_x, br_angle pAngle_y, br_angle pAngle_z, const br_vector3* pPivot, br_scalar pZ, tBend_point_spec* pSpec) {
    tBend_point_context context;
    br_vector3 tv;
    int flag;

    context.field_0x34 = pSpec;
    BrMatrix34Translate(&context.field_0x4, -pPivot->v[0], -pPivot->v[1], -pPivot->v[2]);
    if (pAngle_y != 0) {
        BrMatrix34PostRotateY(&context.field_0x4, pAngle_y);
    }
    if (pAngle_x != 0) {
        BrMatrix34PostRotateX(&context.field_0x4, pAngle_x);
    }
    if (pAngle_z != 0) {
        BrMatrix34PostRotateZ(&context.field_0x4, pAngle_z);
    }
    BrMatrix34PostTranslate(&context.field_0x4, pPivot->v[0], pPivot->v[1], pPivot->v[2]);
    BrActorToBounds(&pSpec->bounds, pActor);
    BrVector3Set(&pSpec->field_0x44, pSpec->bounds.max.v[0], pSpec->bounds.max.v[1], pPivot->v[2]);
    BrVector3Set(&pSpec->field_0x50, pSpec->bounds.max.v[0], pSpec->bounds.min.v[1], pPivot->v[2]);
    BrVector3Set(&pSpec->field_0x5c, pSpec->bounds.min.v[0], pSpec->bounds.max.v[1], pPivot->v[2]);
    BrVector3Set(&pSpec->field_0x68, pSpec->bounds.min.v[0], pSpec->bounds.min.v[1], pPivot->v[2]);
    BrVector3Set(&pSpec->field_0x24, pSpec->bounds.min.v[0], pSpec->bounds.min.v[1], pZ);
    BrVector3Sub(&pSpec->field_0x30, &pSpec->field_0x44, &pSpec->field_0x24);
    BrMatrix34ApplyP(&tv, &pSpec->field_0x44, &context.field_0x4);
    BrVector3Sub(&pSpec->field_0x44, &tv, &pSpec->field_0x44);
    BrMatrix34ApplyP(&tv, &pSpec->field_0x50, &context.field_0x4);
    BrVector3Sub(&pSpec->field_0x50, &tv, &pSpec->field_0x50);
    BrMatrix34ApplyP(&tv, &pSpec->field_0x5c, &context.field_0x4);
    BrVector3Sub(&pSpec->field_0x5c, &tv, &pSpec->field_0x5c);
    BrMatrix34ApplyP(&tv, &pSpec->field_0x68, &context.field_0x4);
    BrVector3Sub(&pSpec->field_0x68, &tv, &pSpec->field_0x68);
    BrVector3Sub(&pSpec->field_0x44, &pSpec->field_0x44, &pSpec->field_0x50);
    BrVector3Sub(&pSpec->field_0x44, &pSpec->field_0x44, &pSpec->field_0x5c);
    BrVector3Accumulate(&pSpec->field_0x44, &pSpec->field_0x68);
    BrVector3Sub(&pSpec->field_0x50, &pSpec->field_0x50, &pSpec->field_0x68);
    BrVector3Sub(&pSpec->field_0x5c, &pSpec->field_0x5c, &pSpec->field_0x68);
    if (pPivot->v[2] < pZ) {
        flag = 1;
    } else {
        flag = 0;
    }
    pSpec->field_0x74 = flag;
    pSpec->field_0x18 = pPivot->v[0];
    pSpec->field_0x1c = pPivot->v[1];
    pSpec->field_0x20 = pPivot->v[2];
    context.car = pCar;
    gBend_counter = 0;
    ARStartPipingSession(ePipe_chunk_model_mash);
    DRActorEnumRecurseWithTranslation(pActor, NULL, BendModels, &context);
    AREndPipingSession();
    pSpec->field_0x3c[0] = pAngle_x;
    pSpec->field_0x3c[1] = pAngle_y;
    pSpec->field_0x3c[2] = pAngle_z;
}

inline void C2_HOOK_FASTCALL BendOtherThings(tCar_spec* pCar, tBend_point_spec* pSpec) {
    tBend_point_context context;

    context.car = pCar;
    context.field_0x34 = pSpec;
    BrMatrix34Translate(&context.field_0x4, -pSpec->field_0x18, -pSpec->field_0x1c, -pSpec->field_0x20);
    if (pSpec->field_0x3c[1] != 0) {
        BrMatrix34PostRotateY(&context.field_0x4, pSpec->field_0x3c[1]);
    }
    if (pSpec->field_0x3c[0] != 0) {
        BrMatrix34PostRotateX(&context.field_0x4, pSpec->field_0x3c[0]);
    }
    if (pSpec->field_0x3c[2] != 0) {
        BrMatrix34PostRotateZ(&context.field_0x4, pSpec->field_0x3c[2]);
    }
    BrMatrix34PostTranslate(&context.field_0x4, pSpec->field_0x18, pSpec->field_0x1c, pSpec->field_0x20);
    LoseDodgyPowerups(pCar);
    BendCollisionShapes(pCar, &context);
    BendWheels(pCar, &context);
}

inline void C2_HOOK_FASTCALL ReAttachOrFullyDetachDifficultBits(tCar_spec* pCar, br_scalar pBend_z, br_scalar pPivot_z) {
    tCar_crush_spec* crush_spec;
    int i;

    crush_spec = pCar->car_crush_spec;
    for (i = 0; i < crush_spec->field_0x270; i++) {
        if (BitIsInBentPartOfCar(crush_spec->field_0x274[i].field_0x0, pBend_z, pPivot_z)) {
            if (BitObjectIsSufficientlyOutsideCarObjectToDetach(crush_spec->field_0x274[i].field_0x8)) {
                FullyDetachBit(pCar, crush_spec->field_0x274[i].field_0x8);
            } else {
                ReAttachBit(pCar, crush_spec->field_0x274[i].field_0x4, crush_spec->field_0x274[i].field_0x0, crush_spec->field_0x274[i].field_0x8);
            }
        }
    }
    MungeDetachLists(crush_spec);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00433c70
// FUNCTION: CARMA2_SW 0x00433ca0
// FUNCTION: CARMA2_CHEAT 0x00433e50
void C2_HOOK_FASTCALL BendCar(tCar_spec* pCar, br_angle pAngle_x, br_angle pAngle_y, br_angle pAngle_z, const br_vector3* pPivot, br_scalar pZ, int pArg7) {
    br_bounds3* bounds;
    br_vector3 margin;

    if (pCar->car_crush_spec == NULL || pCar->invulnerable_no_crushage || pCar->car_crush_spec->field_0x144) {
        return;
    }
    ReAttachOrFullyDetachDifficultBits(pCar, pPivot->v[2], pZ);
    BendActor(pCar, pCar->car_master_actor, pAngle_x, pAngle_y, pAngle_z, pPivot, pZ, &pCar->car_crush_spec->field_0x154);
    BendOtherThings(pCar, &pCar->car_crush_spec->field_0x154);
    SmashEverything(pCar);
    if (pArg7) {
        ChristmasLights(pCar, gMin_bend_damage, gMax_bend_damage);
    }
    pCar->use_shell_model = 0;
    bounds = &pCar->collision_info->bb1;
    BrVector3Sub(&margin, &bounds->max, &bounds->min);
    BrVector3Scale(&margin, &margin, 0.15f);
    BrVector3Add(&pCar->car_crush_spec->field_0x11c.min, &bounds->min, &margin);
    BrVector3Sub(&pCar->car_crush_spec->field_0x11c.max, &bounds->max, &margin);
    pCar->car_crush_spec->field_0x1d0 = pCar->car_crush_spec->field_0x2b0;
    pCar->car_crush_spec->field_0x144 = 1;
    CrashEarnings(pCar, NULL);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline br_angle C2_HOOK_FASTCALL QuantizeAngle(br_angle pAngle, br_angle pMin, br_angle pMax, br_angle pStep) {

    if (pAngle < BR_ANGLE_DEG(180) && pAngle > pMax) {
        return pMax;
    }
    if (pAngle > BR_ANGLE_DEG(180) && pAngle < pMin) {
        return pMin;
    }
    return pAngle / pStep * pStep;
}

inline int C2_HOOK_FASTCALL BendCarOneForce(tCar_spec* pCar, tCar_crush* pCar_crush) {
    tPhysics_object* object;
    br_vector3 bend_v;
    br_scalar z;
    br_scalar force;
    br_angle angle_x;
    br_angle angle_y;
    br_angle quantized_x;
    br_angle quantized_y;
    int bend_max;

    object = pCar->collision_info;
    BrVector3Set(&bend_v, 0.0f, 0.0f, 0.0f);
    if (pCar_crush->field_0x34.v[2] > pCar->car_crush_spec->bend_z_max) {
        bend_max = 1;
        z = object->bb1.min.v[2];
        bend_v.v[2] = pCar->car_crush_spec->bend_z_max;
    } else if (pCar_crush->field_0x34.v[2] < pCar->car_crush_spec->bend_z_min) {
        bend_max = 0;
        z = object->bb1.max.v[2];
        bend_v.v[2] = pCar->car_crush_spec->bend_z_min;
    } else {
        return 0;
    }
    angle_x = 0;
    angle_y = 0;
    if ((br_scalar)fabs(pCar_crush->field_0x44.v[2]) > 0.707107f) {
        force = pCar_crush->field_0x40 * (br_scalar)fabs(pCar_crush->field_0x44.v[2]);
        srand(pCar_crush->field_0x50);
        if (PercentageChance(50)) {
            bend_v.v[1] = object->bb1.max.v[1];
            if (bend_max) {
                angle_x = BrRadianToAngle(atan2(force, gMin_bend_force));
            } else {
                angle_x = BrRadianToAngle(atan2(-force, gMin_bend_force));
            }
        } else {
            bend_v.v[1] = object->bb1.min.v[1];
            if (bend_max) {
                angle_x = BrRadianToAngle(atan2(-force, gMin_bend_force));
            } else {
                angle_x = BrRadianToAngle(atan2(force, gMin_bend_force));
            }
        }
    } else if ((br_scalar)fabs(pCar_crush->field_0x44.v[0]) > 0.707107f) {
        force = (br_scalar)fabs(pCar_crush->field_0x44.v[0]) * pCar_crush->field_0x40;
        if (pCar_crush->field_0x44.v[0] < 0.0f) {
            bend_v.v[0] = object->bb1.max.v[0];
            if (bend_max) {
                angle_y = BrRadianToAngle(atan2(-force, gMin_bend_force));
            } else {
                angle_y = BrRadianToAngle(atan2(force, gMin_bend_force));
            }
        } else {
            bend_v.v[0] = object->bb1.min.v[0];
            if (bend_max) {
                angle_y = BrRadianToAngle(atan2(force, gMin_bend_force));
            } else {
                angle_y = BrRadianToAngle(atan2(-force, gMin_bend_force));
            }
        }
    } else {
        force = (br_scalar)fabs(pCar_crush->field_0x44.v[1]) * pCar_crush->field_0x40;
        if (pCar_crush->field_0x44.v[1] < 0.0f) {
            bend_v.v[1] = object->bb1.max.v[1];
            if (bend_max) {
                angle_x = BrRadianToAngle(atan2(force, gMin_bend_force));
            } else {
                angle_x = BrRadianToAngle(atan2(-force, gMin_bend_force));
            }
        } else {
            bend_v.v[1] = object->bb1.min.v[1];
            if (bend_max) {
                angle_x = BrRadianToAngle(atan2(-force, gMin_bend_force));
            } else {
                angle_x = BrRadianToAngle(atan2(force, gMin_bend_force));
            }
        }
    }
    quantized_x = QuantizeAngle(angle_x, 0xce3c, 0x31c4, 0xe38);
    quantized_y = QuantizeAngle(angle_y, 0xdc74, 0x238c, 0xe38);
    BendCar(pCar, quantized_x, quantized_y, 0, &bend_v, z, 1);
    DRS3StartSound3D(gCar_outlet, eSoundId_BendCar,
        &pCar->collision_info->actor->t.t.translate.t, &gZero_v__car,
        1, 255, IRandomBetween(S3_FIXED_INT(0.875f), S3_FIXED_INT(1.125f)), S3_FIXED_INT(1));
    return 1;
}

// FUNCTION: CARMA2_HW 0x00438a90
// FUNCTION: CARMA2_SW 0x00438ac0
// FUNCTION: CARMA2_CHEAT 0x00438ca0
void C2_HOOK_FASTCALL DoBending(void) {
    int i;
    int j;

    for (i = 0; gCrush_lists[i].car_spec != NULL; i++) {
        if (!gCrush_lists[i].car_spec->car_crush_spec->field_0x4b8 && !gCrush_lists[i].car_spec->car_crush_spec->field_0x144) {
            for (j = 0; j < gCrush_lists[i].count; j++) {
                if (gCrush_lists[i].items[j].field_0x40 < 0.0f) {
                    gCrush_lists[i].items[j].field_0x40 = -gCrush_lists[i].items[j].field_0x40;
                    if (BendCarOneForce(gCrush_lists[i].car_spec, &gCrush_lists[i].items[j])) {
                        break;
                    }
                }
            }
        }
        gCrush_lists[i].car_spec = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x00431590
// FUNCTION: CARMA2_SW 0x004315c0
// FUNCTION: CARMA2_CHEAT 0x00431760
void C2_HOOK_CDECL JitModelUpdate(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pOrder_table, br_uint_8 pStyle, int pOn_screen) {

    (void)pOn_screen;
    BrModelUpdate(pModel, BR_MODU_VERTEX_POSITIONS);
    pModel->flags &= ~BR_MODF_CUSTOM;
    BrZsModelRender(pActor, pModel, pMaterial, pOrder_table, pStyle, BrOnScreenCheck(&pModel->bounds), 0);
}

// FUNCTION: CARMA2_HW 0x004315e0
// FUNCTION: CARMA2_SW 0x00431610
// FUNCTION: CARMA2_CHEAT 0x004317b0
void C2_HOOK_FASTCALL SetModelForUpdate(br_model* pModel) {
    tUser_detail_level_model* user_detail_model;

    if ((pModel->flags & BR_MODF_CUSTOM) != 0 && pModel->user != NULL) {
        user_detail_model = pModel->user;
        user_detail_model->field_0x0 = 1;
    } else {
        pModel->custom = JitModelUpdate;
        pModel->flags |= BR_MODF_CUSTOM;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00435d40
// FUNCTION: CARMA2_SW 0x00435d70
// FUNCTION: CARMA2_CHEAT 0x00435f30
void C2_HOOK_FASTCALL RandomlyXZSplitCar(tCar_spec* pCar) {
    br_bounds3* bounds;
    float angle;
    br_vector3 plane;
    tSplit_info split_info;

    bounds = &pCar->collision_info->bb1;
    angle = FRandomBetween(0.0f, 6.2831855f);
    plane.v[0] = (float)sin(angle);
    plane.v[1] = (float)cos(angle);
    plane.v[2] = plane.v[0] * ((bounds->min.v[0] + bounds->max.v[0]) * 0.5f) + plane.v[1] * ((bounds->min.v[2] + bounds->max.v[2]) * 0.5f);
    if (SplitCheck(pCar, 0, &plane, 0.0f, &split_info)) {
        SplitCar(pCar, &split_info, 0);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

void C2_HOOK_FASTCALL RandomlyBendCar(tCar_spec* pCar) {
    br_vector3 pivot;

    switch (IRandomBetween(1, 8)) {
    case 1:
        BrVector3Set(&pivot, 0.0f, pCar->collision_info->bb1.max.v[1], pCar->car_crush_spec->bend_z_min);
        BendCar(pCar, -BR_ANGLE_DEG(45), 0, 0, &pivot, pCar->collision_info->bb1.max.v[2], 0);
        break;
    case 2:
        BrVector3Set(&pivot, 0.0f, pCar->collision_info->bb1.min.v[1], pCar->car_crush_spec->bend_z_min);
        BendCar(pCar, BR_ANGLE_DEG(45), 0, 0, &pivot, pCar->collision_info->bb1.max.v[2], 0);
        break;
    case 3:
        BrVector3Set(&pivot, pCar->collision_info->bb1.min.v[0], 0.0f, pCar->car_crush_spec->bend_z_min);
        BendCar(pCar, 0, -BR_ANGLE_DEG(45), 0, &pivot, pCar->collision_info->bb1.max.v[2], 0);
        break;
    case 4:
        BrVector3Set(&pivot, pCar->collision_info->bb1.max.v[0], 0.0f, pCar->car_crush_spec->bend_z_min);
        BendCar(pCar, 0, BR_ANGLE_DEG(45), 0, &pivot, pCar->collision_info->bb1.max.v[2], 0);
        break;
    case 5:
    case 6:
    case 7:
    case 8:
        pivot.v[0] = (pCar->collision_info->bb1.min.v[0] + pCar->collision_info->bb1.max.v[0]) * 0.5f;
        pivot.v[1] = (pCar->collision_info->bb1.min.v[1] + pCar->collision_info->bb1.max.v[1]) * 0.5f;
        pivot.v[2] = pCar->car_crush_spec->bend_z_max;
        BendCar(pCar, 0, 0, BR_ANGLE_DEG(45), &pivot, pCar->collision_info->bb1.min.v[2], 0);
        break;
    }
}

// FUNCTION: CARMA2_HW 0x00431610
// FUNCTION: CARMA2_SW 0x00431640
// FUNCTION: CARMA2_CHEAT 0x004317e0
void C2_HOOK_FASTCALL TotallySpamTheCar(tCar_spec* pCar, br_scalar pDamage) {
    tCar_crush crush;
    br_bounds3 bounds;
    int i;
    int side;
    int axis;

    if (gArrow_mode) {
        return;
    }
    if (gPHIL_doing_physics) {
        if (gCount_car_damage_crush_list == REC2_ASIZE(gCar_damage_crush_list)) {
            return;
        }
        for (i = 0; i < gCount_car_damage_crush_list; i++) {
            if (gCar_damage_crush_list[i].car == pCar) {
                if (pDamage > gCar_damage_crush_list[i].damage) {
                    gCar_damage_crush_list[i].damage = pDamage;
                }
                return;
            }
        }
        gCar_damage_crush_list[gCount_car_damage_crush_list].car = pCar;
        gCar_damage_crush_list[gCount_car_damage_crush_list].damage = pDamage;
        gCount_car_damage_crush_list += 1;
        return;
    }
    if (pCar->car_crush_spec == NULL || pCar->invulnerable_no_crushage || pCar->car_crush_spec->field_0x4b8 || pCar->car_crush_spec->field_0x144) {
        return;
    }
    if (gNet_mode != eNet_mode_none) {
        srand(pCar->car_crush_spec->field_0x574);
        pCar->car_crush_spec->field_0x574 = rand();
    }
    FireSomeBitsOffCar(pCar);
    crush.count = 1;
    crush.field_0x40 = pDamage * 1.5f;
    crush.field_0x50 = gPHIL_last_physics_tick;
    bounds.min.v[0] = pCar->collision_info->bb1.min.v[0] - 0.2f / WORLD_SCALE;
    bounds.min.v[1] = pCar->collision_info->bb1.min.v[1] - 0.2f / WORLD_SCALE;
    bounds.min.v[2] = pCar->collision_info->bb1.min.v[2] - 0.2f / WORLD_SCALE;
    bounds.max.v[0] = pCar->collision_info->bb1.max.v[0] + 0.2f / WORLD_SCALE;
    bounds.max.v[1] = pCar->collision_info->bb1.max.v[1] + 0.2f / WORLD_SCALE;
    bounds.max.v[2] = pCar->collision_info->bb1.max.v[2] + 0.2f / WORLD_SCALE;
    for (i = 0; i < 10; i++) {
        side = IRandomBetween(0, 5);
        axis = side >> 1;
        crush.vectors[0].v[axis] = (side & 0x1) ? bounds.min.v[axis] : bounds.max.v[axis];
        crush.field_0x44.v[axis] = (side & 0x1) ? bounds.max.v[axis] : bounds.min.v[axis];
        axis = (axis + 1) % 3;
        crush.vectors[0].v[axis] = SRandomBetween(bounds.min.v[axis], bounds.max.v[axis]);
        crush.field_0x44.v[axis] = SRandomBetween(bounds.min.v[axis], bounds.max.v[axis]);
        axis = (axis + 1) % 3;
        crush.vectors[0].v[axis] = SRandomBetween(bounds.min.v[axis], bounds.max.v[axis]);
        crush.field_0x44.v[axis] = SRandomBetween(bounds.min.v[axis], bounds.max.v[axis]);
        BrVector3Sub(&crush.field_0x44, &crush.field_0x44, &crush.vectors[0]);
        BrVector3Normalise(&crush.field_0x44, &crush.field_0x44);
        BrVector3Copy(&crush.field_0x34, &crush.vectors[0]);
        CrushCar(pCar, pCar->car_master_actor, &crush);
    }
    if (!pCar->car_crush_spec->field_0x144 && PercentageCarHealth(pCar) < 75) {
        if (PercentageChance((int)(pCar->car_crush_spec->snappability_factor * 25.0f))) {
            RandomlyXZSplitCar(pCar);
        } else if (pCar->car_crush_spec->bendability_factor != 0.0f) {
            RandomlyBendCar(pCar);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00435dd0
// FUNCTION: CARMA2_SW 0x00435e00
// FUNCTION: CARMA2_CHEAT 0x00435fc0
intptr_t C2_HOOK_FASTCALL DRActorEnumRecurseUltraPlus(br_actor* pActor, br_actor_enum_cbfn* pCallback, void* pArg) {
    intptr_t result;
    br_actor* actor;
    br_actor* next;

    actor = pActor;
    for (pActor = pActor->children; pActor != NULL; pActor = next) {
        next = pActor->next;
        result = DRActorEnumRecurseUltraPlus(pActor, pCallback, pArg);
        if (result != 0) {
            return result;
        }
    }
    return pCallback(actor, pArg);
}

// FUNCTION: CARMA2_HW 0x00435e10
// FUNCTION: CARMA2_SW 0x00435e40
// FUNCTION: CARMA2_CHEAT 0x00436000
inline intptr_t C2_HOOK_CDECL FireOffBitsCB(br_actor* pActor, void* pContext) {
    tCar_spec* car;
    tUser_crush_data* user_crush;
    tPhysics_object* object;
    br_vector3 car_pos;
    br_vector3 bit_pos;
    br_vector3 dir;
    int found;
    int i;

    car = pContext;
    user_crush = pActor->user;
    if (user_crush == NULL || user_crush->crush_data == NULL || user_crush->crush_data->detach_data == NULL) {
        return 0;
    }
    found = 0;
    for (i = 0; i < (int)REC2_ASIZE(gFire_off_crush_ids); i++) {
        if (gFire_off_crush_ids[i] == user_crush->crush_data->id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        return 0;
    }
    object = DetachBit(car, pActor, NULL);
    if (object == NULL) {
        return 0;
    }
    BrMatrix34ApplyP(&car_pos, &car->collision_info->cmpos, &car->collision_info->actor->t.t.mat);
    BrMatrix34ApplyP(&bit_pos, &object->cmpos, &object->actor->t.t.mat);
    BrVector3Sub(&dir, &bit_pos, &car_pos);
    BrVector3Normalise(&dir, &dir);
    BrVector3Scale(&dir, &dir, 8.0f / WORLD_SCALE);
    BrVector3Accumulate(&object->v, &dir);
    BrVector3Accumulate(&object->v, &car->collision_info->v);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00435fa0
// FUNCTION: CARMA2_SW 0x00435fd0
// FUNCTION: CARMA2_CHEAT 0x00436190
void C2_HOOK_FASTCALL FireSomeBitsOffCar(tCar_spec* pCar) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gFire_off_crush_ids); i++) {
        gFire_off_crush_ids[i] = IRandomBetween(1, pCar->car_crush_spec->nb_entries);
    }
    DRActorEnumRecurseUltraPlus(pCar->car_model_actor, FireOffBitsCB, pCar);
}

inline void C2_HOOK_FASTCALL DoSpams(void) {
    int i;

    for (i = 0; i < gCount_car_damage_crush_list; i++) {
        TotallySpamTheCar(gCar_damage_crush_list[i].car, gCar_damage_crush_list[i].damage);
    }
    gCount_car_damage_crush_list = 0;
}

// FUNCTION: CARMA2_HW 0x00436170
// FUNCTION: CARMA2_SW 0x004361a0
// FUNCTION: CARMA2_CHEAT 0x00436360
void C2_HOOK_FASTCALL CrushBendFlapRend(void) {

    DoSpams();
    DoCrushing();
    DoDroneCrushing();
    DoShapeSwapping();
    DoFlapping();
    DoDetaching();
    DoFullyDetaching();
    DoBending();
    ClearCrushLists();
}

inline void C2_HOOK_FASTCALL SphericizeModel(br_model* pModel, br_vector3* pCenter, br_scalar pRadius) {
    tU16 i;
    br_vector3 v;

    for (i = 0; i < pModel->nvertices; i++) {
        BrVector3Sub(&v, &pModel->vertices[i].p, pCenter);
        BrVector3Normalise(&v, &v);
        BrVector3Scale(&v, &v, pRadius);
        BrVector3Add(&pModel->vertices[i].p, &v, pCenter);
    }
    BrModelUpdate(pModel, BR_MODU_VERTEX_POSITIONS);
}

inline void C2_HOOK_FASTCALL SphericizePhysics(tCar_spec* pCar, br_vector3* pCenter, br_scalar pRadius) {
    br_vector3 offset;

    gGonad_sphere_collision_shape->sphere.sphere.radius = pRadius;
    BrVector3Copy(&gGonad_sphere_collision_shape->sphere.sphere.center, pCenter);
    gGonad_sphere_collision_shape->common.next = NULL;
    FillInShape(gGonad_sphere_collision_shape);
    pCar->collision_info->shape = gGonad_sphere_collision_shape;
    UpdateCollisionObject(pCar->collision_info);
    BrVector3Copy(&pCar->collision_info->cmpos, pCenter);
    pCar->collision_info->M = 50.0f;
    pCar->collision_info->I.v[0] = (pCar->collision_info->shape->sphere.sphere.radius * pCar->collision_info->shape->sphere.sphere.radius) * pCar->collision_info->M / 6.0f;
    pCar->collision_info->I.v[1] = (pCar->collision_info->shape->sphere.sphere.radius * pCar->collision_info->shape->sphere.sphere.radius) * pCar->collision_info->M / 6.0f;
    pCar->collision_info->I.v[2] = (pCar->collision_info->shape->sphere.sphere.radius * pCar->collision_info->shape->sphere.sphere.radius) * pCar->collision_info->M / 6.0f;
    pCar->collision_info->world_friction = 16.0f;
    gGonad_sphere_collision_shape->common.type = kCollisionShapeType_Box;
    while (!TestForCarInSensiblePlace(pCar, &offset)) {
        BrVector3Scale(&offset, &offset, 0.5f / WORLD_SCALE);
        BrVector3Accumulate((br_vector3*)pCar->collision_info->transform_matrix.m[3], &offset);
    }
    gGonad_sphere_collision_shape->common.type = kCollisionShapeType_Sphere;
}

// FUNCTION: CARMA2_HW 0x004391d0
// FUNCTION: CARMA2_SW 0x00439210
// FUNCTION: CARMA2_CHEAT 0x004393e0
void C2_HOOK_FASTCALL SphericizeCar(tCar_spec* pCar) {
    br_model* shell_model;
    br_scalar radius;
    br_vector3 center;
    br_vector3 tmp;

    shell_model = pCar->shell_model;
    if (shell_model != NULL) {
        center.v[0] = (0.5f * shell_model->bounds.min.v[0]) + (0.5f * shell_model->bounds.max.v[0]);
        center.v[1] = (0.5f * shell_model->bounds.min.v[1]) + (0.5f * shell_model->bounds.max.v[1]);
        center.v[2] = (0.5f * shell_model->bounds.min.v[2]) + (0.5f * shell_model->bounds.max.v[2]);
        BrVector3Sub(&tmp, &center, &shell_model->bounds.min);
        radius = BrVector3Length(&tmp);
        SphericizeModel(shell_model, &center, radius);
        pCar->car_model_actor->children = NULL;
        SphericizePhysics(pCar, &center, radius);
        pCar->invulnerable_no_crushage = 1;
        pCar->invulnerable_no_damage = 1;
        pCar->use_shell_model = 1;
        pCar->field_0x18c8 = 2;
    }
}

// FUNCTION: CARMA2_HW 0x004398d0
// FUNCTION: CARMA2_SW 0x00439910
// FUNCTION: CARMA2_CHEAT 0x00439af0
intptr_t C2_HOOK_CDECL BattenDownTheHatches(br_actor* pActor, void* pUser) {
    tUser_crush_data* user_crush_data = pActor->user;
    tCar_crush_buffer_entry* crush_data;
    tCar_spec* car_spec = pUser;

    if (user_crush_data == NULL) {
        return 0;
    }
    crush_data = user_crush_data->crush_data;
    if (crush_data == NULL) {
        return 0;
    }
    if (crush_data->flap_data == NULL) {
        return 0;
    }
    if (crush_data->flap_data->field_0x0 && !crush_data->flap_data->kev_o_flap) {
        StopFlapping(pActor, car_spec);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004398c0
// FUNCTION: CARMA2_SW 0x00439900
// FUNCTION: CARMA2_CHEAT 0x00439ae0
int C2_HOOK_FASTCALL BattenDownTheObjects(tPhysics_object* pCollision_info, void* pUser_data) {
    DRActorEnumRecurse(pCollision_info->actor, BattenDownTheHatches, pUser_data);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00439fd0
// FUNCTION: CARMA2_SW 0x0043a010
// FUNCTION: CARMA2_CHEAT 0x0043a1f0
void C2_HOOK_FASTCALL CompletelyUnBendCollisionShape(tCar_crush_shape_info* pShape) {
    int i;

    pShape->count_points = pShape->original_count_points;
    for (i = 0; i < pShape->count_points; i++) {
        BrVector3Copy(&pShape->field_0x18[i].field_0x18, &pShape->field_0x18[i].field_0x2c);
    }
}

inline void C2_HOOK_FASTCALL CompletelyUnBendCollisionShapes(tCar_spec* pCar_spec) {
    int i;

    for (i = 0; i < pCar_spec->car_crush_spec->count_shapes; i++) {
        CompletelyUnBendCollisionShape(&pCar_spec->car_crush_spec->field_0x4[i]);
    }
    pCar_spec->car_crush_spec->expand_bounding_box = 3;
}

// FUNCTION: CARMA2_HW 0x0043a010
// FUNCTION: CARMA2_SW 0x0043a050
// FUNCTION: CARMA2_CHEAT 0x0043a230
inline void C2_HOOK_FASTCALL CompletelyUnBendWheels(tCar_spec* pCar_spec) {
    br_actor* actor;
    tGroovidelic_spec* groove;
    br_vector3 delta;
    int i;

    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->wheel_actors); i++) {

        actor = pCar_spec->pivot_actors[i];
        if (actor == NULL) {
            actor = pCar_spec->wheel_actors[i];
            if (actor == NULL) {
                continue;
            }
        }
        groove = ActorsGroove(actor);
        if (groove != NULL && groove->path_type == eGroove_path_straight) {
            br_vector3* centre = &groove->path_data.straight_info.centre;

            BrVector3Negate(&delta, centre);
            BrVector3Copy(centre, &pCar_spec->car_crush_spec->field_0x1ec[i]);
            BrVector3Accumulate(&delta, centre);
            PipeSingleVector3(centre, &delta);
        }
    }

    for (i = 0; i < REC2_ASIZE(pCar_spec->wpos); i++) {
        BrVector3Copy(&pCar_spec->wpos[i], &pCar_spec->car_crush_spec->field_0x234[i]);
    }
    SetCarSuspGiveAndHeight(pCar_spec, 1.0f, 1.0f, 1.f, 0.0f, 0.0f);
    pCar_spec->field_0x1260 = 0.0f;
}

inline void C2_HOOK_FASTCALL CompletelyUnBendOtherThings(tCar_spec* pCar_spec) {

    CompletelyUnBendCollisionShapes(pCar_spec);
    CompletelyUnBendWheels(pCar_spec);
    BrVector3Copy(&pCar_spec->collision_info->cmpos, &pCar_spec->car_crush_spec->field_0x264);
}

// FUNCTION: CARMA2_HW 0x00439910
// FUNCTION: CARMA2_SW 0x00439950
// FUNCTION: CARMA2_CHEAT 0x00439b30
intptr_t C2_HOOK_CDECL EnableGroovers(br_actor* pActor, void* pData) {
    tUser_crush_data* user_crush;

    user_crush = pActor->user;
    if (user_crush != NULL && user_crush->groove != NULL) {
        PipeSingleGrooveOnOff(1, pActor, 0x3);
        EnableGroovidelic(pActor, 0x3);
        PipeSingleTransformType(pActor, BR_TRANSFORM_MATRIX34_LP);
        pActor->t.type = BR_TRANSFORM_MATRIX34_LP;
    }
    return 0;
}

inline void C2_HOOK_FASTCALL DoCompletelyUnBentThings(tCar_spec* pCar_spec) {

    pCar_spec->car_crush_spec->field_0x144 = 0;
    CompletelyUnBendOtherThings(pCar_spec);
    DRActorEnumRecurse(pCar_spec->car_model_actor, EnableGroovers, NULL);
}

// FUNCTION: CARMA2_HW 0x00439960
// FUNCTION: CARMA2_SW 0x004399a0
// FUNCTION: CARMA2_CHEAT 0x00439b80
void C2_HOOK_FASTCALL TotallyRepairCarCollisionShapes(tCar_spec* pCar_spec) {
    int i;

    for (i = 0; i < pCar_spec->car_crush_spec->count_shapes; i++) {
        tCar_crush_shape_info* shape_info = &pCar_spec->car_crush_spec->field_0x4[i];
        int j;

        for (j = 0; j < shape_info->count_points; j++) {
            BrVector3Copy(&shape_info->field_0x18[j].field_0x18, &shape_info->field_0x18[j].field_0x0);
            if (DRVector3TestForNan(&shape_info->field_0x18[j].field_0x18)) {
                PDEnterDebugger("NaN");
            }
        }
    }
    pCar_spec->car_crush_spec->expand_bounding_box = 3;
}

inline void C2_HOOK_FASTCALL TotallyRepairModel(br_model* pModel) {
    tUser_detail_level_model* user_detail_model;
    tModel_detail_vertex_data* vertex_detail_data;
    tU16 i;
    br_vector3 vector_mash[1024];

    if (pModel == NULL) {
        return;
    }
    user_detail_model = pModel->user;
    if (user_detail_model == NULL) {
        return;
    }
    vertex_detail_data = user_detail_model->field_0x4;
    if (vertex_detail_data == NULL) {
        return;
    }
    if (pModel->nvertices > REC2_ASIZE(vector_mash)) {
        PDFatalError("Holy polygons Batman! There's a lot of vertices on that model.");
    }
    for (i = 0; i < pModel->nvertices; i++) {
        br_vector3 pos;

        ExpandVector3(&pos, &vertex_detail_data[i].p, -10.f, 10.f);
        BrVector3Sub(&vector_mash[i], &pos, &pModel->vertices[i].p);
        BrVector3Copy(&pModel->vertices[i].p, &pos);
        vertex_detail_data[i].flags &= ~0x4;
    }
    AddModelMashToPipingSession(pModel, vector_mash);
    SetModelForUpdate(pModel);
}

// FUNCTION: CARMA2_HW 0x00439a20
// FUNCTION: CARMA2_SW 0x00439a60
// FUNCTION: CARMA2_CHEAT 0x00439c40
intptr_t C2_HOOK_CDECL TotallyRepairModels(br_actor* pActor, void* pUser) {
    tCar_spec* car_spec;
    tUser_crush_data* user_crush;
    tCar_crush_buffer_entry* crush_data;
    int i;

    car_spec = pUser;
    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 0;
    }
    for (i = 0; i < car_spec->count_detail_levels; i++) {
        TotallyRepairModel(user_crush->models[i]);
    }
    crush_data = user_crush->crush_data;
    if (crush_data != NULL) {
        TotallyRepairSmash(car_spec, crush_data);
        crush_data->field_0x2c = 0;
        if (crush_data->flap_data != NULL && !crush_data->flap_data->kev_o_flap) {
            crush_data->flap_data->field_0x15 = 0;
            crush_data->flap_data->field_0x14 = 1;
            crush_data->flap_data->field_0x18 = 0.0f;
        }
        if (crush_data->detach_data != NULL) {
            crush_data->detach_data->field_0x0 = 0.0f;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00439a10
// FUNCTION: CARMA2_SW 0x00439a50
// FUNCTION: CARMA2_CHEAT 0x00439c30
int C2_HOOK_FASTCALL TotallyRepairObject(tPhysics_object* pCollision_info, void* pUser_data) {
    DRActorEnumRecurse(pCollision_info->actor, TotallyRepairModels, pUser_data);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0043b2a0
// FUNCTION: CARMA2_SW 0x0043b2f0
// FUNCTION: CARMA2_CHEAT 0x0043b4d0
void C2_HOOK_FASTCALL SendReAttachAllBits(tCar_spec* pCar) {
    tNet_message* message;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_reattach_all_bits, player, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_reattach_all_bits, time, 0x8);
    C2_HOOK_BUG_ON(sizeof(tNet_message_chunk_reattach_all_bits) != 0xc);

    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_reattach_all_bits, 0);
    message->contents.reattach_all_bits.player = NetPlayerFromCar(pCar)->ID;
    message->contents.reattach_all_bits.time = gPHIL_last_physics_tick + 120;
    NetGuaranteedSendMessageToEverybody(gCurrent_net_game, message, NULL);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00439510
// FUNCTION: CARMA2_SW 0x00439550
// FUNCTION: CARMA2_CHEAT 0x00439720
void C2_HOOK_FASTCALL TotallyRepairACar(tCar_spec* pCar_spec) {
    int i;
    tCar_crush_spec* car_crush;

#ifdef REC2_CHEAT
    if (gArrow_mode) {
        return;
    }
#endif
    StopCarSmokingInstantly(pCar_spec);
    if (ARIsActionReplayAvailable()) {
        PipeInstantUnSmudge(pCar_spec);
    }
    pCar_spec->repair_time += 100000;
    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->damage_units); i++) {
        pCar_spec->damage_units[i].damage_level = 0;
        pCar_spec->damage_units[i].last_level = 0;
        pCar_spec->damage_units[i].smoke_last_level = 0;
    }
    if (pCar_spec->use_shell_model) {
        return;
    }
    car_crush = pCar_spec->car_crush_spec;
    if (car_crush == NULL) {
        return;
    }
    if (car_crush->field_0x4b8) {
        WeldCar(pCar_spec);
    }
    for (i = 0; i < car_crush->field_0x2b0; i++) {
        ReAttachBit(pCar_spec, car_crush->field_0x2b4[i].field_0x4, car_crush->field_0x2b4[i].field_0x0, NULL);
    }
    car_crush->field_0x2b0 = 0;
    for (i = 0; i < car_crush->field_0x270; i++) {
        ReAttachBit(pCar_spec, car_crush->field_0x274[i].field_0x4, car_crush->field_0x274[i].field_0x0, car_crush->field_0x274[i].field_0x8);
    }
    car_crush->field_0x270 = 0;
    DRActorEnumRecurse(pCar_spec->car_model_actor, MakeCarModelsMaterialsSingleSided, pCar_spec);
    PipeSingleDSModel(0, pCar_spec);
    if (car_crush->field_0x144) {
        DoCompletelyUnBentThings(pCar_spec);
    }
    ARStartPipingSession(ePipe_chunk_model_mash);
    PhysicsObjectRecurse(pCar_spec->collision_info, TotallyRepairObject, pCar_spec);
    AREndPipingSession();
    dr_dprintf("TotallyRepairACar() - Point 7");
    TotallyRepairCarCollisionShapes(pCar_spec);
    dr_dprintf("TotallyRepairACar() - Point 8");
    PhysicsObjectRecurse(pCar_spec->collision_info, BattenDownTheObjects, pCar_spec);
    dr_dprintf("TotallyRepairACar() - Point 9");
    if (gProgram_state.prog_status != eProg_idling) {
        dr_dprintf("TotallyRepairACar() - Point 10");
        SwapShapesIfPossible(pCar_spec);
    }
    dr_dprintf("TotallyRepairACar() - Point 11");
    pCar_spec->use_shell_model = 1;
    RemoveCarFromCrushLists(pCar_spec);
    dr_dprintf("TotallyRepairACar() - Point 12");
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00439bf0
// FUNCTION: CARMA2_SW 0x00439c30
// FUNCTION: CARMA2_CHEAT 0x00439e10
void C2_HOOK_FASTCALL TotallyRepairCar(void) {

    if (!gArrow_mode) {
        TotallyRepairACar(&gProgram_state.current_car);
    }
}

typedef struct {
    tCar_spec* car;
    float repair_step;
    float* total_deflection;
    float repaired_amount;
} tRepair_context;

inline void C2_HOOK_FASTCALL AddTotalDeflectionOfModel(br_model* pModel, float* pDeflection) {
    tUser_detail_level_model* user_detail_model;
    tModel_detail_vertex_data* vertex_data;
    float deflection;
    br_vector3 pos;
    int i;
    int j;

    if (pModel == NULL) {
        return;
    }
    user_detail_model = pModel->user;
    if (user_detail_model == NULL) {
        return;
    }
    vertex_data = user_detail_model->field_0x4;
    if (vertex_data == NULL) {
        return;
    }
    deflection = 0.0f;
    for (i = 0; i < pModel->nvertices; i++) {
        ExpandVector3(&pos, &vertex_data[i].p, -10.0f, 10.0f);
        for (j = 0; j < 3; j++) {
            deflection += (float)fabs(pos.v[j] - pModel->vertices[i].p.v[j]);
        }
    }
    *pDeflection += deflection;
}

// FUNCTION: CARMA2_HW 0x0043b2e0
// FUNCTION: CARMA2_SW 0x0043b330
// FUNCTION: CARMA2_CHEAT 0x0043b510
intptr_t C2_HOOK_CDECL AddTotalDeflection(br_actor* pActor, void* pContext) {
    tUser_crush_data* user_crush;
    tRepair_context* context;
    int i;

    user_crush = pActor->user;
    if (user_crush == NULL || user_crush->crush_data == NULL || !user_crush->crush_data->field_0x2c) {
        return 0;
    }
    context = pContext;
    for (i = 0; i < context->car->count_detail_levels; i++) {
        AddTotalDeflectionOfModel(user_crush->models[i], context->total_deflection);
    }
    return 0;
}

typedef struct {
    tCar_spec* car;
    float repair_step;
    float repaired_amount;
    float* total_deflection;
} tRepair_model_context;

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0043b510
// FUNCTION: CARMA2_SW 0x0043b560
// FUNCTION: CARMA2_CHEAT 0x0043b740
int C2_HOOK_FASTCALL RepairModel(br_model* pModel, tRepair_model_context* pContext) {
    tUser_detail_level_model* user_detail_model;
    tModel_detail_vertex_data* vertex_data;
    br_vector3 mash[1024];
    br_vector3 pos;
    br_vector3 old_pos;
    float repaired;
    float deflection;
    float delta;
    int i;
    int j;
    br_vertex* vertex;

    if (pModel == NULL || (user_detail_model = pModel->user) == NULL || (vertex_data = user_detail_model->field_0x4) == NULL) {
        return 0;
    }
    if (pModel->nvertices > REC2_ASIZE(mash)) {
        PDFatalError("Dog gone it, there's a lot of vertices on that model.");
    }
    repaired = 0.0f;
    vertex = pModel->vertices;
    for (i = 0; i < pModel->nvertices; i++, vertex++) {
        ExpandVector3(&pos, &vertex_data[i].p, -10.0f, 10.0f);
        BrVector3Copy(&old_pos, &vertex->p);
        for (j = 0; j < 3; j++) {
            deflection = (float)fabs(pos.v[j] - old_pos.v[j]);
            if (deflection > 0.0f) {
                *pContext->total_deflection += deflection;
                if (pos.v[j] < old_pos.v[j]) {
                    vertex->p.v[j] -= pContext->repair_step;
                    if (vertex->p.v[j] < pos.v[j]) {
                        vertex->p.v[j] = pos.v[j];
                    }
                    delta = vertex->p.v[j] - old_pos.v[j];
                    repaired -= delta;
                    mash[i].v[j] = delta;
                    vertex_data[i].flags &= ~0x4;
                } else {
                    vertex->p.v[j] += pContext->repair_step;
                    if (vertex->p.v[j] > pos.v[j]) {
                        vertex->p.v[j] = pos.v[j];
                    }
                    delta = vertex->p.v[j] - old_pos.v[j];
                    repaired += delta;
                    mash[i].v[j] = delta;
                    vertex_data[i].flags &= ~0x4;
                }
            } else {
                mash[i].v[j] = 0.0f;
            }
        }
    }
    if (repaired == 0.0f) {
        return 1;
    }
    SetModelForUpdate(pModel);
    AddModelMashToPipingSession(pModel, mash);
    pContext->repaired_amount = repaired + pContext->repaired_amount;
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0043b470
// FUNCTION: CARMA2_SW 0x0043b4c0
// FUNCTION: CARMA2_CHEAT 0x0043b6a0
intptr_t C2_HOOK_CDECL RepairModels2(br_actor* pActor, void* pContext) {
    tRepair_model_context* context;
    tUser_crush_data* user_crush;
    tCar_crush_buffer_entry* crush_data;
    int i;

    context = pContext;
    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 0;
    }
    crush_data = user_crush->crush_data;
    if (crush_data == NULL) {
        return 0;
    }
    if (RepairModel(user_crush->models[0], context)) {
        RepairSmash(context->car, user_crush->crush_data);
        crush_data->field_0x2c = 0;
        if (crush_data->flap_data != NULL && !crush_data->flap_data->kev_o_flap) {
            crush_data->flap_data->field_0x15 = 0;
            crush_data->flap_data->field_0x14 = 1;
            crush_data->flap_data->field_0x18 = 0.0f;
        }
        if (crush_data->detach_data != NULL) {
            crush_data->detach_data->field_0x0 = 0.0f;
        }
    } else {
        for (i = 1; i < context->car->count_detail_levels; i++) {
            RepairModel(user_crush->models[i], context);
        }
    }
    return 0;
}

typedef struct {
    br_matrix34 matrix;
    br_vector3 corners[4];
    tBend_point_spec* spec;
    tCar_spec* car;
} tUnBend_models_context;

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0043a5b0
// FUNCTION: CARMA2_SW 0x0043a5f0
// FUNCTION: CARMA2_CHEAT 0x0043a7d0
void C2_HOOK_FASTCALL UnBendModel(br_model* pModel, br_vector3* pTranslation, tUnBend_models_context* pContext) {
    tUser_detail_level_model* user_detail_model;
    tModel_detail_vertex_data* vertex_detail_data;
    tBend_point_spec* spec;
    tU16 i;
    tU16 bend_index;
    int changed;
    br_scalar sz;
    br_vector3 p;
    br_vector3 tv;
    br_vector3 d;
    br_vector3 old_v;
    br_vector3 new_bend;
    br_vector3 old_bend;
    br_scalar x;
    br_scalar sx;
    br_scalar z;
    br_scalar xy;
    br_scalar y;
    br_scalar sy;
    br_vector3* v;
    br_vector3 vector_mash[1024];

    if (pModel == NULL) {
        return;
    }
    user_detail_model = pModel->user;
    if (user_detail_model == NULL) {
        return;
    }
    vertex_detail_data = user_detail_model->field_0x4;
    if (vertex_detail_data == NULL) {
        return;
    }
    if (pModel->nvertices > REC2_ASIZE(vector_mash)) {
        PDFatalError("My Lord! There's a lot of vertices on that model.");
    }
    spec = pContext->spec;
    bend_index = user_detail_model->field_0x8;
    changed = 0;
    for (i = 0; i < pModel->nvertices; i++) {
        if (vertex_detail_data[i].flags & 0x8) {
            v = &pModel->vertices[i].p;
            if (vertex_detail_data[i].flags & 0x10) {
                BrVector3Negate(&vector_mash[i], v);
                BrVector3Add(&p, v, pTranslation);
                BrMatrix34ApplyP(&tv, &p, &pContext->matrix);
                BrVector3Sub(v, &tv, pTranslation);
                BrVector3Accumulate(&vector_mash[i], v);
            } else {
                ExpandVector3(&p, &spec->field_0x78[bend_index], -10.0f, 10.0f);
                bend_index++;
                BrVector3Sub(&d, &p, &spec->field_0x24);
                sx = spec->field_0x30.v[0];
                sy = spec->field_0x30.v[1];
                sz = spec->field_0x30.v[2];
                x = d.v[0] / sx;
                y = d.v[1] / sy;
                xy = y * x;
                z = d.v[2] / sz;
                new_bend.v[0] = pContext->corners[0].v[0] * xy + pContext->corners[1].v[0] * x + pContext->corners[2].v[0] * y;
                new_bend.v[1] = pContext->corners[0].v[1] * xy + pContext->corners[1].v[1] * x + pContext->corners[2].v[1] * y;
                new_bend.v[2] = pContext->corners[0].v[2] * xy + pContext->corners[1].v[2] * x + pContext->corners[2].v[2] * y;
                BrVector3Accumulate(&new_bend, &pContext->corners[3]);
                BrVector3Scale(&new_bend, &new_bend, z);
                old_bend.v[1] = spec->field_0x44.v[1] * xy + spec->field_0x50.v[1] * x + spec->field_0x5c.v[1] * y;
                old_bend.v[0] = spec->field_0x44.v[0] * xy + spec->field_0x50.v[0] * x + spec->field_0x5c.v[0] * y;
                old_bend.v[2] = spec->field_0x44.v[2] * xy + spec->field_0x50.v[2] * x + spec->field_0x5c.v[2] * y;
                BrVector3Accumulate(&old_bend, &spec->field_0x68);
                BrVector3Scale(&old_bend, &old_bend, z);
                BrVector3Sub(&d, &p, pTranslation);
                BrVector3Sub(&old_v, v, &d);
                BrVector3Negate(&vector_mash[i], v);
                BrVector3Add(v, &d, &new_bend);
                BrVector3Sub(&old_v, &old_v, &old_bend);
                BrVector3Accumulate(v, &old_v);
                BrVector3Accumulate(&vector_mash[i], v);
            }
            changed = 1;
        } else {
            BrVector3Set(&vector_mash[i], 0.0f, 0.0f, 0.0f);
        }
    }
    if (changed) {
        SetModelForUpdate(pModel);
        AddModelMashToPipingSession(pModel, vector_mash);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0043a560
// FUNCTION: CARMA2_SW 0x0043a5a0
// FUNCTION: CARMA2_CHEAT 0x0043a780
intptr_t C2_HOOK_FASTCALL UnBendModels(br_actor* pActor, br_vector3* pTranslation, void* pContext) {
    tUnBend_models_context* context;
    tUser_crush_data* user_crush;
    int i;

    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 0;
    }
    if (user_crush->crush_data != NULL) {
        context = pContext;
        for (i = 0; i < context->car->count_detail_levels; i++) {
            UnBendModel(user_crush->models[i], pTranslation, context);
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0043a150
// FUNCTION: CARMA2_SW 0x0043a190
// FUNCTION: CARMA2_CHEAT 0x0043a370
void C2_HOOK_FASTCALL UnBendActor(br_actor* pActor, tBend_point_spec* pSpec, br_angle pAngle_x, br_angle pAngle_y, br_angle pAngle_z, tCar_spec* pCar) {
    tUnBend_models_context context;
    br_vector3 tv;

    pSpec->field_0x3c[0] += pAngle_x;
    pSpec->field_0x3c[1] += pAngle_y;
    pSpec->field_0x3c[2] += pAngle_z;
    context.spec = pSpec;
    context.car = pCar;
    BrMatrix34Translate(&context.matrix, -pSpec->field_0x18, -pSpec->field_0x1c, -pSpec->field_0x20);
    if (pSpec->field_0x3c[1] != 0) {
        BrMatrix34PostRotateY(&context.matrix, pSpec->field_0x3c[1]);
    }
    if (pSpec->field_0x3c[0] != 0) {
        BrMatrix34PostRotateX(&context.matrix, pSpec->field_0x3c[0]);
    }
    if (pSpec->field_0x3c[2] != 0) {
        BrMatrix34PostRotateZ(&context.matrix, pSpec->field_0x3c[2]);
    }
    BrMatrix34PostTranslate(&context.matrix, pSpec->field_0x18, pSpec->field_0x1c, pSpec->field_0x20);
    BrVector3Set(&context.corners[0], pSpec->bounds.max.v[0], pSpec->bounds.max.v[1], pSpec->field_0x20);
    BrVector3Set(&context.corners[1], pSpec->bounds.max.v[0], pSpec->bounds.min.v[1], pSpec->field_0x20);
    BrVector3Set(&context.corners[2], pSpec->bounds.min.v[0], pSpec->bounds.max.v[1], pSpec->field_0x20);
    BrVector3Set(&context.corners[3], pSpec->bounds.min.v[0], pSpec->bounds.min.v[1], pSpec->field_0x20);
    BrMatrix34ApplyP(&tv, &context.corners[0], &context.matrix);
    BrVector3Sub(&context.corners[0], &tv, &context.corners[0]);
    BrMatrix34ApplyP(&tv, &context.corners[1], &context.matrix);
    BrVector3Sub(&context.corners[1], &tv, &context.corners[1]);
    BrMatrix34ApplyP(&tv, &context.corners[2], &context.matrix);
    BrVector3Sub(&context.corners[2], &tv, &context.corners[2]);
    BrMatrix34ApplyP(&tv, &context.corners[3], &context.matrix);
    BrVector3Sub(&context.corners[3], &tv, &context.corners[3]);
    BrVector3Sub(&context.corners[0], &context.corners[0], &context.corners[1]);
    BrVector3Sub(&context.corners[0], &context.corners[0], &context.corners[2]);
    BrVector3Accumulate(&context.corners[0], &context.corners[3]);
    BrVector3Sub(&context.corners[1], &context.corners[1], &context.corners[3]);
    BrVector3Sub(&context.corners[2], &context.corners[2], &context.corners[3]);
    BrMatrix34Translate(&context.matrix, -pSpec->field_0x18, -pSpec->field_0x1c, -pSpec->field_0x20);
    if (pAngle_y != 0) {
        BrMatrix34PostRotateY(&context.matrix, pAngle_y);
    }
    if (pAngle_x != 0) {
        BrMatrix34PostRotateX(&context.matrix, pAngle_x);
    }
    if (pAngle_z != 0) {
        BrMatrix34PostRotateZ(&context.matrix, pAngle_z);
    }
    BrMatrix34PostTranslate(&context.matrix, pSpec->field_0x18, pSpec->field_0x1c, pSpec->field_0x20);
    ARStartPipingSession(ePipe_chunk_model_mash);
    DRActorEnumRecurseWithTranslation(pActor, NULL, UnBendModels, &context);
    AREndPipingSession();
    BrVector3Copy(&pSpec->field_0x44, &context.corners[0]);
    BrVector3Copy(&pSpec->field_0x50, &context.corners[1]);
    BrVector3Copy(&pSpec->field_0x5c, &context.corners[2]);
    BrVector3Copy(&pSpec->field_0x68, &context.corners[3]);
}

// FUNCTION: CARMA2_HW 0x0043aa20
// FUNCTION: CARMA2_SW 0x0043aa70
// FUNCTION: CARMA2_CHEAT 0x0043ac40
void C2_HOOK_FASTCALL UnBendCollisionShape(tCar_crush_shape_info* pShape, const tBend_point_context* pContext) {
    int i;

    for (i = 0; i < pShape->count_points; i++) {
        BrVector3Copy(&pShape->field_0x18[i].field_0x18, &pShape->field_0x18[i].field_0x2c);
        BendPoint(&pShape->field_0x18[i].field_0x18, pContext);
    }
}

inline void C2_HOOK_FASTCALL UnBendCollisionShapes(tCar_spec* pCar, const tBend_point_context* pContext) {
    int i;

    for (i = 0; i < pCar->car_crush_spec->count_shapes; i++) {
        UnBendCollisionShape(&pCar->car_crush_spec->field_0x4[i], pContext);
    }
    pCar->car_crush_spec->expand_bounding_box = 3;
}

// FUNCTION: CARMA2_HW 0x0043aa80
// FUNCTION: CARMA2_SW 0x0043aad0
// FUNCTION: CARMA2_CHEAT 0x0043aca0
void C2_HOOK_FASTCALL UnBendWheels(tCar_spec* pCar, const tBend_point_context* pContext) {
    int i;
    br_actor* actor;
    tGroovidelic_spec* groove;
    br_vector3* centre;
    br_vector3 delta;
    br_vector3 p;

    for (i = 0; i < (int)REC2_ASIZE(pCar->pivot_actors); i++) {
        actor = pCar->pivot_actors[i];
        if (actor == NULL) {
            actor = pCar->wheel_actors[i];
            if (actor == NULL) {
                continue;
            }
        }
        groove = ActorsGroove(actor);
        if (groove != NULL && groove->path_type == eGroove_path_straight) {
            centre = &groove->path_data.straight_info.centre;
            BrVector3Negate(&delta, centre);
            BrVector3Copy(centre, &pCar->car_crush_spec->field_0x1ec[i]);
            BendPoint(centre, pContext);
            centre->v[1] = pCar->car_crush_spec->field_0x1ec[i].v[1];
            BrVector3Accumulate(&delta, centre);
            PipeSingleVector3(centre, &delta);
        }
    }
    for (i = 0; i < (int)REC2_ASIZE(pCar->wpos); i++) {
        p.v[0] = (br_scalar)(pCar->car_crush_spec->field_0x234[i].v[0] / WORLD_SCALE_D);
        p.v[1] = (br_scalar)(pCar->car_crush_spec->field_0x234[i].v[1] / WORLD_SCALE_D);
        p.v[2] = (br_scalar)(pCar->car_crush_spec->field_0x234[i].v[2] / WORLD_SCALE_D);
        BendPoint(&p, pContext);
        pCar->wpos[i].v[0] = (br_scalar)(p.v[0] * WORLD_SCALE_D);
        pCar->wpos[i].v[1] = (br_scalar)(p.v[1] * WORLD_SCALE_D);
        pCar->wpos[i].v[2] = (br_scalar)(p.v[2] * WORLD_SCALE_D);
    }
    SetCarSuspGiveAndHeight(pCar, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    if (pContext->field_0x34->field_0x20 == pCar->car_crush_spec->bend_z_min) {
        pCar->field_0x1260 = BrAngleToSignedDegree(pContext->field_0x34->field_0x3c[1]) * 0.03f;
    }
}

inline void C2_HOOK_FASTCALL UnBendOtherThings(tCar_spec* pCar, tBend_point_spec* pSpec) {
    tBend_point_context context;

    context.car = pCar;
    context.field_0x34 = pSpec;
    BrMatrix34Translate(&context.field_0x4, -pSpec->field_0x18, -pSpec->field_0x1c, -pSpec->field_0x20);
    if (pSpec->field_0x3c[1] != 0) {
        BrMatrix34PostRotateY(&context.field_0x4, pSpec->field_0x3c[1]);
    }
    if (pSpec->field_0x3c[0] != 0) {
        BrMatrix34PostRotateX(&context.field_0x4, pSpec->field_0x3c[0]);
    }
    if (pSpec->field_0x3c[2] != 0) {
        BrMatrix34PostRotateZ(&context.field_0x4, pSpec->field_0x3c[2]);
    }
    BrMatrix34PostTranslate(&context.field_0x4, pSpec->field_0x18, pSpec->field_0x1c, pSpec->field_0x20);
    UnBendCollisionShapes(pCar, &context);
    UnBendWheels(pCar, &context);
    BrVector3Copy(&pCar->collision_info->cmpos, &pCar->car_crush_spec->field_0x264);
    BendPoint(&pCar->collision_info->cmpos, &context);
}

// FUNCTION: CARMA2_HW 0x0043ac90
// FUNCTION: CARMA2_SW 0x0043ace0
// FUNCTION: CARMA2_CHEAT 0x0043aeb0
br_scalar C2_HOOK_FASTCALL NormalizedAngle(br_angle pAngle) {
    if (pAngle < BR_ANGLE_DEG(180)) {
        return (br_scalar)(pAngle / (double)BR_ONE_LS);
    } else {
        return (br_scalar)((br_angle)-pAngle / (double)BR_ONE_LS);
    }
}

inline br_scalar C2_HOOK_FASTCALL CalculateAmountRepairedFraction(br_angle pAngle_x, br_angle pAngle_y, br_angle pAngle_z, br_angle pDelta_x, br_angle pDelta_y, br_angle pDelta_z, br_scalar* pOriginal_amount) {
    br_scalar original;
    br_scalar repaired;

    original = NormalizedAngle(pAngle_x) + NormalizedAngle(pAngle_y) + NormalizedAngle(pAngle_z);
    repaired = NormalizedAngle(pDelta_x) + NormalizedAngle(pDelta_y) + NormalizedAngle(pDelta_z);
    *pOriginal_amount = 2.0f * original;
    return repaired;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00439c30
// FUNCTION: CARMA2_SW 0x00439c70
// FUNCTION: CARMA2_CHEAT 0x00439e50
br_scalar C2_HOOK_FASTCALL UnBendCar(tCar_spec* pCar_spec, tU32 pDelta_time, br_scalar* pOriginal_amount) {
    tCar_crush_spec* crush_spec;
    br_angle delta_z;
    br_angle delta_x;
    br_angle delta_y;
    br_scalar amount;
    br_angle step;

    step = (br_angle)(pDelta_time * 8);
    crush_spec = pCar_spec->car_crush_spec;
#define UNBEND_STEP(ANGLE, DELTA)        \
    if ((ANGLE) < BR_ANGLE_DEG(90)) {    \
        if ((ANGLE) < step) {            \
            DELTA = -(ANGLE);            \
        } else {                         \
            DELTA = -step;               \
        }                                \
    } else {                             \
        DELTA = -(ANGLE);                \
        if (DELTA >= step) {             \
            DELTA = step;                \
        }                                \
    }
    UNBEND_STEP(crush_spec->field_0x154.field_0x3c[0], delta_x)
    UNBEND_STEP(crush_spec->field_0x154.field_0x3c[1], delta_y)
    UNBEND_STEP(crush_spec->field_0x154.field_0x3c[2], delta_z)
#undef UNBEND_STEP
    amount = CalculateAmountRepairedFraction(crush_spec->field_0x154.field_0x3c[0], crush_spec->field_0x154.field_0x3c[1], crush_spec->field_0x154.field_0x3c[2],
        delta_x, delta_y, delta_z, pOriginal_amount);
    UnBendActor(pCar_spec->car_master_actor, &crush_spec->field_0x154, delta_x, delta_y, delta_z, pCar_spec);
    UnBendOtherThings(pCar_spec, &crush_spec->field_0x154);
    if (crush_spec->field_0x154.field_0x3c[0] == 0 && crush_spec->field_0x154.field_0x3c[1] == 0 && crush_spec->field_0x154.field_0x3c[2] == 0) {
        DoCompletelyUnBentThings(pCar_spec);
    }
    return amount;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00439c10
// FUNCTION: CARMA2_SW 0x00439c50
// FUNCTION: CARMA2_CHEAT 0x00439e30
void C2_HOOK_FASTCALL CompletelyUnBendCar(tCar_spec* pCar_spec) {
    br_scalar original_amount;

    UnBendCar(pCar_spec, 2000, &original_amount);
}

inline void C2_HOOK_FASTCALL ReAttachBits(tCar_spec* pCar) {
    tCar_crush_spec* crush;
    tCar_bit_spec* bit;
    tCar_crush_detach_data* detach_data; /* FIXME: tCar_bit_spec::field_0xc is a tCar_crush_detach_data* */
    tUser_crush_data* user_crush;
    br_vertex* vertices;
    int i;
    int j;
    int found;

    crush = pCar->car_crush_spec;
    for (i = 0; i < crush->field_0x2b0; i++) {
        bit = &crush->field_0x2b4[i];
        detach_data = (tCar_crush_detach_data*)bit->field_0xc;
        if (detach_data == NULL || bit->field_0x4 == NULL) {
            continue;
        }
        user_crush = bit->field_0x4->user;
        if (user_crush == NULL || user_crush->models[0] == NULL) {
            continue;
        }
        vertices = user_crush->models[0]->vertices;
        if (Vector3DistanceSquared(&vertices[detach_data->min_vertex].p, &detach_data->field_0xc) < (0.1f / WORLD_SCALE) * (0.1f / WORLD_SCALE)
            && Vector3DistanceSquared(&vertices[detach_data->max_vertex].p, &detach_data->field_0x18) < (0.1f / WORLD_SCALE) * (0.1f / WORLD_SCALE)) {
            if (gNet_mode == eNet_mode_none) {
                ReAttachBit(pCar, bit->field_0x4, bit->field_0x0, NULL);
            } else {
                found = 0;
                for (j = 0; j < gCount_net_crush_reattach_bit_list; j++) {
                    if (gNet_crush_reattach_bit_list[j].actor == bit->field_0x0) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    SendReAttachBit(pCar, bit->field_0x8);
                }
            }
        }
    }
    for (i = 0; i < crush->field_0x270; i++) {
        bit = &crush->field_0x274[i];
        detach_data = (tCar_crush_detach_data*)bit->field_0xc;
        if (detach_data == NULL || bit->field_0x4 == NULL) {
            continue;
        }
        user_crush = bit->field_0x4->user;
        if (user_crush == NULL || user_crush->models[0] == NULL) {
            continue;
        }
        vertices = user_crush->models[0]->vertices;
        if (Vector3DistanceSquared(&vertices[detach_data->min_vertex].p, &detach_data->field_0xc) < (0.1f / WORLD_SCALE) * (0.1f / WORLD_SCALE)
            && Vector3DistanceSquared(&vertices[detach_data->max_vertex].p, &detach_data->field_0x18) < (0.1f / WORLD_SCALE) * (0.1f / WORLD_SCALE)) {
            if (gNet_mode == eNet_mode_none) {
                ReAttachBit(pCar, bit->field_0x4, bit->field_0x0, bit->field_0x8);
            } else {
                SendReAttachBit(pCar, bit->field_0x8);
            }
        }
    }
    MungeDetachLists(pCar->car_crush_spec);
}

// FUNCTION: CARMA2_HW 0x0043b400
// FUNCTION: CARMA2_SW 0x0043b450
// FUNCTION: CARMA2_CHEAT 0x0043b630
int C2_HOOK_FASTCALL RepairObject(tPhysics_object* pObject, void* pContext) {
    tRepair_context* context;
    tRepair_model_context model_context;

    context = pContext;
    model_context.repaired_amount = 0.0f;
    model_context.car = context->car;
    model_context.repair_step = context->repair_step;
    model_context.total_deflection = context->total_deflection;
    ARStartPipingSession(ePipe_chunk_model_mash);
    DRActorEnumRecurse(pObject->actor, RepairModels2, &model_context);
    AREndPipingSession();
    DRActorEnumRecurse(pObject->actor, CheckFlapAngles, NULL);
    context->repaired_amount += model_context.repaired_amount;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0043b740
// FUNCTION: CARMA2_SW 0x0043b790
// FUNCTION: CARMA2_CHEAT 0x0043b970
void C2_HOOK_FASTCALL RepairCarCollisionShapes(tCar_spec* pCar, float pStep) {
    tCar_crush_shape_info* shape_info;
    br_vector3* point;
    const br_vector3* target;
    float value;
    int i;
    int j;
    int axis;

    for (i = 0; i < pCar->car_crush_spec->count_shapes; i++) {
        shape_info = &pCar->car_crush_spec->field_0x4[i];
        for (j = 0; j < shape_info->count_points; j++) {
            point = &shape_info->field_0x18[j].field_0x18;
            target = &shape_info->field_0x18[j].field_0x0;
            for (axis = 0; axis < 3; axis++) {
                if (point->v[axis] > target->v[axis]) {
                    value = point->v[axis] - pStep;
                    point->v[axis] = value;
                    if (value < target->v[axis]) {
                        point->v[axis] = target->v[axis];
                    }
                } else if (point->v[axis] < target->v[axis]) {
                    value = point->v[axis];
                    point->v[axis] = value + pStep;
                    if (target->v[axis] < value + pStep) {
                        point->v[axis] = target->v[axis];
                    }
                }
            }
            if (DRVector3TestForNan(point)) {
                PDEnterDebugger("NaN");
            }
        }
    }
    pCar->car_crush_spec->expand_bounding_box = 3;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0043ace0
// FUNCTION: CARMA2_SW 0x0043ad30
// FUNCTION: CARMA2_CHEAT 0x0043af00
float C2_HOOK_FASTCALL RepairCar2(tCar_spec* pCar, tU32 pFrame_period, br_scalar* pTotal_deflection) {
    tCar_crush_spec* crush;
    tRepair_context context;
    br_scalar amount;
    int i;

    pCar->repair_time += pFrame_period;
    if (pCar->use_shell_model || pCar == NULL || pCar->driver < eDriver_net_human) {
        return 0.0f;
    }
    crush = pCar->car_crush_spec;
    if (crush == NULL || crush->field_0x4b8 || gAusterity_mode) {
        return 0.0f;
    }
    if (crush->field_0x144) {
        amount = UnBendCar(pCar, pFrame_period, pTotal_deflection);
    } else {
        if (gNet_mode == eNet_mode_none || gNet_mode == eNet_mode_host) {
            ReAttachBits(pCar);
        }
        *pTotal_deflection = 0.0f;
        context.car = pCar;
        context.repair_step = pFrame_period * 0.00005f;
        context.total_deflection = pTotal_deflection;
        context.repaired_amount = 0.0f;
        PhysicsObjectRecurse(pCar->collision_info, RepairObject, &context);
        RepairCarCollisionShapes(pCar, context.repair_step);
        for (i = 0; i < crush->field_0x2b0; i++) {
            DRActorEnumRecurse(crush->field_0x2b4[i].field_0x0, AddTotalDeflection, &context);
        }
        amount = context.repaired_amount;
        if (context.repaired_amount == 0.0f) {
            RepairAllSmashes(pCar);
            TotallyRepairCarCollisionShapes(pCar);
            if (gNet_mode == eNet_mode_none) {
                for (i = 0; i < crush->field_0x2b0; i++) {
                    ReAttachBit(pCar, crush->field_0x2b4[i].field_0x4, crush->field_0x2b4[i].field_0x0, NULL);
                }
                crush->field_0x2b0 = 0;
                for (i = 0; i < crush->field_0x270; i++) {
                    ReAttachBit(pCar, crush->field_0x274[i].field_0x4, crush->field_0x274[i].field_0x0, crush->field_0x274[i].field_0x8);
                }
                crush->field_0x270 = 0;
            } else if (gNet_mode == eNet_mode_host) {
                SendReAttachAllBits(pCar);
            }
            DRActorEnumRecurse(pCar->car_model_actor, MakeCarModelsMaterialsSingleSided, pCar);
            PipeSingleDSModel(0, pCar);
            gCount_toggled_doors = 0;
            gCount_crush_detach_list = 0;
            if (*pTotal_deflection == 0.0f && (gNet_mode == eNet_mode_none || (crush->field_0x270 <= 0 && crush->field_0x2b0 <= 0))) {
                PhysicsObjectRecurse(pCar->collision_info, BattenDownTheObjects, pCar);
                if (pCar != NULL && pCar->driver == eDriver_local_human) {
                    pCar->repair_time += 100000;
                }
                pCar->use_shell_model = 1;
            } else {
                amount = 1.1920929e-07f;
            }
        }
    }
    if (SwapShapesIfPossible(pCar) && pCar != NULL && pCar->driver == eDriver_local_human) {
        NewTextHeadupSlot(4, 0, 1000, -4, GetMiscString(6));
    }
    return amount;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0043b840
// FUNCTION: CARMA2_SW 0x0043b890
// FUNCTION: CARMA2_CHEAT 0x0043ba70
float C2_HOOK_FASTCALL RepairCar(tU16 pCar_ID, tU32 pFrame_period, br_scalar* pTotal_deflection) {
    tCar_spec* car;

    if (VEHICLE_TYPE_FROM_ID(pCar_ID) == eVehicle_self) {
        car = &gProgram_state.current_car;
    } else {
        car = GetCarSpec(VEHICLE_TYPE_FROM_ID(pCar_ID), pCar_ID & 0xff);
    }
    return RepairCar2(car, pFrame_period, pTotal_deflection);
}

inline void C2_HOOK_FASTCALL RestoreVitalBitsOfObject(tPhysics_object* pObject, const tCar_vital_bits* pVital_bits) {

    pObject->actor = pVital_bits->actor;
    pObject->M = pVital_bits->M;
    BrVector3Copy(&pObject->I, &pVital_bits->I);
    BrVector3Copy(&pObject->cmpos, &pVital_bits->cmpos);
    BrVector3Copy(&pObject->field_0x54, &pVital_bits->field_0x50);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0043b8a0
// FUNCTION: CARMA2_SW 0x0043b8f0
// FUNCTION: CARMA2_CHEAT 0x0043bad0
void C2_HOOK_FASTCALL WeldCar(tCar_spec* pCar_spec) {
    tCar_crush_spec* crush_spec;
    tNon_car_spec* non_car;
    tPhysics_object* object;
    tPhysics_object* next;
    tPhysics_shape* last_shape;
    tUser_crush_data* user_crush;
    br_actor* actor;
    char s[256];
    int i;

    crush_spec = pCar_spec->car_crush_spec;
    if (!crush_spec->field_0x4b8) {
        return;
    }
    LoseAllLocalPowerups(pCar_spec);
    non_car = crush_spec->actor->type_data;
    if (non_car != NULL) {
        while (non_car->collision_info->shape->common.type == kCollisionShapeType_Wireframe) {
            non_car->collision_info->shape = non_car->collision_info->shape->common.next;
        }
        for (object = non_car->collision_info->child; object != NULL; object = next) {
            PipeSingleNonCar((tU16)((tNon_car_spec*)object->actor->type_data)->car_ID, object->actor);
            next = object->next;
            PhysicsRemoveObject(object);
            PhysicsAddObject(pCar_spec->collision_info, object);
        }
        PipeSingleNonCar((tU16)non_car->car_ID, crush_spec->actor);
        RemoveNonCar(non_car);
    }
    while (crush_spec->model_actor->children != NULL) {
        actor = crush_spec->model_actor->children;
        PipeSingleRelink(NULL, actor);
        BrActorRemove(actor);
        PipeSingleRelink(pCar_spec->car_model_actor, actor);
        BrActorAdd(pCar_spec->car_model_actor, actor);
    }
    for (i = 0; i < crush_spec->field_0x494; i++) {
        PipeSingleRelink(pCar_spec->car_model_actor, crush_spec->field_0x498[i]);
        BrActorAdd(pCar_spec->car_model_actor, crush_spec->field_0x498[i]);
    }
    crush_spec->field_0x494 = 0;
    user_crush = pCar_spec->car_model_actor->user;
    for (i = 0; i < pCar_spec->count_detail_levels; i++) {
        if (user_crush->models[i] != NULL) {
            BrModelFree(BrModelRemove(user_crush->models[i]));
            user_crush->models[i] = crush_spec->field_0x4c4[i];
        }
    }
    pCar_spec->car_model_actor->model = user_crush->models[0];
    BrModelFree(BrModelRemove(crush_spec->model_actor->model));
    PipeSingleRelink(NULL, crush_spec->actor);
    BrActorRemove(crush_spec->actor);
    DRActorEnumRecurse(pCar_spec->car_model_actor, MakeCarModelsMaterialsSingleSided, pCar_spec);
    last_shape = NULL;
    for (i = 0; i < crush_spec->count_shapes; i++) {
        if (!crush_spec->field_0x4[i].field_0x8) {
            if (last_shape != NULL) {
                last_shape->common.next = (tPhysics_shape*)crush_spec->field_0x4[i].field_0x0;
            } else {
                pCar_spec->collision_info->shape = (tPhysics_shape*)crush_spec->field_0x4[i].field_0x0;
            }
            last_shape = (tPhysics_shape*)crush_spec->field_0x4[i].field_0x0;
        }
    }
    if (last_shape != NULL) {
        last_shape->common.next = NULL;
    }
    UpdateCollisionObject(pCar_spec->collision_info);
    pCar_spec->collision_info->bb2.min.v[1] = GetCarOverallBoundsMinY(pCar_spec);
    pCar_spec->number_of_wheels_on_ground = 0;
    RestoreVitalBitsOfObject(pCar_spec->collision_info, &crush_spec->field_0x4d4);
    pCar_spec->collision_info->box_face_ref = gFace_num__car - 2;
    SetCarSuspGiveAndHeight(pCar_spec, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    pCar_spec->car_crush_spec->field_0x28 = 1;
    pCar_spec->field_0x18c8 = 0;
    crush_spec->field_0x4b8 = 0;
    if (gProgram_state.racing) {
        DRS3StartSound3D(gCar_outlet, 5252,
            &pCar_spec->collision_info->actor->t.t.translate.t, &gZero_v__car,
            1, 255, IRandomBetween(S3_FIXED_INT(0.875f), S3_FIXED_INT(1.125f)), S3_FIXED_INT(1));
    }
    if (pCar_spec != NULL && pCar_spec->driver == eDriver_local_human) {
        SpendCredits(2000);
        sprintf(s, "%s %d", "REPAIR COST", 2000);
        NewTextHeadupSlot(4, 0, 1500, -4, s);
    }
    PipeSingleSplitWeld((tU16)pCar_spec->car_ID, &crush_spec->field_0x548, 0);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0043bca0
// FUNCTION: CARMA2_SW 0x0043bcf0
// FUNCTION: CARMA2_CHEAT 0x0043bee0
void C2_HOOK_FASTCALL ARCompressCrush(tCompressed_vector3* pDirection, tU16* pDest, br_model* pModel, const br_vector3* pVector, const float* pValues) {
    float length;
    br_vector3 direction;
    tU16 i;

    length = BrVector3Length(pVector);
    BrVector3Set(&direction, pVector->v[0] / length, pVector->v[1] / length, pVector->v[2] / length);
    CompressVector3(pDirection, &direction, -1.0f, 1.0f);
    for (i = 0; i < pModel->nvertices; i++) {
        pDest[i] = DRScalarToU16(pValues[i] * length, 0.0f, 10.0f);
    }
}

// FUNCTION: CARMA2_HW 0x0043bd70
// FUNCTION: CARMA2_SW 0x0043bdc0
// FUNCTION: CARMA2_CHEAT 0x0043bfb0
void C2_HOOK_FASTCALL ARApplyCrush(br_model* pModel, const tCompressed_vector3* pDirection, const tU16* pValues) {
    br_vector3 direction;
    br_vector3 delta;
    float scale;
    int i;

    ExpandVector3(&direction, pDirection, -1.0f, 1.0f);
    for (i = 0; i < pModel->nvertices; i++) {
        if (pValues[i] != 0) {
            scale = DRU16ToScalar(pValues[i], 0.0f, 10.0f);
            BrVector3Set(&delta, direction.v[0] * scale, direction.v[1] * scale, direction.v[2] * scale);
            BrVector3Accumulate(&pModel->vertices[i].p, &delta);
        }
    }
    SetModelForUpdate(pModel);
}

// FUNCTION: CARMA2_HW 0x0043be50
// FUNCTION: CARMA2_SW 0x0043bea0
// FUNCTION: CARMA2_CHEAT 0x0043c0a0
void C2_HOOK_FASTCALL ARUndoCrush(br_model* pModel, const tCompressed_vector3* pDirection, const tU16* pValues) {
    br_vector3 direction;
    br_vector3 delta;
    float scale;
    int i;

    ExpandVector3(&direction, pDirection, -1.0f, 1.0f);
    for (i = 0; i < pModel->nvertices; i++) {
        if (pValues[i] != 0) {
            scale = DRU16ToScalar(pValues[i], 0.0f, 10.0f);
            BrVector3Scale(&delta, &direction, -scale);
            BrVector3Accumulate(&pModel->vertices[i].p, &delta);
        }
    }
    SetModelForUpdate(pModel);
}

// FUNCTION: CARMA2_HW 0x0043bf30
// FUNCTION: CARMA2_SW 0x0043bf80
// FUNCTION: CARMA2_CHEAT 0x0043c180
void C2_HOOK_FASTCALL ARCompressModelMash(tCompressed_vector3* pDest, br_model* pModel, br_vector3* pSrc) {
    tU16 i;

    for (i = 0; i < pModel->nvertices; i++) {
        CompressVector3(&pDest[i], &pSrc[i], -10.0f, 10.0f);
    }
}

// FUNCTION: CARMA2_HW 0x0043bf80
// FUNCTION: CARMA2_SW 0x0043bfd0
// FUNCTION: CARMA2_CHEAT 0x0043c1d0
void C2_HOOK_FASTCALL ARApplyModelMash(br_model* pModel, tCompressed_vector3* pSrc) {
    tU16 i;
    br_vector3 delta;

    for (i = 0; i < pModel->nvertices; i++) {
        ExpandVector3(&delta, &pSrc[i], -10.0f, 10.0f);
        BrVector3Accumulate(&pModel->vertices[i].p, &delta);
    }
    SetModelForUpdate(pModel);
}

// FUNCTION: CARMA2_HW 0x0043c030
// FUNCTION: CARMA2_SW 0x0043c080
// FUNCTION: CARMA2_CHEAT 0x0043c280
void C2_HOOK_FASTCALL ARUndoModelMash(br_model* pModel, tCompressed_vector3* pSrc) {
    tU16 i;
    br_vector3 delta;

    for (i = 0; i < pModel->nvertices; i++) {
        ExpandVector3(&delta, &pSrc[i], -10.0f, 10.0f);
        BrVector3Sub(&pModel->vertices[i].p, &pModel->vertices[i].p, &delta);
    }
    SetModelForUpdate(pModel);
}

// FUNCTION: CARMA2_HW 0x0043c0e0
// FUNCTION: CARMA2_SW 0x0043c130
// FUNCTION: CARMA2_CHEAT 0x0043c330
void C2_HOOK_FASTCALL ARApplyFlap(br_actor* pActor, br_angle pAngle) {
    tUser_crush_data* user;
    tUser_crush_data* parent_user;
    br_model* parent_model;
    tCar_crush_flap_data* flap;
    const br_vector3* hinge;
    br_vector3 axis;
    br_vector3 neg;

    user = pActor->user;
    if (user == NULL || user->crush_data == NULL) {
        return;
    }
    flap = user->crush_data->flap_data;
    if (flap == NULL) {
        return;
    }
    flap->field_0x4 = (tU16)(flap->field_0x4 + pAngle);
    hinge = &user->models[0]->vertices[flap->hinge0].p;
    BrVector3Sub(&axis, &user->models[0]->vertices[flap->hinge1].p, hinge);
    BrVector3Normalise(&axis, &axis);
    BrVector3Negate(&neg, hinge);
    BrMatrix34Translate(&pActor->t.t.mat, neg.v[0], neg.v[1], neg.v[2]);
    BrMatrix34PostRotate(&pActor->t.t.mat, flap->field_0x4, &axis);
    parent_user = (tUser_crush_data*)pActor->parent->user;
    parent_model = parent_user->models[0];
    BrMatrix34PostTranslate(&pActor->t.t.mat,
        parent_model->vertices[flap->field_0xc].p.v[0],
        parent_model->vertices[flap->field_0xc].p.v[1],
        parent_model->vertices[flap->field_0xc].p.v[2]);
}

// FUNCTION: CARMA2_HW 0x0043c240
// FUNCTION: CARMA2_SW 0x0043c290
// FUNCTION: CARMA2_CHEAT 0x0043c490
void C2_HOOK_FASTCALL ARApplySplitWeld(tCar_spec* pCar, const br_vector4* pPlane) {
    tCar_crush_spec* car_crush;
    tUser_crush_data* user_crush;
    br_model** split_models;
    br_model* dummy;
    br_model* temp;
    br_vector4 plane;
    int i;

    BrVector4Copy(&plane, pPlane);
    car_crush = pCar->car_crush_spec;
    user_crush = pCar->car_model_actor->user;
    split_models = car_crush->field_0x4c4;
    plane.v[3] -= plane.v[0] * pCar->car_model_actor->t.t.mat.m[3][0] + plane.v[1] * pCar->car_model_actor->t.t.mat.m[3][1] + plane.v[2] * pCar->car_model_actor->t.t.mat.m[3][2];
    SplitModel(user_crush->models[0], &split_models[0], &car_crush->model_actor->model, &plane, 0);
    for (i = 1; i < pCar->count_detail_levels; i++) {
        if (user_crush->models[i] != NULL) {
            SplitModel(user_crush->models[i], &split_models[i], &dummy, &plane, 1);
        }
    }
    for (i = 0; i < pCar->count_detail_levels; i++) {
        temp = user_crush->models[i];
        user_crush->models[i] = split_models[i];
        split_models[i] = temp;
    }
    pCar->car_model_actor->model = user_crush->models[0];
    DRActorEnumRecurse(pCar->car_model_actor, MakeCarModelsMaterialsDoubleSided, pCar);
    MakeModelMaterialsDoubleSided(car_crush->model_actor->model);
}

// FUNCTION: CARMA2_HW 0x0043c3d0
// FUNCTION: CARMA2_SW 0x0043c420
// FUNCTION: CARMA2_CHEAT 0x0043c620
void C2_HOOK_FASTCALL ARUndoSplitWeld(tCar_spec* pCar) {
    tCar_crush_spec* car_crush;
    tUser_crush_data* user_crush;
    int i;

    car_crush = pCar->car_crush_spec;
    user_crush = pCar->car_model_actor->user;
    for (i = 0; i < pCar->count_detail_levels; i++) {
        if (user_crush->models[i] != NULL) {
            BrModelFree(BrModelRemove(user_crush->models[i]));
            user_crush->models[i] = car_crush->field_0x4c4[i];
        }
    }
    pCar->car_model_actor->model = user_crush->models[0];
    BrModelFree(BrModelRemove(car_crush->model_actor->model));
    DRActorEnumRecurse(pCar->car_model_actor, MakeCarModelsMaterialsSingleSided, pCar);
}

// FUNCTION: CARMA2_HW 0x0043c480
// FUNCTION: CARMA2_SW 0x0043c4d0
// FUNCTION: CARMA2_CHEAT 0x0043c6d0
void C2_HOOK_FASTCALL ReceivedCrush(tNet_message_chunk* pContents) {
    tCar_spec* car;
    tCar_crush crush;

    car = NetCarFromPlayerID(pContents->car_crush.car_id);
    if (car == NULL || gNet_mode == eNet_mode_host || car->active || gArrow_mode) {
        return;
    }
    ExpandCrush(&crush, &pContents->car_crush.car_crush);
    CrushCar(car, car->car_master_actor, &crush);
}

// FUNCTION: CARMA2_HW 0x0043cac0
// FUNCTION: CARMA2_SW 0x0043cb10
// FUNCTION: CARMA2_CHEAT 0x0043cd20
intptr_t C2_HOOK_CDECL FindBitWithID(br_actor* pActor, void* pContext) {
    tFindBitWithID_context* context;
    tUser_crush_data* user_crush;

    context = pContext;
    user_crush = pActor->user;
    if (user_crush != NULL && user_crush->crush_data != NULL && user_crush->crush_data->id == context->id) {
        context->actor = pActor;
        return 1;
    } else {
        return 0;
    }
}

inline br_actor* C2_HOOK_FASTCALL AttachedBitFromID(tCar_spec* pCar, tU8 pID) {
    tFindBitWithID_context context;

    context.id = pID;
    context.actor = NULL;
    if (DRActorEnumRecurse(pCar->car_model_actor, FindBitWithID, &context) != 0) {
        return context.actor;
    } else {
        return NULL;
    }
}

// FUNCTION: CARMA2_HW 0x0043c940
// FUNCTION: CARMA2_SW 0x0043c990
// FUNCTION: CARMA2_CHEAT 0x0043cba0
void C2_HOOK_FASTCALL ReceivedSemiDetachBit(tNet_message_chunk* pContents) {
    tCar_spec* car;
    br_actor* actor;
    int i;

    if (gCount_net_crush_semi_detach_bit_list == REC2_ASIZE(gNet_crush_semi_detach_bit_list)) {
        return;
    }
    car = NetCarFromPlayerID(pContents->semi_detach_bit.player);
    if (car == NULL) {
        return;
    }
    actor = AttachedBitFromID(car, pContents->semi_detach_bit.id);
    if (actor == NULL) {
        return;
    }
    for (i = 0; i < gCount_net_crush_semi_detach_bit_list; i++) {
        if (gNet_crush_semi_detach_bit_list[i].actor == actor) {
            return;
        }
    }
    gNet_crush_semi_detach_bit_list[gCount_net_crush_semi_detach_bit_list].car = car;
    gNet_crush_semi_detach_bit_list[gCount_net_crush_semi_detach_bit_list].actor = actor;
    gNet_crush_semi_detach_bit_list[gCount_net_crush_semi_detach_bit_list].time = pContents->semi_detach_bit.time;
    ExpandVector3(&gNet_crush_semi_detach_bit_list[gCount_net_crush_semi_detach_bit_list].point_1, &pContents->semi_detach_bit.point_1, -10.0f, 10.0f);
    ExpandVector3(&gNet_crush_semi_detach_bit_list[gCount_net_crush_semi_detach_bit_list].bounds.min, &pContents->semi_detach_bit.bounds_min, -10.0f, 10.0f);
    ExpandVector3(&gNet_crush_semi_detach_bit_list[gCount_net_crush_semi_detach_bit_list].bounds.max, &pContents->semi_detach_bit.bounds_max, -10.0f, 10.0f);
    ExpandVector3(&gNet_crush_semi_detach_bit_list[gCount_net_crush_semi_detach_bit_list].point_2, &pContents->semi_detach_bit.point_2, -10.0f, 10.0f);
    ExpandVector3(&gNet_crush_semi_detach_bit_list[gCount_net_crush_semi_detach_bit_list].point_3, &pContents->semi_detach_bit.point_3, -10.0f, 10.0f);
    gNet_crush_semi_detach_bit_list[gCount_net_crush_semi_detach_bit_list].value = DRU16ToScalar(pContents->semi_detach_bit.value, 0.0f, 40.0f);
    gCount_net_crush_semi_detach_bit_list += 1;
}

// FUNCTION: CARMA2_HW 0x0043caf0
// FUNCTION: CARMA2_SW 0x0043cb40
// FUNCTION: CARMA2_CHEAT 0x0043cd50
void C2_HOOK_FASTCALL ReceivedDetachBit(tNet_message_chunk* pContents) {
    tCar_spec* car;
    br_actor* actor;
    int i;

    if (gCount_net_crush_detach_list == REC2_ASIZE(gNet_crush_detach_list)) {
        return;
    }
    car = NetCarFromPlayerID(pContents->detach_bit.player);
    if (car == NULL) {
        return;
    }
    actor = AttachedBitFromID(car, pContents->detach_bit.id);
    if (actor == NULL) {
        return;
    }
    for (i = 0; i < gCount_net_crush_detach_list; i++) {
        if (gNet_crush_detach_list[i].actor == actor) {
            return;
        }
    }
    gNet_crush_detach_list[gCount_net_crush_detach_list].car = car;
    gNet_crush_detach_list[gCount_net_crush_detach_list].actor = actor;
    gNet_crush_detach_list[gCount_net_crush_detach_list].time = pContents->detach_bit.time;
    ExpandVector3(&gNet_crush_detach_list[gCount_net_crush_detach_list].bounds.min, &pContents->detach_bit.bounds_min, -10.0f, 10.0f);
    ExpandVector3(&gNet_crush_detach_list[gCount_net_crush_detach_list].bounds.max, &pContents->detach_bit.bounds_max, -10.0f, 10.0f);
    gCount_net_crush_detach_list += 1;
}

inline tPhysics_object* C2_HOOK_FASTCALL SemiDetachedBitObjectFromID(tCar_spec* pCar, tU8 pID) {
    tCar_crush_spec* crush_spec;
    tPhysics_object* object;
    int i;

    crush_spec = pCar->car_crush_spec;
    if (crush_spec != NULL) {
        for (i = 0; i < crush_spec->field_0x270; i++) {
            object = crush_spec->field_0x274[i].field_0x8;
            if (object->uid == pID) {
                return object;
            }
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x0043cbd0
// FUNCTION: CARMA2_SW 0x0043cc20
// FUNCTION: CARMA2_CHEAT 0x0043ce30
void C2_HOOK_FASTCALL ReceivedFullyDetachBit(tNet_message_chunk* pContents) {
    tCar_spec* car;
    tPhysics_object* object;
    br_actor* actor;
    int i;
    int unused;
    br_vector3 p1;
    br_vector3 p2;
    br_vector3 p3;
    br_bounds3 bounds;

    if (gCount_net_crush_full_detach_bit_list == REC2_ASIZE(gNet_crush_full_detach_bit_list)) {
        return;
    }
    car = NetCarFromPlayerID(pContents->fully_detach_bit.player);
    if (car == NULL) {
        return;
    }
    object = SemiDetachedBitObjectFromID(car, pContents->fully_detach_bit.id);
    if (object == NULL) {
        actor = AttachedBitFromID(car, pContents->fully_detach_bit.id);
        if (actor == NULL) {
            return;
        }
        ExpandVector3(&p1, &pContents->fully_detach_bit.point_1, -10.0f, 10.0f);
        ExpandVector3(&p2, &pContents->fully_detach_bit.point_2, -10.0f, 10.0f);
        ExpandVector3(&p3, &pContents->fully_detach_bit.point_3, -10.0f, 10.0f);
        ExpandVector3(&bounds.min, &pContents->fully_detach_bit.bounds_min, -10.0f, 10.0f);
        ExpandVector3(&bounds.max, &pContents->fully_detach_bit.bounds_max, -10.0f, 10.0f);
        object = SemiDetachBit(car, actor, 0.0f, &unused, &p1, &bounds, &p2, &p3);
        if (object == NULL) {
            return;
        }
    }
    for (i = 0; i < gCount_net_crush_full_detach_bit_list; i++) {
        if (gNet_crush_full_detach_bit_list[i].object == object) {
            return;
        }
    }
    gNet_crush_full_detach_bit_list[gCount_net_crush_full_detach_bit_list].car = car;
    gNet_crush_full_detach_bit_list[gCount_net_crush_full_detach_bit_list].object = object;
    gNet_crush_full_detach_bit_list[gCount_net_crush_full_detach_bit_list].time = pContents->fully_detach_bit.time;
    gCount_net_crush_full_detach_bit_list += 1;
}

inline br_actor* C2_HOOK_FASTCALL DetachedBitFromID(tCar_spec* pCar, tU8 pID) {
    tCar_crush_spec* crush_spec;
    int i;

    crush_spec = pCar->car_crush_spec;
    if (crush_spec != NULL) {
        for (i = 0; i < crush_spec->field_0x2b0; i++) {
            if (crush_spec->field_0x2b4[i].field_0x8->uid == pID) {
                return crush_spec->field_0x2b4[i].field_0x0;
            }
        }
    }
    return NULL;
}

inline br_actor* C2_HOOK_FASTCALL SemiDetachedBitFromID(tCar_spec* pCar, tU8 pID) {
    tCar_crush_spec* crush_spec;
    int i;

    crush_spec = pCar->car_crush_spec;
    if (crush_spec != NULL) {
        for (i = 0; i < crush_spec->field_0x270; i++) {
            if (crush_spec->field_0x274[i].field_0x8->uid == pID) {
                return crush_spec->field_0x274[i].field_0x0;
            }
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x0043cd60
// FUNCTION: CARMA2_SW 0x0043cdb0
// FUNCTION: CARMA2_CHEAT 0x0043cfc0
void C2_HOOK_FASTCALL ReceivedReAttachBit(tNet_message_chunk* pContents) {
    tCar_spec* car;
    br_actor* actor;
    int i;

    if (gCount_net_crush_reattach_bit_list == REC2_ASIZE(gNet_crush_reattach_bit_list)) {
        return;
    }
    car = NetCarFromPlayerID(pContents->reattach_bit.player);
    if (car == NULL) {
        return;
    }
    actor = DetachedBitFromID(car, pContents->reattach_bit.uid);
    if (actor == NULL) {
        actor = SemiDetachedBitFromID(car, pContents->reattach_bit.uid);
        if (actor == NULL) {
            return;
        }
    }
    for (i = 0; i < gCount_net_crush_reattach_bit_list; i++) {
        if (gNet_crush_reattach_bit_list[i].actor == actor) {
            return;
        }
    }
    gNet_crush_reattach_bit_list[gCount_net_crush_reattach_bit_list].car = car;
    gNet_crush_reattach_bit_list[gCount_net_crush_reattach_bit_list].actor = actor;
    gNet_crush_reattach_bit_list[gCount_net_crush_reattach_bit_list].time = pContents->reattach_bit.time;
    gCount_net_crush_reattach_bit_list += 1;
}

// FUNCTION: CARMA2_HW 0x0043ce60
// FUNCTION: CARMA2_SW 0x0043ceb0
// FUNCTION: CARMA2_CHEAT 0x0043d0c0
void C2_HOOK_FASTCALL ReceivedReAttachAllBits(tNet_message_chunk* pContents) {
    tCar_spec* car;

    if (gCount_net_crush_reattach_bit_list == REC2_ASIZE(gNet_crush_reattach_bit_list)) {
        return;
    }
    car = NetCarFromPlayerID(pContents->reattach_all_bits.player);
    if (car == NULL) {
        return;
    }
    gNet_crush_reattach_bit_list[gCount_net_crush_reattach_bit_list].car = car;
    gNet_crush_reattach_bit_list[gCount_net_crush_reattach_bit_list].actor = NULL;
    gNet_crush_reattach_bit_list[gCount_net_crush_reattach_bit_list].time = pContents->reattach_all_bits.time;
    gCount_net_crush_reattach_bit_list += 1;
}

// FUNCTION: CARMA2_HW 0x0043ceb0
// FUNCTION: CARMA2_SW 0x0043cf00
// FUNCTION: CARMA2_CHEAT 0x0043d110
void C2_HOOK_FASTCALL DoQueuedNetDetaching(void) {
    int i;
    int j;
    int new_count;
    int keep;
    int found;
    tCar_spec* car;
    tCar_crush_spec* car_crush;
    br_actor* actor;

    new_count = 0;
    for (i = 0; i < gCount_net_crush_semi_detach_bit_list; i++) {
        keep = 1;
        if (gNet_crush_semi_detach_bit_list[i].time <= gPHIL_last_physics_tick) {
            SemiDetachBit(gNet_crush_semi_detach_bit_list[i].car,
                gNet_crush_semi_detach_bit_list[i].actor,
                gNet_crush_semi_detach_bit_list[i].value,
                &keep,
                &gNet_crush_semi_detach_bit_list[i].point_1,
                &gNet_crush_semi_detach_bit_list[i].bounds,
                &gNet_crush_semi_detach_bit_list[i].point_2,
                &gNet_crush_semi_detach_bit_list[i].point_3);
        }
        if (keep) {
            if (new_count != i) {
                gNet_crush_semi_detach_bit_list[new_count] = gNet_crush_semi_detach_bit_list[i];
            }
            new_count++;
        }
    }
    gCount_net_crush_semi_detach_bit_list = new_count;

    new_count = 0;
    for (i = 0; i < gCount_net_crush_detach_list; i++) {
        if (gNet_crush_detach_list[i].time > gPHIL_last_physics_tick) {
            if (new_count != i) {
                gNet_crush_detach_list[new_count] = gNet_crush_detach_list[i];
            }
            new_count++;
        } else {
            DetachBit(gNet_crush_detach_list[i].car, gNet_crush_detach_list[i].actor, &gNet_crush_detach_list[i].bounds);
        }
    }
    gCount_net_crush_detach_list = new_count;

    new_count = 0;
    for (i = 0; i < gCount_net_crush_full_detach_bit_list; i++) {
        if (gNet_crush_full_detach_bit_list[i].time > gPHIL_last_physics_tick) {
            if (new_count != i) {
                gNet_crush_full_detach_bit_list[new_count] = gNet_crush_full_detach_bit_list[i];
            }
            new_count++;
        } else {
            FullyDetachBit(gNet_crush_full_detach_bit_list[i].car, gNet_crush_full_detach_bit_list[i].object);
            MungeDetachLists(gNet_crush_full_detach_bit_list[i].car->car_crush_spec);
        }
    }
    gCount_net_crush_full_detach_bit_list = new_count;

    new_count = 0;
    for (i = 0; i < gCount_net_crush_reattach_bit_list; i++) {
        if (gNet_crush_reattach_bit_list[i].time > gPHIL_last_physics_tick) {
            if (new_count != i) {
                gNet_crush_reattach_bit_list[new_count] = gNet_crush_reattach_bit_list[i];
            }
            new_count++;
        } else {
            car = gNet_crush_reattach_bit_list[i].car;
            actor = gNet_crush_reattach_bit_list[i].actor;
            found = 0;
            car_crush = car->car_crush_spec;
            if (actor == NULL) {
                for (j = 0; j < car_crush->field_0x2b0; j++) {
                    ReAttachBit(car, car_crush->field_0x2b4[j].field_0x4, car_crush->field_0x2b4[j].field_0x0, NULL);
                }
                car_crush->field_0x2b0 = 0;
                for (j = 0; j < car_crush->field_0x270; j++) {
                    ReAttachBit(car, car_crush->field_0x274[j].field_0x4, car_crush->field_0x274[j].field_0x0, car_crush->field_0x274[j].field_0x8);
                }
                car_crush->field_0x270 = 0;
            } else {
                for (j = 0; j < car_crush->field_0x2b0; j++) {
                    if (car_crush->field_0x2b4[j].field_0x0 == actor) {
                        ReAttachBit(car, car_crush->field_0x2b4[j].field_0x4, actor, NULL);
                        MungeDetachLists(car_crush);
                        found = 1;
                    }
                }
                if (!found) {
                    for (j = 0; j < car_crush->field_0x270; j++) {
                        if (car_crush->field_0x274[j].field_0x0 == actor) {
                            ReAttachBit(car, car_crush->field_0x274[j].field_0x4, actor, car_crush->field_0x274[j].field_0x8);
                            MungeDetachLists(car_crush);
                            break;
                        }
                    }
                }
            }
        }
    }
    gCount_net_crush_reattach_bit_list = new_count;
}

inline tCar_spec* C2_HOOK_FASTCALL DBNonCarOwner(tNon_car_spec* pNon_car) {
    tUser_crush_data* user;

    if (pNon_car->driver == eDriver_detached_bit && pNon_car->car_master_actor != NULL) {
        user = pNon_car->car_master_actor->user;
        if (user != NULL && user->crush_data != NULL && user->crush_data->detach_data != NULL) {
            return user->crush_data->detach_data->field_0x2c;
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x0043d1d0
// FUNCTION: CARMA2_SW 0x0043d220
// FUNCTION: CARMA2_CHEAT 0x0043d430
void C2_HOOK_FASTCALL SendDBNonCar(tNon_car_spec* pNon_car, tU32 pTime, tNet_game_player_info* pPlayer) {
    tNet_message* message;
    tNet_message_chunk* contents;
    tCar_spec* car;
    tNet_game_player_info* player;
    tUser_crush_data* user;
    int size;
    int contents_size;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_db_non_car, bounds_min, 0xa);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_db_non_car, time, 0x18);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_db_non_car, flags, 0x20);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNet_message_chunk_db_non_car, object_hierarchy, 0x22);

    message = NULL;
    size = GetHierarchyNetworkSize(pNon_car->collision_info);
    contents_size = size + offsetof(tNet_message_chunk_db_non_car, object_hierarchy);
    if (pPlayer == NULL) {
        if (pNon_car->collision_info->disable_move_rotate && (pNon_car->flags & 0x100000)) {
            message = NetBuildGuaranteedMessage(eNet_message_chunk_type_db_non_car, contents_size);
            contents = &message->contents;
            pNon_car->flags &= ~0x100000;
        } else {
            contents = NetStartBroadcastContents(eNet_message_chunk_type_db_non_car, contents_size);
        }
    } else {
        contents = NetGetToPlayerContents(eNet_message_chunk_type_db_non_car, contents_size, pPlayer->ID);
    }
    if (contents == NULL) {
        return;
    }
    contents->db_non_car.time = pTime;
    contents->db_non_car.flags = (pNon_car->car_master_actor->identifier[3] == '!') | (pNon_car->collision_info->disable_move_rotate << 1);
    if (GetHierarchyNetworkStuff(pNon_car->collision_info, contents->db_non_car.object_hierarchy, NET_OBJECT_HIERARCHY_DEFAULT_SIZE) != size) {
        FatalError(kFatalError_NetContentsTooBig_S, "in detached bit non_car object data");
    }
    car = DBNonCarOwner(pNon_car);
#ifdef REC2_CHEAT
    if (car == NULL) {
        PDFatalError("Can't find detached bit's owner");
    }
#endif
    player = NetPlayerFromCar(car);
#ifdef REC2_CHEAT
    if (player == NULL) {
        PDFatalError("Can't find player for detached bit's car");
    }
#endif
    contents->db_non_car.player = player->ID;
    user = pNon_car->car_master_actor->user;
    contents->db_non_car.id = user->crush_data->id;
    CompressVector3(&contents->db_non_car.bounds_min, &pNon_car->collision_info->bb1.min, -10.0f, 10.0f);
    CompressVector3(&contents->db_non_car.bounds_max, &pNon_car->collision_info->bb1.max, -10.0f, 10.0f);
    if (pPlayer == NULL) {
        if (message == NULL) {
            NetBroadcastContents(contents);
        } else {
            NetGuaranteedSendMessageToEverybody(gCurrent_net_game, message, NULL);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0043d340
// FUNCTION: CARMA2_SW 0x0043d390
// FUNCTION: CARMA2_CHEAT 0x0043d5c0
void C2_HOOK_FASTCALL ReceivedDBNonCar(tNet_message_chunk* pContents) {
    int i;
    int changed;
    tCar_spec* car;
    br_actor* actor;
    tPhysics_object* object;
    tNon_car_spec* non_car;
    tPhysics_object* non_car_object;
    tUser_crush_data* user;
    tCar_crush_detach_data* detach_data;
    br_bounds3 bounds;

    car = NetCarFromPlayerID(pContents->db_non_car.player);
    if (car == NULL) {
        return;
    }
    actor = DetachedBitFromID(car, pContents->db_non_car.id);
    if (actor == NULL) {
        object = SemiDetachedBitObjectFromID(car, pContents->db_non_car.id);
        if (object != NULL) {
            FullyDetachBit(car, object);
            MungeDetachLists(car->car_crush_spec);
            actor = object->actor;
        } else {
            actor = AttachedBitFromID(car, pContents->db_non_car.id);
            if (actor == NULL) {
                return;
            }
            ExpandVector3(&bounds.min, &pContents->db_non_car.bounds_min, -10.0f, 10.0f);
            ExpandVector3(&bounds.max, &pContents->db_non_car.bounds_max, -10.0f, 10.0f);
            if (DetachBit(car, actor, &bounds) == NULL) {
                return;
            }
        }
    }
    non_car = actor->type_data;
    if (non_car == NULL) {
        return;
    }
    non_car_object = non_car->collision_info;
    user = actor->user;
    if (user == NULL || user->crush_data == NULL) {
        return;
    }
    detach_data = user->crush_data->detach_data;
    if (detach_data == NULL) {
        return;
    }
    changed = 0;
    for (i = 0; i < 3; i++) {
        if (pContents->db_non_car.bounds_min.v[i] != detach_data->bounds_min.v[i]) {
            non_car_object->shape->common.bb.min.v[i] = DRU16ToScalar(pContents->db_non_car.bounds_min.v[i], -10.0f, 10.0f);
            changed = 1;
        }
        if (pContents->db_non_car.bounds_max.v[i] != detach_data->bounds_max.v[i]) {
            non_car_object->shape->common.bb.max.v[i] = DRU16ToScalar(pContents->db_non_car.bounds_max.v[i], -10.0f, 10.0f);
            changed = 1;
        }
    }
    if (changed) {
        UpdateCollisionObject(non_car_object);
    }
    if (!(pContents->db_non_car.flags & 0x2) && pContents->db_non_car.time != (tU32)-1) {
        memcpy(non_car->collision_info->field_0x294, pContents->db_non_car.object_hierarchy, GetNetworkDataSize(pContents->db_non_car.object_hierarchy));
        non_car->collision_info->message_time = pContents->db_non_car.time;
        non_car->collision_info->field_0x261 = eNet_message_chunk_type_db_non_car;
        non_car->collision_info->disable_move_rotate = 0;
    } else {
        WriteHierarchyNetworkStuff(pContents->db_non_car.object_hierarchy, non_car->collision_info, 2);
        non_car->collision_info->disable_move_rotate = 1;
    }
}

// FUNCTION: CARMA2_HW 0x0043d5b0
// FUNCTION: CARMA2_SW 0x0043d600
// FUNCTION: CARMA2_CHEAT 0x0043d830
void C2_HOOK_FASTCALL SendAllDBNonCars(tNet_game_player_info* pPlayer) {
    int i;

    for (i = 0; i < gNum_active_non_cars; i++) {
        if (gActive_non_car_list[i]->driver == eDriver_detached_bit) {
            SendDBNonCar(gActive_non_car_list[i], (tU32)-1, pPlayer);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0043d5f0
// FUNCTION: CARMA2_SW 0x0043d640
// FUNCTION: CARMA2_CHEAT 0x0043d870
void C2_HOOK_FASTCALL ReceivedDBNonCarPosition(tNet_message_chunk* pContents) {
    tCar_spec* car;
    br_actor* actor;

    car = NetCarFromPlayerID(pContents->db_non_car_position.player);
    if (car != NULL) {
        actor = DetachedBitFromID(car, pContents->db_non_car_position.id);
        if (actor != NULL && gNet_mode != eNet_mode_host) {
            BrMatrix34Copy(&actor->t.t.mat, &pContents->db_non_car_position.mat);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0043d670
// FUNCTION: CARMA2_SW 0x0043d6c0
// FUNCTION: CARMA2_CHEAT 0x0043d8f0
void C2_HOOK_FASTCALL ReceivedToggleFlaps(tNet_message_chunk* pContents) {
    tCar_spec* car;

    car = NetCarFromPlayerID(pContents->toggle_doors.id);
    if (car != NULL) {
        PhysicsObjectRecurse(car->collision_info, ToggleFlapsCB, car);
    }
}

inline tCar_spec* C2_HOOK_FASTCALL SHNonCarOwner(tNon_car_spec* pNon_car) {

    if (pNon_car->car_master_actor != NULL) {
        return pNon_car->car_master_actor->user;
    } else {
        return NULL;
    }
}

// FUNCTION: CARMA2_HW 0x0043d690
// FUNCTION: CARMA2_SW 0x0043d6e0
// FUNCTION: CARMA2_CHEAT 0x0043d910
void C2_HOOK_FASTCALL SendSHNonCar(tNon_car_spec* pNon_car, tU32 pTime, tNet_game_player_info* pPlayer) {
    tNet_message* message;
    tNet_message_chunk* contents;
    tCar_spec* car;
    tNet_game_player_info* player;
    int size;
    int contents_size;

    message = NULL;
    size = GetHierarchyNetworkSize(pNon_car->collision_info);
    contents_size = size + offsetof(tNet_message_chunk_sh_non_car, object_hierarchy);
    if (pPlayer == NULL) {
        if (pNon_car->collision_info->disable_move_rotate && (pNon_car->flags & 0x100000)) {
            message = NetBuildGuaranteedMessage(eNet_message_chunk_type_sh_non_car, contents_size);
            contents = &message->contents;
            pNon_car->flags &= ~0x100000;
        } else {
            contents = NetStartBroadcastContents(eNet_message_chunk_type_sh_non_car, contents_size);
        }
    } else {
        contents = NetGetToPlayerContents(eNet_message_chunk_type_sh_non_car, contents_size, pPlayer->ID);
    }
    if (contents == NULL) {
        return;
    }
    car = SHNonCarOwner(pNon_car);
#ifdef REC2_CHEAT
    if (car == NULL) {
        PDFatalError("Can't find split half's owner");
    }
#endif
    player = NetPlayerFromCar(car);
#ifdef REC2_CHEAT
    if (player == NULL) {
        PDFatalError("Can't find player for split half's car");
    }
#endif
    contents->sh_non_car.player = player->ID;
    contents->sh_non_car.time = pTime;
    contents->sh_non_car.flags = pNon_car->collision_info->disable_move_rotate << 1;
    CompressPlane(&contents->sh_non_car.plane, &car->car_crush_spec->field_0x548);
    if (GetHierarchyNetworkStuff(pNon_car->collision_info, contents->sh_non_car.object_hierarchy, NET_OBJECT_HIERARCHY_DEFAULT_SIZE) != size) {
        FatalError(kFatalError_NetContentsTooBig_S, "in split half non_car object data");
    }
    if (pPlayer == NULL) {
        if (message == NULL) {
            NetBroadcastContents(contents);
        } else {
            NetGuaranteedSendMessageToEverybody(gCurrent_net_game, message, NULL);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0043d7d0
// FUNCTION: CARMA2_SW 0x0043d820
// FUNCTION: CARMA2_CHEAT 0x0043da80
void C2_HOOK_FASTCALL SendAllSHNonCars(tNet_game_player_info* pPlayer) {
    int i;

    for (i = 0; i < gNum_active_non_cars; i++) {
        if (gActive_non_car_list[i]->driver == eDriver_split_car) {
            SendSHNonCar(gActive_non_car_list[i], (tU32)-1, pPlayer);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0043d810
// FUNCTION: CARMA2_SW 0x0043d860
// FUNCTION: CARMA2_CHEAT 0x0043dac0
void C2_HOOK_FASTCALL ReceivedSHNonCar(tNet_message_chunk* pContents) {
    tCar_spec* car;
    tNon_car_spec* non_car;
    br_vector4 plane;

    car = NetCarFromPlayerID(pContents->sh_non_car.player);
    if (car == NULL) {
        return;
    }
    if (!car->car_crush_spec->field_0x4b8) {
        ExpandPlane(&plane, &pContents->sh_non_car.plane);
        SplitCar(car, (tSplit_info*)&plane, 0); /* FIXME: ExpandPlane writes the plane as a br_vector4 */
    }
    non_car = car->car_crush_spec->actor->type_data;
    if (non_car == NULL) {
        return;
    }
    if (!(pContents->sh_non_car.flags & 0x2) && pContents->sh_non_car.time != (tU32)-1) {
        memcpy(non_car->collision_info->field_0x294, pContents->sh_non_car.object_hierarchy, GetNetworkDataSize(pContents->sh_non_car.object_hierarchy));
        non_car->collision_info->message_time = pContents->sh_non_car.time;
        non_car->collision_info->field_0x261 = eNet_message_chunk_type_sh_non_car;
        non_car->collision_info->disable_move_rotate = 0;
    } else {
        WriteHierarchyNetworkStuff(pContents->sh_non_car.object_hierarchy, non_car->collision_info, 2);
        non_car->collision_info->disable_move_rotate = 1;
    }
}

// FUNCTION: CARMA2_HW 0x0043d900
// FUNCTION: CARMA2_SW 0x0043d950
// FUNCTION: CARMA2_CHEAT 0x0043dbb0
int C2_HOOK_FASTCALL GetNetShapeDataLengthFromShape(tCar_spec* pCar) {
    int i;
    int count;
    int length;
    tPhysics_shape* shape;

    C2_HOOK_BUG_ON(sizeof(tCompressed_vector3) != 6);

    if (pCar->car_crush_spec->field_0x4b8) {
        length = sizeof(tU8);
        for (shape = pCar->collision_info->shape; shape != NULL; shape = shape->common.next) {
            if (shape->common.type == kCollisionShapeType_Polyhedron || shape->common.type == kCollisionShapeType_Wireframe_Polyhedron) {
                length += sizeof(tU8) + shape->polyhedron.polyhedron.count_points * sizeof(tCompressed_vector3);
            }
        }
        return length;
    } else {
        count = 0;
        for (i = 0; i < pCar->car_crush_spec->count_shapes; i++) {
            count += pCar->car_crush_spec->field_0x4[i].count_points;
        }
        return sizeof(tU8) + count * sizeof(tCompressed_vector3);
    }
}

// FUNCTION: CARMA2_HW 0x0043d960
// FUNCTION: CARMA2_SW 0x0043d9b0
// FUNCTION: CARMA2_CHEAT 0x0043dc10
int C2_HOOK_FASTCALL GetNetShapeDataLengthFromData(tU8* pData) {
    tU8 count_points;
    int count_packets;
    int total_size;
    int i;

    count_points = *pData++;
    if (count_points <= 4) {
        count_packets = count_points;
        total_size = 1;
        for (i = 0; i < count_packets; i++) {
            count_points = *pData;
            total_size += 1 + count_points * sizeof(tCompressed_vector3);
            pData += 1 + count_points * sizeof(tCompressed_vector3);
        }
        return total_size;
    } else {
        return count_points * 6 + 1;
    }
}

// FUNCTION: CARMA2_HW 0x0043d9c0
// FUNCTION: CARMA2_SW 0x0043da10
// FUNCTION: CARMA2_CHEAT 0x0043dc70
void C2_HOOK_FASTCALL EncodeNetShapeData(tU8* pData, tCar_spec* pCar) {
    int i;
    int j;
    int count;
    tCar_crush_shape_info* shape_info;
    tPhysics_shape* shape;
    br_vector3* point;

    C2_HOOK_BUG_ON(sizeof(tCompressed_vector3) != 6);

    if (pCar->car_crush_spec->field_0x4b8) {
        count = 0;
        for (shape = pCar->collision_info->shape; shape != NULL; shape = shape->common.next) {
            if (shape->common.type == kCollisionShapeType_Polyhedron || shape->common.type == kCollisionShapeType_Wireframe_Polyhedron) {
                count++;
            }
        }
        *pData++ = (tU8)count;
        for (shape = pCar->collision_info->shape; shape != NULL; shape = shape->common.next) {
            if (shape->common.type == kCollisionShapeType_Polyhedron || shape->common.type == kCollisionShapeType_Wireframe_Polyhedron) {
                *pData = (tU8)shape->polyhedron.polyhedron.count_points;
                pData++;
                for (j = 0; j < shape->polyhedron.polyhedron.count_points; j++) {
                    point = shape->polyhedron.polyhedron.points;
                    point += j;
                    CompressVector3((tCompressed_vector3*)pData, point, -2.5f, 2.5f);
                    pData += sizeof(tCompressed_vector3);
                }
            }
        }
    } else {
        count = 0;
        for (i = 0; i < pCar->car_crush_spec->count_shapes; i++) {
            count += pCar->car_crush_spec->field_0x4[i].count_points;
        }
        *pData++ = (tU8)count;
        for (i = 0; i < pCar->car_crush_spec->count_shapes; i++) {
            shape_info = &pCar->car_crush_spec->field_0x4[i];
            for (j = 0; j < shape_info->count_points; j++) {
                CompressVector3((tCompressed_vector3*)pData, &shape_info->field_0x18[j].field_0xc, -2.5f, 2.5f);
                pData += sizeof(tCompressed_vector3);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x0043db00
// FUNCTION: CARMA2_SW 0x0043db50
// FUNCTION: CARMA2_CHEAT 0x0043ddb0
void C2_HOOK_FASTCALL DecodeNetShapeData(tCar_spec* pCar, tU8* pData) {
    int i;
    int j;
    int count;
    tCar_crush_shape_info* shape_info;
    tPhysics_shape* shape;

    if (pCar->car_crush_spec->field_0x4b8) {
        count = *pData++;
        for (shape = pCar->collision_info->shape; shape != NULL && count > 0; shape = shape->common.next) {
            if (shape->common.type == kCollisionShapeType_Polyhedron || shape->common.type == kCollisionShapeType_Wireframe_Polyhedron) {
                shape->polyhedron.polyhedron.count_points = *pData++;
                for (j = 0; j < shape->polyhedron.polyhedron.count_points; j++) {
                    ExpandVector3(&shape->polyhedron.polyhedron.points[j], (tCompressed_vector3*)pData, -2.5f, 2.5f);
                    pData += sizeof(tCompressed_vector3);
                }
                count--;
            }
        }
    } else {
        pData++;
        for (i = 0; i < pCar->car_crush_spec->count_shapes; i++) {
            shape_info = &pCar->car_crush_spec->field_0x4[i];
            for (j = 0; j < shape_info->count_points; j++) {
                ExpandVector3(&shape_info->field_0x18[j].field_0x18, (tCompressed_vector3*)pData, -2.5f, 2.5f);
                pData += sizeof(tCompressed_vector3);
                BrVector3Copy(&shape_info->field_0x18[j].field_0xc, &shape_info->field_0x18[j].field_0x18);
                BrVector3Copy(&shape_info->field_0x0->polyhedron.points[j], &shape_info->field_0x18[j].field_0xc);
            }
            FillInShape((tPhysics_shape*)shape_info->field_0x0);
        }
    }
    UpdateCollisionObject(pCar->collision_info);
    pCar->collision_info->bb2.min.v[1] = GetCarOverallBoundsMinY(pCar);
    pCar->car_crush_spec->field_0x26 = pCar->collision_info->field_0x290;
    pCar->car_crush_spec->field_0x24 = pCar->car_crush_spec->field_0x26;
    pCar->car_crush_spec->expand_bounding_box = 0;
}

// FUNCTION: CARMA2_HW 0x0043dce0
// FUNCTION: CARMA2_SW 0x0043dd30
// FUNCTION: CARMA2_CHEAT 0x0043df90
void C2_HOOK_FASTCALL CopyBendInMessage(tCar_spec* pCar) {
    br_vector3 pos;
    tPhysics_object* object;
    int positive;
    int same_z;
    int same_angle;
    br_angle angle_x;
    br_angle angle_y;
    br_angle angle_z;
    br_scalar z;
    tCar_crush_spec* crush;

    crush = pCar->car_crush_spec;
    if (crush->field_0x144) {
        object = pCar->collision_info;
        if (((object->field_0x481 & 0x1) && crush->field_0x154.field_0x20 == crush->bend_z_min)
                || (!(object->field_0x481 & 0x1) && crush->field_0x154.field_0x20 == crush->bend_z_max)) {
            same_z = 1;
        } else {
            same_z = 0;
        }
        if (((object->field_0x481 & 0x2) && crush->field_0x154.field_0x3c[0] == object->field_0x482)
                || ((object->field_0x481 & 0x4) && crush->field_0x154.field_0x3c[1] == object->field_0x482)
                || ((object->field_0x481 & 0x8) && object->field_0x482 == crush->field_0x154.field_0x3c[2])) {
            same_angle = 1;
        } else {
            same_angle = 0;
        }
        if (same_z & same_angle) {
            return;
        }
        CompletelyUnBendCar(pCar);
    }
    angle_x = 0;
    angle_y = 0;
    angle_z = 0;
    BrVector3Set(&pos, 0.0f, 0.0f, 0.0f);
    object = pCar->collision_info;
    if (object->field_0x481 & 0x1) {
        pos.v[2] = crush->bend_z_min;
        positive = 1;
        z = object->bb1.max.v[2];
    } else {
        pos.v[2] = crush->bend_z_max;
        z = object->bb1.min.v[2];
        positive = 0;
    }
    switch (pCar->collision_info->field_0x481 >> 1) {
    case 1:
        angle_x = pCar->collision_info->field_0x482;
        if ((angle_x < 0x7ff8 && positive) || (angle_x > 0x7ff8 && !positive)) {
            pos.v[1] = object->bb1.min.v[1];
        } else {
            pos.v[1] = object->bb1.max.v[1];
        }
        break;
    case 2:
        angle_y = pCar->collision_info->field_0x482;
        if ((angle_y > 0x7ff8 && positive) || (angle_y < 0x7ff8 && !positive)) {
            pos.v[0] = object->bb1.min.v[0];
        } else {
            pos.v[0] = object->bb1.max.v[0];
        }
        break;
    case 4:
        angle_z = pCar->collision_info->field_0x482;
        pos.v[0] = (object->bb1.max.v[0] + object->bb1.min.v[0]) * 0.5f;
        pos.v[1] = (object->bb1.min.v[1] + object->bb1.max.v[1]) * 0.5f;
        break;
    }
    BendCar(pCar, angle_x, angle_y, angle_z, &pos, z, 0);
}

inline int C2_HOOK_FASTCALL Vector4Equal(const br_vector4* pV1, const br_vector4* pV2) {

    if (pV1->v[0] == pV2->v[0] && pV1->v[1] == pV2->v[1] && pV1->v[2] == pV2->v[2] && pV1->v[3] == pV2->v[3]) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0043deb0
// FUNCTION: CARMA2_SW 0x0043df00
// FUNCTION: CARMA2_CHEAT 0x0043e160
void C2_HOOK_FASTCALL CompressPlane(tCompressed_vector4* pDest, const br_vector4* pSrc) {

    CompressVector3((tCompressed_vector3*)pDest, (const br_vector3*)pSrc, -1.0f, 1.0f);
    pDest->v[3] = DRScalarToU16(pSrc->v[3], -2.5f, 2.5f);
}

// FUNCTION: CARMA2_HW 0x0043dee0
// FUNCTION: CARMA2_SW 0x0043df30
// FUNCTION: CARMA2_CHEAT 0x0043e190
void C2_HOOK_FASTCALL ExpandPlane(br_vector4* pDest, const tCompressed_vector4* pSrc) {

    ExpandVector3((br_vector3*)pDest, (const tCompressed_vector3*)pSrc, -1.0f, 1.0f);
    pDest->v[3] = DRU16ToScalar(pSrc->v[3], -2.5f, 2.5f);
}

// FUNCTION: CARMA2_HW 0x0043df10
// FUNCTION: CARMA2_SW 0x0043df60
// FUNCTION: CARMA2_CHEAT 0x0043e1c0
void C2_HOOK_FASTCALL CopySplitInMessage(tCar_spec* pCar) {
    tCar_crush_spec* crush;
    br_vector4 plane;

    crush = pCar->car_crush_spec;
    if (crush == NULL) {
        return;
    }
    ExpandPlane(&plane, &pCar->collision_info->field_0x484);
    if (crush->field_0x4b8) {
        if (Vector4Equal(&crush->field_0x548, &plane)) {
            return;
        }
        WeldCar(pCar);
    }
    SplitCar(pCar, (tSplit_info*)&plane, 0); /* FIXME: ExpandPlane writes the plane as a br_vector4 */
}

// FUNCTION: CARMA2_HW 0x0043dfd0
// FUNCTION: CARMA2_SW 0x0043e020
// FUNCTION: CARMA2_CHEAT 0x0043e280
void C2_HOOK_FASTCALL SetAllShapeStatusFlags(tCar_crush_network_shapes* pShapes) {
    int i;

    if (pShapes == NULL) {
        return;
    }
    for (i = 0; i < (int)REC2_ASIZE(pShapes->items); i++) {
        if (pShapes->items[i].network_id != 0) {
            pShapes->items[i].field_0x4 = 1;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00438e50
// FUNCTION: CARMA2_SW 0x00438e80
// FUNCTION: CARMA2_CHEAT 0x00439060
void C2_HOOK_FASTCALL TestBendCar(void) {
    // GLOBAL: CARMA2_HW 0x0067be8c
    // GLOBAL: CARMA2_SW 0x006765fc
    // GLOBAL: CARMA2_CHEAT 0x0068373c
    static int index = 0;
    br_vector3 pivot;

    switch (index % 5) {
    case 0:
        BrVector3Set(&pivot, 0.0f, gCar_to_view->collision_info->bb1.max.v[1], gCar_to_view->car_crush_spec->bend_z_min);
        BendCar(gCar_to_view, (br_angle)0xe002, 0, 0, &pivot, gCar_to_view->collision_info->bb1.max.v[2], 0);
        break;
    case 1:
        BrVector3Set(&pivot, 0.0f, gCar_to_view->collision_info->bb1.min.v[1], gCar_to_view->car_crush_spec->bend_z_min);
        BendCar(gCar_to_view, (br_angle)0x1ffe, 0, 0, &pivot, gCar_to_view->collision_info->bb1.max.v[2], 0);
        break;
    case 2:
        BrVector3Set(&pivot, gCar_to_view->collision_info->bb1.min.v[0], 0.0f, gCar_to_view->car_crush_spec->bend_z_min);
        BendCar(gCar_to_view, 0, (br_angle)0xe002, 0, &pivot, gCar_to_view->collision_info->bb1.max.v[2], 0);
        break;
    case 3:
        BrVector3Set(&pivot, gCar_to_view->collision_info->bb1.max.v[0], 0.0f, gCar_to_view->car_crush_spec->bend_z_min);
        BendCar(gCar_to_view, 0, (br_angle)0x1ffe, 0, &pivot, gCar_to_view->collision_info->bb1.max.v[2], 0);
        break;
    case 4:
        BrVector3Set(&pivot, (gCar_to_view->collision_info->bb1.max.v[0] + gCar_to_view->collision_info->bb1.min.v[0]) * 0.5f, (gCar_to_view->collision_info->bb1.max.v[1] + gCar_to_view->collision_info->bb1.min.v[1]) * 0.5f, gCar_to_view->car_crush_spec->bend_z_max);
        BendCar(gCar_to_view, 0, 0, (br_angle)0x1ffe, &pivot, gCar_to_view->collision_info->bb1.min.v[2], 0);
        break;
    }
    index++;
}

// FUNCTION: CARMA2_HW 0x00439000
// FUNCTION: CARMA2_SW 0x00439030
// FUNCTION: CARMA2_CHEAT 0x00439210
void C2_HOOK_FASTCALL FireSomeBitsOffViewedCar(void) {

    FireSomeBitsOffCar(gCar_to_view);
}

// FUNCTION: CARMA2_HW 0x00439500
// FUNCTION: CARMA2_SW 0x00439540
// FUNCTION: CARMA2_CHEAT 0x00439710
void C2_HOOK_FASTCALL RandomlyXZSplitViewedCar(void) {

    RandomlyXZSplitCar(gCar_to_view);
}
