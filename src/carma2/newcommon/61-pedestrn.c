/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "61-pedestrn.h"

#include "07-structur.h"
#include "08-loading1.h"
#include "10-loading2.h"
#include "15-displays.h"
#include "21-mainloop.h"
#include "22-replay.h"
#include "23-piping.h"
#include "27-powerup.h"
#include "28-world3.h"
#include "29-raycast.h"
#include "30-opponent.h"
#include "32-spark.h"
#include "41-utility.h"
#include "42-input.h"
#include "43-pratcam.h"
#include "49-physics.h"
#include "51-smash.h"
#include "52-errors.h"
#include "54-runtime.h"
#include "60-phil.h"
#include "61-pedestrn-phys.h"
#include "62-graphics3.h"
#include "63-loading3.h"
#include "69-sound.h"
#include "70-packfile.h"
#include "globvars.h"
#include "brender/brender.h"
#include "globvrkm.h"
#include "platform.h"
#include "rec2_macros.h"

#include "c2_math.h"
#include "c2_stdlib.h"
#include "c2_string.h"

#include <stdarg.h>

// GLOBAL: CARMA2_HW 0x006a0420
// GLOBAL: CARMA2_SW 0x0069a478
// GLOBAL: CARMA2_CHEAT 0x006a7f98
int gPed_count_limbed_actors;

// GLOBAL: CARMA2_HW 0x006a0424
// GLOBAL: CARMA2_SW 0x0069a47c
// GLOBAL: CARMA2_CHEAT 0x006a7f9c
br_actor* gLimbs_actor;

// GLOBAL: CARMA2_HW 0x00694468
// GLOBAL: CARMA2_SW 0x0068e4c0
// GLOBAL: CARMA2_CHEAT 0x0069bfe0
tSmashable_initial_position_spec gGiblet_initial_position;

// GLOBAL: CARMA2_HW 0x0069411c
// GLOBAL: CARMA2_SW 0x0068e174
// GLOBAL: CARMA2_CHEAT 0x0069bc94
float gGiblet_scrape_start;

// GLOBAL: CARMA2_HW 0x00694140
// GLOBAL: CARMA2_SW 0x0068e198
// GLOBAL: CARMA2_CHEAT 0x0069bcb8
tProximity_ray gProximity_rays[20] = { 0 };

// GLOBAL: CARMA2_HW 0x00694230
// GLOBAL: CARMA2_SW 0x0068e288
// GLOBAL: CARMA2_CHEAT 0x0069bda8
int gPed_animal_count = 0;

// GLOBAL: CARMA2_HW 0x00694234
// GLOBAL: CARMA2_SW 0x0068e28c
// GLOBAL: CARMA2_CHEAT 0x0069bdac
int gPed_severing_damage = 0;

// GLOBAL: CARMA2_HW 0x00694238
// GLOBAL: CARMA2_SW 0x0068e290
// GLOBAL: CARMA2_CHEAT 0x0069bdb0
tSlick_spec gPed_slick = { 0 };

// GLOBAL: CARMA2_HW 0x0069445c
// GLOBAL: CARMA2_SW 0x0068e4b4
// GLOBAL: CARMA2_CHEAT 0x0069bfd4
int gPed_spurting_period;

// GLOBAL: CARMA2_HW 0x00694460
// GLOBAL: CARMA2_SW 0x0068e4b8
// GLOBAL: CARMA2_CHEAT 0x0069bfd8
br_material* gPed_smear_material;

// GLOBAL: CARMA2_HW 0x00694478
// GLOBAL: CARMA2_SW 0x0068e4d0
// GLOBAL: CARMA2_CHEAT 0x0069bff0
tExplosion_animation gPed_explosion_small_blood_cloud;

// GLOBAL: CARMA2_HW 0x00694480
// GLOBAL: CARMA2_SW 0x0068e4d8
// GLOBAL: CARMA2_CHEAT 0x0069bff8
tExplosion_animation gPed_medium_blood_cloud;

// GLOBAL: CARMA2_HW 0x00694488
// GLOBAL: CARMA2_SW 0x0068e4e0
// GLOBAL: CARMA2_CHEAT 0x0069c000
tExplosion_animation gPed_large_blood_cloud;

// GLOBAL: CARMA2_HW 0x0069bc38
// GLOBAL: CARMA2_SW 0x00695c90
// GLOBAL: CARMA2_CHEAT 0x006a37b0
tMovement_spec gGiblet_initial_speed;

// GLOBAL: CARMA2_HW 0x006a0408
// GLOBAL: CARMA2_SW 0x0069a460
// GLOBAL: CARMA2_CHEAT 0x006a7f80
tShrapnel_time_info gGiblet_min_max_time;

// GLOBAL: CARMA2_HW 0x0069bc18
// GLOBAL: CARMA2_SW 0x00695c70
// GLOBAL: CARMA2_CHEAT 0x006a3790
int gGiblet_size_count;

// GLOBAL: CARMA2_HW 0x0058f2a8
// GLOBAL: CARMA2_SW 0x0058a2a8
// GLOBAL: CARMA2_CHEAT 0x005942a8
const br_vector3 gPed_x_unit_vector = { { 1.0f, 0.0f, 0.0f } };

// GLOBAL: CARMA2_HW 0x0058f2b8
// GLOBAL: CARMA2_SW 0x0058a2b8
// GLOBAL: CARMA2_CHEAT 0x005942b8
const br_vector3 gPed_y_unit_vector = { { 0.0f, 1.0f, 0.0f } };

// GLOBAL: CARMA2_HW 0x0058f2c8
// GLOBAL: CARMA2_SW 0x0058a2c8
// GLOBAL: CARMA2_CHEAT 0x005942c8
const br_vector3 gPed_z_unit_vector = { { 0.0f, 0.0f, 1.0f } };

// GLOBAL: CARMA2_HW 0x0065d7f0
// GLOBAL: CARMA2_SW 0x00658128
// GLOBAL: CARMA2_CHEAT 0x00664ea8
int gPed_move_fsm[118][7] = {
    {   0,  -2,   5,   6, 111,  31, 112 },
    {   0,   0,   5,   6, 111,  31, 112 },
    {   0,   1,   5,   6, 111,  31, 112 },
    {   0,   2,   5,   6, 111,  31, 112 },
    {   0,   2,   5,   6, 111,  31, 112 },
    {   0,   2,   2,   6, 111,  31, 112 },
    {   0,   2,   2,   6, 111,  31, 112 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,   2,   5,   6, 111,  31, 112 },
    {   0,  10,   5,   6, 111,  31, 112 },
    {   0,   2,   5,   6, 111,  31, 112 },
    {   0,  10,   5,   6, 111,  31, 112 },
    {   0,   1,   5,   6, 111,  31, 112 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   1,  -1,  -1,  -1,  -1,  -1,  -1 },
    {   1,  -1,  -1,  -1,  -1,  -1,  -1 },
    {   1,  -1,  -1,  -1,  -1,  -1,  -1 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   1,  -2,  50,  51, 111,  31, 112 },
    {   1,  30,  31,  31, 111,  31, 112 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   1,  -2,  50,  51, 111,  31, 112 },
    {   1,  40,  50,  51, 111,  31, 112 },
    {   1,  40,  50,  51, 111,  31, 112 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   1,  52,  50,  51, 111,  31, 112 },
    {   1,  52,  50,  51, 111,  31, 112 },
    {   1,  40,  50,  51, 111,  31, 112 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   1,  -1,  -1,  -1,  -1,  -1,  -1 },
    {   1,  -1,  -1,  -1,  -1,  -1,  -1 },
    {   1,  -1,  -1,  -1,  -1,  -1,  -1 },
    {   1,  -1,  -1,  -1,  -1,  -1,  -1 },
    {   1,  -1,  -1,  -1,  -1,  -1,  -1 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   1,  -1,  -1,  -1,  -1,  -1,  -1 },
    {   1,  72,  71,  71,  71,  71,  71 },
    {   1,  -2,  72,  72,  72,  72,  72 },
    {   1,  -1,  -1,  -1,  -1,  -1,  -1 },
    {   1,  -2,  74,  74,  74,  74,  74 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -2,  82,  83,  80,  80,  80 },
    {   0,  -2,  84,  85,  81,  81,  81 },
    {   0,  80,  82,  83,  80,  80,  80 },
    {   0,  80,  82,  83,  80,  80,  80 },
    {   0,  81,  84,  85,  81,  81,  81 },
    {   0,  81,  84,  85,  81,  81,  81 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  91,  90,  90,  90,  90,  90 },
    {   0,  -2,  91,  91,  91,  91,  91 },
    {   0,  91,  92,  92,  92,  92,  92 },
    {   0,  94,  93,  93,  93,  93,  93 },
    {   0,  -2,  94,  94,  94,  94,  94 },
    {   0,  -2,  95,  95,  95,  95,  95 },
    {   0,  91,  96,  96,  96,  96,  96 },
    {   0,  72,  97,  97,  97,  97,  97 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   0,  -3,  -3,  -3,  -3,  -3,  -3 },
    {   1,  72, 110, 110, 110, 110, 110 },
    {   1,  -2, 111, 111, 111,  31, 112 },
    {   1,  -2, 112, 112, 111,  31, 112 },
    {   0,  91, 113, 113, 113, 113, 113 },
    {   2,   2,   2,   2,   2,   2,   3 },
    {   4,   2,   2,   2,  10,  11,  13 },
    { -41, -41, -41,   0,   2,   2,   2 },
    {   2,   2,   3,   4,   4,  10,  11 },
};

// GLOBAL: CARMA2_HW 0x0067697c
// GLOBAL: CARMA2_SW 0x006710ec
// GLOBAL: CARMA2_CHEAT 0x0067e22c
tPedForms_vtable* gPed_vtable = NULL;

// GLOBAL: CARMA2_HW 0x00677234
// GLOBAL: CARMA2_SW 0x006719a4
// GLOBAL: CARMA2_CHEAT 0x0067eae4
int gPed_retain_root_mode = 0;

// GLOBAL: CARMA2_HW 0x00676980
// GLOBAL: CARMA2_SW 0x006710f0
// GLOBAL: CARMA2_CHEAT 0x0067e230
tPed_move* gPed_moves[250] = { 0 };

// GLOBAL: CARMA2_HW 0x00676d68
// GLOBAL: CARMA2_SW 0x006714d8
// GLOBAL: CARMA2_CHEAT 0x0067e618
br_material* gPedestrian_character_cloned_materials[50] = { 0 };

// GLOBAL: CARMA2_HW 0x0067772c
// GLOBAL: CARMA2_SW 0x00671e9c
// GLOBAL: CARMA2_CHEAT 0x0067efdc
int gCount_pedestrian_personality_cloned_materials;

// GLOBAL: CARMA2_HW 0x00677730
// GLOBAL: CARMA2_SW 0x00671ea0
// GLOBAL: CARMA2_CHEAT 0x0067efe0
tPed_morph gPed_morphs[20];

// GLOBAL: CARMA2_HW 0x00677238
// GLOBAL: CARMA2_SW 0x006719a8
// GLOBAL: CARMA2_CHEAT 0x0067eae8
tPed_remap* gPed_remaps[10] = { 0 };

// GLOBAL: CARMA2_HW 0x00677260
// GLOBAL: CARMA2_SW 0x006719d0
// GLOBAL: CARMA2_CHEAT 0x0067eb10
tPed_personality* gPed_personalities[50] = { 0 };

// GLOBAL: CARMA2_HW 0x00677328
// GLOBAL: CARMA2_SW 0x00671a98
// GLOBAL: CARMA2_CHEAT 0x0067ebd8
float gPed_sin_table[256] = { 0 };

// GLOBAL: CARMA2_HW 0x007447e0
// GLOBAL: CARMA2_SW 0x0073b2a0
// GLOBAL: CARMA2_CHEAT 0x0074be80
float gPedestrian_speed_factor;

// GLOBAL: CARMA2_HW 0x007447ec
// GLOBAL: CARMA2_SW 0x0073b2ac
// GLOBAL: CARMA2_CHEAT 0x0074be8c
int gCount_active_peds;

// GLOBAL: CARMA2_HW 0x007447f0
// GLOBAL: CARMA2_SW 0x0073b2b0
// GLOBAL: CARMA2_CHEAT 0x0074be90
int gSelected_ped;

// GLOBAL: CARMA2_HW 0x007447ac
// GLOBAL: CARMA2_SW 0x0073b26c
// GLOBAL: CARMA2_CHEAT 0x0074be4c
int gPeds_suicidal;

// GLOBAL: CARMA2_HW 0x007447b0
// GLOBAL: CARMA2_SW 0x0073b270
// GLOBAL: CARMA2_CHEAT 0x0074be50
int gExploding_pedestrians;

// GLOBAL: CARMA2_HW 0x007447b4
// GLOBAL: CARMA2_SW 0x0073b274
// GLOBAL: CARMA2_CHEAT 0x0074be54
tPedestrian* gPedestrians_in_sight;

// GLOBAL: CARMA2_HW 0x007447c0
// GLOBAL: CARMA2_SW 0x0073b280
// GLOBAL: CARMA2_CHEAT 0x0074be60
br_vector3 gPed_scale;

// GLOBAL: CARMA2_HW 0x0069bc24
// GLOBAL: CARMA2_SW 0x00695c7c
// GLOBAL: CARMA2_CHEAT 0x006a379c
float gAverage_ped_scale;

// GLOBAL: CARMA2_HW 0x006a03f8
// GLOBAL: CARMA2_SW 0x0069a450
// GLOBAL: CARMA2_CHEAT 0x006a7f70
tPed_face_cache_0x34* gPed_face_caches[4];

// GLOBAL: CARMA2_HW 0x006a0410
// GLOBAL: CARMA2_SW 0x0069a468
// GLOBAL: CARMA2_CHEAT 0x006a7f88
int gPipe_halted_ped_status;

// GLOBAL: CARMA2_HW 0x006a041c
// GLOBAL: CARMA2_SW 0x0069a474
// GLOBAL: CARMA2_CHEAT 0x006a7f94
int gPed_valium_left;

// GLOBAL: CARMA2_HW 0x006944c0
// GLOBAL: CARMA2_SW 0x0068e518
// GLOBAL: CARMA2_CHEAT 0x0069c038
tPed_cache_006944c0 gPed_cache_006944c0[100] = { 0 };

// GLOBAL: CARMA2_HW 0x0069b9f0
// GLOBAL: CARMA2_SW 0x00695a48
// GLOBAL: CARMA2_CHEAT 0x006a3568
tNapalm_bolt gNapalm_bolts[5] = { 0 };

// GLOBAL: CARMA2_HW 0x0069bc0c
// GLOBAL: CARMA2_SW 0x00695c64
// GLOBAL: CARMA2_CHEAT 0x006a3784
int gPed_severing_chance = 0;

// GLOBAL: CARMA2_HW 0x0069bc10
// GLOBAL: CARMA2_SW 0x00695c68
// GLOBAL: CARMA2_CHEAT 0x006a3788
br_material* gPed_slick_material = NULL;

// GLOBAL: CARMA2_HW 0x0069fd88
// GLOBAL: CARMA2_SW 0x00699de0
// GLOBAL: CARMA2_CHEAT 0x006a7900
br_material* gNapalm_bolt_materials[7] = { 0 };

// GLOBAL: CARMA2_HW 0x0069fda4
// GLOBAL: CARMA2_CHEAT 0x006a791c
int gINT_0069fda4 = 0;

// GLOBAL: CARMA2_HW 0x00694308
// GLOBAL: CARMA2_SW 0x0068e360
// GLOBAL: CARMA2_CHEAT 0x0069be80
br_model* gNapalm_bolt_models[7];

// GLOBAL: CARMA2_HW 0x0065e598
// GLOBAL: CARMA2_SW 0x00658ed0
// GLOBAL: CARMA2_CHEAT 0x00665c50
const char* gNapalm_bolt_texture_names[7] = {
    "Ex00006",
    "Ex00006",
    "Ex00006",
    "Ex00006",
    "Ex00006",
    "Ex00006",
    "Ex00006",
};

// GLOBAL: CARMA2_HW 0x0069412c
// GLOBAL: CARMA2_SW 0x0068e184
// GLOBAL: CARMA2_CHEAT 0x0069bca4
int gCount_changed_points;

// GLOBAL: CARMA2_HW 0x0069bc68
// GLOBAL: CARMA2_SW 0x00695cc0
// GLOBAL: CARMA2_CHEAT 0x006a37e0
br_vector3 gChanged_points[10];

// GLOBAL: CARMA2_HW 0x00694454
// GLOBAL: CARMA2_SW 0x0068e4ac
// GLOBAL: CARMA2_CHEAT 0x0069bfcc
int gPed_dismember_spurting_member_count;

// GLOBAL: CARMA2_HW 0x00694458
// GLOBAL: CARMA2_SW 0x0068e4b0
// GLOBAL: CARMA2_CHEAT 0x0069bfd0
br_pixelmap* gProx_ray_shade_table;

// GLOBAL: CARMA2_HW 0x00694490
// GLOBAL: CARMA2_SW 0x0068e4e8
// GLOBAL: CARMA2_CHEAT 0x0069c008
int gPed_nearness;

// GLOBAL: CARMA2_HW 0x00694494
// GLOBAL: CARMA2_SW 0x0068e4ec
// GLOBAL: CARMA2_CHEAT 0x0069c00c
float gPed_max_survivable_impact;

// GLOBAL: CARMA2_HW 0x00694498
// GLOBAL: CARMA2_SW 0x0068e4f0
// GLOBAL: CARMA2_CHEAT 0x0069c010
tTWTVFS gTwtPeds;

// GLOBAL: CARMA2_HW 0x006944a0
// GLOBAL: CARMA2_SW 0x0068e4f8
// GLOBAL: CARMA2_CHEAT 0x0069c018
tMovement_spec gPed_spurt_initial_speed;

// GLOBAL: CARMA2_HW 0x0069fda8
// GLOBAL: CARMA2_SW 0x00699e00
// GLOBAL: CARMA2_CHEAT 0x006a7920
tSmashable_initial_position_spec gPed_spurt_initial_position;

// GLOBAL: CARMA2_HW 0x0069bc30
// GLOBAL: CARMA2_SW 0x00695c88
// GLOBAL: CARMA2_CHEAT 0x006a37a8
int gPed_recent_points;

// GLOBAL: CARMA2_HW 0x0069bce4
// GLOBAL: CARMA2_SW 0x00695d3c
// GLOBAL: CARMA2_CHEAT 0x006a385c
int gPed_score_multiplier;

// GLOBAL: CARMA2_HW 0x0069bcf8
// GLOBAL: CARMA2_SW 0x00695d50
// GLOBAL: CARMA2_CHEAT 0x006a3870
int gPed_points[3];

// GLOBAL: CARMA2_HW 0x006a0418
// GLOBAL: CARMA2_SW 0x0069a470
// GLOBAL: CARMA2_CHEAT 0x006a7f90
tU32 gDAT_006a0418;

// GLOBAL: CARMA2_HW 0x007447a4
// GLOBAL: CARMA2_SW 0x0073b264
// GLOBAL: CARMA2_CHEAT 0x0074be44
float gMutant_speed;

// GLOBAL: CARMA2_HW 0x007447a8
// GLOBAL: CARMA2_SW 0x0073b268
// GLOBAL: CARMA2_CHEAT 0x0074be48
int gDancing_peds;

// GLOBAL: CARMA2_HW 0x007447b8
// GLOBAL: CARMA2_SW 0x0073b278
// GLOBAL: CARMA2_CHEAT 0x0074be58
int gDrunk_pedestrians;

// GLOBAL: CARMA2_HW 0x0069bce0
// GLOBAL: CARMA2_SW 0x00695d38
// GLOBAL: CARMA2_CHEAT 0x006a3858
int gPeds_already_munged;

// GLOBAL: CARMA2_HW 0x0065d7a8
// GLOBAL: CARMA2_SW 0x006580e0
// GLOBAL: CARMA2_CHEAT 0x00664e60
int gPed_cache_sizes_2[4] = { 5, 10, 40, 75 };

// GLOBAL: CARMA2_HW 0x0065e568
// GLOBAL: CARMA2_SW 0x00658ea0
// GLOBAL: CARMA2_CHEAT 0x00665c20
br_matrix34 gPed_identity_matrix = {
    { { 1.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 0.0f } }
};

// GLOBAL: CARMA2_HW 0x0065d7b8
// GLOBAL: CARMA2_SW 0x006580f0
// GLOBAL: CARMA2_CHEAT 0x00664e70
int gPed_cache_sizes_1[4] = { 40, 25, 15, 5 };

// GLOBAL: CARMA2_HW 0x00694120
// GLOBAL: CARMA2_SW 0x0068e178
// GLOBAL: CARMA2_CHEAT 0x0069bc98
tPedestrian* gPTR_00694120;

// GLOBAL: CARMA2_HW 0x0069bc54
// GLOBAL: CARMA2_SW 0x00695cac
// GLOBAL: CARMA2_CHEAT 0x006a37cc
tFace_ref* gPed_face_cache;

// GLOBAL: CARMA2_HW 0x0069bc58
// GLOBAL: CARMA2_SW 0x00695cb0
// GLOBAL: CARMA2_CHEAT 0x006a37d0
tPed_face_cache_0x34* gPed_face_cache_heads[4];

// GLOBAL: CARMA2_HW 0x00694134
// GLOBAL: CARMA2_SW 0x0068e18c
// GLOBAL: CARMA2_CHEAT 0x0069bcac
int gPed_groups_count;

// GLOBAL: CARMA2_HW 0x00694138
// GLOBAL: CARMA2_SW 0x0068e190
// GLOBAL: CARMA2_CHEAT 0x0069bcb0
tRace_ped_spec* gRace_pedestrian_specs;

// GLOBAL: CARMA2_HW 0x0069bc14
// GLOBAL: CARMA2_SW 0x00695c6c
// GLOBAL: CARMA2_CHEAT 0x006a378c
tPed_group_spec* gPed_groups;

// GLOBAL: CARMA2_HW 0x00694124
// GLOBAL: CARMA2_SW 0x0068e17c
// GLOBAL: CARMA2_CHEAT 0x0069bc9c
int gPed_cache_notify_flags;

// GLOBAL: CARMA2_HW 0x0069bce8
// GLOBAL: CARMA2_SW 0x00695d40
// GLOBAL: CARMA2_CHEAT 0x006a3860
int gCount_race_pedestrian_specs;

// GLOBAL: CARMA2_HW 0x0069bcec
// GLOBAL: CARMA2_SW 0x00695d44
// GLOBAL: CARMA2_CHEAT 0x006a3864
int gPed_movements_count;

// GLOBAL: CARMA2_HW 0x0069bcf0
// GLOBAL: CARMA2_SW 0x00695d48
// GLOBAL: CARMA2_CHEAT 0x006a3868
tPed_movement_spec* gPed_movements;


inline void C2_HOOK_FASTCALL ClearOutMorphs(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gPed_morphs); i++) {
        gPed_morphs[i].field_0x4 = 0.0f;
    }
}

// InitBoner

// FUNCTION: CARMA2_HW 0x00403f90
// FUNCTION: CARMA2_SW 0x00403f90
// FUNCTION: CARMA2_CHEAT 0x00403f90
void C2_HOOK_FASTCALL DRVector3SafeCross(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB) {

    BrVector3Cross(pDest, pA, pB);
    if ((br_scalar)fabs(pDest->v[0]) < BR_SCALAR_EPSILON * 20 && (br_scalar)fabs(pDest->v[1]) < BR_SCALAR_EPSILON * 20 && (br_scalar)fabs(pDest->v[2]) < BR_SCALAR_EPSILON * 20) {
        if ((br_scalar)fabs(pA->v[0]) <= (br_scalar)fabs(pA->v[1]) && (br_scalar)fabs(pA->v[0]) <= (br_scalar)fabs(pA->v[2])) {
            BrVector3Cross(pDest, pA, &gPed_x_unit_vector);
        } else if ((br_scalar)fabs(pA->v[1]) <= (br_scalar)fabs(pA->v[0]) && (br_scalar)fabs(pA->v[1]) <= (br_scalar)fabs(pA->v[2])) {
            BrVector3Cross(pDest, pA, &gPed_y_unit_vector);
        } else {
            BrVector3Cross(pDest, pA, &gPed_z_unit_vector);
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x00404150
// STUB: CARMA2_SW 0x00404150
// STUB: CARMA2_CHEAT 0x00404150
void C2_HOOK_FASTCALL DRVector3SafeCrossXZ(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00404290
// FUNCTION: CARMA2_SW 0x00404290
// FUNCTION: CARMA2_CHEAT 0x00404290
void C2_HOOK_FASTCALL ScaleModelXYZ(br_model* pModel, br_scalar pScale_x, br_scalar pScale_y, br_scalar pScale_z) {
    int i;
    br_vertex* v;

    v = pModel->vertices;
    for (i = 0; i < pModel->nvertices; i++, v++) {
        v->p.v[0] *= pScale_x;
        v->p.v[1] *= pScale_y;
        v->p.v[2] *= pScale_z;
    }
    BrModelUpdate(pModel, BR_MODU_VERTEX_POSITIONS);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004042f0
// FUNCTION: CARMA2_SW 0x004042f0
// FUNCTION: CARMA2_CHEAT 0x004042f0
void C2_HOOK_FASTCALL ScaleModel(br_model* pModel, float pScale) {

    ScaleModelXYZ(pModel, pScale, pScale, pScale);
}

inline void C2_HOOK_FASTCALL DisposeMove(tPed_move* pMove) {
    int i;

    for (i = 0; i < pMove->count_frames; i++) {
        if (pMove->frames[i].axis != NULL) {
            BrMemFree(pMove->frames[i].axis);
        }
    }
    if (pMove->frames != NULL) {
        BrMemFree(pMove->frames);
    }
    if (pMove != NULL) {
        BrMemFree(pMove);
    }
}

inline void C2_HOOK_FASTCALL DisposeAllLoadedMoves(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gPed_moves); i++) {
        if (gPed_moves[i] != NULL) {
            DisposeMove(gPed_moves[i]);
            gPed_moves[i] = NULL;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// ReadRemap

// FUNCTION: CARMA2_HW 0x004046d0
// FUNCTION: CARMA2_SW 0x004046d0
// FUNCTION: CARMA2_CHEAT 0x004046d0
void C2_HOOK_FASTCALL DisposeRemap(tPed_remap* pRemap) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_remap, bones, 0x2c);

    if (pRemap != NULL) {
        if (pRemap->bones != NULL) {
            BrMemFree(pRemap->bones);
        }
        BrMemFree(pRemap);
    }
}

// FUNCTION: CARMA2_HW 0x00404700
// FUNCTION: CARMA2_SW 0x00404700
// FUNCTION: CARMA2_CHEAT 0x00404700
void C2_HOOK_FASTCALL DisposeAllLoadedRemaps(void) {
    int i;

    for (i = 0; i < 10; i++) {
        if (gPed_remaps[i] != NULL) {
            DisposeRemap(gPed_remaps[i]);
            gPed_remaps[i] = NULL;
        }
    }
}

// FindOrOpenRemap

// Flip3DStoBRaxes

// ReadMove

// FindOrOpenMove

// RemapVector

// RemapPowerupVector

// RemapModelAxis

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x00404f60
// STUB: CARMA2_SW 0x00404f60
tPed_form* C2_HOOK_FASTCALL SetUpCharacterForm(const char* pName) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma inline_depth(0)
#endif

// FUNCTION: CARMA2_HW 0x004067e0
// FUNCTION: CARMA2_SW 0x004067e0
// FUNCTION: CARMA2_CHEAT 0x004067e0
void C2_HOOK_FASTCALL DisposeCharacterForm(tPed_form* pForm) {
    int i;
    int j;
    tPhysics_object* object;

    if (gPed_vtable->dispose_form != NULL) {
        gPed_vtable->dispose_form(pForm);
    }
    for (i = 0; i < pForm->max_rendering_at_once; i++) {
        for (j = 0; j < pForm->count_bones; j++) {
            if (IsActorRenderworthy(pForm->actor_sets[i].actors[j])) {
                StopActorBeingRenderable(pForm->actor_sets[i].actors[j]);
            }
            BrActorFree(pForm->actor_sets[i].actors[j]);
        }
        if (pForm->actor_sets[i].actors != NULL) {
            BrMemFree(pForm->actor_sets[i].actors);
        }
    }
    for (i = 0; i < pForm->count_bones; i++) {
        if (pForm->boned_physicing[0].collision_infos[i] != NULL) {
            if (pForm->bones[i].hinge != NULL) {
                FreePhysicsJoint(pForm->bones[i].hinge);
            }
            for (j = 0; j < pForm->max_boned_physicing_at_once; j++) {
                if (pForm->boned_physicing[j].collision_infos[i]->shape != NULL) {
                    FreeShape(pForm->boned_physicing[j].collision_infos[i]->shape);
                }
                if (pForm->boned_physicing[j].collision_infos[i] != NULL) {
                    object = pForm->boned_physicing[j].collision_infos[i];
                    if (object != NULL) {
                        BrMemFree(object);
                    }
                }
            }
        }
    }
    for (i = 0; i < pForm->max_boned_physicing_at_once; i++) {
        if (pForm->boned_physicing[i].collision_infos != NULL) {
            BrMemFree(pForm->boned_physicing[i].collision_infos);
        }
    }
    for (i = 0; i < pForm->max_simple_physicing_at_once; i++) {
        FreeShape(pForm->simple_physicing[i].collision_info->shape);
        if (pForm->simple_physicing[i].collision_info != NULL) {
            BrMemFree(pForm->simple_physicing[i].collision_info);
        }
    }
    for (i = 0; i < pForm->max_stored_dismembered_characters; i++) {
        if (pForm->stored_dismembered_characters[i] != NULL) {
            BrMemFree(pForm->stored_dismembered_characters[i]);
        }
    }
    if (pForm->stored_dismembered_characters != NULL) {
        BrMemFree(pForm->stored_dismembered_characters);
    }
    if (pForm->moves != NULL) {
        BrMemFree(pForm->moves);
    }
    if (pForm->actor_sets != NULL) {
        BrMemFree(pForm->actor_sets);
    }
    if (pForm->simple_physicing != NULL) {
        BrMemFree(pForm->simple_physicing);
    }
    if (pForm->boned_physicing != NULL) {
        BrMemFree(pForm->boned_physicing);
    }
    if (pForm->bones != NULL) {
        BrMemFree(pForm->bones);
    }
    if (pForm != NULL) {
        BrMemFree(pForm);
    }
}

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma inline_depth()
#endif

inline void C2_HOOK_FASTCALL DisposeAllLoadedForms(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gPed_forms); i++) {
        if (gPed_forms[i] != NULL) {
            DisposeCharacterForm(gPed_forms[i]);
            gPed_forms[i] = NULL;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00406a30
// FUNCTION: CARMA2_SW 0x00406a30
// FUNCTION: CARMA2_CHEAT 0x00406a30
void C2_HOOK_FASTCALL DisposeCharacterInstance(tPed_character_instance* pCharacter) {

    if (pCharacter != NULL) {
        BrMemFree(pCharacter);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00406a40
// FUNCTION: CARMA2_SW 0x00406a40
tPed_form* C2_HOOK_FASTCALL FindOrOpenForm(const char* pName) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gPed_forms) != 20);
    for (i = 0; i < (int)REC2_ASIZE(gPed_forms); i++) {
        if (gPed_forms[i] != NULL) {
            if (strcmp(pName, gPed_forms[i]->name) == 0) {
                return gPed_forms[i];
            }
        }
    }
    return SetUpCharacterForm(pName);
}

// MakeRotationMatrix

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x00407e70
// STUB: CARMA2_SW 0x00407e60
// STUB: CARMA2_CHEAT 0x00407e60
void C2_HOOK_FASTCALL SetBoner(tPed_character_instance* pPed, br_matrix34* pMat, br_matrix34* pParent_mat, br_matrix34* pArg4, tU8 pAngle_x, tU8 pAngle_y, tU8 pAngle_z, br_vector3* pArg8, br_vector3* pArg9) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// CalcBoundsRadius

// BonerCloneModel

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x00406ab0
// STUB: CARMA2_SW 0x00406ab0
// STUB: CARMA2_CHEAT 0x00406ab0
tPed_personality* C2_HOOK_FASTCALL ReadPersonality(const char* pName) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004077f0
// FUNCTION: CARMA2_SW 0x004077f0
// FUNCTION: CARMA2_CHEAT 0x004077f0
void C2_HOOK_FASTCALL DisposePersonality(tPed_personality* pPersonality) {
    int i;
    int j;
    int k;

    if (gPed_vtable->dispose_personality != NULL) {
        gPed_vtable->dispose_personality(pPersonality);
    }
    if (pPersonality->moves != NULL) {
        BrMemFree(pPersonality->moves);
    }
    for (i = 0; i < pPersonality->form->count_bones; i++) {
        for (j = 0; j < 4; j++) {
            if (pPersonality->bones[i].models[j].models[0] == NULL) {
                break;
            }
            for (k = 1; k < 2; k++) {
                BrModelRemove(pPersonality->bones[i].models[j].models[k]);
                BrModelFree(pPersonality->bones[i].models[j].models[k]);
            }
        }
        if (pPersonality->bones[i].hinge != NULL) {
            FreePhysicsJoint(pPersonality->bones[i].hinge);
        }
    }
    if (pPersonality->bones != NULL) {
        BrMemFree(pPersonality->bones);
    }
    if (pPersonality != NULL) {
        BrMemFree(pPersonality);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL DisposeAllLoadedPersonalities(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gPed_personalities); i++) {
        if (gPed_personalities[i] != NULL) {
            DisposePersonality(gPed_personalities[i]);
            gPed_personalities[i] = NULL;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00407930
// FUNCTION: CARMA2_SW 0x00407920
// FUNCTION: CARMA2_CHEAT 0x00407920
tPed_personality* C2_HOOK_FASTCALL FindOrOpenPersonality(const char* pName) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gPed_personalities) != 50);
    C2_HOOK_BUG_ON(REC2_ASIZE(gPed_sin_table) != 256);

    for (i = 0; i < (int)REC2_ASIZE(gPed_personalities); i++) {
        if (gPed_personalities[i] == NULL) {
            continue;
        }
        if (strcmp(pName, gPed_personalities[i]->name) == 0) {
            return gPed_personalities[i];
        }
    }
    return ReadPersonality(pName);
}

// FUNCTION: CARMA2_HW 0x004079a0
// FUNCTION: CARMA2_SW 0x00407990
// FUNCTION: CARMA2_CHEAT 0x00407990
tPed_character_instance* C2_HOOK_FASTCALL BuildCharacterInstance(const char* pGroup_name, br_matrix34* pMat34) {
    tPed_character_instance* instance;

    C2_HOOK_BUG_ON(sizeof(tPed_character_instance) != 0xec);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x4, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x6, 0x6);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x7, 0x7);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x8, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x9, 0x9);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0xa, 0xa);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0xc, 0xc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x14, 0x14);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x28, 0x28);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x2c, 0x2c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x5c, 0x5c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x8c, 0x8c);

    instance = BrMemAllocate(sizeof(tPed_character_instance), kBoner_mem_type_char_instance);
    if (instance == NULL) {
        FatalError(kFatalError_BonerError_UnableToAllocateMemory, 0);
    }
    instance->personality = FindOrOpenPersonality(pGroup_name);
    instance->field_0x4 = -1;
    instance->field_0x7 = -1;
    instance->field_0x6 = -1;
    instance->field_0x28 = 0;
    instance->field_0x2c = *pMat34;
    instance->field_0x8 = -1;
    instance->field_0x9 = 0;
    instance->field_0xa = 0;
    instance->field_0x14 = 0;
    instance->field_0xc = 0;
    BrMatrix34Identity(&instance->field_0x5c);
    BrMatrix34Identity(&instance->field_0x8c);
    return instance;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00407aa0
// FUNCTION: CARMA2_SW 0x00407a90
// FUNCTION: CARMA2_CHEAT 0x00407a90
inline br_matrix34* C2_HOOK_FASTCALL GetCharacterMatrixPtr(tPed_character_instance* pCharacter) {

    if (pCharacter->field_0x4 < 0) {
        return &pCharacter->field_0x2c;
    }
    if (pCharacter->field_0xe8 != NULL) {
        return pCharacter->field_0xe8;
    }
    return &pCharacter->personality->form->actor_sets[pCharacter->field_0x4].actors[0]->t.t.mat;
}

#ifdef REC2_MATCHING
// #pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00407ad0
// FUNCTION: CARMA2_SW 0x00407ac0
// FUNCTION: CARMA2_CHEAT 0x00407ac0
inline br_matrix34* C2_HOOK_FASTCALL GetBoneMatrixPtr(tPed_character_instance* pCharacter, int pBone_index) {
    if (pCharacter->field_0x4 < 0) {
        return &pCharacter->field_0x2c;
    }
    if (pCharacter->field_0xe8 != NULL) {
        return &pCharacter->field_0xe8[pBone_index];
    }
    return &pCharacter->personality->form->actor_sets[pCharacter->field_0x4].actors[pBone_index]->t.t.mat;
}

// FUNCTION: CARMA2_HW 0x00407b10
// FUNCTION: CARMA2_SW 0x00407b00
// FUNCTION: CARMA2_CHEAT 0x00407b00
br_actor* C2_HOOK_FASTCALL GetCharacterActorPtr(const tPed_character_instance* pCharacter) {

    if (pCharacter->field_0x4 < 0) {
        return NULL;
    }
    return pCharacter->personality->form->actor_sets[pCharacter->field_0x4].actors[0];
}

#ifdef REC2_MATCHING
// #pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00407b30
// FUNCTION: CARMA2_SW 0x00407b20
// FUNCTION: CARMA2_CHEAT 0x00407b20
void C2_HOOK_FASTCALL SetCharacterBonePositions(tPed_character_instance* pPed, int pArg2, int pArg3) {
    tPed_personality* personality;
    tPed_form* form;
    tPed_form_actor_set* actor_set;
    tPed_move_frame* frame;
    int i;
    int parent_index;
    br_matrix34* mat;
    br_matrix34* parent_mat;
    br_vector3 original_pos;
    br_vector3 move;
    br_vector3 delta;

    if (pPed->field_0x7 < 0) {
        return;
    }
    if ((pPed->field_0x14 & 0x4) && (pPed->field_0x14 & 0x2) && pPed->field_0xe8 == NULL) {
        return;
    }
    pPed->field_0x9 &= ~0x1;
    if (pPed->field_0xbc != NULL) {
        MorphCharacterBonePositions(pPed, 0);
        return;
    }
    personality = pPed->personality;
    form = personality->form;
    if (pPed->field_0x4 >= 0) {
        actor_set = &form->actor_sets[pPed->field_0x4];
    } else {
        actor_set = NULL;
    }
    frame = &form->moves[pPed->field_0x7].move->frames[pPed->field_0x1c];
    for (i = 0; i < form->count_bones; i++) {
        parent_index = form->bones[i].indices[0];
        if (parent_index >= 0) {
            if (!(gPow2_array[i] & pPed->field_0xc) && !(gPow2_array[parent_index] & pPed->field_0xc)
                && pArg2 != 1 && pArg2 != 2 && actor_set != NULL) {
                if (pPed->field_0xe8 != NULL) {
                    parent_mat = &pPed->field_0xe8[parent_index];
                } else {
                    parent_mat = &actor_set->actors[parent_index]->t.t.mat;
                }
                if (pPed->field_0xe8 != NULL) {
                    mat = &pPed->field_0xe8[i];
                } else {
                    mat = &actor_set->actors[i]->t.t.mat;
                }
                SetBoner(pPed, mat, parent_mat, &pPed->field_0x8c,
                    frame->axis[i].euler1, frame->axis[i].euler2, frame->axis[i].euler3,
                    &personality->bones[i].field_0x20, &personality->bones[i].field_0x2c);
            }
        } else if (pArg2 != 3 && !(pPed->field_0x14 & 0x4)) {
            mat = GetCharacterMatrixPtr(pPed);
            BrVector3Copy(&original_pos, (br_vector3*)mat->m[3]);
            if (pArg2 != 2) {
                BrMatrix34Mul(mat, &frame->mat, &pPed->field_0x8c);
            }
            if (pArg3 != 0 && !gPed_overall_movement_disabled) {
                BrVector3Scale(&move, (br_vector3*)frame->mat.m[3], personality->moves[pPed->field_0x7].scale_factor);
                BrMatrix34ApplyV(&delta, &move, &pPed->field_0x5c);
                if (gAction_replay_mode && ARGetReplayRate() < 0.0f) {
                    BrVector3Sub((br_vector3*)mat->m[3], &original_pos, &delta);
                } else {
                    BrVector3Add((br_vector3*)mat->m[3], &delta, &original_pos);
                }
            } else {
                BrVector3Copy((br_vector3*)mat->m[3], &original_pos);
            }
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

#if defined(REC2_MATCHING)
// #pragma inline_depth(0)
#endif

// FUNCTION: CARMA2_HW 0x00408200
// FUNCTION: CARMA2_SW 0x00408200
// FUNCTION: CARMA2_CHEAT 0x00408200
int C2_HOOK_FASTCALL MakeCharacterRenderable2(tPed_character_instance* pCharacter, int pIndex) {
    tPed_personality* personality;
    tPed_form* form;
    tPed_form_actor_set* actor_set;
    // br_matrix34* matrix;
    int i;

    if (pCharacter->field_0x4 >= 0) {
        return 2;
    }
    personality = pCharacter->personality;
    form = personality->form;
    actor_set = &form->actor_sets[pIndex];
    if (!gAction_replay_mode) {
        actor_set->field_0x0 = 1;
    }
    pCharacter->field_0x4 = pIndex;
    BrMatrix34Copy(GetCharacterMatrixPtr(pCharacter), &pCharacter->field_0x2c);
    if (pCharacter->field_0xc != 0) {
        if (pCharacter->field_0x28 != NULL) {
            for (i = 1; i < form->count_bones; i++) {
                if (pCharacter->field_0xc & gPow2_array[i]) {
                    BrMatrix34Copy(GetBoneMatrixPtr(pCharacter, i), &pCharacter->field_0x28[i]);
                }
            }
            pCharacter->field_0x28->m[0][0] = 0.0f;
        } else {
            pCharacter->field_0x10 = pCharacter->field_0xc;
        }
    }
    for (i = 0; i < form->count_bones; i++) {
        actor_set->actors[i]->type_data = pCharacter;
        actor_set->actors[i]->render_style = BR_RSTYLE_DEFAULT;
        actor_set->actors[i]->model = personality->bones[i].models->models[pCharacter->field_0xa];
        if (actor_set->actors[i]->model != NULL) {
            actor_set->actors[i]->type = BR_ACTOR_MODEL;
        } else {
            actor_set->actors[i]->type = BR_ACTOR_NONE;
        }
        if (!((pCharacter->field_0xc & gPow2_array[i]) && (pCharacter->field_0x10 & gPow2_array[i]))) {
            MakeActorRenderable(actor_set->actors[i], i, pCharacter);
        }
    }
    SetCharacterBonePositions(pCharacter, 0, 0);
    return 0;
}
#if defined(REC2_MATCHING)
// #pragma inline_depth()
#endif


#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004083b0
// FUNCTION: CARMA2_SW 0x004083b0
// FUNCTION: CARMA2_CHEAT 0x004083b0
int C2_HOOK_FASTCALL MakeCharacterRenderable(tPed_character_instance* pCharacter) {
    int i;
    tPed_form_actor_set* actor_set;

    if (pCharacter->field_0x4 >= 0) {
        return 2;
    }
    for (i = 0, actor_set = pCharacter->personality->form->actor_sets; i < pCharacter->personality->form->max_rendering_at_once; i++, actor_set++) {
        if (!actor_set->field_0x0) {
            break;
        }
    }
    if (i == pCharacter->personality->form->max_rendering_at_once) {
        return 1;
    }
    return MakeCharacterRenderable2(pCharacter, i);
}

// FUNCTION: CARMA2_HW 0x00408400
// FUNCTION: CARMA2_SW 0x00408400
// FUNCTION: CARMA2_CHEAT 0x00408400
int C2_HOOK_FASTCALL CharacterNoLongerRenderable(tPed_character_instance* pCharacter) {
    int i;
    tPed_form* form;
    tPed_form_actor_set* actor_set;

    if (pCharacter->field_0x4 < 0) {
        return 0xb;
    }
    if (!gAction_replay_mode) {
        CharacterNoLongerCollideworthy(pCharacter);
    }
    form = pCharacter->personality->form;
    actor_set = &form->actor_sets[pCharacter->field_0x4];
    if (!gAction_replay_mode) {
        actor_set->field_0x0 = 0;
    }
    BrMatrix34Copy(&pCharacter->field_0x2c, GetCharacterMatrixPtr(pCharacter));
    if (pCharacter->field_0xc != 0) {
        for (i = 0; i < form->max_stored_dismembered_characters; i++) {
            if (form->stored_dismembered_characters[i]->bone_matrices[0].m[0][0] == 0.0f) {
                break;
            }
        }
        if (i == form->max_stored_dismembered_characters) {
            pCharacter->field_0x28 = NULL;
        } else {
            form->stored_dismembered_characters[i]->bone_matrices[0].m[0][0] = 1.0f;
            pCharacter->field_0x28 = form->stored_dismembered_characters[i]->bone_matrices;
            for (i = 1; i < form->count_bones; i++) {
                if (pCharacter->field_0xc & gPow2_array[i]) {
                    BrMatrix34Copy(&pCharacter->field_0x28[i], GetBoneMatrixPtr(pCharacter, i));
                }
            }
        }
    }
    for (i = 0; i < form->count_bones; i++) {
        StopActorBeingRenderable(actor_set->actors[i]);
    }
    pCharacter->field_0x4 = -1;
    return 0;
}

// FUNCTION: CARMA2_HW 0x004087b0
// FUNCTION: CARMA2_SW 0x004087b0
// FUNCTION: CARMA2_CHEAT 0x004087b0
void C2_HOOK_FASTCALL CalcCollisionObjectThings(tPhysics_object* pObject, br_bounds3* pFrame, int pNull, br_vector3* pBoneVec, br_vector3* pBonePtr) {
    br_scalar maxcomp;
    br_vector3 P;
    br_vector3 Q;
    br_vector3 dmax;
    br_vector3 d;
    br_vector3 tv;
    int index;
    int r1;
    int r2;
    int i;

    if (pFrame != NULL) {
        BrVector3Sub(&d, &pFrame->max, &pFrame->min);
        BrVector3Copy(&dmax, &d);
    } else {
#ifdef REC2_CHEAT
        if (pObject->shape->common.type != kCollisionShapeType_Wireframe || pBoneVec == NULL) {
            PDFatalError("Can't make shape for object with no model unless its a wireframe");
        }
#endif
    }
    switch (pObject->shape->common.type) {
    case kCollisionShapeType_Box:
        pObject->shape->common.bb = *pFrame;
        break;
    case kCollisionShapeType_Wireframe:
        if (pBoneVec != NULL && pBonePtr != NULL) {
            BrVector3Copy(&pObject->shape->wireframe.wireframe.points[0], pBoneVec);
            BrVector3Copy(&pObject->shape->wireframe.wireframe.points[1], pBonePtr);
        } else {
            maxcomp = -1.0f;
            index = -1;
            for (i = 0; i < 3; i++) {
                if (maxcomp < dmax.v[i]) {
                    maxcomp = dmax.v[i];
                    index = i;
                }
            }
            r1 = (index + 1) % 3;
            r2 = (index + 2) % 3;
            P.v[index] = pFrame->min.v[index];
            Q.v[index] = pFrame->max.v[index];
            P.v[r1] = (pFrame->min.v[r1] + pFrame->max.v[r1]) / 2.0f;
            Q.v[r1] = P.v[r1];
            P.v[r2] = (pFrame->min.v[r2] + pFrame->max.v[r2]) / 2.0f;
            Q.v[r2] = P.v[r2];
            if (pBoneVec == NULL && pBonePtr == NULL) {
                BrVector3Copy(&pObject->shape->wireframe.wireframe.points[0], &P);
                BrVector3Copy(&pObject->shape->wireframe.wireframe.points[1], &Q);
            } else {
                if (pBoneVec != NULL) {
                    BrVector3Copy(&tv, pBoneVec);
                } else {
                    BrVector3Copy(&tv, pBonePtr);
                }
                if (Vector3DistanceSquared(&tv, &P) > Vector3DistanceSquared(&tv, &Q)) {
                    BrVector3Copy(&pObject->shape->wireframe.wireframe.points[0], &P);
                    BrVector3Copy(&pObject->shape->wireframe.wireframe.points[1], &tv);
                } else {
                    BrVector3Copy(&pObject->shape->wireframe.wireframe.points[0], &Q);
                    BrVector3Copy(&pObject->shape->wireframe.wireframe.points[1], &tv);
                }
            }
        }
        break;
    case kCollisionShapeType_Sphere:
        pObject->shape->sphere.sphere.radius = (d.v[0] + d.v[1] + d.v[2]) / 6.0f;
        pObject->shape->sphere.sphere.radius_squared = REC2_SQR(pObject->shape->sphere.sphere.radius);
        pObject->shape->sphere.sphere.center.v[0] = pFrame->min.v[0] + d.v[0] / 2.0f;
        pObject->shape->sphere.sphere.center.v[1] = pFrame->min.v[1] + d.v[1] / 2.0f;
        pObject->shape->sphere.sphere.center.v[2] = pFrame->min.v[2] + d.v[2] / 2.0f;
        break;
    default:
        break;
    }
    FillInShape(pObject->shape);
    UpdateCollisionObject(pObject);
    if (pFrame == NULL) {
        pFrame = &pObject->shape->common.bb;
        BrVector3Sub(&d, &pFrame->max, &pFrame->min);
    }
    pObject->I.v[2] = pObject->M * (REC2_SQR(d.v[1]) + REC2_SQR(d.v[0])) / 40.0f;
    pObject->I.v[1] = pObject->M * (REC2_SQR(d.v[2]) + REC2_SQR(d.v[0])) / 40.0f;
    pObject->I.v[0] = pObject->M * (REC2_SQR(d.v[2]) + REC2_SQR(d.v[1])) / 40.0f;
    if (pNull != 0) {
        pObject->cmpos.v[0] = pFrame->min.v[0] + d.v[0] / 2.0f;
        pObject->cmpos.v[1] = pFrame->min.v[1] + d.v[1] / 2.0f;
        pObject->cmpos.v[2] = pFrame->min.v[2] + d.v[2] / 2.0f;
    }
}

// SetCollisionObject

// FindAndSetSeveredPhysicsSet

// SetSeveredLimbObject

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x00408c30
// STUB: CARMA2_SW 0x00408c30
// STUB: CARMA2_CHEAT 0x00408c40
int C2_HOOK_FASTCALL MakeCharacterCollideworthy2(tPed_character_instance* pCharacter, int pArg2, int pArg3, int pArg4) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00409030
// FUNCTION: CARMA2_SW 0x00409030
// FUNCTION: CARMA2_CHEAT 0x00409060
int C2_HOOK_FASTCALL MakeCharacterCollideworthy(tPed_character_instance* pCharacter, int pArg2, int pArg3) {
    return MakeCharacterCollideworthy2(pCharacter, pArg2, pArg3, -1);
}

// FUNCTION: CARMA2_HW 0x00409040
// FUNCTION: CARMA2_SW 0x00409040
// FUNCTION: CARMA2_CHEAT 0x00409070
tPhysics_object* C2_HOOK_FASTCALL GetRootObject(tPed_character_instance* pPed) {
    tPed_form* form;
    tPed_form_boned_phys* boned;
    int i;

    form = pPed->personality->form;
    boned = &form->boned_physicing[(tS8)pPed->field_0x5];
    for (i = 0; i < form->count_bones; i++) {
        if (boned->collision_infos[i]->shape != NULL) {
            return boned->collision_infos[i];
        }
    }
    return NULL;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00409090
// FUNCTION: CARMA2_SW 0x00409090
// FUNCTION: CARMA2_CHEAT 0x004090c0
int C2_HOOK_FASTCALL CharacterNoLongerCollideworthy(tPed_character_instance* pCharacter) {
    tPed_form* form;
    tPhysics_object* object;
    tPed_form_boned_phys* boned;
    int i;

#ifdef REC2_CHEAT
    if (gAction_replay_mode) {
        PDFatalError("Spam spam spam spam!");
    }
#endif
    if (pCharacter->field_0x14 == 0) {
        return 0x1f;
    }
    form = pCharacter->personality->form;
    if (pCharacter->field_0x14 & 0x1) {
        object = form->simple_physicing[(tS8)pCharacter->field_0x5].collision_info;
        PHILRemoveObject(object);
        object->field183_0x1d8 = 0;
        object->owner = NULL;
        form->simple_physicing[(tS8)pCharacter->field_0x5].field_0x0 = 0;
        if (pCharacter->field_0xc != 0 && pCharacter->field_0x6 >= 0) {
            boned = &form->boned_physicing[pCharacter->field_0x6];
            for (i = 1; i < form->count_bones; i++) {
                if (pCharacter->field_0xc & gPow2_array[i]) {
                    if (PHILReturnObjectStatus(boned->collision_infos[i]) == 2) {
                        pCharacter->field_0x10 |= gPow2_array[i];
                    }
                    PHILRemoveObject(boned->collision_infos[i]);
                    boned->collision_infos[i]->field183_0x1d8 = 0;
                    boned->collision_infos[i]->owner = NULL;
                }
            }
            pCharacter->field_0x6 = -1;
            boned->field_0x0 = 0;
        }
    } else {
        object = GetRootObject(pCharacter);
        PHILRemoveObject(object);
        object->field183_0x1d8 = 0;
        form->boned_physicing[(tS8)pCharacter->field_0x5].field_0x0 = 0;
    }
    pCharacter->field_0x14 = 0;
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00409300
// FUNCTION: CARMA2_SW 0x00409300
// FUNCTION: CARMA2_CHEAT 0x00409350
void C2_HOOK_FASTCALL SetObjectV(tPhysics_object* pObject, const br_vector3* pV) {
    tPhysics_object* child;

    BrVector3Copy(&pObject->v, pV);
    for (child = pObject->child; child != NULL; child = child->next) {
        SetObjectV(child, pV);
    }
}

// SetObjectOmega

inline void C2_HOOK_FASTCALL MakePartPhysicallyActive(tPhysics_object* pObject, const br_vector3* pV) {

#ifdef REC2_CHEAT
    if (gAction_replay_mode) {
        PDFatalError("Spam spam spam spam!");
    }
#endif
    pObject->disable_move_rotate = 0;
    if (pV != NULL) {
        SetObjectV(pObject, pV);
    }
    PHILMakeObjectActive(pObject, NULL, NULL, 1);
    pObject->field_0xed = 1;
    PHILSetObjectProperty(pObject, 0, 1.0);
    PHILSetObjectProperty(pObject, 3, 0);
    PHILSetObjectProperty(pObject, 4, 0);
    PHILSetObjectProperty(pObject, 5, 0);
}

inline void C2_HOOK_FASTCALL TurnPhysicsOn(tPed_character_instance* pCharacter) {
    tPhysics_object* object;

    object = (pCharacter->field_0x14 & 0x1) ? pCharacter->personality->form->simple_physicing[(tS8)pCharacter->field_0x5].collision_info : GetRootObject(pCharacter);
    MakePartPhysicallyActive(object, &pCharacter->field_0xd8);
    pCharacter->field_0x14 |= 0x4;
}

inline int C2_HOOK_FASTCALL MakeCharacterPhysicworthy(tPed_character_instance* pCharacter) {

    if (pCharacter->field_0x14 & 0x4) {
        return 0x17;
    }
    if (pCharacter->field_0x14 == 0) {
        return 0x15;
    }
    TurnPhysicsOn(pCharacter);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00409340
// FUNCTION: CARMA2_SW 0x00409340
// FUNCTION: CARMA2_CHEAT 0x00409390
void C2_HOOK_FASTCALL RecalculateOrientationOfRoot(tPed_character_instance* pCharacter) {
    tPed_form* form;
    br_matrix34* character_matrix;
    br_matrix34 mat;

    form = pCharacter->personality->form;
    character_matrix = GetCharacterMatrixPtr(pCharacter);
    BrMatrix34LPInverse(&mat, &form->moves[pCharacter->field_0x7].move->frames[pCharacter->field_0x1c].mat);
    BrMatrix34Mul(&pCharacter->field_0x8c, &mat, character_matrix);
    BrVector3Set((br_vector3*)pCharacter->field_0x8c.m[3], 0.0f, 0.0f, 0.0f);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00409400
// FUNCTION: CARMA2_SW 0x00409400
// FUNCTION: CARMA2_CHEAT 0x00409450
int C2_HOOK_FASTCALL BonerActiveHalted2(tPed_character_instance* pCharacter, undefined4 pArg2) {
    tPhysics_object* object;

    object = (pCharacter->field_0x14 & 0x1) ? pCharacter->personality->form->simple_physicing[(tS8)pCharacter->field_0x5].collision_info : GetRootObject(pCharacter);
    RecalculateOrientationOfRoot(pCharacter);
    SetCharacterBonePositions(pCharacter, 3, 0);
    pCharacter->field_0x14 &= ~0x4;
    if (gPed_vtable->active_halted != NULL && !gPed_vtable->active_halted(pCharacter, object)) {
        pCharacter->field_0x14 |= 0x4;
        return 0;
    }
    object->disable_move_rotate = 1;
    BrVector3Copy(&pCharacter->field_0xd8, &object->v);
    PHILSetObjectProperty(object, 3, 1);
    PHILSetObjectProperty(object, 4, 1);
    PHILSetObjectProperty(object, 5, 1);
    return 1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004093e0
// FUNCTION: CARMA2_SW 0x004093e0
// FUNCTION: CARMA2_CHEAT 0x00409430
int C2_HOOK_FASTCALL CharacterNoLongerPhysicworthy(tPed_character_instance* pCharacter) {

    if ((pCharacter->field_0x14 & 4) == 0) {
        return 0x1f;
    }
    BonerActiveHalted2(pCharacter, 1);
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00409570
// FUNCTION: CARMA2_SW 0x00409570
// FUNCTION: CARMA2_CHEAT 0x004095c0
int C2_HOOK_CDECL SetCharacterPhysicsLevel(tPed_character_instance* pCharacter, tU32 pLevel, ...) {
    va_list ap;
    int result;

    result = 0;
    if ((int)pLevel < 5) {
        result = CharacterNoLongerPhysicworthy(pCharacter);
    }
    if ((int)pLevel < 1) {
        result = CharacterNoLongerCollideworthy(pCharacter);
    }
    if (pLevel != 0) {
        va_start(ap, pLevel);
        result = MakeCharacterCollideworthy(pCharacter, pLevel & 0x2, va_arg(ap, int));
        va_end(ap);
        if (result == 0x17) {
            result = 0;
        }
        if ((pLevel & 0x4) && result == 0) {
            result = MakeCharacterPhysicworthy(pCharacter);
            if (result == 0x17) {
                result = 0;
            }
        }
    }
    return result;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004096f0
// FUNCTION: CARMA2_SW 0x004096f0
// FUNCTION: CARMA2_CHEAT 0x00409760
void C2_HOOK_FASTCALL StopCharacterMorphing(tPed_character_instance* pCharacter) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0x1c, 0x1c);

    if (pCharacter->field_0xbc != NULL) {
        pCharacter->field_0xbc->field_0x4 = 0.f;
        if (pCharacter->field_0xbc->field_0x2c) {
            RecalculateOrientationOfRoot(pCharacter);
        }
        pCharacter->field_0xbc = NULL;
        SetCharacterBonePositions(pCharacter, 0, 0);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004097b0
// STUB: CARMA2_SW 0x004097b0
// STUB: CARMA2_CHEAT 0x00409820
int C2_HOOK_FASTCALL MorphCharacterBonePositions(tPed_character_instance* pPed, tU32 pArg2) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00409c20
// FUNCTION: CARMA2_SW 0x00409c20
// FUNCTION: CARMA2_CHEAT 0x00409c90
inline int C2_HOOK_FASTCALL StopCharacterMove(tPed_character_instance* pCharacter, tU32 pTime) {
    int result;

    result = 0;
    pCharacter->field_0x1c = pCharacter->personality->form->moves[pCharacter->field_0x7].move->count_frames - 1;
    if (pCharacter->field_0x9 & 0x2) {
        pCharacter->field_0x9 &= ~0x2;
        result = gPed_vtable->move_completed(pCharacter);
    }
    if (pCharacter->field_0x8 >= 0) {
        SetCharacterMove(pCharacter, pCharacter->field_0x8, (float)pCharacter->field_0x20, 0, (pCharacter->field_0x9 & 0x4) >> 2, pTime);
        return 1;
    } else {
        pCharacter->field_0x1c = 0;
        return result;
    }
}

// FUNCTION: CARMA2_HW 0x00409ca0
// FUNCTION: CARMA2_SW 0x00409ca0
// FUNCTION: CARMA2_CHEAT 0x00409d10
void C2_HOOK_FASTCALL MungeCharacterAnimation(tPed_character_instance* pCharacter, tU32 pTime, int pArg3) {
    br_matrix34* mat;
    tPed_move* move;
    int i;
    double t;
    br_vector3 old_pos;
    int frames;
    float f;

    frames = 0;
    if (0 > pCharacter->field_0x7) {
        return;
    }
    if ((pCharacter->field_0x14 & 0x4) && (pCharacter->field_0x14 & 0x2) && pCharacter->field_0xe8 == NULL) {
        return;
    }
    if (pCharacter->field_0xbc != NULL) {
        if (MorphCharacterBonePositions(pCharacter, pTime - pCharacter->field_0x24)) {
            pCharacter->field_0x24 = pTime;
            return;
        }
        pCharacter->field_0x24 = pTime - pCharacter->field_0x1e;
    }
    move = pCharacter->personality->form->moves[pCharacter->field_0x7].move;
    mat = GetCharacterMatrixPtr(pCharacter);
    old_pos = *(br_vector3*)mat->m[3];
    if (pCharacter->field_0x1e != 0) {
        if (!pCharacter->field_0x24) {
            SetCharacterBonePositions(pCharacter, 0, 0);
        } else {
            f = (float)(int)(pTime - pCharacter->field_0x24) / pCharacter->field_0x1e;
            if (f > 10.0f) {
                f = 10.0f;
            } else if (f < -10.0f) {
                f = -10.0f;
            }
            t = pCharacter->field_0x1c + (f + pCharacter->field_0x18);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float '/'int ', possible loss of data
#endif
            pCharacter->field_0x18 = t - floor(t);
            frames = floor(t) - pCharacter->field_0x1c;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
            if (0 < frames) {
                for (i = 0; i < frames; i++) {
                    pCharacter->field_0x1c++;
                    if (pCharacter->personality->form->moves[pCharacter->field_0x7].move->count_frames <= pCharacter->field_0x1c) {
                        if (gAction_replay_mode) {
                            if (move->move_flags & 0x1) {
                                pCharacter->field_0x1c--;
                                i = frames - 1;
                            } else {
                                pCharacter->field_0x1c = 0;
                            }
                        } else if (StopCharacterMove(pCharacter, pTime)) {
                            SetCharacterBonePositions(pCharacter, 0, 0);
                            break;
                        }
                    }
                    if (i == frames - 1) {
                        SetCharacterBonePositions(pCharacter, 0, 1);
                    } else {
                        SetCharacterBonePositions(pCharacter, 2, 1);
                    }
                }
            } else if (frames < 0) {
                for (i = frames; i < 0; i++) {
                    if (i < -1) {
                        SetCharacterBonePositions(pCharacter, 2, 1);
                    } else {
                        SetCharacterBonePositions(pCharacter, 0, 1);
                    }
                    pCharacter->field_0x1c--;
                    if (pCharacter->field_0x1c < 0) {
                        if (move->move_flags & 0x1) {
                            pCharacter->field_0x1c++;
                            SetCharacterBonePositions(pCharacter, 3, 1);
                            i = 0;
                        } else {
                            pCharacter->field_0x1c = pCharacter->personality->form->moves[pCharacter->field_0x7].move->count_frames - 1;
                        }
                    }
                }
            }
            if (!frames && ((pCharacter->field_0x14 & 0x4) || gAction_replay_mode)) {
                SetCharacterBonePositions(pCharacter, 0, 0);
            }
        }
    }
    pCharacter->field_0x24 = pTime;
    if (frames != 0) {
        BrVector3Sub(&pCharacter->field_0xd8, (br_vector3*)mat->m[3], &old_pos);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '/=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
        pCharacter->field_0xd8.v[0] /= pCharacter->field_0x1e * (float)frames * 0.001;
        pCharacter->field_0xd8.v[1] /= pCharacter->field_0x1e * (float)frames * 0.001;
        pCharacter->field_0xd8.v[2] /= (float)frames * pCharacter->field_0x1e * 0.001;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    } else if (!pCharacter->field_0x1e) {
        BrVector3Set(&pCharacter->field_0xd8, 0.0, 0.0f, 0.0f);
    }
}

inline void C2_HOOK_FASTCALL SetOnGroundVector(tPed_character_instance* pCharacter, br_vector3* pPos, br_vector3* pNew_pos) {
    br_scalar y;

    y = FindYVerticallyBelow2(pPos);
    BrVector3Set(pNew_pos, pPos->v[0], y + pCharacter->personality->moves[pCharacter->field_0x7].grounding_offset, pPos->v[2]);
}

inline void C2_HOOK_FASTCALL ResetAnimation(tPed_character_instance* pCharacter) {

    pCharacter->field_0x1c = 0;
    pCharacter->field_0x24 = 0;
    pCharacter->field_0x18 = 0;
    pCharacter->field_0x8 = -1;
    if (pCharacter->field_0xbc != NULL) {
        pCharacter->field_0xbc->field_0x4 = 0.0f;
        pCharacter->field_0xbc = NULL;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0040a050
// FUNCTION: CARMA2_SW 0x0040a050
// FUNCTION: CARMA2_CHEAT 0x0040a0c0
int C2_HOOK_FASTCALL SetCharacterMove(tPed_character_instance* pPed, int pMove_action, float pSpeed, int pArg4, int pArg5, tU32 pTime) {
    tPed_personality* personality;
    tPed_form* form;
    tPed_move* original_ped_move;
    tPed_move* ped_move;
    tPed_move_frame* ped_frame;
    br_matrix34* character_matrix;
    int restart;
    int i;
    int original_move_index;
    tS16 original_speed;
    tS16 speed;
    float new_speed;
    float sum;
    br_euler e;
    br_vector3 offset;

    personality = pPed->personality;
    form = personality->form;
    if (pPed->field_0x7 >= 0) {
        original_ped_move = pPed->personality->form->moves[pPed->field_0x7].move;
    } else {
        original_ped_move = NULL;
    }
    character_matrix = GetCharacterMatrixPtr(pPed);
    restart = pMove_action & 0x40000000;
    pMove_action &= ~0x40000000;
    original_move_index = pPed->field_0x7;
    if (0 <= pMove_action) {
        for (i = 0; i < form->count_moves; i++) {
            if (form->moves[i].id == pMove_action) {
                if (pArg4 < 0) {
                    pPed->field_0x8 = i;
                    if (pArg5 != 0) {
                        pPed->field_0x9 |= 0x4;
                    } else {
                        pPed->field_0x9 &= ~0x4;
                    }
                } else {
                    pPed->field_0x7 = i;
                    if (pArg5 != 0) {
                        pPed->field_0x9 |= 0x2;
                    } else {
                        pPed->field_0x9 &= ~0x2;
                    }
                    pPed->field_0x8 = -1;
                }
                break;
            }
        }
        if (i == form->count_moves) {
            return 2;
        }
    }
    original_speed = pPed->field_0x1e;
    if (pSpeed >= 0.0f) {
        new_speed = pSpeed;
    } else {
        new_speed = -(form->moves[pPed->field_0x7].move->frametime * pSpeed);
    }
    speed = (tS16)new_speed;
    if (pArg4 < 0) {
        pPed->field_0x20 = speed;
    } else {
        pPed->field_0x1e = speed;
    }
    if (original_move_index >= 0 && ((form->moves[original_move_index].id == pMove_action && !restart) || pMove_action < 0 || pArg4 < 0)) {
        return 1;
    }
    ped_move = personality->form->moves[pPed->field_0x7].move;
    BrVector3Set(&offset, 0.0f, 0.0f, 0.0f);
    if (original_ped_move != NULL && original_ped_move->field_0x2a == 0 && !gPed_overall_movement_disabled) {
        for (i = pPed->field_0x1c; i > 0; i--) {
            BrVector3Accumulate(&offset, (br_vector3*)original_ped_move->frames[i].mat.m[3]);
        }
    }
    if (original_ped_move != NULL) {
        ped_frame = &original_ped_move->frames[pPed->field_0x1c];
    }
    ResetAnimation(pPed);
    if (pArg4 != 0 && original_ped_move != NULL && pTime != 0) {
        for (i = 0; i < 20; i++) {
            if (gPed_morphs[i].field_0x4 == 0.0f) {
                pPed->field_0xbc = &gPed_morphs[i];
                break;
            }
        }
    }
    if (pPed->field_0xbc == NULL) {
        pArg4 = 0;
    }
    if (pArg4 != 0) {
        pPed->field_0xbc->field_0x20 = original_ped_move->field_0x40;
        sum = 0.0f;
        if (original_speed != 0 && original_ped_move->field_0x2a == 0) {
            pPed->field_0xbc->field_0x8.v[0] = (br_scalar)(pPed->field_0xbc->field_0x20.v[0] / (double)(original_ped_move->count_frames * original_speed));
            pPed->field_0xbc->field_0x8.v[1] = (br_scalar)(pPed->field_0xbc->field_0x20.v[1] / (double)(original_ped_move->count_frames * original_speed));
            pPed->field_0xbc->field_0x8.v[2] = (br_scalar)(pPed->field_0xbc->field_0x20.v[2] / (double)(original_ped_move->count_frames * original_speed));
        } else {
            BrVector3Set(&pPed->field_0xbc->field_0x8, 0.0f, 0.0f, 0.0f);
        }
        if (speed != 0 && ped_move->field_0x2a == 0) {
            pPed->field_0xbc->field_0x14.v[0] = (br_scalar)(ped_move->field_0x34.v[0] / (double)(ped_move->count_frames * speed));
            pPed->field_0xbc->field_0x14.v[1] = (br_scalar)(ped_move->field_0x34.v[1] / (double)(ped_move->count_frames * speed));
            pPed->field_0xbc->field_0x14.v[2] = (br_scalar)(ped_move->field_0x34.v[2] / (double)(ped_move->count_frames * speed));
        } else {
            BrVector3Set(&pPed->field_0xbc->field_0x14, 0.0f, 0.0f, 0.0f);
        }
        e.order = 0;
        BrMatrix34ToEuler(&e, &ped_frame->mat);
        pPed->field_0xbc->field_0x2d[0][0] = e.a >> 8;
        pPed->field_0xbc->field_0x2d[0][1] = e.b >> 8;
        pPed->field_0xbc->field_0x2d[0][2] = e.c >> 8;
        BrMatrix34ToEuler(&e, &ped_move->frames[0].mat);
        pPed->field_0xbc->field_0x2d[0][3] = (e.a >> 8) - pPed->field_0xbc->field_0x2d[0][0];
        pPed->field_0xbc->field_0x2d[0][4] = (e.b >> 8) - pPed->field_0xbc->field_0x2d[0][1];
        pPed->field_0xbc->field_0x2d[0][5] = (e.c >> 8) - pPed->field_0xbc->field_0x2d[0][2];
        for (i = 1; i < form->count_bones; i++) {
            pPed->field_0xbc->field_0x2d[i][0] = ped_frame->axis[i].euler1;
            pPed->field_0xbc->field_0x2d[i][1] = ped_frame->axis[i].euler2;
            pPed->field_0xbc->field_0x2d[i][2] = ped_frame->axis[i].euler3;
            pPed->field_0xbc->field_0x2d[i][3] = ped_move->frames[0].axis[i].euler1 - ped_frame->axis[i].euler1;
            pPed->field_0xbc->field_0x2d[i][4] = ped_move->frames[0].axis[i].euler2 - ped_frame->axis[i].euler2;
            pPed->field_0xbc->field_0x2d[i][5] = ped_move->frames[0].axis[i].euler3 - ped_frame->axis[i].euler3;
            sum += abs(pPed->field_0xbc->field_0x2d[i][3]) + abs(pPed->field_0xbc->field_0x2d[i][4]) + abs(pPed->field_0xbc->field_0x2d[i][5]);
        }
        pPed->field_0xbc->field_0x2c = (pArg4 & 0x40000000) != 0;
        pPed->field_0xbc->field_0x0 = 0.0f;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
        pPed->field_0xbc->field_0x4 = 1.0 / (sum / (form->count_bones * 3.0) * (float)(pArg4 & ~0x40000000) / 64.0);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        pPed->field_0x24 = 0;
    }
    if (gPed_retain_root_mode) {
        RecalculateOrientationOfRoot(pPed);
        SetCharacterBonePositions(pPed, 3, 0);
    } else {
        if (personality->moves[pPed->field_0x7].grounding_mode == ePed_personality_grounded) {
            SetOnGroundVector(pPed, (br_vector3*)character_matrix->m[3], (br_vector3*)character_matrix->m[3]);
        }
        SetCharacterBonePositions(pPed, 0, 0);
    }
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0040aed0
// FUNCTION: CARMA2_SW 0x0040aec0
// FUNCTION: CARMA2_CHEAT 0x0040af40
void C2_HOOK_FASTCALL DRMatrix34RotateCos(br_matrix34* pDest, const br_vector3* pAxis, br_scalar pCos_a) {
    br_scalar s;
    br_scalar t;
    br_scalar txy;
    br_scalar txz;
    br_scalar tyz;
    br_scalar sx;
    br_scalar sy;
    br_scalar sz;
    br_scalar c;

    if (pCos_a < -1.0f) {
        c = -1.0f;
    } else if (pCos_a > 1.0f) {
        c = 1.0f;
    } else {
        c = pCos_a;
    }
    s = (br_scalar)sqrt(1.0f - c * c);
    t = 1.0f - c;
    txy = t * (pAxis->v[0] * pAxis->v[1]);
    txz = t * (pAxis->v[0] * pAxis->v[2]);
    tyz = t * (pAxis->v[1] * pAxis->v[2]);
    sx = s * pAxis->v[0];
    sy = s * pAxis->v[1];
    sz = s * pAxis->v[2];
    pDest->m[0][0] = t * (pAxis->v[0] * pAxis->v[0]) + c;
    pDest->m[0][1] = txy + sz;
    pDest->m[0][2] = txz - sy;
    pDest->m[1][0] = txy - sz;
    pDest->m[1][1] = t * (pAxis->v[1] * pAxis->v[1]) + c;
    pDest->m[1][2] = tyz + sx;
    pDest->m[2][0] = txz + sy;
    pDest->m[2][1] = tyz - sx;
    pDest->m[2][2] = t * (pAxis->v[2] * pAxis->v[2]) + c;
    pDest->m[3][0] = pDest->m[3][1] = pDest->m[3][2] = 0.0f;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0040b030
// FUNCTION: CARMA2_SW 0x0040b020
// FUNCTION: CARMA2_CHEAT 0x0040b0a0
void C2_HOOK_FASTCALL DropPointOntoPlane(const br_vector3* pPoint, const br_vector3* pPlane, br_vector3* pDest) {
    float dot;

    dot = BrVector3Dot(pPlane, pPoint);
    BrVector3Scale(pDest, pPlane, -dot);
    BrVector3Accumulate(pDest, pPoint);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0040a730
// FUNCTION: CARMA2_SW 0x0040a730
// FUNCTION: CARMA2_CHEAT 0x0040a7a0
void C2_HOOK_FASTCALL SetCharacterDirection(tPed_character_instance* pPed, const br_vector3* pDir, const br_vector3* pUp) {
    br_vector3 dropped_move_dir;
    br_vector3 dropped_dir;
    br_matrix34 mat;
    br_vector3 move_dir;
    int keep_direction;
    br_vector3 axis;
    tPed_move* move;
    br_matrix34 rot_up;
    br_matrix34* character_matrix;
    br_vector3 cross;
    br_vector3 norm_dir;
    br_matrix34 inverse;
    br_vector3 norm_up;
    br_vector3 norm_dropped_dir;
    br_scalar cos_a;
    br_vector3 original_pos;
    br_matrix34 rot_dir;

    if (pPed->field_0x7 < 0) {
        return;
    }
    if ((pPed->field_0x14 & 0x4) && !gAction_replay_mode) {
        return;
    }
    if (pDir == NULL) {
        pDir = &pPed->field_0xc0;
        pUp = &pPed->field_0xcc;
        keep_direction = 1;
    } else {
        BrVector3Normalise(&pPed->field_0xc0, pDir);
        pPed->field_0xcc = *pUp;
        keep_direction = 0;
    }
    move = pPed->personality->form->moves[pPed->field_0x7].move;
    character_matrix = GetCharacterMatrixPtr(pPed);
    BrMatrix34Inverse(&inverse, &pPed->field_0x8c);
    original_pos = *(br_vector3*)character_matrix->m[3];
    BrVector3Set((br_vector3*)character_matrix->m[3], 0.0f, 0.0f, 0.0f);
    BrMatrix34Mul(&mat, character_matrix, &inverse);
    if (pUp != NULL) {
        BrVector3Normalise(&norm_up, pUp);
    } else {
        BrVector3Set(&norm_up, 0.0f, 1.0f, 0.0f);
    }
    BrVector3Normalise(&norm_dir, pDir);
    BrVector3Copy(&move_dir, &move->field_0x40);
    if (pPed->field_0xbc != NULL) {
        move_dir.v[0] = (1.0f - pPed->field_0xbc->field_0x0) * pPed->field_0xbc->field_0x20.v[0] + pPed->field_0xbc->field_0x0 * move_dir.v[0];
        move_dir.v[1] = (1.0f - pPed->field_0xbc->field_0x0) * pPed->field_0xbc->field_0x20.v[1] + pPed->field_0xbc->field_0x0 * move_dir.v[1];
        move_dir.v[2] = (1.0f - pPed->field_0xbc->field_0x0) * pPed->field_0xbc->field_0x20.v[2] + pPed->field_0xbc->field_0x0 * move_dir.v[2];
        BrVector3Normalise(&move_dir, &move_dir);
    }
    DropPointOntoPlane(&norm_dir, &norm_up, &dropped_dir);
    DropPointOntoPlane(&move_dir, &norm_up, &dropped_move_dir);
    BrVector3Normalise(&norm_dropped_dir, &dropped_dir);
    BrVector3Normalise(&dropped_move_dir, &dropped_move_dir);
    cos_a = BrVector3Dot(&norm_dropped_dir, &dropped_move_dir);
    DRVector3SafeCrossXZ(&cross, &dropped_move_dir, &norm_dropped_dir);
    BrVector3Normalise(&axis, &cross);
    DRMatrix34RotateCos(&pPed->field_0x8c, &axis, cos_a);
    BrVector3Set(&cross, norm_up.v[2], 0.0f, -norm_up.v[0]);
    BrVector3Normalise(&axis, &cross);
    DRMatrix34RotateCos(&rot_up, &axis, norm_up.v[1]);
    BrMatrix34Pre(&pPed->field_0x8c, &rot_up);
    cos_a = BrVector3Dot(&norm_dropped_dir, &norm_dir);
    DRVector3SafeCross(&cross, &norm_dropped_dir, &norm_dir);
    BrVector3Normalise(&axis, &cross);
    DRMatrix34RotateCos(&rot_dir, &axis, cos_a);
    BrMatrix34Mul(&pPed->field_0x5c, &pPed->field_0x8c, &rot_dir);
    BrMatrix34Post(&mat, &pPed->field_0x8c);
    BrVector3Add((br_vector3*)mat.m[3], &original_pos, (br_vector3*)mat.m[3]);
    BrMatrix34LPNormalise(character_matrix, &mat);
    if (!keep_direction) {
        SetCharacterBonePositions(pPed, 3, 0);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0040b0a0
// FUNCTION: CARMA2_SW 0x0040b090
// FUNCTION: CARMA2_CHEAT 0x0040b110
void C2_HOOK_FASTCALL SetCharacterPosition(tPed_character_instance* pCharacter, br_vector3* pPos, int pArg3) {
    tPed_personality* personality;
    tPed_move* move;
    br_matrix34* mat;
    br_vector3 new_pos;
    br_vector3 delta;
    int i;
    int mode;

    if ((pCharacter->field_0x14 & 0x4) && !gAction_replay_mode) {
        return;
    }
    personality = pCharacter->personality;
    if (pCharacter->field_0x7 >= 0) {
        move = pCharacter->personality->form->moves[pCharacter->field_0x7].move;
    } else {
        move = NULL;
    }
    if (pCharacter->field_0x1c >= 0) {
        mode = pArg3;
    } else {
        mode = -1;
    }
    switch (mode) {
    case -1:
        new_pos = *pPos;
        break;
    case 0:
        SetOnGroundVector(pCharacter, pPos, &new_pos);
        break;
    case 1:
        BrVector3Set(&new_pos, pPos->v[0], pPos->v[1] + pCharacter->personality->moves[pCharacter->field_0x7].grounding_offset, pPos->v[2]);
        break;
    }
    mat = GetCharacterMatrixPtr(pCharacter);
    BrVector3Set(&delta, 0.0f, 0.0f, 0.0f);
    if (move != NULL && move->field_0x2a == 0) {
        for (i = pCharacter->field_0x1c; i > 0; i--) {
            BrVector3Accumulate(&delta, (br_vector3*)move->frames[i].mat.m[3]);
        }
        if (!(move->looping_reset_flags & 0x1)) {
            delta.v[0] = 0.0f;
        }
        if (!(move->looping_reset_flags & 0x2)) {
            delta.v[1] = 0.0f;
        }
        if (!(move->looping_reset_flags & 0x4)) {
            delta.v[2] = 0.0f;
        }
    }
    BrVector3Copy((br_vector3*)mat->m[3], &new_pos);
    if (!gAction_replay_mode) {
        BrVector3Scale(&delta, &delta, personality->moves[pCharacter->field_0x7].scale_factor);
        BrVector3Accumulate((br_vector3*)mat->m[3], &delta);
    }
    if ((pCharacter->field_0x14 & 0x1) && !gAction_replay_mode) {
        BrMatrix34Copy(&pCharacter->personality->form->simple_physicing[(tS8)pCharacter->field_0x5].collision_info->transform_matrix, mat);
    }
    SetCharacterBonePositions(pCharacter, 0, 0);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL DisposeClonedMaterials(void) {
    int i;

    for (i = 0; i < gCount_pedestrian_personality_cloned_materials; i++) {
        BrMaterialRemove(gPedestrian_character_cloned_materials[i]);
        BrMaterialFree(gPedestrian_character_cloned_materials[i]);
    }
    gCount_pedestrian_personality_cloned_materials = 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0040b2e0
// FUNCTION: CARMA2_SW 0x0040b2d0
// FUNCTION: CARMA2_CHEAT 0x0040b350
void C2_HOOK_FASTCALL DisposeAllBonerData(void) {

    DisposeAllLoadedRemaps();
    DisposeAllLoadedPersonalities();
    DisposeAllLoadedMoves();
    DisposeAllLoadedForms();
    ClearOutMorphs();
    DisposeClonedMaterials();
    gPed_overall_movement_disabled = 0;
}

// FUNCTION: CARMA2_HW 0x0040b420
// FUNCTION: CARMA2_SW 0x0040b410
// FUNCTION: CARMA2_CHEAT 0x0040b490
int C2_HOOK_FASTCALL SetCharacterBoneModel(tPed_character_instance* pCharacter, int pBone_index, int pModel_index, int pModel_set) {

    C2_HOOK_BUG_ON(REC2_ASIZE(pCharacter->personality->bones[0].models) != 4);

    if (pModel_index >= (int)REC2_ASIZE(pCharacter->personality->bones[0].models)
            || pBone_index >= pCharacter->personality->form->count_bones
            || pBone_index < 0
            || pCharacter->field_0x4 < 0) {
        return 0;
    }
    if (pModel_index < 0) {
        br_actor* actor;
        br_model* old_model;
        int i;

        actor = pCharacter->personality->form->actor_sets[pCharacter->field_0x4].actors[pBone_index];
        old_model = actor->model;
        for (i = 0; i < (int)REC2_ASIZE(pCharacter->personality->bones[pBone_index].models); i++) {
            if (pCharacter->personality->bones[pBone_index].models[i].models[pCharacter->field_0xa] == old_model) {
                break;
            }
        }
        if (i == REC2_ASIZE(pCharacter->personality->bones[pBone_index].models)) {
            i = 0;
        }
        actor->model = pCharacter->personality->bones[pBone_index].models[i].models[pModel_set];
        pCharacter->field_0xa = (tS8)pModel_set;
    } else {
        br_model* model;

        pCharacter->field_0xa = (tS8)pModel_set;
        model = pCharacter->personality->bones[pBone_index].models[pModel_index].models[pCharacter->field_0xa];
        if (model == NULL) {
            return 0;
        }
        pCharacter->personality->form->actor_sets[pCharacter->field_0x4].actors[pBone_index]->model = model;
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x0040b500
// FUNCTION: CARMA2_SW 0x0040b4f0
void C2_HOOK_FASTCALL SetCharacterBoneModelP(tPed_character_instance* pCharacter, int pBone_index, br_model* pModel, int pArg4) {
    if (pCharacter->field_0x4 >= 0) {
        pCharacter->field_0xa = (tS8)pArg4;
        pCharacter->personality->form->actor_sets[(tS8)pCharacter->field_0x4].actors[pBone_index]->model = pModel;
    }
}

// FUNCTION: CARMA2_HW 0x0040b530
// FUNCTION: CARMA2_SW 0x0040b520
// FUNCTION: CARMA2_CHEAT 0x0040b5a0
void C2_HOOK_FASTCALL SetCharacterAllBonesModel(tPed_character_instance* pCharacter, int pModel_index, int pModel_set) {
    int i;

    for (i = 0; i < pCharacter->personality->form->count_bones; i++) {
        SetCharacterBoneModel(pCharacter, i, pModel_index, pModel_set);
    }
}

// FUNCTION: CARMA2_HW 0x0040b570
// FUNCTION: CARMA2_SW 0x0040b560
// FUNCTION: CARMA2_CHEAT 0x0040b5e0
br_model* C2_HOOK_FASTCALL GetCharacterBoneModel(tPed_character_instance* pCharacter, int pBone_index) {

    return pCharacter->personality->form->actor_sets[pCharacter->field_0x4].actors[pBone_index]->model;
}

// FUNCTION: CARMA2_HW 0x0040b590
// FUNCTION: CARMA2_SW 0x0040b580
// FUNCTION: CARMA2_CHEAT 0x0040b600
int C2_HOOK_FASTCALL GetCharacterModelSet(tPed_character_instance* pCharacter) {
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPed_character_instance, field_0xa, 0xa);

    return pCharacter->field_0xa;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// BonerPassiveCollision

// FUNCTION: CARMA2_HW 0x0040b760
// FUNCTION: CARMA2_SW 0x0040b750
int C2_HOOK_FASTCALL BonerActiveHalted(tPed_character_instance* pCharacter) {

    return BonerActiveHalted2(pCharacter, 0);
}

// BonerPedMovedByPhysics

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x0040b860
// STUB: CARMA2_SW 0x0040b850
// STUB: CARMA2_CHEAT 0x0040b8e0
int C2_HOOK_FASTCALL DismemberCharacter(tPed_character_instance* pCharacter, int pBone_index, br_vector3* pVelocity, br_vector3* pAngular_velocity) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0040bae0
// FUNCTION: CARMA2_SW 0x0040bad0
// FUNCTION: CARMA2_CHEAT 0x0040bb80
float C2_HOOK_FASTCALL GetClearanceFromCharacterInstance(tPed_character_instance* pCharacter, int pMoveNum) {

    if (pMoveNum < 0 || pMoveNum > pCharacter->personality->form->count_moves) {
        BrFailure("MoveNum out of range in GetClearance()");
    }
    return pCharacter->personality->moves[pMoveNum].grounding_offset;
}

// VectorScaleVector

// ScaleCharacterBone

// ScaleCollisionObject

// ScaleFormBone

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x0040c420
// STUB: CARMA2_SW 0x0040c410
// STUB: CARMA2_CHEAT 0x0040c4c0
void C2_HOOK_FASTCALL ScaleBone(int pBone_index, br_vector3* pScale, int pArg3) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0040c490
// FUNCTION: CARMA2_SW 0x0040c480
// FUNCTION: CARMA2_CHEAT 0x0040c530
void C2_HOOK_FASTCALL MungeAllCharacterMaterials(material_cbfn* pCallback) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gPed_personalities) != 50);
    C2_HOOK_BUG_ON(REC2_ASIZE(gPedestrian_character_cloned_materials) != 50);
    C2_HOOK_BUG_ON(REC2_ASIZE(gPed_sin_table) != 256);

    for (i = 0; i < (int)REC2_ASIZE(gPed_personalities); i++) {
        if (gPed_personalities[i] != NULL) {
            pCallback(gPed_personalities[i]->bones[0].models[0].models[0]->faces[0].material);
        }
    }
    for (i = 0; i < gCount_pedestrian_personality_cloned_materials; i++) {
        pCallback(gPedestrian_character_cloned_materials[i]);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0040c4e0
// FUNCTION: CARMA2_SW 0x0040c4d0
// FUNCTION: CARMA2_CHEAT 0x0040c580
void C2_HOOK_FASTCALL MungeAllCharacterObjects(void (C2_HOOK_FASTCALL *pCallback)(tPhysics_object*)) {
    tPed_form** form;
    int i;
    int j;
    int k;

    for (i = 0; i < (int)REC2_ASIZE(gPed_forms); i++) {
        form = &gPed_forms[i];
        if (*form != NULL) {
            for (j = 0; j < (*form)->max_boned_physicing_at_once; j++) {
                for (k = 0; k < (*form)->count_bones; k++) {
                    pCallback((*form)->boned_physicing[j].collision_infos[k]);
                }
            }
            for (j = 0; j < (*form)->max_simple_physicing_at_once; j++) {
                pCallback((*form)->simple_physicing[j].collision_info);
            }
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0040c560
// FUNCTION: CARMA2_SW 0x0040c550
// FUNCTION: CARMA2_CHEAT 0x0040c600
void C2_HOOK_FASTCALL MungeAllCharacterModels(void (C2_HOOK_FASTCALL *pCallback)(br_model*)) {
    int i;
    int j;
    int k;
    int l;
    tPed_personality_bone* bone;

    for (i = 0; i < (int)REC2_ASIZE(gPed_personalities); i++) {
        if (gPed_personalities[i] != NULL) {
            for (j = 0; j < gPed_personalities[i]->form->count_bones; j++) {
                bone = &gPed_personalities[i]->bones[j];
                for (k = 0; k < (int)REC2_ASIZE(bone->models[0].models); k++) {
                    for (l = 0; l < (int)REC2_ASIZE(bone->models); l++) {
                        br_model* model = bone->models[l].models[k];

                        if (model != NULL) {
                            pCallback(model);
                        }
                    }
                }
            }
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0040c600
// FUNCTION: CARMA2_SW 0x0040c5f0
// FUNCTION: CARMA2_CHEAT 0x0040c6a0
void C2_HOOK_FASTCALL DisableOverallMovement(void) {
    gPed_overall_movement_disabled = 1;
}

// FUNCTION: CARMA2_HW 0x0040c610
// FUNCTION: CARMA2_SW 0x0040c600
// FUNCTION: CARMA2_CHEAT 0x0040c6b0
void C2_HOOK_FASTCALL EnableOverallMovement(void) {
    gPed_overall_movement_disabled = 0;
}

// FUNCTION: CARMA2_HW 0x0040c620
// FUNCTION: CARMA2_SW 0x0040c610
// FUNCTION: CARMA2_CHEAT 0x0040c6c0
void C2_HOOK_FASTCALL EnableRetainRootMode(void) {
    gPed_retain_root_mode = 1;
}

// FUNCTION: CARMA2_HW 0x0040c630
// FUNCTION: CARMA2_SW 0x0040c620
// FUNCTION: CARMA2_CHEAT 0x0040c6d0
void C2_HOOK_FASTCALL DisableRetainRootMode(void) {
    gPed_retain_root_mode = 0;
}
