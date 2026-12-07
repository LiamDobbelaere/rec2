/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "30-opponent.h"

#include <c2_hooks.h>
#include "00-car.h"
#include "08-loading1.h"
#include "13-crush1.h"
#include "15-displays.h"
#include "20-skidmark.h"
#include "23-piping.h"
#include "26-oppoproc.h"
#include "36-trig.h"
#include "39-oil.h"
#include "41-utility.h"
#include "53-controls.h"
#include "55-volume.h"
#include "56-aiworld.h"
#include "60-phil.h"
#include "70-packfile.h"
#include "globvars.h"
#include "globvrkm.h"
#include "globvrme.h"
#include "globvrpb.h"
#include "c2_math.h"
#include "c2_stdio.h"
#include "platform.h"
#include "rec2_macros.h"
#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <string.h>

#define CAR_SPEC_IS_ROZZER(CAR_SPEC) (VEHICLE_TYPE_FROM_ID((tU16)(CAR_SPEC)->car_ID) == eVehicle_rozzer)
#define CAR_SPEC_IS_OPPONENT(CAR_SPEC) (VEHICLE_TYPE_FROM_ID((tU16)(CAR_SPEC)->car_ID) == eVehicle_opponent)
#define GET_CAR_SPEED_FACTOR(CAR) (CAR_SPEC_IS_ROZZER(CAR) ? gCop_speed_factor : gOpponent_speed_factor)

// GLOBAL: CARMA2_HW 0x0065a3bc
// GLOBAL: CARMA2_SW 0x00654cd4
// GLOBAL: CARMA2_CHEAT 0x00660d48
const char* gCop_name = "Faceless Cop";

// GLOBAL: CARMA2_HW 0x0065a3c0
// GLOBAL: CARMA2_SW 0x00654cd8
// GLOBAL: CARMA2_CHEAT 0x00660d4c
const char* gDrone_name = "Innocent Civilian";

// GLOBAL: CARMA2_HW 0x0065a3c4
// GLOBAL: CARMA2_SW 0x00654cdc
// GLOBAL: CARMA2_CHEAT 0x00660d50
int gBIG_APC_index = -1;

// GLOBAL: CARMA2_HW 0x0065a3c8
// GLOBAL: CARMA2_SW 0x00654ce0
// GLOBAL: CARMA2_CHEAT 0x00660d54
int gChallenger_index__opponent = -1;

// GLOBAL: CARMA2_HW 0x0065a3cc
// GLOBAL: CARMA2_SW 0x00654ce4
// GLOBAL: CARMA2_CHEAT 0x00660d58
float gOpponent_nastyness_frigger = 1.0f;

// GLOBAL: CARMA2_HW 0x0074a684
// GLOBAL: CARMA2_SW 0x00741144
// GLOBAL: CARMA2_CHEAT 0x00751d24
int gMinTimeOpponentRepair;

// GLOBAL: CARMA2_HW 0x0074a688
// GLOBAL: CARMA2_SW 0x00741148
// GLOBAL: CARMA2_CHEAT 0x00751d28
int gMaxTimeOpponentRepair;

// GLOBAL: CARMA2_HW 0x00676850
// GLOBAL: CARMA2_SW 0x00670fc0
// GLOBAL: CARMA2_CHEAT 0x0067e100
int gMats_allocated;

// GLOBAL: CARMA2_HW 0x00676858
// GLOBAL: CARMA2_SW 0x00670fc8
// GLOBAL: CARMA2_CHEAT 0x0067e108
br_material* gMat_dk_yel;

// GLOBAL: CARMA2_HW 0x0067685c
// GLOBAL: CARMA2_SW 0x00670fcc
// GLOBAL: CARMA2_CHEAT 0x0067e10c
br_material* gMat_md_yel;

// GLOBAL: CARMA2_HW 0x00676860
// GLOBAL: CARMA2_SW 0x00670fd0
// GLOBAL: CARMA2_CHEAT 0x0067e110
br_material* gMat_lt_yel;

// GLOBAL: CARMA2_HW 0x00676864
// GLOBAL: CARMA2_SW 0x00670fd4
// GLOBAL: CARMA2_CHEAT 0x0067e114
br_material* gMat_dk_red;

// GLOBAL: CARMA2_HW 0x00676868
// GLOBAL: CARMA2_SW 0x00670fd8
// GLOBAL: CARMA2_CHEAT 0x0067e118
br_material* gMat_md_red;

// GLOBAL: CARMA2_HW 0x0067686c
// GLOBAL: CARMA2_SW 0x00670fdc
// GLOBAL: CARMA2_CHEAT 0x0067e11c
br_material* gMat_lt_red;

// GLOBAL: CARMA2_HW 0x00676870
// GLOBAL: CARMA2_SW 0x00670fe0
// GLOBAL: CARMA2_CHEAT 0x0067e120
br_material* gMat_dk_grn;

// GLOBAL: CARMA2_HW 0x00676874
// GLOBAL: CARMA2_SW 0x00670fe4
// GLOBAL: CARMA2_CHEAT 0x0067e124
br_material* gMat_md_grn;

// GLOBAL: CARMA2_HW 0x00676878
// GLOBAL: CARMA2_SW 0x00670fe8
// GLOBAL: CARMA2_CHEAT 0x0067e128
br_material* gMat_lt_grn;

// GLOBAL: CARMA2_HW 0x0067687c
// GLOBAL: CARMA2_SW 0x00670fec
// GLOBAL: CARMA2_CHEAT 0x0067e12c
br_material* gMat_dk_blu;

// GLOBAL: CARMA2_HW 0x00676880
// GLOBAL: CARMA2_SW 0x00670ff0
// GLOBAL: CARMA2_CHEAT 0x0067e130
br_material* gMat_lt_blu;

// GLOBAL: CARMA2_HW 0x00676884
// GLOBAL: CARMA2_SW 0x00670ff4
// GLOBAL: CARMA2_CHEAT 0x0067e134
br_material* gMat_dk_turq;

// GLOBAL: CARMA2_HW 0x00676888
// GLOBAL: CARMA2_SW 0x00670ff8
// GLOBAL: CARMA2_CHEAT 0x0067e138
br_material* gMat_lt_turq;

// GLOBAL: CARMA2_HW 0x0067688c
// GLOBAL: CARMA2_SW 0x00670ffc
// GLOBAL: CARMA2_CHEAT 0x0067e13c
br_material* gMat_dk_gry;

// GLOBAL: CARMA2_HW 0x00691754
// GLOBAL: CARMA2_SW 0x0068b7ac
// GLOBAL: CARMA2_CHEAT 0x00699104
tU32 gNext_grudge_reduction;

// GLOBAL: CARMA2_HW 0x00691724
// GLOBAL: CARMA2_SW 0x0068b77c
// GLOBAL: CARMA2_CHEAT 0x006990d0
int gGrudge_reduction_per_period;

// GLOBAL: CARMA2_HW 0x00691760
// GLOBAL: CARMA2_SW 0x0068b7b8
// GLOBAL: CARMA2_CHEAT 0x00699110
br_scalar gMinimum_yness_before_knackerisation;

// GLOBAL: CARMA2_HW 0x00691728
// GLOBAL: CARMA2_SW 0x0068b780
// GLOBAL: CARMA2_CHEAT 0x006990d4
tU32 gAcme_frame_count;

// GLOBAL: CARMA2_HW 0x00676890
// GLOBAL: CARMA2_SW 0x00671000
// GLOBAL: CARMA2_CHEAT 0x0067e140
br_material* gMat_md_gry;

// GLOBAL: CARMA2_HW 0x00676894
// GLOBAL: CARMA2_SW 0x00671004
// GLOBAL: CARMA2_CHEAT 0x0067e144
br_material* gMat_lt_gry;

// GLOBAL: CARMA2_HW 0x0067689c
// GLOBAL: CARMA2_SW 0x0067100c
// GLOBAL: CARMA2_CHEAT 0x0067e14c
int gAI_world_alternate_frame;

// GLOBAL: CARMA2_HW 0x0069173c
// GLOBAL: CARMA2_SW 0x0068b794
// GLOBAL: CARMA2_CHEAT 0x006990e8
int gActive_car_list_rebuild_required;

// GLOBAL: CARMA2_HW 0x00691744
// GLOBAL: CARMA2_SW 0x0068b79c
// GLOBAL: CARMA2_CHEAT 0x006990f0
int gNumber_of_cops_before_faffage;

// GLOBAL: CARMA2_HW 0x00691758
// GLOBAL: CARMA2_SW 0x0068b7b0
// GLOBAL: CARMA2_CHEAT 0x00699108
int gNum_of_opponents_completing_race;

// GLOBAL: CARMA2_HW 0x00691740
// GLOBAL: CARMA2_SW 0x0068b798
// GLOBAL: CARMA2_CHEAT 0x006990ec
int gNum_of_opponents_getting_near;

// GLOBAL: CARMA2_HW 0x00691718
// GLOBAL: CARMA2_SW 0x0068b770
// GLOBAL: CARMA2_CHEAT 0x00698fc0
int gNum_of_opponents_pursuing;

// GLOBAL: CARMA2_HW 0x0069175c
// GLOBAL: CARMA2_SW 0x0068b7b4
// GLOBAL: CARMA2_CHEAT 0x0069910c
tU8* gBit_per_node;

// GLOBAL: CARMA2_HW 0x00691764
// GLOBAL: CARMA2_SW 0x0068b7bc
// GLOBAL: CARMA2_CHEAT 0x00699114
float gIn_view_distance;

// GLOBAL: CARMA2_HW 0x0069176c
// GLOBAL: CARMA2_SW 0x0068b7c4
// GLOBAL: CARMA2_CHEAT 0x0069911c
int gRoute_search_calls;

// GLOBAL: CARMA2_HW 0x0069174c
// GLOBAL: CARMA2_SW 0x0068b7a4
// GLOBAL: CARMA2_CHEAT 0x006990f8
int gRoute_search_last_target_count;

// GLOBAL: CARMA2_HW 0x0069172c
// GLOBAL: CARMA2_SW 0x0068b784
// GLOBAL: CARMA2_CHEAT 0x006990d8
int gRoute_search_target_count;

// GLOBAL: CARMA2_HW 0x0069171c
// GLOBAL: CARMA2_SW 0x0068b774
// GLOBAL: CARMA2_CHEAT 0x00698fc4
float gShortest_route_length;

// GLOBAL: CARMA2_HW 0x00691720
// GLOBAL: CARMA2_SW 0x0068b778
// GLOBAL: CARMA2_CHEAT 0x00698fc8
int gStart_jumped;

// GLOBAL: CARMA2_HW 0x00691750
// GLOBAL: CARMA2_SW 0x0068b7a8
// GLOBAL: CARMA2_CHEAT 0x006990fc
int gAcknowledged_start;

// GLOBAL: CARMA2_HW 0x0074c7c0
// GLOBAL: CARMA2_SW 0x00742e80
// GLOBAL: CARMA2_CHEAT 0x00753e60
tCar_spec* gActive_car_list[139];

// GLOBAL: CARMA2_HW 0x0074c9ec
// GLOBAL: CARMA2_SW 0x007430ac
// GLOBAL: CARMA2_CHEAT 0x0075408c
int gNum_active_cars;

// GLOBAL: CARMA2_HW 0x00691770
// GLOBAL: CARMA2_SW 0x0068b7c8
// GLOBAL: CARMA2_CHEAT 0x00699150
int gRoute_search_attempts;

#ifdef REC2_CHEAT
// GLOBAL: CARMA2_CHEAT 0x00698fd0
char gOppo_path_filename[256];

// GLOBAL: CARMA2_CHEAT 0x00699140
int gMade_path_filename;
#endif

// GLOBAL: CARMA2_HW 0x00691778
// GLOBAL: CARMA2_SW 0x0068b7d0
// GLOBAL: CARMA2_CHEAT 0x00699158
int gRoute_search_max_calls;

// GLOBAL: CARMA2_HW 0x00691774
// GLOBAL: CARMA2_SW 0x0068b7cc
// GLOBAL: CARMA2_CHEAT 0x00699154
int gRoute_search_total_calls;

// GLOBAL: CARMA2_HW 0x00691730
// GLOBAL: CARMA2_SW 0x0068b788
// GLOBAL: CARMA2_CHEAT 0x006990dc
float gDefinite_cop_pursuit_speed;

// GLOBAL: CARMA2_HW 0x00691734
// GLOBAL: CARMA2_SW 0x0068b78c
// GLOBAL: CARMA2_CHEAT 0x006990e0
float gDefinite_no_cop_pursuit_speed;

// GLOBAL: CARMA2_HW 0x00691738
// GLOBAL: CARMA2_SW 0x0068b790
// GLOBAL: CARMA2_CHEAT 0x006990e4
int gFirst_frame;

// GLOBAL: CARMA2_HW 0x00691748
// GLOBAL: CARMA2_SW 0x0068b7a0
// GLOBAL: CARMA2_CHEAT 0x006990f4
float gCop_pursuit_speed_percentage_multiplier;

// GLOBAL: CARMA2_HW 0x00691768
// GLOBAL: CARMA2_SW 0x0068b7c0
float gHead_on_cos_value;

#ifdef REC2_CHEAT
// GLOBAL: CARMA2_CHEAT 0x00698fb8
tS16 gMobile_section;

// GLOBAL: CARMA2_CHEAT 0x00699130
int gAlready_elasticating;
#endif

#ifdef REC2_CHEAT
// GLOBAL: CARMA2_CHEAT 0x00699100
int gProcessing_opponents;

// GLOBAL: CARMA2_CHEAT 0x00699148
tU32 gNext_elastication;

// GLOBAL: CARMA2_CHEAT 0x0069914c
tU32 gNext_write_during_elastication;

// GLOBAL: CARMA2_CHEAT 0x00699120
br_actor* gOppo_path_actor;

// GLOBAL: CARMA2_CHEAT 0x00699124
br_model* gOppo_path_model;

// GLOBAL: CARMA2_CHEAT 0x00699128
int gMellow_opponents;

// GLOBAL: CARMA2_CHEAT 0x0069913c
int gOppo_paths_shown;

// GLOBAL: CARMA2_CHEAT 0x00660d38
const char* gPath_section_type_names[3] = {
    "General",
    "Race",
    "Cheat-only",
};
#endif

// FUNCTION: CARMA2_HW 0x004a8160
// FUNCTION: CARMA2_SW 0x004a42d0
// FUNCTION: CARMA2_CHEAT 0x004a9470
void C2_HOOK_CDECL DoNotDprintf(const char* pMessage, ...) {

}

static void C2_HOOK_FASTCALL ProcessCompleteRace(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);
static void C2_HOOK_FASTCALL ProcessRunAway(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);
static void C2_HOOK_FASTCALL ProcessFrozen(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);
void C2_HOOK_FASTCALL ProcessPursueAndTwat(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);
void C2_HOOK_FASTCALL ProcessReturnToStart(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);
void C2_HOOK_FASTCALL ProcessLevitate(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004aa900
// FUNCTION: CARMA2_SW 0x004a6a70
// FUNCTION: CARMA2_CHEAT 0x004abdf0
// STUB: CARMA2_CHEAT 0x004abdf0
void C2_HOOK_FASTCALL ProcessCurrentObjective(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {

    switch (pOpponent_spec->current_objective) {
    case eOOT_complete_race:
        ProcessCompleteRace(pOpponent_spec, pCommand);
        break;
    case eOOT_pursue_and_twat:
        ProcessPursueAndTwat(pOpponent_spec, pCommand);
        break;
    case eOOT_run_away:
        ProcessRunAway(pOpponent_spec, pCommand);
        break;
    case eOOT_get_near_player:
        ProcessGetNearPlayer(pOpponent_spec, pCommand);
        break;
    case eOOT_levitate:
        ProcessLevitate(pOpponent_spec, pCommand);
        break;
    case eOOT_knackered_and_freewheeling:
        memset(&pOpponent_spec->car_spec->keys, 0, sizeof(pOpponent_spec->car_spec->keys));
        pOpponent_spec->car_spec->acc_force = 0.0f;
        pOpponent_spec->car_spec->brake_force = 0.0f;
        pOpponent_spec->car_spec->curvature = 0.0f;
        break;
    case eOOT_frozen:
        ProcessFrozen(pOpponent_spec, pCommand);
        break;
    case eOOT_wait_for_some_hapless_sod:
        ProcessWaitForSomeHaplessSod(pOpponent_spec, pCommand);
        break;
    case eOOT_return_to_start:
        ProcessReturnToStart(pOpponent_spec, pCommand);
        break;
    default:
        break;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline tS16 C2_HOOK_FASTCALL ReallocExtraPathNodes(int pHow_many_then) {
    tPath_node* new_nodes;
    tS16 first_new_node;

    first_new_node = -1;
    if (pHow_many_then != 0) {
        first_new_node = gProgram_state.AI_vehicles.number_of_path_nodes;
        new_nodes = BrMemAllocate(sizeof(tPath_node) * (pHow_many_then + gProgram_state.AI_vehicles.number_of_path_nodes), kMem_oppo_new_nodes);
        memcpy(new_nodes, gProgram_state.AI_vehicles.path_nodes, sizeof(tPath_node) * gProgram_state.AI_vehicles.number_of_path_nodes);
        if (gProgram_state.AI_vehicles.path_nodes != NULL) {
            BrMemFree(gProgram_state.AI_vehicles.path_nodes);
        }
        gProgram_state.AI_vehicles.path_nodes = new_nodes;
        gProgram_state.AI_vehicles.number_of_path_nodes += pHow_many_then;
    }
    DoNotDprintf("ReallocExtraPathNodes(): Allocated %d bytes for %d path nodes",
        sizeof(tPath_node) * (pHow_many_then + gProgram_state.AI_vehicles.number_of_path_nodes),
        pHow_many_then);
    return first_new_node;
}

inline tS16 C2_HOOK_FASTCALL ReallocExtraPathSections(int pHow_many_then) {
    tPath_section* new_sections;
    tS16 first_new_section;

    first_new_section = -1;
    if (pHow_many_then != 0) {
        first_new_section = gProgram_state.AI_vehicles.number_of_path_sections;
        new_sections = BrMemAllocate(sizeof(tPath_section) * (pHow_many_then + gProgram_state.AI_vehicles.number_of_path_sections), kMem_oppo_new_sections);
        memcpy(new_sections, gProgram_state.AI_vehicles.path_sections, sizeof(tPath_section) * gProgram_state.AI_vehicles.number_of_path_sections);
        if (gProgram_state.AI_vehicles.path_sections != NULL) {
            BrMemFree(gProgram_state.AI_vehicles.path_sections);
        }
        gProgram_state.AI_vehicles.path_sections = new_sections;
        gProgram_state.AI_vehicles.number_of_path_sections += pHow_many_then;
    }
    DoNotDprintf("ReallocExtraPathSections(): Allocated %d bytes for %d path sections",
        sizeof(tPath_section) * (pHow_many_then + gProgram_state.AI_vehicles.number_of_path_sections),
        pHow_many_then);
    return first_new_section;
}

// FUNCTION: CARMA2_HW 0x004aa400
// FUNCTION: CARMA2_SW 0x004a6570
// FUNCTION: CARMA2_CHEAT 0x004ab8f0
inline int C2_HOOK_FASTCALL PointVisibleFromHere(br_vector3* pFrom, br_vector3* pTo) {
    br_vector3 from;
    br_vector3 dir;
    br_vector3 norm;
    br_scalar t;
    br_material* material;

    BrVector3Sub(&dir, pTo, pFrom);
    BrVector3Copy(&from, pFrom);
    from.v[1] += 0.15f;
    dir.v[1] += 0.15f;
    FindFace(&from, &dir, &norm, &t, &material);
    if (t > 1.0f) {
        return 1;
    } else {
        return 0;
    }
}

inline void C2_HOOK_FASTCALL WeightedFindNearestNodeAndSection(tCar_spec* pCar, const br_vector3* pActor_coords, int* pNearest_node_section_no, int* pNearest_node, br_scalar* pT, br_scalar pWeight) {
    int section_no;
    int no_sections;
    int nearest_section;
    br_scalar nearest_section_distance_squared;
    br_scalar closest_distance_squared;
    br_scalar the_distance_squared;
    br_scalar t;
    br_scalar length_squared_a;
    br_vector3 a;
    br_vector3 p;
    br_vector3 wank;
    br_vector3* start;
    br_vector3* finish;

    *pNearest_node_section_no = -1;
    *pNearest_node = -1;
    nearest_section_distance_squared = BR_SCALAR_MAX;
    closest_distance_squared = BR_SCALAR_MAX;
    if (pCar != NULL) {
        no_sections = pCar->my_trail.number_of_nodes - 1;
    } else {
        no_sections = gProgram_state.AI_vehicles.number_of_path_sections;
    }
    for (section_no = 0; section_no < no_sections; section_no++) {
        if (pCar != NULL) {
            start = &pCar->my_trail.trail_nodes[section_no];
            finish = &pCar->my_trail.trail_nodes[section_no + 1];
        } else {
            start = &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]].pos;
            finish = &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]].pos;
        }
#ifdef REC2_CHEAT
        if (gAlready_elasticating && section_no == gMobile_section) {
            continue;
        }
#endif
        BrVector3Sub(&a, finish, start);
        a.v[1] *= pWeight;
        BrVector3Sub(&p, pActor_coords, start);
        p.v[1] *= pWeight;
        BrVector3Sub(&wank, &p, &a);
        the_distance_squared = BrVector3LengthSquared(&wank);
        if (the_distance_squared < closest_distance_squared) {
            closest_distance_squared = the_distance_squared;
            if (pCar != NULL) {
                *pNearest_node = section_no;
            } else {
                *pNearest_node = (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1];
            }
            nearest_section = section_no;
        }
        the_distance_squared = BrVector3LengthSquared(&p);
        if (the_distance_squared < closest_distance_squared) {
            closest_distance_squared = the_distance_squared;
            if (pCar != NULL) {
                *pNearest_node = section_no + 1;
            } else {
                *pNearest_node = (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0];
            }
            nearest_section = section_no;
        }
        if ((length_squared_a = BrVector3LengthSquared(&a)) >= 0.0001f) {
            t = BrVector3Dot(&p, &a) / length_squared_a;
            if (t >= 0.0f && t <= 1.0f) {
                BrVector3Scale(&wank, &a, t);
                BrVector3Sub(&wank, &p, &wank);
                the_distance_squared = BrVector3LengthSquared(&wank);
                if (the_distance_squared < nearest_section_distance_squared) {
                    *pNearest_node_section_no = section_no;
                    *pT = t;
                    nearest_section_distance_squared = the_distance_squared;
                }
            }
        }
    }
    if (closest_distance_squared < nearest_section_distance_squared) {
        *pNearest_node_section_no = nearest_section;
    } else {
        *pNearest_node = -1;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004a82d0
// FUNCTION: CARMA2_SW 0x004a4440
// FUNCTION: CARMA2_CHEAT 0x004a95e0
tS16 C2_HOOK_FASTCALL FindNearestGeneralSection(tCar_spec* pCar, const br_vector3* pActor_coords, br_vector3* pPath_direction, br_vector3* pIntersect, br_scalar* pDistance) {
    int nearest_node_section_no;
    int nearest_node;
    br_scalar t;
    br_vector3 delta;
    br_vector3 tv;

    WeightedFindNearestNodeAndSection(pCar, pActor_coords, &nearest_node_section_no, &nearest_node, &t, 2.0f);
    if (pCar != NULL) {
        BrVector3Sub(&delta, &pCar->my_trail.trail_nodes[nearest_node_section_no + 1], &pCar->my_trail.trail_nodes[nearest_node_section_no]);
    } else {
        BrVector3Sub(&delta,
            &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[nearest_node_section_no].node_indices[1]].pos,
            &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[nearest_node_section_no].node_indices[0]].pos);
    }
    if (nearest_node >= 0) {
        BrVector3Copy(pIntersect, pCar != NULL ? &pCar->my_trail.trail_nodes[nearest_node] : &gProgram_state.AI_vehicles.path_nodes[nearest_node].pos);
    } else {
        BrVector3Scale(pIntersect, &delta, t);
        BrVector3Accumulate(pIntersect, &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[nearest_node_section_no].node_indices[0]].pos);
    }
    BrVector3NormaliseQuick(pPath_direction, &delta);
    BrVector3Sub(&tv, pActor_coords, pIntersect);
    *pDistance = BrVector3Length(&tv);
    if (pCar != NULL) {
        nearest_node_section_no += 15000;
    }
    return nearest_node_section_no;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

tS16 C2_HOOK_FASTCALL FindNearestPathSection(const br_vector3* pActor_coords, br_vector3* pPath_direction, br_vector3* pIntersect, br_scalar* pDistance) {

    return FindNearestGeneralSection(NULL, pActor_coords, pPath_direction, pIntersect, pDistance);
}

inline void C2_HOOK_FASTCALL DeadStopCar(tCar_spec* pCar_spec) {

    pCar_spec->acc_force = 0.0f;
    pCar_spec->brake_force = 0.0f;
    pCar_spec->curvature = 0.0f;
    pCar_spec->gear = 0;
    pCar_spec->revs = 0.0f;
    BrVector3Set(&pCar_spec->collision_info->omega, 0.0f, 0.0f, 0.0f);
    BrVector3Set(&pCar_spec->collision_info->v, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: CARMA2_HW 0x004a7960
// FUNCTION: CARMA2_SW 0x004a3ad0
// FUNCTION: CARMA2_CHEAT 0x004a8c70
void C2_HOOK_FASTCALL TurnOpponentPhysicsOn(tOpponent_spec* pOpponent_spec) {
    pOpponent_spec->car_spec->car_master_actor->render_style = BR_RSTYLE_DEFAULT;
    PipeSingleOppoRenderage(pOpponent_spec, 1);
    if (!pOpponent_spec->physics_me) {
        pOpponent_spec->physics_me = 1;
        gActive_car_list_rebuild_required = 1;
    }
}

// FUNCTION: CARMA2_HW 0x004a79a0
// FUNCTION: CARMA2_SW 0x004a3b10
// FUNCTION: CARMA2_CHEAT 0x004a8cb0
inline void C2_HOOK_FASTCALL TurnOpponentPhysicsOff(tOpponent_spec* pOpponent_spec) {

    DeadStopCar(pOpponent_spec->car_spec);
    if (pOpponent_spec->physics_me) {
        pOpponent_spec->physics_me = 0;
        pOpponent_spec->car_spec->car_master_actor->render_style = BR_RSTYLE_NONE;
        PipeSingleOppoRenderage(pOpponent_spec, 0);
        gActive_car_list_rebuild_required = 1;
    }
}

// FUNCTION: CARMA2_HW 0x004a7a20
// FUNCTION: CARMA2_SW 0x004a3b90
// FUNCTION: CARMA2_CHEAT 0x004a8d30
void C2_HOOK_FASTCALL ApplyOppoRenderage2(tOpponent_spec* pOpponent_spec, int pRender) {

    if (gAction_replay_mode && ARGetReplayRate() < 0.0f) {
        pRender = !pRender;
    }
    pOpponent_spec->car_spec->car_master_actor->render_style = pRender ? BR_RSTYLE_DEFAULT : BR_RSTYLE_NONE;
}

// FUNCTION: CARMA2_HW 0x004aad70
// FUNCTION: CARMA2_SW 0x004a6ee0
// FUNCTION: CARMA2_CHEAT 0x004ac260
void C2_HOOK_CDECL NewObjective(tOpponent_spec* pOpponent_spec, tOpponent_objective_type pObjective_type, ...) {
    va_list marker;

    if (pOpponent_spec->current_objective != eOOT_none) {
        ProcessCurrentObjective(pOpponent_spec, ePOC_die);
    }
    pOpponent_spec->current_objective = pObjective_type;
    pOpponent_spec->time_this_objective_started = gTime_stamp_for_this_munging;
    pOpponent_spec->time_for_this_objective_to_finish = gTime_stamp_for_this_munging + IRandomBetween(20, 60) * 1000;
    if (pObjective_type == eOOT_pursue_and_twat) {
        pOpponent_spec->time_for_this_objective_to_finish += 90000;
    }
    va_start(marker, pObjective_type);
    switch (pObjective_type) {
    case eOOT_complete_race:
        gNum_of_opponents_completing_race++;
        break;
    case eOOT_get_near_player:
        gNum_of_opponents_getting_near++;
        break;
    case eOOT_pursue_and_twat:
        pOpponent_spec->pursue_car_data.pursuee = va_arg(marker, tCar_spec*);
        gNum_of_opponents_pursuing++;
        break;
    default:
        break;
    }
    DoNotDprintf("%s: NewObjective() - type %d", pOpponent_spec->car_spec->driver_name, pObjective_type);
    ProcessCurrentObjective(pOpponent_spec, ePOC_start);
    va_end(marker);
}

// FUNCTION: CARMA2_HW 0x004aae20
// FUNCTION: CARMA2_SW 0x004a6f90
// FUNCTION: CARMA2_CHEAT 0x004ac310
void C2_HOOK_FASTCALL CalcRaceRoute(tOpponent_spec* pOpponent_spec) {
    tS16 section_no;
    tS16 section_no_index;
    tS16 node_no;
    tS16 race_section_count;
    tS16 normal_section_ok_direction_count;
    tS16 normal_section_wrong_direction_count;
    tS16 temp_section_array[REC2_ASIZE(gProgram_state.AI_vehicles.path_nodes[0].sections)];
    br_scalar distance;
    br_vector3 direction_v;
    br_vector3 intersect;

    C2_HOOK_BUG_ON(REC2_ASIZE(pOpponent_spec->next_sections) != 12);
    C2_HOOK_BUG_ON(REC2_ASIZE(temp_section_array) != 8);

    if (pOpponent_spec->nnext_sections >= (int)REC2_ASIZE(pOpponent_spec->next_sections)) {
        DoNotDprintf("%s: CalcRaceRoute() - Pissing off 'cos projected route full up", pOpponent_spec->car_spec->driver_name);
        return;
    }
    if (pOpponent_spec->nnext_sections == 0) {
        DoNotDprintf("%s: CalcRaceRoute() - Projected route empty; starting from nearest section", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->complete_race_data.finished_calcing_race_route = 0;
        pOpponent_spec->complete_race_data.found_race_section = 0;
        section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (section_no < 0) {
            return;
        }
        AddToOpponentsProjectedRoute(pOpponent_spec, section_no, 1);
        if (gProgram_state.AI_vehicles.path_sections[section_no].type == ePST_race_path) {
            pOpponent_spec->complete_race_data.found_race_section = 1;
        }
    }
    while (pOpponent_spec->nnext_sections < (int)REC2_ASIZE(pOpponent_spec->next_sections) && !pOpponent_spec->complete_race_data.finished_calcing_race_route) {
        node_no = gProgram_state.AI_vehicles.path_sections[pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no].node_indices[pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction];
        race_section_count = 0;
        normal_section_ok_direction_count = 0;
        normal_section_wrong_direction_count = 0;
        for (section_no_index = 0; section_no_index < gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections; section_no_index++) {
            section_no = gProgram_state.AI_vehicles.path_nodes[node_no].sections[section_no_index];
            if (section_no != pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no) {
                if (gProgram_state.AI_vehicles.path_sections[section_no].type == ePST_race_path && node_no == (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]) {
                    pOpponent_spec->complete_race_data.found_race_section = 1;
                    temp_section_array[race_section_count] = section_no;
                    race_section_count++;
                } else if (race_section_count == 0 && node_no == (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]) {
                    temp_section_array[normal_section_ok_direction_count] = section_no;
                    normal_section_ok_direction_count++;
                } else if (race_section_count == 0 && normal_section_ok_direction_count == 0 && (!gProgram_state.AI_vehicles.path_sections[section_no].one_way || node_no != (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1])) {
                    temp_section_array[normal_section_wrong_direction_count] = section_no;
                    normal_section_wrong_direction_count++;
                }
            }
        }
        if (race_section_count != 0) {
            AddToOpponentsProjectedRoute(pOpponent_spec, temp_section_array[IRandomBetween(0, race_section_count - 1)], 1);
        } else if (normal_section_ok_direction_count != 0) {
            AddToOpponentsProjectedRoute(pOpponent_spec, temp_section_array[IRandomBetween(0, normal_section_ok_direction_count - 1)], 1);
        } else if (normal_section_wrong_direction_count != 0) {
            AddToOpponentsProjectedRoute(pOpponent_spec, temp_section_array[IRandomBetween(0, normal_section_wrong_direction_count - 1)], 0);
        } else if (pOpponent_spec->complete_race_data.found_race_section) {
            pOpponent_spec->complete_race_data.finished_calcing_race_route = 1;
        } else {
            AddToOpponentsProjectedRoute(pOpponent_spec, pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no, pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction == 0);
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004a93c0
// FUNCTION: CARMA2_SW 0x004a5530
// FUNCTION: CARMA2_CHEAT 0x004aa6e0
void C2_HOOK_FASTCALL TopUpRandomRoute(tOpponent_spec* pOpponent_spec, int pSections_to_add) {
    tS16 section_no;
    tS16 node_no;
    tS16 temp_section_array[8];
    int i;
    int target;
    int num_of_temp_sections;
    int direction;

    if (!pSections_to_add) {
        PDEnterDebugger("TopUpRandomRoute() called with no seed (woof, bark, etc.)");
    }
    if (pSections_to_add < 0) {
        target = REC2_ASIZE(pOpponent_spec->next_sections);
    } else {
        target = MIN(pSections_to_add + pOpponent_spec->nnext_sections, (int)REC2_ASIZE(pOpponent_spec->next_sections));
    }
    while (pOpponent_spec->nnext_sections < target) {
        node_no = (tS16)gProgram_state.AI_vehicles.path_sections[pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no].node_indices[pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction];
        if (gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections > 1) {
            num_of_temp_sections = 0;
            for (i = 0; i < gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections; i++) {
                section_no = (tS16)gProgram_state.AI_vehicles.path_nodes[node_no].sections[i];
                if (section_no != pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no
                    && (!gProgram_state.AI_vehicles.path_sections[section_no].one_way || node_no != (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1])
                    && (pOpponent_spec->cheating || gProgram_state.AI_vehicles.path_sections[section_no].type != 2)) {
                    temp_section_array[num_of_temp_sections] = section_no;
                    num_of_temp_sections++;
                }
            }
            if (num_of_temp_sections > 1) {
                section_no = temp_section_array[IRandomBetween(0, num_of_temp_sections - 1)];
                direction = node_no != (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1];
            } else if (num_of_temp_sections == 1) {
                section_no = temp_section_array[0];
                direction = node_no != (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1];
            } else {
                section_no = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no;
                direction = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction == 0;
            }
        } else {
            section_no = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no;
            direction = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction == 0;
        }
        AddToOpponentsProjectedRoute(pOpponent_spec, section_no, direction);
    }
}


#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004a9550
// FUNCTION: CARMA2_SW 0x004a56c0
// FUNCTION: CARMA2_CHEAT 0x004aa870
void C2_HOOK_FASTCALL CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck(tOpponent_spec* pOpponent_spec) {

    BrVector3Sub(&pOpponent_spec->player_to_oppo_v, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &gProgram_state.current_car.car_master_actor->t.t.translate.t);
    pOpponent_spec->player_to_oppo_d = BrVector3Length(&pOpponent_spec->player_to_oppo_v);
    if (pOpponent_spec->player_to_oppo_d < gIn_view_distance) {
        pOpponent_spec->last_in_view = gTime_stamp_for_this_munging;
    }
}

// FUNCTION: CARMA2_HW 0x004ac180
// FUNCTION: CARMA2_SW 0x004a82f0
// FUNCTION: CARMA2_CHEAT 0x004ad670
int C2_HOOK_FASTCALL SearchForSection(tRoute_section* pRoute, tRoute_section* pBest_route, int* pBest_count, tS16 pTarget, int pDepth, br_scalar pLength, tOpponent_spec* pOpponent_spec) {
    char prefix[32];
    const tPath_node* path_node;
    tS16 node;
    tS16 next_node;
    tS16 section;
    tS16 i;
    int direction;
    br_scalar length;

    C2_HOOK_BUG_ON(sizeof(tRoute_section) != 4);

    DoNotDprintf("%sSearchForSection() - START: depth %d", prefix, pDepth);
    gRoute_search_calls++;
    if (pDepth == 1) {
        DoNotDprintf("%sSearchForSection() - First time called", prefix);
        memset(gBit_per_node, 0, (gProgram_state.AI_vehicles.number_of_path_nodes + 7) / 8);
        gShortest_route_length = BR_SCALAR_MAX;
        gRoute_search_target_count = 0;
        *pBest_count = 0;
    }
    if (pDepth >= 10) {
        DoNotDprintf("%sSearchForSection() - *** Reached max depth ***", prefix);
        return 0;
    }
    node = (tS16)gProgram_state.AI_vehicles.path_sections[pRoute[pDepth - 1].section_no].node_indices[pRoute[pDepth - 1].direction];
    path_node = &gProgram_state.AI_vehicles.path_nodes[node];
    gBit_per_node[node / 8] |= 1 << (node % 8);
    DoNotDprintf("%sSearchForSection() - node #%d has %d sections", prefix, node, path_node->number_of_sections);
    for (i = 0; i < path_node->number_of_sections; i++) {
        section = (tS16)path_node->sections[i];
        direction = node != (tS16)gProgram_state.AI_vehicles.path_sections[section].node_indices[1];
        DoNotDprintf("%sSearchForSection() - node's section #%d is #%d", prefix, i, section);
        next_node = (tS16)gProgram_state.AI_vehicles.path_sections[section].node_indices[direction];
        if (gBit_per_node[next_node / 8] & (1 << (next_node % 8))) {
            DoNotDprintf("%sSearchForSection() - *** node #%d already visited ***", prefix, next_node);
            continue;
        }
        if (gProgram_state.AI_vehicles.path_sections[section].one_way && node == (tS16)gProgram_state.AI_vehicles.path_sections[section].node_indices[1]) {
            DoNotDprintf("%sSearchForSection() - *** no entry ***", prefix);
            continue;
        }
        if (!pOpponent_spec->cheating && gProgram_state.AI_vehicles.path_sections[section].type == ePST_cheat_only) {
            continue;
        }
        DoNotDprintf("%sSearchForSection() - adding section #%d to list", prefix, section);
        pRoute[pDepth].section_no = section;
        pRoute[pDepth].direction = direction;
        length = gProgram_state.AI_vehicles.path_sections[section].length + pLength;
        if (section == pTarget && length < gShortest_route_length) {
            gShortest_route_length = length;
            *pBest_count = pDepth + 1;
            memcpy(pBest_route, pRoute, (pDepth + 1) * sizeof(tRoute_section));
            gRoute_search_last_target_count = gRoute_search_target_count + 1;
            gRoute_search_target_count++;
            if (gRoute_search_target_count >= 2) {
                DoNotDprintf("%sSearchForSection() - Found final target", prefix);
                return 1;
            }
            DoNotDprintf("%sSearchForSection() - Found a target", prefix);
            DoNotDprintf("%sSearchForSection() - Returning to depth %d", prefix, pDepth - 1);
            gBit_per_node[node / 8] &= ~(1 << (node % 8));
            return 0;
        }
        if (pDepth < 9 && SearchForSection(pRoute, pBest_route, pBest_count, pTarget, pDepth + 1, length, pOpponent_spec)) {
            return 1;
        }
    }
    gBit_per_node[node / 8] &= ~(1 << (node % 8));
    DoNotDprintf("%sSearchForSection() - Returning to depth %d", prefix, pDepth - 1);
    return 0;
}

inline void C2_HOOK_FASTCALL UpdatePlayersSection(tCar_spec* pPursuee, int pForce) {
    br_vector3 section_v;
    br_vector3 intersect;
    br_scalar distance;

    if (pForce || pPursuee->field_0x155c < 0 || gTime_stamp_for_this_munging > pPursuee->field_0x1540) {
        pPursuee->field_0x1540 = gTime_stamp_for_this_munging + IRandomBetween(-100, 100) + 1000;
        pPursuee->field_0x155c = FindNearestPathSection(&pPursuee->car_master_actor->t.t.translate.t, &section_v, &intersect, &distance);
    }
}

inline int C2_HOOK_FASTCALL AllowForDecel(tOpponent_spec* pOpponent_spec, int pSection_index, br_vector3* pPos) {
    br_scalar decel_distance;
    br_scalar distance;
    br_vector3 tv;

    decel_distance = (br_scalar)((100.0f - BrVector3LengthSquared(&pOpponent_spec->car_spec->collision_info->v)) / -16.0f / WORLD_SCALE_D);
    if (decel_distance > 0.0f) {
        BrVector3Sub(&tv, &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[pSection_index].node_indices[pOpponent_spec->next_sections[pSection_index].direction]].pos, pPos);
        distance = BrVector3Length(&tv);
        while (pSection_index < pOpponent_spec->nnext_sections - 1 && distance < decel_distance) {
            decel_distance -= distance;
            pSection_index++;
            distance = gProgram_state.AI_vehicles.path_sections[pOpponent_spec->next_sections[pSection_index].section_no].length;
        }
    }
    return pSection_index;
}

// FUNCTION: CARMA2_HW 0x004ab100
// FUNCTION: CARMA2_SW 0x004a7270
// FUNCTION: CARMA2_CHEAT 0x004ac5f0
int C2_HOOK_FASTCALL ShiftOpponentsProjectedRoute(tOpponent_spec* pOpponent_spec, int pPlaces) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(pOpponent_spec->next_sections) != 12);

    if (pOpponent_spec->nnext_sections > pPlaces) {
        for (i = 0; i < (int)REC2_ASIZE(pOpponent_spec->next_sections) - pPlaces; i++) {
            pOpponent_spec->next_sections[i].section_no = pOpponent_spec->next_sections[pPlaces + i].section_no;
            pOpponent_spec->next_sections[i].direction = pOpponent_spec->next_sections[pPlaces + i].direction;
        }
        pOpponent_spec->nnext_sections -= pPlaces;
        return 1;
    } else {
        return 0;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ac9e0
// FUNCTION: CARMA2_SW 0x004a8b50
// FUNCTION: CARMA2_CHEAT 0x004aded0
void C2_HOOK_FASTCALL NewCalcGetNearPlayerRoute(tOpponent_spec* pOpponent_spec, tCar_spec* pPursuee, int pForce) {
    int fuck_it;
    br_vector3 intersect;
    tRoute_section temp_store[10];
    int i;
    br_vector3 section_v;
    tRoute_section perm_store[10];
    int sections_to_copy;
    tS16 section_no;
    int section_index;
    br_vector3 tv;
    br_scalar distance;
    int num_of_perm_store_sections;

    fuck_it = 0;
    if (pOpponent_spec->nnext_sections >= (int)REC2_ASIZE(pOpponent_spec->next_sections)) {
        return;
    }
    UpdatePlayersSection(pPursuee, 0);
    if (pPursuee->field_0x155c < 0) {
        PDEnterDebugger("No path section near player. THIS CAN'T HAPPEN!");
        return;
    }
    if (pOpponent_spec->nnext_sections == 0) {
        pForce = 1;
    }
    if (pForce || pPursuee->field_0x155c != pOpponent_spec->players_section_when_last_calced_full_path) {
        section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &section_v, &intersect, &distance);
        if (section_no < 0) {
            PDEnterDebugger("No path section near us. THIS CAN'T HAPPEN!");
            return;
        }
        section_index = -1;
        for (i = 0; i < pOpponent_spec->nnext_sections; i++) {
            if ((pOpponent_spec->next_sections[i].section_no = section_no) != 0) {
                section_index = i;
                break;
            }
        }
        if (section_index >= 0) {
            ShiftOpponentsProjectedRoute(pOpponent_spec, AllowForDecel(pOpponent_spec, section_index, &intersect));
        } else {
            ClearOpponentsProjectedRoute(pOpponent_spec);
            BrVector3Sub(&tv, &intersect, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
            AddToOpponentsProjectedRoute(pOpponent_spec, section_no, BrVector3Dot(&tv, (br_vector3*)pOpponent_spec->car_spec->car_master_actor->t.t.mat.m[2]) >= 0.0f);
        }
    }
    while (pOpponent_spec->nnext_sections < (int)REC2_ASIZE(pOpponent_spec->next_sections) && !fuck_it) {
        temp_store[0].section_no = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no;
        temp_store[0].direction = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction;
        gRoute_search_calls = 0;
        gRoute_search_attempts++;
        SearchForSection(temp_store, perm_store, &num_of_perm_store_sections, pPursuee->field_0x155c, 1, 0.0f, pOpponent_spec);
        gRoute_search_total_calls += gRoute_search_calls;
        if (gRoute_search_calls > gRoute_search_max_calls) {
            gRoute_search_max_calls = gRoute_search_calls;
        }
        if (num_of_perm_store_sections > 1) {
            sections_to_copy = MIN(num_of_perm_store_sections - 1, (int)REC2_ASIZE(pOpponent_spec->next_sections) - pOpponent_spec->nnext_sections);
            memcpy(&pOpponent_spec->next_sections[pOpponent_spec->nnext_sections], &perm_store[1], sections_to_copy * sizeof(tRoute_section));
            pOpponent_spec->nnext_sections += sections_to_copy;
            if (pOpponent_spec->next_sections[pOpponent_spec->nnext_sections].section_no == pPursuee->field_0x155c) {
                if (gOpponents[pOpponent_spec->index].strength_rating < 5) {
                    TopUpRandomRoute(pOpponent_spec, IRandomBetween(1, 2));
                } else {
                    TopUpRandomRoute(pOpponent_spec, 1);
                }
            }
        } else {
            fuck_it = 1;
            if (pOpponent_spec->nnext_sections < (int)REC2_ASIZE(pOpponent_spec->next_sections)) {
                if (gOpponents[pOpponent_spec->index].strength_rating < 5) {
                    TopUpRandomRoute(pOpponent_spec, 4);
                } else {
                    TopUpRandomRoute(pOpponent_spec, 2);
                }
            }
        }
    }
    pOpponent_spec->players_section_when_last_calced_full_path = pPursuee->field_0x155c;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004abf60
// FUNCTION: CARMA2_SW 0x004a80d0
// FUNCTION: CARMA2_CHEAT 0x004ad450
void C2_HOOK_FASTCALL CalcReturnToStartPointRoute(tOpponent_spec* pOpponent_spec) {
    br_vector3 direction;
    br_vector3 intersect;
    br_scalar distance;
    tRoute_section route[10];
    tRoute_section best[10];
    tS16 section;
    int best_count;
    int count;

    C2_HOOK_BUG_ON(REC2_ASIZE(pOpponent_spec->next_sections) != 12);
    C2_HOOK_BUG_ON(sizeof(tRoute_section) != 4);

    ClearOpponentsProjectedRoute(pOpponent_spec);
    section = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction, &intersect, &distance);
    BrVector3Normalise(&direction, &direction);
    if (BrVector3Dot(&pOpponent_spec->car_spec->direction, &direction) > 0.f) {
        AddToOpponentsProjectedRoute(pOpponent_spec, section, 1);
    } else {
        AddToOpponentsProjectedRoute(pOpponent_spec, section, 0);
    }
    route[0].section_no = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].section_no;
    route[0].direction = pOpponent_spec->next_sections[pOpponent_spec->nnext_sections - 1].direction;
    gRoute_search_calls = 0;
    gRoute_search_attempts++;
    SearchForSection(route, best, &best_count, pOpponent_spec->return_to_start_data.section_no, 1, 0.f, pOpponent_spec);
    gRoute_search_total_calls += gRoute_search_calls;
    if (gRoute_search_calls > gRoute_search_max_calls) {
        gRoute_search_max_calls = gRoute_search_calls;
    }
    DoNotDprintf(">>>SearchForSection() - max %d, avg %.1f", gRoute_search_max_calls, (double)gRoute_search_total_calls / (double)gRoute_search_attempts);
    if (best_count > 1) {
        count = MIN(best_count - 1, (int)REC2_ASIZE(pOpponent_spec->next_sections) - pOpponent_spec->nnext_sections);
        memcpy(&pOpponent_spec->next_sections[pOpponent_spec->nnext_sections], &best[1], count * sizeof(tRoute_section));
        pOpponent_spec->nnext_sections += count;
        TopUpRandomRoute(pOpponent_spec, 2);
    } else {
        DoNotDprintf("%s: CalcReturnToStartPointRoute() - SearchForSection() produced bugger all", pOpponent_spec->car_spec->driver_name);
        if (pOpponent_spec->nnext_sections <= (int)REC2_ASIZE(pOpponent_spec->next_sections)) {
            TopUpRandomRoute(pOpponent_spec, (int)REC2_ASIZE(pOpponent_spec->next_sections) + 2 - pOpponent_spec->nnext_sections);
        }
    }
}

void C2_HOOK_FASTCALL ClearOpponentsProjectedRoute(tOpponent_spec* pOpponent_spec) {

    pOpponent_spec->nnext_sections = 0;
}

// FUNCTION: CARMA2_HW 0x004ab150
// FUNCTION: CARMA2_SW 0x004a72c0
// FUNCTION: CARMA2_CHEAT 0x004ac640
int C2_HOOK_FASTCALL AddToOpponentsProjectedRoute(tOpponent_spec* pOpponent_spec, tS16 pSection_no, int pDirection) {

    C2_HOOK_BUG_ON(REC2_ASIZE(pOpponent_spec->next_sections) != 12);

    if (pOpponent_spec->nnext_sections < (int)REC2_ASIZE(pOpponent_spec->next_sections)) {
        pOpponent_spec->next_sections[pOpponent_spec->nnext_sections].section_no = pSection_no;
        pOpponent_spec->next_sections[pOpponent_spec->nnext_sections].direction = pDirection;
        pOpponent_spec->nnext_sections++;
        return 1;
    } else {
        return 0;
    }
}

void C2_HOOK_FASTCALL StunTheBugger(tOpponent_spec* pOpponent, int pMilliseconds) {

    pOpponent->car_spec->acc_force = 0.0f;
    pOpponent->car_spec->brake_force = 0.0f;
    pOpponent->car_spec->curvature = 0.0f;
    pOpponent->stun_time_ends = MAX(pOpponent->stun_time_ends, gTime_stamp_for_this_munging + pMilliseconds);
}

void C2_HOOK_FASTCALL UnStunTheBugger(tOpponent_spec* pOpponent) {

    pOpponent->stun_time_ends = 0;
}

static inline void C2_HOOK_FASTCALL ProcessCompleteRace(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    int res;

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf("%s: ProcessCompleteRace() - new objective started", pOpponent_spec->car_spec->driver_name);
        ClearOpponentsProjectedRoute(pOpponent_spec);
        CalcRaceRoute(pOpponent_spec);
        ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
        break;
    case ePOC_run:
        if (pOpponent_spec->follow_path_data.section_no > 20000) {
            ShiftOpponentsProjectedRoute(pOpponent_spec, pOpponent_spec->follow_path_data.section_no - 20000);
            pOpponent_spec->follow_path_data.section_no = 20000;
        }
        if (pOpponent_spec->nnext_sections <= (int)REC2_ASIZE(pOpponent_spec->next_sections) - 2 && !pOpponent_spec->complete_race_data.finished_calcing_race_route) {
            CalcRaceRoute(pOpponent_spec);
        }
        if (pOpponent_spec->nnext_sections == 0 || (res = ProcessFollowPath(pOpponent_spec, ePOC_run, 0, 0, 0)) == eFPR_end_of_path) {
            DoNotDprintf("%s: Giving up following race path because ran out of race path", pOpponent_spec->car_spec->driver_name);
            NewObjective(pOpponent_spec, eOOT_get_near_player);
        }
        if (res != eFPR_OK) {
            if (res == eFPR_given_up) {
                ClearOpponentsProjectedRoute(pOpponent_spec);
                CalcRaceRoute(pOpponent_spec);
                ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
            } else {
                ObjectiveComplete(pOpponent_spec);
            }
        }
        break;
    default:
        break;
    }
}

// FUNCTION: CARMA2_HW 0x004aa490
// FUNCTION: CARMA2_SW 0x004a6600
// FUNCTION: CARMA2_CHEAT 0x004ab980
void C2_HOOK_FASTCALL StartRecordingTrail(tCar_spec* pPursuee) {

    if (pPursuee->no_of_processes_recording_my_trail == 0) {
        DoNotDprintf("StartRecordingTrail - starting from scratch");
        pPursuee->no_of_processes_recording_my_trail = 1;
        pPursuee->my_trail.nodes_shifted_this_frame = 0;
        pPursuee->my_trail.has_deviated_recently = 0;
        pPursuee->my_trail.number_of_nodes = 2;
        pPursuee->my_trail.time_of_next_recording = gTime_stamp_for_this_munging + 500;
        BrVector3Copy(&pPursuee->my_trail.base_heading, &pPursuee->direction);
        BrVector3Copy(&pPursuee->my_trail.trail_nodes[0], &pPursuee->car_master_actor->t.t.translate.t);
        BrVector3Copy(&pPursuee->my_trail.trail_nodes[1], &pPursuee->car_master_actor->t.t.translate.t);
        pPursuee->my_trail.trail_nodes[0].v[2] += 0.2f;
    } else {
        DoNotDprintf("StartRecordingTrail - another pursuer attaching");
        pPursuee->no_of_processes_recording_my_trail++;
    }
}

inline void C2_HOOK_FASTCALL RecordNextTrailNode(tCar_spec* pPursuee) {
    tPursuee_trail* trail;
    br_vector3 start1;
    br_vector3 finish1;
    br_vector3 start2;
    br_vector3 finish2;
    br_vector3 offset_v;
    br_vector3 car_to_last_point_v;
    br_scalar length;
    int visible;

    trail = &pPursuee->my_trail;
    visible = 1;
    trail->nodes_shifted_this_frame = 0;
    if (trail->time_of_next_recording >= gTime_stamp_for_this_munging) {
        return;
    }
    trail->time_of_next_recording = gTime_stamp_for_this_munging + 500;
    if (BrVector3Dot(&pPursuee->direction, &trail->base_heading) < FastScalarCos(30)) {
        trail->has_deviated_recently = 1;
    }
    BrVector3Sub(&car_to_last_point_v, &trail->trail_nodes[trail->number_of_nodes - 2], &pPursuee->car_master_actor->t.t.translate.t);
    length = BrVector3Length(&car_to_last_point_v);
    if (length < 0.3f) {
        return;
    }
    CalcNegativeXVector(&offset_v, &trail->trail_nodes[trail->number_of_nodes - 2], &pPursuee->car_master_actor->t.t.translate.t, 0.5f);
    BrVector3Add(&start1, &trail->trail_nodes[trail->number_of_nodes - 2], &offset_v);
    BrVector3Add(&finish1, &pPursuee->car_master_actor->t.t.translate.t, &offset_v);
    BrVector3Sub(&start2, &trail->trail_nodes[trail->number_of_nodes - 2], &offset_v);
    BrVector3Sub(&finish2, &pPursuee->car_master_actor->t.t.translate.t, &offset_v);
    if (!trail->has_deviated_recently) {
        visible = PointVisibleFromHere(&start1, &finish1);
        if (visible) {
            visible = PointVisibleFromHere(&start2, &finish2);
            if (visible) {
                visible = PointVisibleFromHere(&trail->trail_nodes[trail->number_of_nodes - 2], &pPursuee->car_master_actor->t.t.translate.t);
            }
        }
    }
    if (trail->has_deviated_recently || !visible) {
        if ((visible && length > 2.0f) || (!visible && length > 1.5f)) {
            if (trail->number_of_nodes < (int)REC2_ASIZE(trail->trail_nodes)) {
                trail->number_of_nodes++;
            } else {
                memmove(&trail->trail_nodes[0], &trail->trail_nodes[1], sizeof(trail->trail_nodes) - sizeof(trail->trail_nodes[0]));
                trail->nodes_shifted_this_frame = 1;
            }
            trail->has_deviated_recently = 0;
            BrVector3Copy(&trail->base_heading, &pPursuee->direction);
        }
    }
    BrVector3Copy(&trail->trail_nodes[trail->number_of_nodes - 1], &pPursuee->car_master_actor->t.t.translate.t);
}

inline tS16 C2_HOOK_FASTCALL FindNearestTrailSection(tOpponent_spec* pOpponent_spec, tCar_spec* pPursuee, br_vector3* pSection_v, br_vector3* pIntersect, br_scalar* pDistance) {

    return FindNearestGeneralSection(pPursuee, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, pSection_v, pIntersect, pDistance);
}

// CalcNextTrailSection

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ab190
// FUNCTION: CARMA2_SW 0x004a7300
// FUNCTION: CARMA2_CHEAT 0x004ac680
void C2_HOOK_FASTCALL ProcessPursueAndTwat(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    tPursue_car_data* data;
    br_vector3 wank;
    br_vector3 section_v;
    br_vector3 intersect;
    br_scalar d;
    br_scalar s;
    br_scalar t;
    br_scalar distance;
    tFollow_path_result res;
    char str[256];
    tS16 section_no;

    data = &pOpponent_spec->pursue_car_data;
    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf("%s: ProcessPursueAndTwat() - new objective started", pOpponent_spec->car_spec->driver_name);
        data->direct_line_nodes[0].number_of_sections = 1;
        data->direct_line_nodes[0].sections[0] = 10000;
        data->direct_line_nodes[1].number_of_sections = 1;
        data->direct_line_nodes[1].sections[0] = 10000;
        data->direct_line_section.node_indices[0] = 10000;
        data->direct_line_section.node_indices[1] = 10001;
        data->direct_line_section.min_speed[0] = 0;
        data->direct_line_section.min_speed[1] = 0;
        data->direct_line_section.max_speed[0] = 255;
        data->direct_line_section.max_speed[1] = 255;
        data->direct_line_section.width = 0.5f;
        data->direct_line_section.type = ePST_normal;
        data->start_backup_time = 0;
        data->time_of_next_visibility_check = 0;
        data->time_pursuee_last_visible = 0;
        data->time_last_twatted_em = 0;
        data->time_last_away_from_pursuee = gTime_stamp_for_this_munging;
        data->state = ePCS_what_now;
        return;
    case ePOC_run:
        if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec) && pOpponent_spec->distance_from_home > 75.0f) {
            DoNotDprintf("%s: Completing pursuit objective because I'm out of my precinct", pOpponent_spec->car_spec->driver_name);
            NewObjective(pOpponent_spec, eOOT_return_to_start);
            return;
        }
        data->direct_line_section.length = MAX(3.0f, pOpponent_spec->player_to_oppo_d);
        if (pOpponent_spec->player_to_oppo_d > 3.0f) {
            data->time_last_away_from_pursuee = gTime_stamp_for_this_munging;
        }
        if (pOpponent_spec->field_0xb4 != 3 && gOpponents[pOpponent_spec->index].psyche.grudge_against_player < 15) {
            DoNotDprintf("%s: Completing pursuit objective because I'm happy now", pOpponent_spec->car_spec->driver_name);
            ObjectiveComplete(pOpponent_spec);
            return;
        }
        if (data->state != ePCS_backing_up) {
            if (data->time_last_twatted_em + 1000 < gTime_stamp_for_this_munging
                    && data->time_last_twatted_em + 3000 > gTime_stamp_for_this_munging
                    && BrVector3Length(&data->pursuee->collision_info->v) < 0.3f / WORLD_SCALE) {
                DoNotDprintf("%s: Backing up because we're 'stationary' after colliding with pursuee", pOpponent_spec->car_spec->driver_name);
                data->start_backup_time = gTime_stamp_for_this_munging;
                data->state = ePCS_backing_up;
            } else if (data->time_last_away_from_pursuee + 7000 < gTime_stamp_for_this_munging
                    && data->time_last_twatted_em + 7000 < gTime_stamp_for_this_munging
                    && data->start_backup_time + 10000 < gTime_stamp_for_this_munging) {
                DoNotDprintf("%s: Backing up because we're too close to pursuee without having twatted him", pOpponent_spec->car_spec->driver_name);
                data->start_backup_time = gTime_stamp_for_this_munging;
                data->state = ePCS_backing_up;
            } else {
                if (pOpponent_spec->cheating) {
                    if (pOpponent_spec->player_to_oppo_d < 30.0f
                            && PointVisibleFromHere(&data->pursuee->car_master_actor->t.t.translate.t, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t)) {
                        data->time_pursuee_last_visible = gTime_stamp_for_this_munging;
                    } else {
                        data->time_pursuee_last_visible = 0;
                    }
                } else if (pOpponent_spec->player_in_view_now
                        || (data->time_of_next_visibility_check < gTime_stamp_for_this_munging
                            && pOpponent_spec->player_to_oppo_d < 35.0f
                            && PointVisibleFromHere(&data->pursuee->car_master_actor->t.t.translate.t, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t))) {
                    data->time_pursuee_last_visible = gTime_stamp_for_this_munging;
                    data->time_of_next_visibility_check = gTime_stamp_for_this_munging + 900;
                }
                if (data->time_pursuee_last_visible + 3000 > gTime_stamp_for_this_munging) {
                    if (data->state != ePCS_following_line_of_sight) {
                        DoNotDprintf("%s: Commencing ePCS_following_line_of_sight state", pOpponent_spec->car_spec->driver_name);
                        data->state = ePCS_following_line_of_sight;
                        sprintf(str, "%s: I've spotted you!", pOpponent_spec->car_spec->driver_name);
                        ProcessFollowPath(pOpponent_spec, ePOC_start, 1, 1, 0);
                    }
                } else {
                    if (data->pursuee->my_trail.number_of_nodes < 2) {
                        DoNotDprintf("%s: Giving up pursuit - not visible & no trail yet", pOpponent_spec->car_spec->driver_name);
                        NewObjective(pOpponent_spec, eOOT_get_near_player);
                        return;
                    }
                    if (data->state != ePCS_following_trail) {
                        section_no = FindNearestTrailSection(pOpponent_spec, data->pursuee, &section_v, &intersect, &distance);
                        data->state = ePCS_following_trail;
                        if (distance > 20.0f || section_no == -1) {
                            DoNotDprintf("%s: Giving up pursuit - not visible & trail ain't close enough (%f)", pOpponent_spec->car_spec->driver_name, distance);
                            NewObjective(pOpponent_spec, eOOT_get_near_player);
                            return;
                        }
                        DoNotDprintf("%s: Commencing ePCS_following_trail state", pOpponent_spec->car_spec->driver_name);
                        pOpponent_spec->follow_path_data.section_no = section_no;
                        ProcessFollowPath(pOpponent_spec, ePOC_start, 1, 0, 0);
                    }
                }
            }
        }
        switch (data->state) {
        case ePCS_backing_up:
            if (data->start_backup_time + 2200 < gTime_stamp_for_this_munging) {
                pOpponent_spec->car_spec->acc_force = 0.0f;
                pOpponent_spec->car_spec->brake_force = pOpponent_spec->car_spec->collision_info->M * 15.0f;
                if (data->start_backup_time + 3000 < gTime_stamp_for_this_munging) {
                    pOpponent_spec->car_spec->brake_force = 0.0f;
                    data->state = ePCS_what_now;
                    DoNotDprintf("%s: Finished backing up.", pOpponent_spec->car_spec->driver_name);
                }
            } else {
                pOpponent_spec->car_spec->curvature = 0.0f;
                pOpponent_spec->car_spec->brake_force = 0.0f;
                pOpponent_spec->car_spec->acc_force = pOpponent_spec->car_spec->collision_info->M * -8.0f;
            }
            break;
        case ePCS_following_line_of_sight:
            BrVector3Copy(&data->direct_line_nodes[0].pos, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
            BrVector3Sub(&wank, &data->pursuee->car_master_actor->t.t.translate.t, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
            d = BrVector3Length(&wank);
            BrVector3Sub(&wank, &data->pursuee->collision_info->v, &pOpponent_spec->car_spec->collision_info->v);
            s = BrVector3Length(&wank);
            if (s < 1.0f) {
                t = 0.0f;
            } else {
                t = d / s * 0.5f;
            }
            BrVector3Scale(&data->direct_line_nodes[1].pos, &data->pursuee->collision_info->v, t);
            BrVector3Accumulate(&data->direct_line_nodes[1].pos, &data->pursuee->car_master_actor->t.t.translate.t);
            if (d < 2.0f) {
                ProcessFollowPath(pOpponent_spec, ePOC_run, 1, 1, 1);
            } else {
                ProcessFollowPath(pOpponent_spec, ePOC_run, 1, 1, 0);
            }
            break;
        case ePCS_following_trail:
            if (data->pursuee->my_trail.nodes_shifted_this_frame) {
                if (pOpponent_spec->follow_path_data.section_no > 15000) {
                    pOpponent_spec->follow_path_data.section_no--;
                } else {
                    data->state = ePCS_following_trail;
                    section_no = FindNearestTrailSection(pOpponent_spec, data->pursuee, &section_v, &intersect, &distance);
                    DoNotDprintf("%s: Trail got away; found new trail section %d", pOpponent_spec->car_spec->driver_name, section_no);
                    if (section_no == -1 || distance > 20.0f || !PointVisibleFromHere(&intersect, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t)) {
                        DoNotDprintf("%s: ...which unfortunately is too far away (%fBRU) or not visible - end of pursuit", pOpponent_spec->car_spec->driver_name, distance);
                        NewObjective(pOpponent_spec, eOOT_get_near_player);
                        return;
                    }
                    pOpponent_spec->follow_path_data.section_no = section_no;
                    ProcessFollowPath(pOpponent_spec, ePOC_start, 1, 0, 0);
                }
                DoNotDprintf("%s: Following re-jobbied section %d/%d", pOpponent_spec->car_spec->driver_name, pOpponent_spec->follow_path_data.section_no, data->pursuee->my_trail.number_of_nodes - 1);
            }
            sprintf(str, "%s: Trail section %d/%d", pOpponent_spec->car_spec->driver_name, pOpponent_spec->follow_path_data.section_no, data->pursuee->my_trail.number_of_nodes - 1);
            res = ProcessFollowPath(pOpponent_spec, ePOC_run, 1, 0, 0);
            if (res == eFPR_given_up) {
                NewObjective(pOpponent_spec, eOOT_get_near_player);
                return;
            }
            if (res == eFPR_end_of_path) {
                NewObjective(pOpponent_spec, eOOT_get_near_player);
                return;
            }
            break;
        case ePCS_what_now:
            PDEnterDebugger("ERROR: what_now state called in ProcessPursueAndTwat()");
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

static inline void C2_HOOK_FASTCALL ProcessRunAway(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    tS16 section_no;
    br_scalar distance;
    br_vector3 direction_v;
    br_vector3 intersect;
    char str[256];

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf("%s: ProcessRunAway() - new objective started", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->run_away_data.time_to_stop = gTime_stamp_for_this_munging + 1000 * IRandomBetween(30, 90);
        ClearOpponentsProjectedRoute(pOpponent_spec);
        section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (BrVector3Dot(&pOpponent_spec->car_spec->direction, &direction_v) >= 0.0f) {
            AddToOpponentsProjectedRoute(pOpponent_spec, section_no, 1);
        } else {
            AddToOpponentsProjectedRoute(pOpponent_spec, section_no, 0);
        }
        TopUpRandomRoute(pOpponent_spec, -1);
        ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
        sprintf(str, "%s: Shit! I'm out of here...", pOpponent_spec->car_spec->driver_name);
        break;
    case ePOC_run:
        if (gTime_stamp_for_this_munging > pOpponent_spec->run_away_data.time_to_stop) {
            ObjectiveComplete(pOpponent_spec);
        } else {
            if (pOpponent_spec->follow_path_data.section_no > 20000) {
                ShiftOpponentsProjectedRoute(pOpponent_spec, pOpponent_spec->follow_path_data.section_no - 20000);
                pOpponent_spec->follow_path_data.section_no = 20000;
            }
            if (pOpponent_spec->nnext_sections < (int)REC2_ASIZE(pOpponent_spec->next_sections)) {
                TopUpRandomRoute(pOpponent_spec, (int)REC2_ASIZE(pOpponent_spec->next_sections) - pOpponent_spec->nnext_sections);
            }
            if (ProcessFollowPath(pOpponent_spec, ePOC_run, 0, 0, 0) == eFPR_given_up) {
                ClearOpponentsProjectedRoute(pOpponent_spec);
                section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
                if (BrVector3Dot(&pOpponent_spec->car_spec->direction, &direction_v) >= 0.0f) {
                    AddToOpponentsProjectedRoute(pOpponent_spec, section_no, 1);
                } else {
                    AddToOpponentsProjectedRoute(pOpponent_spec, section_no, 0);
                }
                TopUpRandomRoute(pOpponent_spec, -1);
                ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
            }
        }
        break;
    default:
        break;
    }
}

// FUNCTION: CARMA2_HW 0x004abc00
// FUNCTION: CARMA2_SW 0x004a7d70
// FUNCTION: CARMA2_CHEAT 0x004ad0f0
void C2_HOOK_FASTCALL ProcessWaitForSomeHaplessSod(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {

    switch (pCommand) {
    case ePOC_start:
        pOpponent_spec->car_spec->brake_force = 15.f * pOpponent_spec->car_spec->collision_info->M;
        return;
    case ePOC_run:
        pOpponent_spec->car_spec->brake_force = 15.f * pOpponent_spec->car_spec->collision_info->M;
        return;
    case ePOC_die:
        return;
    }
}

inline int C2_HOOK_FASTCALL TeleportCopToStart(tOpponent_spec* pOpponent_spec) {
    br_vector3 wank;

    if (!pOpponent_spec->cheating || !CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
        return 0;
    }
    BrVector3Sub(&wank, &gProgram_state.current_car.car_master_actor->t.t.translate.t, &pOpponent_spec->start_pos);
    if (BrVector3Length(&wank) > gIn_view_distance) {
        BrVector3Copy(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &pOpponent_spec->start_pos);
        PointActorAlongThisBloodyVector(pOpponent_spec->car_spec->car_master_actor, &pOpponent_spec->start_direction);
        pOpponent_spec->physics_me = 0;
        RematerialiseOpponent(pOpponent_spec, 0.0f);
        TurnOpponentPhysicsOff(pOpponent_spec);
        RebuildActiveCarList();
        NewObjective(pOpponent_spec, eOOT_wait_for_some_hapless_sod);
        return 1;
    }
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004abc40
// FUNCTION: CARMA2_SW 0x004a7db0
// FUNCTION: CARMA2_CHEAT 0x004ad130
void C2_HOOK_FASTCALL ProcessReturnToStart(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    br_vector3 section_v;
    br_vector3 our_pos_xz;
    br_vector3 cop_to_start;
    br_scalar distance;
    int res;

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf("%s: ProcessReturnToStart() - new objective started", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->return_to_start_data.waiting_near_start = 0;
        pOpponent_spec->return_to_start_data.section_no = FindNearestPathSection(&pOpponent_spec->start_pos, &section_v, &pOpponent_spec->return_to_start_data.nearest_path_point, &distance);
        pOpponent_spec->return_to_start_data.nearest_path_point.v[1] = 0.0f;
        CalcReturnToStartPointRoute(pOpponent_spec);
        ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
        break;
    case ePOC_run:
        if (TeleportCopToStart(pOpponent_spec)) {
            break;
        }
        if (!pOpponent_spec->return_to_start_data.waiting_near_start) {
            BrVector3Copy(&our_pos_xz, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
            our_pos_xz.v[1] = 0.0f;
            BrVector3Sub(&cop_to_start, &pOpponent_spec->start_pos, &our_pos_xz);
            if (BrVector3Length(&cop_to_start) < 10.0f) {
                pOpponent_spec->return_to_start_data.waiting_near_start = 1;
                pOpponent_spec->car_spec->brake_force = pOpponent_spec->car_spec->collision_info->M * 15.0f;
            } else {
                if (pOpponent_spec->follow_path_data.section_no > 20000) {
                    ShiftOpponentsProjectedRoute(pOpponent_spec, pOpponent_spec->follow_path_data.section_no - 20000);
                    pOpponent_spec->follow_path_data.section_no = 20000;
                }
                if (pOpponent_spec->nnext_sections <= 10) {
                    CalcReturnToStartPointRoute(pOpponent_spec);
                }
                res = ProcessFollowPath(pOpponent_spec, ePOC_run, 0, 0, 0);
                if (res == eFPR_given_up || res == eFPR_end_of_path) {
                    if (res == eFPR_given_up) {
                        DoNotDprintf("%s: Restarting return_to_start route because ProcessFollowPath() gave up.", pOpponent_spec->car_spec->driver_name);
                    } else {
                        DoNotDprintf("%s: Restarting return_to_start route because ran out of path!", pOpponent_spec->car_spec->driver_name);
                    }
                    ClearOpponentsProjectedRoute(pOpponent_spec);
                    CalcReturnToStartPointRoute(pOpponent_spec);
                    ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
                }
            }
        } else {
            pOpponent_spec->car_spec->brake_force = pOpponent_spec->car_spec->collision_info->M * 15.0f;
        }
        break;
    default:
        break;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ac540
// FUNCTION: CARMA2_SW 0x004a86b0
// FUNCTION: CARMA2_CHEAT 0x004ada30
void C2_HOOK_FASTCALL ProcessLevitate(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    float t;
    float terminal_time;
    float y;

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf("%s: ProcessLevitate() - new objective started", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->levitate_data.waiting_to_levitate = 1;
        pOpponent_spec->car_spec->brake_force = 15.0f * pOpponent_spec->car_spec->collision_info->M;
        pOpponent_spec->car_spec->acc_force = 0.0f;
        pOpponent_spec->levitate_data.time_started = gTime_stamp_for_this_munging;
        break;
    case ePOC_run:
        if (pOpponent_spec->levitate_data.waiting_to_levitate) {
            if ((BrVector3Length(&pOpponent_spec->car_spec->collision_info->v) < 0.01f / WORLD_SCALE && BrVector3Length(&pOpponent_spec->car_spec->collision_info->omega) < 1.0f)
                || gTime_stamp_for_this_munging - pOpponent_spec->levitate_data.time_started > 4000) {
                pOpponent_spec->levitate_data.waiting_to_levitate = 0;
                pOpponent_spec->levitate_data.time_started = gTime_stamp_for_this_munging;
                pOpponent_spec->levitate_data.initial_y = pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[1];
                if (pOpponent_spec->car_spec->has_been_stolen) {
                    NewTextHeadupSlot(4, 250, 5000, -4, GetMiscString(eMiscString_car_added_to_change_car_list));
                }
            } else {
                pOpponent_spec->car_spec->brake_force = 15.0f * pOpponent_spec->car_spec->collision_info->M;
                pOpponent_spec->car_spec->acc_force = 0.0f;
#define OMEGA_DIVISOR (float)pow(2.0, gFrame_period_for_this_munging / 1000.0)
                /* FIXME: BrVector3InvScale(&omega, &omega, OMEGA_DIVISOR); the original divides each component */
                pOpponent_spec->car_spec->collision_info->omega.v[0] = (br_scalar)((double)pOpponent_spec->car_spec->collision_info->omega.v[0] / OMEGA_DIVISOR);
                pOpponent_spec->car_spec->collision_info->omega.v[1] = (br_scalar)((double)pOpponent_spec->car_spec->collision_info->omega.v[1] / OMEGA_DIVISOR);
                pOpponent_spec->car_spec->collision_info->omega.v[2] = (br_scalar)((double)pOpponent_spec->car_spec->collision_info->omega.v[2] / OMEGA_DIVISOR);
#undef OMEGA_DIVISOR
            }
        }
        if (!pOpponent_spec->levitate_data.waiting_to_levitate) {
            TurnOpponentPhysicsOff(pOpponent_spec);
            t = (float)((gTime_stamp_for_this_munging - pOpponent_spec->levitate_data.time_started) / 1000.0);
            terminal_time = 20.0f;
            if (t < terminal_time) {
                y = t * t * 0.5f / 2.0f;
            } else {
                y = (float)(terminal_time * terminal_time * 0.5 / 2.0 + (t - terminal_time) * 10.0);
            }
            pOpponent_spec->car_spec->car_master_actor->t.t.translate.t.v[1] = pOpponent_spec->levitate_data.initial_y + y;
            if (y > 200.0f) {
                pOpponent_spec->finished_for_this_race = 1;
            }
        }
        break;
    default:
        break;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004ac890
// FUNCTION: CARMA2_SW 0x004a8a00
// FUNCTION: CARMA2_CHEAT 0x004add80
void C2_HOOK_FASTCALL ProcessGetNearPlayer(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {
    int res;

    C2_HOOK_BUG_ON(REC2_ASIZE(pOpponent_spec->next_sections) != 12);

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf("%s: ProcessGetNearPlayer() - new objective started", pOpponent_spec->car_spec->driver_name);
        NewCalcGetNearPlayerRoute(pOpponent_spec, &gProgram_state.current_car, 1);
        ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
        break;
    case ePOC_run:
        if (((tU16)pOpponent_spec->car_spec->car_ID >> 8) == eVehicle_rozzer && pOpponent_spec->distance_from_home > 75.0f) {
            DoNotDprintf("%s: Completing get_near objective because I'm out of my precinct", pOpponent_spec->car_spec->driver_name);
            NewObjective(pOpponent_spec, eOOT_return_to_start);
            return;
        }
        if (pOpponent_spec->follow_path_data.section_no > 20000) {
            ShiftOpponentsProjectedRoute(pOpponent_spec, pOpponent_spec->follow_path_data.section_no - 20000);
            pOpponent_spec->follow_path_data.section_no = 20000;
        }
        if (pOpponent_spec->nnext_sections <= (int)REC2_ASIZE(pOpponent_spec->next_sections) - 2) {
            NewCalcGetNearPlayerRoute(pOpponent_spec, &gProgram_state.current_car, 0);
        }
        res = ProcessFollowPath(pOpponent_spec, ePOC_run, 0, 0, 0);
        if (res == eFPR_given_up || res == eFPR_end_of_path) {
            if (res == eFPR_given_up) {
                NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                return;
            } else {
                DoNotDprintf("%s: Restarting get_near_player route because ran out of path!", pOpponent_spec->car_spec->driver_name);
            }
            NewCalcGetNearPlayerRoute(pOpponent_spec, &gProgram_state.current_car, 1);
            ProcessFollowPath(pOpponent_spec, ePOC_start, 0, 0, 0);
        }
        break;
    default:
        break;
    }
}

static inline void C2_HOOK_FASTCALL ProcessFrozen(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand) {

    switch (pCommand) {
    case ePOC_start:
        DoNotDprintf("%d ProcessFrozen() - new task started", pOpponent_spec->index);
        DoNotDprintf("%s: Rematerialising from ePOC_start in ProcessFrozen()...", pOpponent_spec->car_spec->driver_name);
        RematerialiseOpponentOnNearestSection(pOpponent_spec, 0.0f);
        pOpponent_spec->car_spec->acc_force = 0.0f;
        pOpponent_spec->car_spec->brake_force = 15.0f * pOpponent_spec->car_spec->collision_info->M;
        break;
    case ePOC_run:
        pOpponent_spec->car_spec->brake_force = 15.0f * pOpponent_spec->car_spec->collision_info->M;
        break;
    case ePOC_die:
        pOpponent_spec->car_spec->brake_force = 0.0f;
        break;
    }
}

inline int C2_HOOK_FASTCALL HeadOnWithPlayerPossible(tOpponent_spec* pOpponent_spec) {
    br_vector3 oppo_to_player_norm;

    BrVector3Sub(&oppo_to_player_norm,
        &gProgram_state.current_car.car_master_actor->t.t.translate.t,
        &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
    BrVector3Normalise(&oppo_to_player_norm, &oppo_to_player_norm);
    if (BrVector3Dot(&pOpponent_spec->car_spec->direction, &oppo_to_player_norm) > gHead_on_cos_value
            && BrVector3Dot(&gProgram_state.current_car.direction, &oppo_to_player_norm) < -gHead_on_cos_value) {
        DoNotDprintf("HOORAY! Head-on imminent");
        return 1;
    }
    return 0;
}

inline int C2_HOOK_FASTCALL AlreadyPursuingCar(tOpponent_spec* pOpponent_spec, tCar_spec* pPursuee) {

    return pOpponent_spec->current_objective == eOOT_pursue_and_twat && pOpponent_spec->pursue_car_data.pursuee == pPursuee;
}

inline int C2_HOOK_FASTCALL LastTwatteeAPlayer(tOpponent_spec* pOpponent_spec) {

    return pOpponent_spec->car_spec->last_person_we_hit != NULL && pOpponent_spec->car_spec->last_person_we_hit->driver == eDriver_local_human;
}

inline int C2_HOOK_FASTCALL LastTwatterAPlayer(tOpponent_spec* pOpponent_spec) {

    return pOpponent_spec->car_spec->last_person_to_hit_us != NULL && pOpponent_spec->car_spec->last_person_to_hit_us->driver == eDriver_local_human;
}

// FUNCTION: CARMA2_HW 0x004ace20
// FUNCTION: CARMA2_SW 0x004a8f90
// FUNCTION: CARMA2_CHEAT 0x004ae310
void C2_HOOK_FASTCALL ObjectiveComplete(tOpponent_spec* pOpponent_spec) {
    DoNotDprintf("%s: Objective Completed", pOpponent_spec->car_spec->driver_name);
    pOpponent_spec->new_objective_required = 1;
    switch (pOpponent_spec->current_objective) {
    case eOOT_complete_race:
        gNum_of_opponents_completing_race--;
        break;
    case eOOT_get_near_player:
        gNum_of_opponents_getting_near--;
        break;
    case eOOT_pursue_and_twat:
        gNum_of_opponents_pursuing--;
        break;
    default:
        break;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004a9180
// FUNCTION: CARMA2_SW 0x004a52f0
// FUNCTION: CARMA2_CHEAT 0x004aa4a0
void C2_HOOK_FASTCALL TeleportOpponentToNearestSafeLocation(tOpponent_spec* pOpponent_spec) {
    tS16 section_no;
    br_vector3 direction_v;
    br_vector3 intersect;
    br_scalar distance;
    int found_safe_place;
    int section_no_index;
    tU8 reversed;

    found_safe_place = 0;
    section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
    if (section_no >= 0) {
        pOpponent_spec->last_in_view = 0;
        TurnOpponentPhysicsOff(pOpponent_spec);
        reversed = BrVector3Dot(&pOpponent_spec->car_spec->direction, &direction_v) < 0.f;
        ClearOpponentsProjectedRoute(pOpponent_spec);
        AddToOpponentsProjectedRoute(pOpponent_spec, section_no, reversed);
        TopUpRandomRoute(pOpponent_spec, -1);
        section_no_index = 1;
        while (!found_safe_place) {
            BrVector3Copy(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t,
                &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[pOpponent_spec->next_sections[section_no_index].section_no].node_indices[pOpponent_spec->next_sections[section_no_index].direction]].pos);
            CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck(pOpponent_spec);
            if (pOpponent_spec->player_to_oppo_d > gIn_view_distance) {
                found_safe_place = 1;
            }
            section_no_index++;
            if (section_no_index >= pOpponent_spec->nnext_sections) {
                ShiftOpponentsProjectedRoute(pOpponent_spec, section_no_index - 1);
                TopUpRandomRoute(pOpponent_spec, -1);
                section_no_index = 0;
            }
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004ace70
// FUNCTION: CARMA2_SW 0x004a8fe0
// FUNCTION: CARMA2_CHEAT 0x004ae360
void C2_HOOK_FASTCALL ChooseNewObjective(tOpponent_spec* pOpponent_spec, int pMust_choose_one) {
    char str[256];

    if (pOpponent_spec->current_objective == eOOT_knackered_and_freewheeling || pOpponent_spec->knackeredness_detected) {
        return;
    }
    if (gTime_stamp_for_this_munging > pOpponent_spec->next_out_of_world_check) {
        pOpponent_spec->next_out_of_world_check = gTime_stamp_for_this_munging + 500;
        if (HasCarFallenOffWorld(pOpponent_spec->car_spec)) {
            TeleportOpponentToNearestSafeLocation(pOpponent_spec);
            NewObjective(pOpponent_spec, eOOT_get_near_player);
            return;
        }
    }
    if (pOpponent_spec->car_spec->knackered && !pOpponent_spec->knackeredness_detected) {
        pOpponent_spec->knackeredness_detected = 1;
        DoNotDprintf("%s: Knackered - dealing with appropriately", pOpponent_spec->car_spec->driver_name);
        if (pOpponent_spec->car_spec->has_been_stolen) {
            NewObjective(pOpponent_spec, eOOT_levitate);
        } else {
            NewObjective(pOpponent_spec, eOOT_knackered_and_freewheeling);
        }
        return;
    }

    if (pOpponent_spec->current_objective == eOOT_frozen) {
        if (GET_CAR_SPEED_FACTOR(pOpponent_spec->car_spec) == 0.f) {
            return;
        }
        DoNotDprintf("%s: Time to unfreeze", pOpponent_spec->car_spec->driver_name);
        if (pOpponent_spec->pursuing_player_before_freeze) {
            NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
        } else {
            NewObjective(pOpponent_spec, eOOT_get_near_player);
        }
        return;
    }
    if (GET_CAR_SPEED_FACTOR(pOpponent_spec->car_spec) == 0.f) {
        DoNotDprintf("%s: Decided to freeze", pOpponent_spec->car_spec->driver_name);
        pOpponent_spec->pursuing_player_before_freeze = pOpponent_spec->current_objective == eOOT_pursue_and_twat && pOpponent_spec->pursue_car_data.pursuee == &gProgram_state.current_car;
        NewObjective(pOpponent_spec, eOOT_frozen);
        return;
    }
    if (!gFirst_frame) {
        int general_grudge_increase;

        general_grudge_increase = (int)(pOpponent_spec->nastiness * 40.0f + 10.0f);
        if (pOpponent_spec->car_spec->scary_bang && pOpponent_spec->player_to_oppo_d < 10.f) {
            int pursuit_percentage;

            if (pOpponent_spec->current_objective == eOOT_pursue_and_twat) {
                pursuit_percentage = 40;
            } else {
                pursuit_percentage = 0;
            }
            if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
                if (PercentageChance(20)) {
                    DoNotDprintf("%s: Decided to run away", pOpponent_spec->car_spec->driver_name);
                    NewObjective(pOpponent_spec, eOOT_run_away);
                    return;
                }
            } else if (gOpponents[pOpponent_spec->index].strength_rating < 5) {
                if (PercentageChance((int)((pursuit_percentage + 60) - 50.f * pOpponent_spec->nastiness))) {
                    DoNotDprintf("%s: Decided to run away", pOpponent_spec->car_spec->driver_name);
                    NewObjective(pOpponent_spec, eOOT_run_away);
                    return;
                }
            }
        }

        if (pOpponent_spec->current_objective != eOOT_run_away || gTime_stamp_for_this_munging >= pOpponent_spec->time_this_objective_started + 20000) {
            if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec) && pOpponent_spec->murder_reported && pOpponent_spec->player_to_oppo_d < 20.f && !AlreadyPursuingCar(pOpponent_spec, &gProgram_state.current_car)) {
                gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + general_grudge_increase);
                sprintf(str, "%s: Furderous melon!", pOpponent_spec->car_spec->driver_name);
                DoNotDprintf("%s: Decided to pursue after MURDER", pOpponent_spec->car_spec->driver_name);
                NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                return;
            }
            if (pOpponent_spec->car_spec->big_bang
                    && LastTwatterAPlayer(pOpponent_spec)
                    && !AlreadyPursuingCar(pOpponent_spec, pOpponent_spec->car_spec->last_person_to_hit_us)) {

                gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + general_grudge_increase);
                sprintf(str, "%s: Christ! What was that?", pOpponent_spec->car_spec->driver_name);
                DoNotDprintf("%s: Decided to pursue after big bang; last person to twat us was %s",
                    pOpponent_spec->car_spec->driver_name,
                    pOpponent_spec->car_spec->last_person_to_hit_us->driver_name);
                NewObjective(pOpponent_spec, eOOT_pursue_and_twat, pOpponent_spec->car_spec->last_person_to_hit_us);
                return;
            }
            if (LastTwatteeAPlayer(pOpponent_spec) && !AlreadyPursuingCar(pOpponent_spec, pOpponent_spec->car_spec->last_person_we_hit)) {

                gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + general_grudge_increase);
                sprintf(str, "%s: Ha! Bet you weren't expecting that!", pOpponent_spec->car_spec->driver_name);
                DoNotDprintf("%s: Decided to pursue %s after accidentally hitting them",
                    pOpponent_spec->car_spec->driver_name,
                    pOpponent_spec->car_spec->last_person_we_hit->driver_name);
                NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                return;
            }
            if (!AlreadyPursuingCar(pOpponent_spec, &gProgram_state.current_car)) {
                if (pOpponent_spec->car_spec->grudge_raised_recently
                        && (!CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec) || pOpponent_spec->player_to_oppo_d <= 20.f)
                        && LastTwatterAPlayer(pOpponent_spec)
                        && gOpponents[pOpponent_spec->index].psyche.grudge_against_player > 20) {
                    gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + general_grudge_increase);
                    sprintf(str, "%s: Right! That's enough, %s!", pOpponent_spec->car_spec->driver_name, gProgram_state.current_car.driver_name);
                    DoNotDprintf("%s: Decided to pursue after grudginess raised; last person to twat us was %s",
                        pOpponent_spec->car_spec->driver_name, pOpponent_spec->car_spec->last_person_to_hit_us->driver_name);
                    NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                    return;
                }
                if (pOpponent_spec->player_in_view_now && !pOpponent_spec->acknowledged_piv) {
                    int pursuit_percentage;
                    int do_it;

                    pOpponent_spec->acknowledged_piv = 1;
                    if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
                        pursuit_percentage = (int)(gCop_pursuit_speed_percentage_multiplier * (BrVector3Length(&gProgram_state.current_car.collision_info->v) * WORLD_SCALE_D - gDefinite_no_cop_pursuit_speed));
                    } else if (gNum_of_opponents_pursuing < gProgram_state.skill_level + 3) {
                        pursuit_percentage = (int)((float)(gOpponents[pOpponent_spec->index].psyche.grudge_against_player - 20) + 30.f * pOpponent_spec->nastiness);
                    } else {
                        pursuit_percentage = 0;
                    }

                    pursuit_percentage += 50 * HeadOnWithPlayerPossible(pOpponent_spec);
                    do_it = PercentageChance(pursuit_percentage);
                    DoNotDprintf("%s: Spotted player; chance of pursuing %d%%: %s", pOpponent_spec->car_spec->driver_name, pursuit_percentage, do_it ? "YES, Decided to pursue" : "NO, Decided NOT to pursue");
                    if (do_it) {
                        gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + general_grudge_increase);
                        sprintf(str, "%s: I've decided to kill you for the fun of it", pOpponent_spec->car_spec->driver_name);
                        NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                        return;
                    }
                }
            }
        }
    }
    if (pMust_choose_one) {
        DoNotDprintf("%s: Choosing new objective because we have to...", pOpponent_spec->car_spec->driver_name, pOpponent_spec->car_spec->last_person_to_hit_us);
        if (pOpponent_spec->has_moved_at_some_point) {
            int pursuit_percentage;

            if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
                NewObjective(pOpponent_spec, eOOT_return_to_start);
                return;
            }
            switch (pOpponent_spec->field_0xb4) {
            case 1:
                NewObjective(pOpponent_spec, eOOT_complete_race);
                break;
            case 2:
                NewObjective(pOpponent_spec, eOOT_get_near_player);
                break;
            case 3:
                NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
                break;
            default:
                pursuit_percentage = (int)pOpponent_spec->player_to_oppo_d - 15;
                if (PercentageChance(pursuit_percentage)) {
                    DoNotDprintf("%s: Choosing to get_near because chance dictated it (%d%%)", pOpponent_spec->car_spec->driver_name, pursuit_percentage);
                    NewObjective(pOpponent_spec, eOOT_get_near_player);
                } else {
                    DoNotDprintf("%s: Choosing to complete_race because chance dictated it (%d%%)", pOpponent_spec->car_spec->driver_name, pursuit_percentage);
                    NewObjective(pOpponent_spec, eOOT_complete_race);
                }
                return;
            }
        } else if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
            NewObjective(pOpponent_spec, eOOT_wait_for_some_hapless_sod);
            return;
        } else if (pOpponent_spec->pursue_from_start) {

            gOpponents[pOpponent_spec->index].psyche.grudge_against_player = (tU8)MIN(100, MAX(gOpponents[pOpponent_spec->index].psyche.grudge_against_player, 20) + 20 + 40 * pOpponent_spec->nastiness);
            NewObjective(pOpponent_spec, eOOT_pursue_and_twat, &gProgram_state.current_car);
            return;
        } else {
            NewObjective(pOpponent_spec, eOOT_complete_race);
        }
    }
}

inline void C2_HOOK_FASTCALL DisplayOpponentRecoveringHeadup(tOpponent_spec* pOpponent_spec) {
}

inline void C2_HOOK_FASTCALL StartToCheat(tOpponent_spec* pOpponent_spec) {
    tS16 section_no;
    int i;
    br_vector3 direction_v;
    br_vector3 intersect;
    br_scalar distance;

    if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
        DoNotDprintf("%s: StartToCheat() - Turning physics OFF", pOpponent_spec->car_spec->driver_name);
        TurnOpponentPhysicsOff(pOpponent_spec);
        RebuildActiveCarList();
        return;
    }
    DoNotDprintf("%s: StartToCheat() - Starting to cheat", pOpponent_spec->car_spec->driver_name);
    pOpponent_spec->cheating = 1;
    if (pOpponent_spec->current_objective != eOOT_levitate
        && pOpponent_spec->current_objective != eOOT_knackered_and_freewheeling
        && pOpponent_spec->current_objective != eOOT_none
        && !pOpponent_spec->car_spec->knackered
        && ((pOpponent_spec->car_spec->collision_info->last_special_volume != NULL && pOpponent_spec->car_spec->collision_info->last_special_volume->gravity_multiplier < 1.0f)
            || !pOpponent_spec->follow_path_data.has_moved_during_this_task
            || (pOpponent_spec->follow_path_data.struggle_time != 0 && !TimeToStopStruggling(pOpponent_spec)))) {
        DisplayOpponentRecoveringHeadup(pOpponent_spec);
    }
    if (pOpponent_spec->current_objective == eOOT_complete_race
        || pOpponent_spec->current_objective == eOOT_pursue_and_twat
        || pOpponent_spec->current_objective == eOOT_run_away
        || pOpponent_spec->current_objective == eOOT_get_near_player
        || pOpponent_spec->current_objective == eOOT_return_to_start) {
        if (pOpponent_spec->follow_path_data.section_no >= 15000 && pOpponent_spec->follow_path_data.section_no < 20000) {
            return;
        }
        i = pOpponent_spec->follow_path_data.section_no - 20000;
        if (i < 0 || i >= pOpponent_spec->nnext_sections - 1) {
            return;
        }
        section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (section_no == GetOpponentsRealSection(pOpponent_spec, pOpponent_spec->follow_path_data.section_no)) {
            return;
        }
        for (; i < pOpponent_spec->nnext_sections; i++) {
            if (pOpponent_spec->next_sections[i].section_no == section_no) {
                break;
            }
        }
        if (i < pOpponent_spec->nnext_sections) {
            ShiftOpponentsProjectedRoute(pOpponent_spec, i);
            pOpponent_spec->follow_path_data.section_no = 20000;
        } else {
            pOpponent_spec->follow_path_data.section_no = 20000;
            pOpponent_spec->nnext_sections = 1;
            pOpponent_spec->next_sections[0].section_no = section_no;
            if ((intersect.v[2] - pOpponent_spec->car_spec->car_master_actor->t.t.mat.m[3][2]) * pOpponent_spec->car_spec->car_master_actor->t.t.mat.m[2][2]
                    + (intersect.v[0] - pOpponent_spec->car_spec->car_master_actor->t.t.mat.m[3][0]) * pOpponent_spec->car_spec->car_master_actor->t.t.mat.m[2][0]
                    + (intersect.v[1] - pOpponent_spec->car_spec->car_master_actor->t.t.mat.m[3][1]) * pOpponent_spec->car_spec->car_master_actor->t.t.mat.m[2][1]
                >= 0.0f) {
                pOpponent_spec->next_sections[0].direction = 1;
            } else {
                pOpponent_spec->next_sections[0].direction = 0;
            }
        }
    }
}

inline void C2_HOOK_FASTCALL OiStopCheating(tOpponent_spec* pOpponent_spec) {

    DoNotDprintf("%s: OiStopCheating() - End of cheating sesh", pOpponent_spec->car_spec->driver_name);
    pOpponent_spec->cheating = 0;
    if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
        DoNotDprintf("%s: OiStopCheating() - Turning physics ON", pOpponent_spec->car_spec->driver_name);
        TurnOpponentPhysicsOn(pOpponent_spec);
        RebuildActiveCarList();
    }
}

// FUNCTION: CARMA2_HW 0x004aa570
// FUNCTION: CARMA2_SW 0x004a66e0
// FUNCTION: CARMA2_CHEAT 0x004aba60
void C2_HOOK_FASTCALL ProcessThisOpponent(tOpponent_spec* pOpponent_spec) {

    if ((gMap_view != 2 || !gShow_opponents) && gTime_stamp_for_this_munging > pOpponent_spec->last_in_view + 3000) {
        if (!pOpponent_spec->cheating) {
            StartToCheat(pOpponent_spec);
        }
    } else {
        if (pOpponent_spec->cheating) {
            OiStopCheating(pOpponent_spec);
        }
    }
    PossiblyRepairOpponent(pOpponent_spec);
    ChooseNewObjective(pOpponent_spec, pOpponent_spec->new_objective_required || gTime_stamp_for_this_munging > pOpponent_spec->time_for_this_objective_to_finish);
    pOpponent_spec->new_objective_required = 0;
    if (gCountdown || gRace_finished) {
        pOpponent_spec->car_spec->brake_force = 10.0f * pOpponent_spec->car_spec->collision_info->M;
    }
    if (!pOpponent_spec->finished_for_this_race && !gStop_opponents_moving && !gRace_finished && pOpponent_spec->stun_time_ends < gTime_stamp_for_this_munging) {
        ProcessCurrentObjective(pOpponent_spec, ePOC_run);
    }
    if (pOpponent_spec->cheating) {
        BrVector3Copy(&pOpponent_spec->car_spec->pos, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
    }
}


static inline int C2_HOOK_FASTCALL IsNetCarActive(br_vector3* pPoint) {
    br_vector3 tv;

    BrVector3Sub(&tv, &gProgram_state.current_car.car_master_actor->t.t.translate.t, pPoint);
    if (BrVector3LengthSquared(&tv) < 100.0f) {
        return 1;
    } else if (gCar_to_view != &gProgram_state.current_car) {
        BrVector3Sub(&tv, &gCar_to_view->car_master_actor->t.t.translate.t, pPoint);
        if (BrVector3LengthSquared(&tv) < 100.0f) {
            return 1;
        }
    }
    return 0;
}

static inline void C2_HOOK_FASTCALL NoteCarsCurrentlyUsed(tPhysics_object** pCollision_infos, int* pCount) {
    tPhysics_object* current;
    tPhysics_object* next;

    for (current = PHILGetFirstObject(); current != NULL; current = next) {
        next = PHILGetNextObject(current);
        if (current != NULL && current->owner != NULL && current->flags_0x238 == 1 && ((tCar_spec*)current->owner)->driver > 5) {
            pCollision_infos[*pCount] = current;
            *pCount += 1;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004a7ea0
// FUNCTION: CARMA2_SW 0x004a4010
// FUNCTION: CARMA2_CHEAT 0x004a91b0
void C2_HOOK_FASTCALL AddIfNotInList(tPhysics_object* pObject, tPhysics_object** pList, int pCount) {
    int i;

    for (i = 0; i < pCount; i++) {
        if (pList[i] == pObject) {
            pList[i] = NULL;
            return;
        }
    }
    PHILAddActiveObject(pObject, NULL, NULL, NULL);
}

// FUNCTION: CARMA2_HW 0x004a7ef0
// FUNCTION: CARMA2_SW 0x004a4060
// FUNCTION: CARMA2_CHEAT 0x004a9200
void C2_HOOK_FASTCALL RemoveAnythingStillInList(tPhysics_object** pList, int pCount) {
    int i;

    for (i = 0; i < pCount; i++) {
        if (pList[i] != NULL) {
            PHILRemoveObject(pList[i]);
            pList[i]->field183_0x1d8 = 0;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004a7a80
// FUNCTION: CARMA2_SW 0x004a3bf0
// FUNCTION: CARMA2_CHEAT 0x004a8d90
void C2_HOOK_FASTCALL RebuildActiveCarList(void) {
    int new_count_active_cars;
    int count_used_cars;
    tPhysics_object* used_cars[1000];
    int i;

    new_count_active_cars = gNum_active_cars;
    if (gActive_car_list_rebuild_required) {
        gActive_car_list_rebuild_required = 0;
        count_used_cars = 0;
        NoteCarsCurrentlyUsed(used_cars, &count_used_cars);
        new_count_active_cars = 0;
        for (i = 0; i < 1; i++) {
            tCar_spec* car;

            if (i > 0) {
                PDFatalError("mGet_car_count( eVehicle_self ) > 1 - I didn't know this could happen!");
            }
            car = &gProgram_state.current_car;
            if (!car->disabled || gAction_replay_mode) {
                gActive_car_list[new_count_active_cars] = car;
                new_count_active_cars++;
                car->active = 1;
                AddIfNotInList(car->collision_info, used_cars, count_used_cars);
            }
        }
        if (gNet_mode == eNet_mode_host) {
            for (i = 0; i < GetCarCount(eVehicle_net_player); i++) {
                tCar_spec* car;

                car = GetCarSpec(eVehicle_net_player, i);
                if (!car->disabled) {
                    gActive_car_list[new_count_active_cars] = car;
                    new_count_active_cars++;
                    car->active = 1;
                    AddIfNotInList(car->collision_info, used_cars, count_used_cars);
                } else {
                    car->active = 0;
                }
            }
        } else if (gNet_mode == eNet_mode_client) {
            for (i = 0; i < GetCarCount(eVehicle_net_player); i++) {
                tCar_spec* car;

                car = GetCarSpec(eVehicle_net_player, i);
                if (!car->disabled && IsNetCarActive(&car->car_master_actor->t.t.translate.t)) {
                    gActive_car_list[new_count_active_cars] = car;
                    new_count_active_cars++;
                    car->active = 1;
                    AddIfNotInList(car->collision_info, used_cars, count_used_cars);
                } else {
                    car->active = 0;
                }
            }
        }
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
            tCar_spec* car;

            car = GetCarSpec(eVehicle_opponent, i);
            if (gProgram_state.AI_vehicles.opponents[i].physics_me || gAction_replay_mode) {
                gActive_car_list[new_count_active_cars] = car;
                new_count_active_cars++;
                car->active = 1;
                AddIfNotInList(car->collision_info, used_cars, count_used_cars);
            } else {
                car->active = 0;
            }
        }
        for (i = 0; i < gNumber_of_cops_before_faffage; i++) {
            tCar_spec* car;

            car = GetCarSpec(eVehicle_rozzer, i);
            if (gProgram_state.AI_vehicles.cops[i].physics_me || gAction_replay_mode) {
                gActive_car_list[new_count_active_cars] = car;
                new_count_active_cars++;
                car->active = 1;
                AddIfNotInList(car->collision_info, used_cars, count_used_cars);
            }
        }
        RemoveAnythingStillInList(used_cars, count_used_cars);
    }
    if (gNum_active_cars != new_count_active_cars) {
        gNum_active_cars = new_count_active_cars;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004a7a60
// FUNCTION: CARMA2_SW 0x004a3bd0
// FUNCTION: CARMA2_CHEAT 0x004a8d70
void C2_HOOK_FASTCALL ForceRebuildActiveCarList(void) {
    gActive_car_list_rebuild_required = 1;
    if (gProgram_state.racing) {
        RebuildActiveCarList();
    }
}

int C2_HOOK_FASTCALL OpponentRepairNecessary(tOpponent_spec* pOpponent_spec) {
    int i;
    tDamage_unit* damage = pOpponent_spec->car_spec->damage_units;

    for (i = 0, damage = pOpponent_spec->car_spec->damage_units; i < (int)REC2_ASIZE(pOpponent_spec->car_spec->damage_units); i++, damage++) {
        if (i != eDamage_driver && damage != NULL) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004ad910
// FUNCTION: CARMA2_SW 0x004a9a80
// FUNCTION: CARMA2_CHEAT 0x004aee20
void C2_HOOK_FASTCALL PossiblyRepairOpponent(tOpponent_spec* pOpponent_spec) {
    char message[256];
    char headup[256];

    if (((tU16)pOpponent_spec->car_spec->car_ID >> 8) != eVehicle_rozzer
            && gTime_stamp_for_this_munging > pOpponent_spec->next_repair_check
            && pOpponent_spec->cheating
            && pOpponent_spec->current_objective != eOOT_levitate
            && pOpponent_spec->current_objective != eOOT_knackered_and_freewheeling
            && !pOpponent_spec->car_spec->knackered) {
        pOpponent_spec->next_repair_check = IRandomBetween(0, 2000) + 3000 + gTime_stamp_for_this_munging;
        if (gTime_stamp_for_this_munging > pOpponent_spec->car_spec->last_time_we_touched_a_player + pOpponent_spec->repair_interval) {
            if (OpponentRepairNecessary(pOpponent_spec)) {
                DoNotDprintf("*** Opponent %d, REPAIRING, timestamp %d", pOpponent_spec->car_spec->driver_name, gTime_stamp_for_this_munging);
                TotallyRepairACar(pOpponent_spec->car_spec);
                sprintf(message, "%s %s", pOpponent_spec->car_spec->driver_name, GetMiscString(273));
                strcpy(headup, message);
                pOpponent_spec->repair_interval = IRandomBetween(gMinTimeOpponentRepair, gMaxTimeOpponentRepair) * 60000;
                pOpponent_spec->last_repair_time = gTime_stamp_for_this_munging;
                DoNotDprintf("*** Opponent %s, repair_interval is %d", pOpponent_spec->car_spec->driver_name, pOpponent_spec->repair_interval);
            }
        }
    }
}

// DisplayOpponentRecoveringHeadup (moved above ProcessThisOpponent for inlining purposes)

// StartToCheat (moved above ProcessThisOpponent for inlining purposes)

// OiStopCheating (moved above ProcessThisOpponent for inlining purposes)

// TeleportCopToStart (moved above ProcessReturnToStart for inlining purposes)

// FUNCTION: CARMA2_HW 0x004ada90
// FUNCTION: CARMA2_SW 0x004a9c00
// FUNCTION: CARMA2_CHEAT 0x004aefa0
void C2_HOOK_FASTCALL CalcDistanceFromHome(tOpponent_spec* pOpponent_spec) {
    br_vector3 wank;

    BrVector3Sub(&wank, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &pOpponent_spec->start_pos);
    pOpponent_spec->distance_from_home = BrVector3Length(&wank);
}

inline int C2_HOOK_FASTCALL MassageOpponentPosition(tOpponent_spec* pOpponent_spec, int pMassage_count) {
    br_matrix34* mat;
    br_vector3* car_trans;
    br_vector3 displacement;
    br_vector3 positive_y_vector;
    br_vector3 direction_v;

    mat = &pOpponent_spec->car_spec->car_master_actor->t.t.mat;
    car_trans = &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t;
    if (pMassage_count > 22) {
        return 0;
    }
    if (pMassage_count > 20) {
        car_trans->v[1] += (pMassage_count - 20) * 2.0f;
    } else {
        direction_v.v[0] = -mat->m[2][0];
        direction_v.v[1] = -mat->m[2][1];
        direction_v.v[2] = -mat->m[2][2];
        if (pMassage_count % 4 < 2) {
            BrVector3Normalise(&displacement, &direction_v);
            BrVector3Scale(&displacement, &displacement, (pMassage_count / 4) * 0.5f);
        } else {
            BrVector3Set(&positive_y_vector, 0.0f, 1.0f, 0.0f);
            BrVector3Cross(&displacement, &positive_y_vector, &direction_v);
            BrVector3Normalise(&displacement, &displacement);
            BrVector3Scale(&displacement, &displacement, (pMassage_count / 4) * 0.1f);
        }
        if (pMassage_count % 2) {
            BrVector3Negate(&displacement, &displacement);
        }
        BrVector3Accumulate(car_trans, &displacement);
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x004a7f20
// FUNCTION: CARMA2_SW 0x004a4090
// FUNCTION: CARMA2_CHEAT 0x004a9230
int C2_HOOK_FASTCALL RematerialiseOpponentOnThisSection(tOpponent_spec* pOpponent_spec, tS16 pSection_no, br_scalar pSpeed) {
    const br_vector3* start;
    const br_vector3* finish;
    br_vector3 a;
    br_vector3 p;
    br_vector3 section_v;
    br_vector3 intersect;
    br_scalar t;
    br_scalar length;

    if (pOpponent_spec->physics_me) {
        DoNotDprintf("%s: Actually, we're already materialised", pOpponent_spec->car_spec->driver_name);
        return 1;
    }
    start = GetOpponentsSectionStartNodePoint(pOpponent_spec, pSection_no);
    finish = GetOpponentsSectionFinishNodePoint(pOpponent_spec, pSection_no);
    BrVector3Sub(&a, finish, start);
    if ((length = BrVector3Length(&a)) != 0.0f) {
        BrVector3Sub(&p, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, start);
        if ((t = BrVector3Dot(&p, &a) / BrVector3LengthSquared(&a)) < 0.0f) {
            BrVector3Copy(&intersect, start);
        } else if (t > 1.0f) {
            BrVector3Copy(&intersect, finish);
        } else {
            BrVector3Scale(&intersect, &a, t);
            BrVector3Accumulate(&intersect, start);
        }
        BrVector3Copy(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &intersect);
        BrVector3Sub(&section_v, finish, start);
        PointActorAlongThisBloodyVector(pOpponent_spec->car_spec->car_master_actor, &section_v);
    }
    return RematerialiseOpponent(pOpponent_spec, pSpeed);
}

// FUNCTION: CARMA2_HW 0x004a8170
// FUNCTION: CARMA2_SW 0x004a42e0
// FUNCTION: CARMA2_CHEAT 0x004a9480
int C2_HOOK_FASTCALL RematerialiseOpponentOnNearestSection(tOpponent_spec* pOpponent_spec, br_scalar pSpeed) {
    br_vector3 intersect;
    br_vector3 direction_v;
    br_vector3 car_to_end;
    br_vector3* finish;
    br_scalar distance;
    br_scalar distance_to_end;
    tS16 section_no;

    if (pOpponent_spec->physics_me) {
        DoNotDprintf("%s: Actually, we're already materialised", pOpponent_spec->car_spec->driver_name);
        return 1;
    }
    section_no = FindNearestPathSection(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
    finish = &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]].pos;
    BrVector3Copy(&pOpponent_spec->car_spec->car_master_actor->t.t.translate.t, &intersect);
    PointActorAlongThisBloodyVector(pOpponent_spec->car_spec->car_master_actor, &direction_v);
    BrVector3Sub(&car_to_end, finish, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t);
    if (RematerialiseOpponent(pOpponent_spec, pSpeed)) {
        pOpponent_spec->car_spec->brake_force = 0.0f;
        pOpponent_spec->car_spec->acc_force = 0.0f;
        distance_to_end = BrVector3Length(&car_to_end);

        if (distance_to_end < 5.0f) {
            pOpponent_spec->car_spec->brake_force = pOpponent_spec->car_spec->collision_info->M * 15.0f;
        } else {
            pOpponent_spec->car_spec->acc_force = pOpponent_spec->car_spec->collision_info->M / 2.0f;
        }
    }
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004a87a0
// FUNCTION: CARMA2_SW 0x004a4910
// FUNCTION: CARMA2_CHEAT 0x004a9ac0
int C2_HOOK_FASTCALL RematerialiseOpponent(tOpponent_spec* pOpponent_spec, br_scalar pSpeed) {
    // GLOBAL: CARMA2_HW 0x00691780
    // GLOBAL: CARMA2_SW 0x0068b7d8
    // GLOBAL: CARMA2_CHEAT 0x00699160
    static int count;
    // GLOBAL: CARMA2_HW 0x0069177c
    // GLOBAL: CARMA2_SW 0x0068b7d4
    // GLOBAL: CARMA2_CHEAT 0x0069915c
    static int total;
    // GLOBAL: CARMA2_HW 0x00691784
    // GLOBAL: CARMA2_SW 0x0068b7dc
    // GLOBAL: CARMA2_CHEAT 0x00699164
    static int highest;
    int this_total;
    br_matrix34* mat;
    br_matrix34 original_mat;
    br_vector3 a;
    br_vector3 b;
    br_vector3 norm;
    br_vector3 norm2;
    br_scalar dist;
    br_scalar dist2;
    br_angle phi;
    int i;
    int j;
    int massage_count;
    br_angle theta;
    int sensible_place;
    br_vector3 pos;

    this_total = 0;
    mat = &pOpponent_spec->car_spec->car_master_actor->t.t.mat;
    massage_count = 0;
    theta = BR_ANGLE_DEG(90) - BrRadianToAngle(atan2(mat->m[2][2], mat->m[2][0]));
    if (pOpponent_spec->physics_me) {
        DoNotDprintf("%s: Actually, we're already materialised", pOpponent_spec->car_spec->driver_name);
        return 1;
    }
    total++;
    BrMatrix34Copy(&original_mat, mat);
    pOpponent_spec->car_spec->collision_info->flags |= 0x100;
    TurnOpponentPhysicsOn(pOpponent_spec);
    gActive_car_list_rebuild_required = 1;
    RebuildActiveCarList();
    do {
        count++;
        this_total++;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
        BrVector3Scale((br_vector3*)mat->m[3], (br_vector3*)mat->m[3], WORLD_SCALE_D);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        BrVector3Copy(&b, (br_vector3*)mat->m[3]);
        BrMatrix34RotateY(mat, theta);
        BrVector3Copy((br_vector3*)mat->m[3], &b);
        BrVector3SetFloat(&b, 0.0f, -100.0f, 0.0f);
        BrVector3Copy(&a, (br_vector3*)mat->m[3]);
        a.v[1] += 1.0f;
        findfloor(&a, &b, &norm, &dist);
        a.v[1] += 100.0f;
        findfloor(&a, &b, &norm2, &dist2);
        if (dist2 <= 1.0f) {
            BrVector3SetFloat(&b, 0.0f, -5.01f, 0.0f);
            a.v[1] -= 100.0f;
            for (i = 0; i < 20; i++) {
                a.v[1] += 5.0f;
                findfloor(&a, &b, &norm2, &dist2);
                if (dist2 <= 1.0f) {
                    break;
                }
            }
            dist2 = -dist2 / 20.0f + (i + 1) * 0.05f;
        }
        if (dist2 < dist) {
            dist = -dist2;
            BrVector3Copy(&norm, &norm2);
        }
        if ((float)fabs(dist) <= 1.0f) {
            mat->m[3][1] -= dist * 100.0f - 2.0f;
            phi = BrRadianToAngle(asin(BrVector3Dot((br_vector3*)mat->m[2], &norm)));
            BrMatrix34PreRotateX(mat, phi);
            phi = -BrRadianToAngle(asin(BrVector3Dot((br_vector3*)mat->m[0], &norm)));
            BrMatrix34PreRotateZ(mat, phi);
        }
        BrVector3Negate(&pOpponent_spec->car_spec->direction, (br_vector3*)mat->m[2]);
        BrMatrix34ApplyP(&pOpponent_spec->car_spec->pos, &pOpponent_spec->car_spec->centre_of_mass_world_scale, mat);
        BrVector3InvScale(&pOpponent_spec->car_spec->pos, &pOpponent_spec->car_spec->pos, WORLD_SCALE);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
        BrVector3Scale((br_vector3*)mat->m[3], (br_vector3*)mat->m[3], 1.0 / WORLD_SCALE_D);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        BrVector3Copy(&pOpponent_spec->car_spec->collision_info->v, (br_vector3*)pOpponent_spec->car_spec->car_master_actor->t.t.mat.m[2]);
        BrVector3Negate(&pOpponent_spec->car_spec->collision_info->v, &pOpponent_spec->car_spec->collision_info->v);
        BrVector3Normalise(&pOpponent_spec->car_spec->collision_info->v, &pOpponent_spec->car_spec->collision_info->v);
        BrVector3Scale(&pOpponent_spec->car_spec->collision_info->v, &pOpponent_spec->car_spec->collision_info->v, MIN(10.0f, pSpeed));
        BrVector3Set(&pOpponent_spec->car_spec->collision_info->omega, 0.0f, 0.0f, 0.0f);
        pOpponent_spec->car_spec->curvature = 0.0f;
        BrMatrix34Copy(&pOpponent_spec->car_spec->collision_info->transform_matrix, mat);
        BrMatrix34Copy(&pOpponent_spec->car_spec->old_frame_mat, mat);
        for (j = 0; j < 4; j++) {
            pOpponent_spec->car_spec->oldd[j] = pOpponent_spec->car_spec->ride_height;
        }
        pOpponent_spec->car_spec->gear = 0;
        pOpponent_spec->car_spec->revs = 0.0f;
        pOpponent_spec->car_spec->traction_control = 1;
        BrMatrix34ApplyP(&pOpponent_spec->car_spec->pos, &pOpponent_spec->car_spec->centre_of_mass_world_scale, mat);
        BrVector3InvScale(&pOpponent_spec->car_spec->pos, &pOpponent_spec->car_spec->pos, WORLD_SCALE);
        BrVector3Negate(&pOpponent_spec->car_spec->direction, (br_vector3*)pOpponent_spec->car_spec->collision_info->transform_matrix.m[3]);
        pOpponent_spec->car_spec->collision_info->box_face_ref = gFace_num__car - 2;
        pOpponent_spec->car_spec->collision_info->disable_move_rotate = 0;
        sensible_place = TestForCarInSensiblePlace(pOpponent_spec->car_spec, &pos);
        if (!sensible_place) {
            BrMatrix34Copy(mat, &original_mat);
        }
    } while (!sensible_place && MassageOpponentPosition(pOpponent_spec, massage_count++));
    count--;
    this_total--;
    if (sensible_place) {
        DoNotDprintf("%s: Rematerialised (took %d attempts, orig. pos. (%7.3f,%7.3f,%7.3f), actual pos. (%7.3f,%7.3f,%7.3f))",
            pOpponent_spec->car_spec->driver_name,
            this_total + 1,
            original_mat.m[3][0], original_mat.m[3][1], original_mat.m[3][2],
            mat->m[3][0], mat->m[3][1], mat->m[3][2]);
    }
    if (this_total > highest) {
        highest = this_total;
    }
    if (count != 0) {
        DoNotDprintf("MassageOpponentPosition() called an avg of %.1f times (max %d) per ReMaterialisation", count / (float)total, highest);
    }
    if (!sensible_place) {
        TurnOpponentPhysicsOff(pOpponent_spec);
        gActive_car_list_rebuild_required = 1;
        RebuildActiveCarList();
        TeleportOpponentToNearestSafeLocation(pOpponent_spec);
        return 1;
    }
    ResetCarSpecialVolume(pOpponent_spec->car_spec->collision_info);
    return 1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004adae0
// FUNCTION: CARMA2_SW 0x004a9c50
// FUNCTION: CARMA2_CHEAT 0x004aeff0
void C2_HOOK_FASTCALL CalcPlayerConspicuousness(tOpponent_spec* pOpponent_spec) {
    br_vector3 pos_in_cop_space;
    br_matrix34 inverse_transform;

    if (gTime_stamp_for_this_munging <= pOpponent_spec->next_player_visibility_check) {
        return;
    }
    pOpponent_spec->player_in_view_now = 0;
    if (CAR_SPEC_IS_ROZZER(pOpponent_spec->car_spec)) {
        pOpponent_spec->next_player_visibility_check = gTime_stamp_for_this_munging + IRandomBetween(0, 900) + 100;
        if (pOpponent_spec->player_to_oppo_d < 20.0f) {
            BrMatrix34LPInverse(&inverse_transform, &pOpponent_spec->car_spec->car_master_actor->t.t.mat);
            BrMatrix34ApplyP(&pos_in_cop_space, &gProgram_state.current_car.car_master_actor->t.t.translate.t, &inverse_transform);
            if (pos_in_cop_space.v[2] < 0.0f && PointVisibleFromHere(&gProgram_state.current_car.car_master_actor->t.t.translate.t, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t)) {
                pOpponent_spec->player_in_view_now = 1;
                pOpponent_spec->acknowledged_piv = 0;
            }
        }
    } else {
        pOpponent_spec->next_player_visibility_check = gTime_stamp_for_this_munging + IRandomBetween(0, 900) + 4000;
        DoNotDprintf("%s: Time now: %9.2f; next vis check at %9.2f", pOpponent_spec->car_spec->driver_name, gTime_stamp_for_this_munging / 1000.0, pOpponent_spec->next_player_visibility_check / 1000.0);
        if (pOpponent_spec->player_to_oppo_d < 50.0f && PointVisibleFromHere(&gProgram_state.current_car.car_master_actor->t.t.translate.t, &pOpponent_spec->car_spec->car_master_actor->t.t.translate.t)) {
            pOpponent_spec->player_in_view_now = 1;
            pOpponent_spec->acknowledged_piv = 0;
        }
    }
}

// CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck

// NumberOfOpponentsStillRunning

inline void C2_HOOK_FASTCALL ResetPredominantJobbies(void) {
    int i;
    int j;
    int start;
    int count;
    int number_of_racers;
    int number_of_pursuers;

    count = 0;
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
        if (!gProgram_state.AI_vehicles.opponents[i].car_spec->knackered) {
            count++;
        }
    }
    if (count != 0) {
        if (gCurrent_race.race_spec->opponent_nastiness_level >= 10.0f) {
            for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
                gProgram_state.AI_vehicles.opponents[i].field_0xb4 = 3;
            }
        } else {
            for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
                gProgram_state.AI_vehicles.opponents[i].field_0xb4 = 0;
            }
            number_of_pursuers = (int)(count * 0.6);
            number_of_racers = (int)(count * 0.2);
            for (i = 0; i < number_of_pursuers; i++) {
                start = IRandomBetween(0, count - i - 1);
                j = start;
                do {
                    if (gProgram_state.AI_vehicles.opponents[j].field_0xb4 == 0) {
                        gProgram_state.AI_vehicles.opponents[j].field_0xb4 = 2;
                        break;
                    }
                    j++;
                    if (j >= count) {
                        j = 0;
                    }
                } while (j != start);
            }
            for (i = 0; i < number_of_racers; i++) {
                start = IRandomBetween(0, count - number_of_pursuers - i - 1);
                j = start;
                do {
                    if (gProgram_state.AI_vehicles.opponents[j].field_0xb4 == 0) {
                        gProgram_state.AI_vehicles.opponents[j].field_0xb4 = 1;
                        break;
                    }
                    j++;
                    if (j >= count) {
                        j = 0;
                    }
                } while (j != start);
            }
        }
    }
}

#ifdef REC2_CHEAT
// FUNCTION: CARMA2_CHEAT 0x004b0d30
void C2_HOOK_FASTCALL DeleteSection(tS16 pSection_to_delete) {
    tS16 section_no;
    tS16 section_no_index;
    tS16 node_no;
    tS16 node_no_index;
    tS16 found_it;

    for (node_no_index = 0; node_no_index < 2; node_no_index++) {
        node_no = (tS16)gProgram_state.AI_vehicles.path_sections[pSection_to_delete].node_indices[node_no_index];
        if (node_no >= 0) {
            found_it = 0;
            for (section_no_index = 0; section_no_index < gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections - 1; section_no_index++) {
                if ((tS16)gProgram_state.AI_vehicles.path_nodes[node_no].sections[section_no_index] == pSection_to_delete) {
                    found_it = 1;
                }
                if (found_it) {
                    gProgram_state.AI_vehicles.path_nodes[node_no].sections[section_no_index] = gProgram_state.AI_vehicles.path_nodes[node_no].sections[section_no_index + 1];
                }
            }
            if (gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections != 0) {
                gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections--;
            }
        }
    }
    for (section_no = pSection_to_delete; section_no < gProgram_state.AI_vehicles.number_of_path_sections - 1; section_no++) {
        gProgram_state.AI_vehicles.path_sections[section_no] = gProgram_state.AI_vehicles.path_sections[section_no + 1];
    }
    gProgram_state.AI_vehicles.number_of_path_sections--;
    for (node_no = 0; node_no < gProgram_state.AI_vehicles.number_of_path_nodes; node_no++) {
        for (section_no_index = 0; section_no_index < gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections; section_no_index++) {
            if (pSection_to_delete < (tS16)gProgram_state.AI_vehicles.path_nodes[node_no].sections[section_no_index]) {
                gProgram_state.AI_vehicles.path_nodes[node_no].sections[section_no_index]--;
            }
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b0ea0
void C2_HOOK_FASTCALL DeleteNode(tS16 pNode_to_delete, int pAnd_sections) {
    tS16 node_no;
    tS16 section_no;
    tS16 section1;
    tS16 section2;
    tS16 section_no_index;

    DoNotDprintf("Node to be deleted #%d", pNode_to_delete);
    if (pAnd_sections) {
        while (gProgram_state.AI_vehicles.path_nodes[pNode_to_delete].number_of_sections != 0) {
            DeleteSection((tS16)gProgram_state.AI_vehicles.path_nodes[pNode_to_delete].sections[0]);
        }
    } else {
        if ((tS16)gProgram_state.AI_vehicles.path_sections[(tS16)gProgram_state.AI_vehicles.path_nodes[pNode_to_delete].sections[0]].node_indices[0] == pNode_to_delete) {
            section1 = (tS16)gProgram_state.AI_vehicles.path_nodes[pNode_to_delete].sections[1];
            section2 = (tS16)gProgram_state.AI_vehicles.path_nodes[pNode_to_delete].sections[0];
        } else {
            section1 = (tS16)gProgram_state.AI_vehicles.path_nodes[pNode_to_delete].sections[0];
            section2 = (tS16)gProgram_state.AI_vehicles.path_nodes[pNode_to_delete].sections[1];
        }
        DoNotDprintf("Section 1#%d(#%d,#%d), section 2#%d(#%d,#%d)",
            section1,
            (tS16)gProgram_state.AI_vehicles.path_sections[section1].node_indices[0],
            (tS16)gProgram_state.AI_vehicles.path_sections[section1].node_indices[1],
            section2,
            (tS16)gProgram_state.AI_vehicles.path_sections[section2].node_indices[0],
            (tS16)gProgram_state.AI_vehicles.path_sections[section2].node_indices[1]);
        gProgram_state.AI_vehicles.path_sections[section1].min_speed[1] = gProgram_state.AI_vehicles.path_sections[section2].min_speed[1];
        gProgram_state.AI_vehicles.path_sections[section1].max_speed[1] = gProgram_state.AI_vehicles.path_sections[section2].max_speed[1];
        node_no = (tS16)gProgram_state.AI_vehicles.path_sections[section2].node_indices[1];
        gProgram_state.AI_vehicles.path_sections[section1].node_indices[1] = node_no;
        DoNotDprintf("Section 1's new end node is #%d", node_no);
        for (section_no_index = 0; section_no_index < gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections; section_no_index++) {
            if ((tS16)gProgram_state.AI_vehicles.path_nodes[node_no].sections[section_no_index] == section2) {
                gProgram_state.AI_vehicles.path_nodes[node_no].sections[section_no_index] = section1;
            }
        }
        gProgram_state.AI_vehicles.path_nodes[pNode_to_delete].number_of_sections = 0;
        gProgram_state.AI_vehicles.path_sections[section2].node_indices[0] = -1;
        gProgram_state.AI_vehicles.path_sections[section2].node_indices[1] = -1;
        DeleteSection(section2);
    }
    for (node_no = pNode_to_delete; node_no < gProgram_state.AI_vehicles.number_of_path_nodes - 1; node_no++) {
        gProgram_state.AI_vehicles.path_nodes[node_no] = gProgram_state.AI_vehicles.path_nodes[node_no + 1];
    }
    for (section_no = 0; section_no < gProgram_state.AI_vehicles.number_of_path_sections; section_no++) {
        if (pNode_to_delete < (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]) {
            gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]--;
        }
        if (pNode_to_delete < (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]) {
            gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]--;
        }
    }
    gProgram_state.AI_vehicles.number_of_path_nodes--;
}

inline void C2_HOOK_FASTCALL MakeSection(br_uint_16 pFirst_vertex, br_uint_16 pFirst_face, const br_vector3* pStart, const br_vector3* pFinish, br_scalar pWidth, br_material* pMaterial_centre_lt, br_material* pMaterial_centre_dk, br_material* pMaterial_edges_start_lt, br_material* pMaterial_edges_start_dk, br_material* pMaterial_edges_finish_lt, br_material* pMaterial_edges_finish_dk) {
    int i;
    br_vector3 offset_v;
    br_vector3 centre_length_v;
    br_material* the_material_start_lt;
    br_material* the_material_start_dk;
    br_material* the_material_finish_lt;
    br_material* the_material_finish_dk;
    br_scalar height;

    CalcNegativeXVector(&offset_v, pStart, pFinish, pWidth);
    for (i = 0; i < 3; i++) {
        the_material_start_lt = pMaterial_edges_start_lt;
        the_material_start_dk = pMaterial_edges_start_dk;
        the_material_finish_lt = pMaterial_edges_finish_lt;
        the_material_finish_dk = pMaterial_edges_finish_dk;
        height = 0.15f;
        if (i == 1) {
            BrVector3Negate(&offset_v, &offset_v);
        } else if (i == 2) {
            height = 0.3f;
            BrVector3Set(&offset_v, 0.0f, 0.0f, 0.0f);
            the_material_finish_lt = pMaterial_centre_lt;
            the_material_start_lt = the_material_finish_lt;
            the_material_finish_dk = pMaterial_centre_dk;
            the_material_start_dk = the_material_finish_dk;
        }
        BrVector3Sub(&centre_length_v, pFinish, pStart);
        BrVector3InvScale(&centre_length_v, &centre_length_v, 2.0f);
        BrVector3Accumulate(&centre_length_v, pStart);

        MakeVertexAndOffsetIt__opponent(pStart->v[0], pStart->v[1], pStart->v[2], gOppo_path_model, pFirst_vertex + 6 * i + 0, &offset_v);
        MakeVertexAndOffsetIt__opponent(pStart->v[0], pStart->v[1] + height, pStart->v[2], gOppo_path_model, pFirst_vertex + 6 * i + 1, &offset_v);
        MakeVertexAndOffsetIt__opponent(centre_length_v.v[0], centre_length_v.v[1] + height, centre_length_v.v[2], gOppo_path_model, pFirst_vertex + 6 * i + 2, &offset_v);
        MakeVertexAndOffsetIt__opponent(centre_length_v.v[0], centre_length_v.v[1], centre_length_v.v[2], gOppo_path_model, pFirst_vertex + 6 * i + 3, &offset_v);
        MakeVertexAndOffsetIt__opponent(pFinish->v[0], pFinish->v[1] + height, pFinish->v[2], gOppo_path_model, pFirst_vertex + 6 * i + 4, &offset_v);
        MakeVertexAndOffsetIt__opponent(pFinish->v[0], pFinish->v[1], pFinish->v[2], gOppo_path_model, pFirst_vertex + 6 * i + 5, &offset_v);

        MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 4 * i + 0, pFirst_vertex + 6 * i + 0, pFirst_vertex + 6 * i + 1, pFirst_vertex + 6 * i + 2, the_material_start_lt);
        MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 4 * i + 1, pFirst_vertex + 6 * i + 0, pFirst_vertex + 6 * i + 2, pFirst_vertex + 6 * i + 3, the_material_start_dk);
        MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 4 * i + 2, pFirst_vertex + 6 * i + 3, pFirst_vertex + 6 * i + 2, pFirst_vertex + 6 * i + 4, the_material_finish_lt);
        MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 4 * i + 3, pFirst_vertex + 6 * i + 3, pFirst_vertex + 6 * i + 4, pFirst_vertex + 6 * i + 5, the_material_finish_dk);
    }
}

inline void C2_HOOK_FASTCALL CalcNumberOfFacesAndVerticesForOppoPathModel(br_uint_16* pFace_index_ptr, br_uint_16* pVertex_index_ptr) {

    *pFace_index_ptr = gProgram_state.AI_vehicles.number_of_cops * 12 + gProgram_state.AI_vehicles.number_of_path_sections * 12;
    *pVertex_index_ptr = gProgram_state.AI_vehicles.number_of_path_sections * 18 + gProgram_state.AI_vehicles.number_of_cops * 8;
}

inline void C2_HOOK_FASTCALL CopyVertex__opponent(br_vertex* pDest_vertex, const br_vertex* pSrc_vertex) {

    BrVector3Copy(&pDest_vertex->p, &pSrc_vertex->p);
    pDest_vertex->map.v[0] = pSrc_vertex->map.v[0];
    pDest_vertex->map.v[1] = pSrc_vertex->map.v[1];
    pDest_vertex->index = pSrc_vertex->index;
    pDest_vertex->red = pSrc_vertex->red;
    pDest_vertex->grn = pSrc_vertex->grn;
    pDest_vertex->blu = pSrc_vertex->blu;
}

inline void C2_HOOK_FASTCALL CopyFace__opponent(br_face* pDest_face, const br_face* pSrc_face) {

    pDest_face->vertices[0] = pSrc_face->vertices[0];
    pDest_face->vertices[1] = pSrc_face->vertices[1];
    pDest_face->vertices[2] = pSrc_face->vertices[2];
    pDest_face->material = pSrc_face->material;
    pDest_face->smoothing = pSrc_face->smoothing;
    pDest_face->flags = pSrc_face->flags;
}

inline void C2_HOOK_FASTCALL ReallocModelFacesAndVertices__opponent(br_model* pModel, int pNum_faces, int pNum_vertices) {
    br_vertex* new_vertices;
    br_face* new_faces;
    int i;

    new_vertices = BrResAllocate(pModel, pNum_vertices * sizeof(br_vertex), BR_MEMORY_VERTICES);
    BrBlockFill(new_vertices, 0, pNum_vertices * sizeof(br_vertex) / sizeof(br_uint_32));
    if (pModel->nvertices != 0) {
        for (i = 0; i < (pModel->nvertices < pNum_vertices ? pModel->nvertices : pNum_vertices); i++) {
            CopyVertex__opponent(&new_vertices[i], &pModel->vertices[i]);
        }
        BrResRemove(pModel->vertices);
        BrResFree(pModel->vertices);
    }
    pModel->vertices = new_vertices;
    pModel->nvertices = pNum_vertices;

    new_faces = BrResAllocate(pModel, pNum_faces * sizeof(br_face), BR_MEMORY_FACES);
    BrBlockFill(new_faces, 0, pNum_faces * sizeof(br_face) / sizeof(br_uint_32));
    if (pModel->nfaces != 0) {
        for (i = 0; i < (pModel->nfaces < pNum_faces ? pModel->nfaces : pNum_faces); i++) {
            CopyFace__opponent(&new_faces[i], &pModel->faces[i]);
        }
        BrResRemove(pModel->faces);
        BrResFree(pModel->faces);
    }
    pModel->faces = new_faces;
    pModel->nfaces = pNum_faces;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_CHEAT 0x004b10c0
void C2_HOOK_FASTCALL RebuildOppoPathModel(void) {
    // GLOBAL: CARMA2_CHEAT 0x00699168
    static int nvertices_last_time;
    // GLOBAL: CARMA2_CHEAT 0x0069916c
    static int nfaces_last_time;
    int i;
    br_uint_16 nfaces;
    br_uint_16 nvertices;
    br_uint_16 first_face;
    br_uint_16 first_vertex;
    br_material* centre_mat_lt;
    br_material* centre_mat_dk;
    br_material* edge_mat_start_lt;
    br_material* edge_mat_start_dk;
    br_material* edge_mat_finish_lt;
    br_material* edge_mat_finish_dk;

    if (gProgram_state.AI_vehicles.number_of_path_nodes < 2) {
        if (gOppo_path_model != NULL) {
            BrModelRemove(gOppo_path_model);
            BrModelFree(gOppo_path_model);
            gOppo_path_model = NULL;
        }
        if (gOppo_path_actor != NULL) {
            gOppo_path_actor->type = BR_ACTOR_NONE;
            gOppo_path_actor->render_style = BR_RSTYLE_NONE;
        }
    } else {
        if (gOppo_path_actor == NULL) {
            gOppo_path_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
            BrActorAdd(gNon_track_actor, gOppo_path_actor);
        }
        if (gOppo_path_model == NULL) {
            gOppo_path_actor->model = BrModelAllocate("OppoPathModel", 3, 1);
            gOppo_path_model = gOppo_path_actor->model;
            gOppo_path_model->flags |= BR_MODF_DONT_WELD | BR_MODF_KEEP_ORIGINAL | BR_MODF_GENERATE_TAGS;
            BrModelAdd(gOppo_path_model);
        }
        gOppo_path_actor->model = gOppo_path_model;
        gOppo_path_actor->type = BR_ACTOR_MODEL;
        gOppo_path_actor->render_style = BR_RSTYLE_FACES;
        CalcNumberOfFacesAndVerticesForOppoPathModel(&nfaces, &nvertices);
        if (nvertices_last_time < nvertices || nfaces_last_time < nfaces) {
            ReallocModelFacesAndVertices__opponent(gOppo_path_model, nfaces, nvertices);
            nvertices_last_time = nvertices;
            nfaces_last_time = nfaces;
        } else {
            gOppo_path_model->nvertices = nvertices;
            gOppo_path_model->nfaces = nfaces;
        }
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_path_sections; i++) {
            centre_mat_lt = gMat_lt_grn;
            centre_mat_dk = gMat_dk_grn;
            edge_mat_start_lt = gMat_lt_grn;
            edge_mat_start_dk = gMat_dk_grn;
            edge_mat_finish_lt = gMat_lt_grn;
            edge_mat_finish_dk = gMat_dk_grn;
            if (gProgram_state.AI_vehicles.path_sections[i].type == 1) {
                centre_mat_lt = gMat_lt_red;
                centre_mat_dk = gMat_dk_red;
            } else if (gProgram_state.AI_vehicles.path_sections[i].type == 2) {
                centre_mat_lt = gMat_lt_blu;
                centre_mat_dk = gMat_dk_blu;
            }
            if (gProgram_state.AI_vehicles.path_sections[i].one_way) {
                centre_mat_lt = gMat_lt_yel;
            }
            if (gProgram_state.AI_vehicles.path_sections[i].min_speed[0] != 0 || gProgram_state.AI_vehicles.path_sections[i].max_speed[0] != 255) {
                edge_mat_start_lt = gMat_lt_turq;
                edge_mat_start_dk = gMat_dk_turq;
            }
            if (gProgram_state.AI_vehicles.path_sections[i].min_speed[1] != 0 || gProgram_state.AI_vehicles.path_sections[i].max_speed[1] != 255) {
                edge_mat_finish_lt = gMat_lt_turq;
                edge_mat_finish_dk = gMat_dk_turq;
            }
            if (gAlready_elasticating && i == gMobile_section) {
                BrVector3Copy(&gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[i].node_indices[1]].pos, &gPlayer_car_master_actor->t.t.translate.t);
            }
            MakeSection(18 * i, 12 * i,
                &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[i].node_indices[0]].pos,
                &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[i].node_indices[1]].pos,
                gProgram_state.AI_vehicles.path_sections[i].width,
                centre_mat_lt, centre_mat_dk,
                edge_mat_start_lt, edge_mat_start_dk,
                edge_mat_finish_lt, edge_mat_finish_dk);
        }
        first_face = 12 * gProgram_state.AI_vehicles.number_of_path_sections;
        first_vertex = 18 * gProgram_state.AI_vehicles.number_of_path_sections;
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            MakeCube(first_vertex + 8 * i, first_face + 12 * i, &gProgram_state.AI_vehicles.cop_start_points[i], gMat_lt_turq, gMat_lt_turq, gMat_dk_turq);
        }
        BrModelUpdate(gOppo_path_model, BR_MODU_ALL);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_CHEAT 0x004b1830
void C2_HOOK_FASTCALL MakeVertexAndOffsetIt__opponent(br_scalar pX, br_scalar pY, br_scalar pZ, br_model* pModel, int pVertex_num, const br_vector3* pOffset) {

    BrVector3Set(&pModel->vertices[pVertex_num].p, pX, pY, pZ);
    BrVector3Accumulate(&pModel->vertices[pVertex_num].p, pOffset);
}

// FUNCTION: CARMA2_CHEAT 0x004b1890
void C2_HOOK_FASTCALL MakeFaceAndTextureIt__opponent(br_model* pModel, int pFace_num, br_uint_16 pV0, br_uint_16 pV1, br_uint_16 pV2, br_material* pMaterial) {

    pModel->faces[pFace_num].vertices[0] = pV0;
    pModel->faces[pFace_num].vertices[1] = pV1;
    pModel->faces[pFace_num].vertices[2] = pV2;
    pModel->faces[pFace_num].smoothing = 0xffff;
    pModel->faces[pFace_num].material = pMaterial;
}

// FUNCTION: CARMA2_CHEAT 0x004b18e0
void C2_HOOK_FASTCALL MakeCube(br_uint_16 pFirst_vertex, br_uint_16 pFirst_face, const br_vector3* pPoint, br_material* pMaterial_1, br_material* pMaterial_2, br_material* pMaterial_3) {
    br_vector3 offset_v;
    br_vector3 point;

    BrVector3Copy(&point, pPoint);
    point.v[1] += 0.15f;

    BrVector3Set(&offset_v, 0.1f, 0.1f, 0.1f);
    MakeVertexAndOffsetIt__opponent(point.v[0], point.v[1], point.v[2], gOppo_path_model, pFirst_vertex + 0, &offset_v);
    BrVector3Set(&offset_v, 0.1f, -0.1f, 0.1f);
    MakeVertexAndOffsetIt__opponent(point.v[0], point.v[1], point.v[2], gOppo_path_model, pFirst_vertex + 1, &offset_v);
    BrVector3Set(&offset_v, -0.1f, -0.1f, 0.1f);
    MakeVertexAndOffsetIt__opponent(point.v[0], point.v[1], point.v[2], gOppo_path_model, pFirst_vertex + 2, &offset_v);
    BrVector3Set(&offset_v, -0.1f, 0.1f, 0.1f);
    MakeVertexAndOffsetIt__opponent(point.v[0], point.v[1], point.v[2], gOppo_path_model, pFirst_vertex + 3, &offset_v);
    BrVector3Set(&offset_v, 0.1f, 0.1f, -0.1f);
    MakeVertexAndOffsetIt__opponent(point.v[0], point.v[1], point.v[2], gOppo_path_model, pFirst_vertex + 4, &offset_v);
    BrVector3Set(&offset_v, 0.1f, -0.1f, -0.1f);
    MakeVertexAndOffsetIt__opponent(point.v[0], point.v[1], point.v[2], gOppo_path_model, pFirst_vertex + 5, &offset_v);
    BrVector3Set(&offset_v, -0.1f, -0.1f, -0.1f);
    MakeVertexAndOffsetIt__opponent(point.v[0], point.v[1], point.v[2], gOppo_path_model, pFirst_vertex + 6, &offset_v);
    BrVector3Set(&offset_v, -0.1f, 0.1f, -0.1f);
    MakeVertexAndOffsetIt__opponent(point.v[0], point.v[1], point.v[2], gOppo_path_model, pFirst_vertex + 7, &offset_v);

    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 0, pFirst_vertex + 3, pFirst_vertex + 2, pFirst_vertex + 1, pMaterial_1);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 1, pFirst_vertex + 0, pFirst_vertex + 3, pFirst_vertex + 1, pMaterial_1);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 2, pFirst_vertex + 1, pFirst_vertex + 5, pFirst_vertex + 4, pMaterial_2);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 3, pFirst_vertex + 1, pFirst_vertex + 4, pFirst_vertex + 0, pMaterial_2);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 4, pFirst_vertex + 0, pFirst_vertex + 4, pFirst_vertex + 3, pMaterial_3);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 5, pFirst_vertex + 3, pFirst_vertex + 4, pFirst_vertex + 7, pMaterial_3);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 6, pFirst_vertex + 4, pFirst_vertex + 5, pFirst_vertex + 7, pMaterial_1);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 7, pFirst_vertex + 5, pFirst_vertex + 6, pFirst_vertex + 7, pMaterial_1);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 8, pFirst_vertex + 2, pFirst_vertex + 7, pFirst_vertex + 6, pMaterial_2);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 9, pFirst_vertex + 2, pFirst_vertex + 3, pFirst_vertex + 7, pMaterial_2);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 10, pFirst_vertex + 1, pFirst_vertex + 2, pFirst_vertex + 6, pMaterial_3);
    MakeFaceAndTextureIt__opponent(gOppo_path_model, pFirst_face + 11, pFirst_vertex + 1, pFirst_vertex + 6, pFirst_vertex + 5, pMaterial_3);
}

inline void C2_HOOK_FASTCALL DeleteOrphanNodes(void) {
    tS16 node_no;

    for (node_no = 0; node_no < gProgram_state.AI_vehicles.number_of_path_nodes; node_no++) {
        while (node_no < gProgram_state.AI_vehicles.number_of_path_nodes && gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections == 0) {
            DeleteNode(node_no, 1);
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b1ec0
int C2_HOOK_FASTCALL ConsistencyCheck(void) {
    tS16 node_no;
    tS16 section_no;
    tS16 start_node;
    tS16 finish_node;
    tS16 section_no_index;
    tS16 section_no_index1;
    int found_how_many;
    int failed;
    tU8* nodes_referenced_by_sections_array;
    tU8* sections_referenced_by_nodes_array;

    failed = 0;
#ifdef REC2_FIX_BUGS
    nodes_referenced_by_sections_array = NULL;
    sections_referenced_by_nodes_array = NULL;
#endif
    if (gProgram_state.AI_vehicles.number_of_path_nodes != 0) {
        nodes_referenced_by_sections_array = BrMemAllocate(gProgram_state.AI_vehicles.number_of_path_nodes, kMem_nodes_array);
        memset(nodes_referenced_by_sections_array, 0, gProgram_state.AI_vehicles.number_of_path_nodes);
    }
    if (gProgram_state.AI_vehicles.number_of_path_sections != 0) {
        sections_referenced_by_nodes_array = BrMemAllocate(gProgram_state.AI_vehicles.number_of_path_sections, kMem_sections_array);
        memset(sections_referenced_by_nodes_array, 0, gProgram_state.AI_vehicles.number_of_path_sections);
    }
    for (section_no = 0; section_no < gProgram_state.AI_vehicles.number_of_path_sections; section_no++) {
        start_node = (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0];
        finish_node = (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1];
        if (start_node == finish_node) {
            DoNotDprintf("CONSISTENCY FAILURE: Section #%d has both ends attached to same node!", section_no);
            failed = 1;
        }
        if (start_node < 0 || start_node > gProgram_state.AI_vehicles.number_of_path_nodes - 1) {
            DoNotDprintf("CONSISTENCY FAILURE: Section #%d references invalid node (#%d) - should be in range 0..%d",
                section_no, start_node, gProgram_state.AI_vehicles.number_of_path_nodes - 1);
            failed = 1;
        } else {
            nodes_referenced_by_sections_array[start_node] = 1;
            nodes_referenced_by_sections_array[finish_node] = 1;
            found_how_many = 0;
            for (section_no_index = 0; section_no_index < gProgram_state.AI_vehicles.path_nodes[start_node].number_of_sections; section_no_index++) {
                if ((tS16)gProgram_state.AI_vehicles.path_nodes[start_node].sections[section_no_index] == section_no) {
                    found_how_many++;
                }
            }
            if (found_how_many == 0) {
                DoNotDprintf("CONSISTENCY FAILURE: Section #%d references node #%d but not vice-versa",
                    section_no, start_node);
                failed = 1;
            }
        }
        if (finish_node < 0 || finish_node > gProgram_state.AI_vehicles.number_of_path_nodes - 1) {
            DoNotDprintf("CONSISTENCY FAILURE: Section #%d references invalid node (#%d) - should be in range 0..%d",
                section_no, finish_node, gProgram_state.AI_vehicles.number_of_path_nodes - 1);
            failed = 1;
        } else {
            found_how_many = 0;
            for (section_no_index = 0; section_no_index < gProgram_state.AI_vehicles.path_nodes[finish_node].number_of_sections; section_no_index++) {
                if ((tS16)gProgram_state.AI_vehicles.path_nodes[finish_node].sections[section_no_index] == section_no) {
                    found_how_many++;
                }
            }
            if (found_how_many == 0) {
                DoNotDprintf("CONSISTENCY FAILURE: Section #%d references node #%d but not vice-versa",
                    section_no, finish_node);
                failed = 1;
            }
        }
    }
    for (node_no = 0; node_no < gProgram_state.AI_vehicles.number_of_path_nodes; node_no++) {
        for (section_no_index = 0; section_no_index < gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections; section_no_index++) {
            section_no = (tS16)gProgram_state.AI_vehicles.path_nodes[node_no].sections[section_no_index];
            if (section_no < 0 || section_no > gProgram_state.AI_vehicles.number_of_path_sections - 1) {
                DoNotDprintf("CONSISTENCY FAILURE: Node #%d references invalid section (#%d) - should be in range 0..%d",
                    node_no, section_no, gProgram_state.AI_vehicles.number_of_path_sections - 1);
                failed = 1;
            } else {
                sections_referenced_by_nodes_array[section_no] = 1;
                if ((tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0] != node_no
                    && (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1] != node_no) {
                    DoNotDprintf("CONSISTENCY FAILURE: Node #%d references section #%d but not vice-versa",
                        node_no, section_no);
                    failed = 1;
                }
            }
            found_how_many = 0;
            for (section_no_index1 = section_no_index; section_no_index1 < gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections; section_no_index1++) {
                found_how_many += ((tS16)gProgram_state.AI_vehicles.path_nodes[node_no].sections[section_no_index1] == section_no);
            }
            if (found_how_many > 1) {
                DoNotDprintf("CONSISTENCY FAILURE: Node #%d references section #%d multiple times",
                    node_no, section_no);
                failed = 1;
            }
        }
    }
    for (section_no = 0; section_no < gProgram_state.AI_vehicles.number_of_path_sections; section_no++) {
        if (!sections_referenced_by_nodes_array[section_no]) {
            DoNotDprintf("CONSISTENCY FAILURE: Section #%d not referenced by any nodes", section_no);
            failed = 1;
        }
    }
    for (node_no = 0; node_no < gProgram_state.AI_vehicles.number_of_path_nodes; node_no++) {
        if (!nodes_referenced_by_sections_array[node_no]) {
            DoNotDprintf("CONSISTENCY FAILURE: Node #%d not referenced by any sections", node_no);
            failed = 1;
        }
    }
    if (gProgram_state.AI_vehicles.number_of_path_nodes != 0) {
        BrMemFree(nodes_referenced_by_sections_array);
    }
    if (gProgram_state.AI_vehicles.number_of_path_sections != 0) {
        BrMemFree(sections_referenced_by_nodes_array);
    }
    if (failed) {
        DoNotDprintf("CONSISTENCY FAILURE INFORMATION: Allegedly %d sections and %d nodes",
            gProgram_state.AI_vehicles.number_of_path_sections,
            gProgram_state.AI_vehicles.number_of_path_nodes);
        DoNotDprintf("^^^ CONSISTENCY FAILURE ^^^");
        PDEnterDebugger("OPPONENT PATH CONSISTENCY FAILURE - refer to DIAGNOST.TXT");
        return 0;
    }
    return 1;
}

// FUNCTION: CARMA2_CHEAT 0x004b2310
void C2_HOOK_FASTCALL WriteOutOppoPaths(void) {
    char the_path[256];
    char str[13];
    FILE* f;
    int i;

    if (!gMade_path_filename) {
        i = 0;
#ifdef REC2_MATCHING
        sprintf(str, "OPATH%0.3d.TXT", i);
#else
        sprintf(str, "OPATH%03d.TXT", i);
#endif
        PathCat(the_path, gApplication_path, str);
        f = DRfopen(the_path, "r+");
        while (f != NULL) {
            PFfclose(f);
            i++;
#ifdef REC2_MATCHING
            sprintf(str, "OPATH%0.3d.TXT", i);
#else
            sprintf(str, "OPATH%03d.TXT", i);
#endif
            PathCat(the_path, gApplication_path, str);
            f = DRfopen(the_path, "r+");
        }
        strcpy(gOppo_path_filename, the_path);
        gMade_path_filename = 1;
    }
    f = DRfopen(gOppo_path_filename, "wt");
    fprintf(f, "%s\n", "START OF OPPONENT PATHS");
    fprintf(f, "\n%-3d                             // Number of path nodes\n",
        gProgram_state.AI_vehicles.number_of_path_nodes);
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_path_nodes; i++) {
        fprintf(f, "%9.3f,%9.3f,%9.3f   // Node #%d\n",
            gProgram_state.AI_vehicles.path_nodes[i].pos.v[0],
            gProgram_state.AI_vehicles.path_nodes[i].pos.v[1],
            gProgram_state.AI_vehicles.path_nodes[i].pos.v[2],
            i);
    }
    fprintf(f, "\n%-3d                                           // Number of path sections\n",
        gProgram_state.AI_vehicles.number_of_path_sections);
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_path_sections; i++) {
        fprintf(f, "%4d,%4d,%4d,%4d,%4d,%4d,%7.1f,%5d   // Section #%d\n",
            (tS16)gProgram_state.AI_vehicles.path_sections[i].node_indices[0],
            (tS16)gProgram_state.AI_vehicles.path_sections[i].node_indices[1],
            gProgram_state.AI_vehicles.path_sections[i].min_speed[0],
            gProgram_state.AI_vehicles.path_sections[i].max_speed[0],
            gProgram_state.AI_vehicles.path_sections[i].min_speed[1],
            gProgram_state.AI_vehicles.path_sections[i].max_speed[1],
            gProgram_state.AI_vehicles.path_sections[i].width,
            gProgram_state.AI_vehicles.path_sections[i].one_way ? (gProgram_state.AI_vehicles.path_sections[i].type + 1000) : gProgram_state.AI_vehicles.path_sections[i].type,
            i);
    }
    fprintf(f, "\n%-2d                                                            // Number of cop start points\n",
        gProgram_state.AI_vehicles.number_of_cops);
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
        fprintf(f, "%9.3f,%9.3f,%9.3f,%9.3f,%9.3f,%9.3f   // Cop start point #%d\n",
            gProgram_state.AI_vehicles.cop_start_points[i].v[0],
            gProgram_state.AI_vehicles.cop_start_points[i].v[1],
            gProgram_state.AI_vehicles.cop_start_points[i].v[2],
            0.f, 0.f, 0.f, i);
    }
    fprintf(f, "\n%s\n", "END OF OPPONENT PATHS");
    PFfclose(f);
}

inline void C2_HOOK_FASTCALL TrackElasticateyPath(void) {

    if (gAlready_elasticating && gNext_elastication < gTime_stamp_for_this_munging) {
        gNext_elastication = gTime_stamp_for_this_munging + 2000;
        BrVector3Copy(&gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1]].pos, &gPlayer_car_master_actor->t.t.translate.t);
        RebuildOppoPathModel();
        if (gNext_write_during_elastication < gTime_stamp_for_this_munging) {
            gNext_write_during_elastication = gTime_stamp_for_this_munging + 10000;
            WriteOutOppoPaths();
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b0a40
void C2_HOOK_FASTCALL ToggleOpponentProcessing(void) {
    int i;

    gProcessing_opponents = !gProcessing_opponents;
    if (gProcessing_opponents) {
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
            ObjectiveComplete(&gProgram_state.AI_vehicles.opponents[i]);
        }
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            ObjectiveComplete(&gProgram_state.AI_vehicles.cops[i]);
        }
        NewTextHeadupSlot(4, 0, 2000, -1, "OPPONENTS SWITCHED ON");
    } else {
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
            gProgram_state.AI_vehicles.opponents[i].physics_me = 0;
        }
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            gProgram_state.AI_vehicles.cops[i].physics_me = 0;
        }
        gActive_car_list_rebuild_required = 1;
        RebuildActiveCarList();
        NewTextHeadupSlot(4, 0, 2000, -1, "OPPONENTS SWITCHED OFF");
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b0bd0
void C2_HOOK_FASTCALL ToggleMellowOpponents(void) {
    int i;

    gMellow_opponents = !gMellow_opponents;
    if (gMellow_opponents) {
        NewTextHeadupSlot(4, 0, 3000, -1, "Opponents all nice and fluffy");
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
            ObjectiveComplete(&gProgram_state.AI_vehicles.opponents[i]);
        }
    } else {
        NewTextHeadupSlot(4, 0, 3000, -1, "Opponents hostile again");
    }
}

static void C2_HOOK_FASTCALL ShowOppoPaths(void) {
    char str[256];

    if (gOppo_paths_shown) {
        RebuildOppoPathModel();
        sprintf(str, "Total %d nodes, %d sections",
            gProgram_state.AI_vehicles.number_of_path_nodes,
            gProgram_state.AI_vehicles.number_of_path_sections);
        NewTextHeadupSlot(4, 0, 3000, -1, str);
    } else {
        if (gOppo_path_actor != NULL) {
            gOppo_path_actor->render_style = BR_RSTYLE_NONE;
        }
    }
    if (ConsistencyCheck()) {
        WriteOutOppoPaths();
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b2570
void C2_HOOK_FASTCALL HideOppoPaths(void) {

    if (!gAlready_elasticating) {
        gOppo_paths_shown = 0;
        ShowOppoPaths();
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b25a0
void C2_HOOK_FASTCALL ShowOppoPathsMode(void) {

    if (!gAlready_elasticating) {
        gOppo_paths_shown = 1;
        ShowOppoPaths();
        NewTextHeadupSlot(4, 0, 3000, -1, "Showing Opponent Paths");
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_CHEAT 0x004b2be0
tS16 C2_HOOK_FASTCALL FindNearestPathNode(const br_vector3* pActor_coords, br_scalar* pDistance) {
    int i;
    tS16 nearest_node;
    br_scalar distance;
    br_vector3 actor_to_node;

    nearest_node = -1;
    *pDistance = FLT_MAX;
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_path_nodes; i++) {
        BrVector3Sub(&actor_to_node, &gProgram_state.AI_vehicles.path_nodes[i].pos, pActor_coords);
        distance = BrVector3Length(&actor_to_node);
        if (distance < *pDistance) {
            if (!gAlready_elasticating || (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1] != i) {
                *pDistance = distance;
                nearest_node = (tS16)i;
            }
        }
    }
    return nearest_node;
}

// FUNCTION: CARMA2_CHEAT 0x004b2cb0
int C2_HOOK_FASTCALL NewNodeOKHere(void) {
    br_vector3 last_node_to_this;

    if (gAlready_elasticating) {
        BrVector3Sub(&last_node_to_this,
            &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1]].pos,
            &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[0]].pos);
        if (BrVector3Length(&last_node_to_this) == 0.0f) {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: CARMA2_CHEAT 0x004b32b0
void C2_HOOK_FASTCALL InsertThisNodeInThisSectionHere(tS16 pInserted_node, tS16 pSection_no, const br_vector3* pWhere) {
    tS16 new_section;
    tS16 section_no_index;
    tS16 node1;
    tS16 node2;
    tS16 node3;

    node1 = (tS16)gProgram_state.AI_vehicles.path_sections[pSection_no].node_indices[0];
    (void)node1;
    node2 = pInserted_node;
    node3 = (tS16)gProgram_state.AI_vehicles.path_sections[pSection_no].node_indices[1];
    new_section = ReallocExtraPathSections(1);
    gProgram_state.AI_vehicles.path_sections[new_section].node_indices[0] = (tU16)node2;
    gProgram_state.AI_vehicles.path_sections[new_section].node_indices[1] = (tU16)node3;
    gProgram_state.AI_vehicles.path_sections[new_section].min_speed[0] = 0;
    gProgram_state.AI_vehicles.path_sections[new_section].max_speed[0] = 255;
    gProgram_state.AI_vehicles.path_sections[new_section].min_speed[1] = gProgram_state.AI_vehicles.path_sections[pSection_no].min_speed[1];
    gProgram_state.AI_vehicles.path_sections[new_section].max_speed[1] = gProgram_state.AI_vehicles.path_sections[pSection_no].max_speed[1];
    gProgram_state.AI_vehicles.path_sections[new_section].width = gProgram_state.AI_vehicles.path_sections[pSection_no].width;
    gProgram_state.AI_vehicles.path_sections[new_section].type = gProgram_state.AI_vehicles.path_sections[pSection_no].type;
    gProgram_state.AI_vehicles.path_sections[new_section].one_way = gProgram_state.AI_vehicles.path_sections[pSection_no].one_way;
    gProgram_state.AI_vehicles.path_sections[pSection_no].node_indices[1] = (tU16)node2;
    gProgram_state.AI_vehicles.path_sections[pSection_no].min_speed[1] = 0;
    gProgram_state.AI_vehicles.path_sections[pSection_no].max_speed[1] = 255;
    BrVector3Copy(&gProgram_state.AI_vehicles.path_nodes[node2].pos, pWhere);
    gProgram_state.AI_vehicles.path_nodes[node2].sections[gProgram_state.AI_vehicles.path_nodes[node2].number_of_sections] = (tU16)pSection_no;
    gProgram_state.AI_vehicles.path_nodes[node2].number_of_sections++;
    gProgram_state.AI_vehicles.path_nodes[node2].sections[gProgram_state.AI_vehicles.path_nodes[node2].number_of_sections] = (tU16)new_section;
    gProgram_state.AI_vehicles.path_nodes[node2].number_of_sections++;
    for (section_no_index = 0; section_no_index < gProgram_state.AI_vehicles.path_nodes[node3].number_of_sections; section_no_index++) {
        if ((tS16)gProgram_state.AI_vehicles.path_nodes[node3].sections[section_no_index] == pSection_no) {
            gProgram_state.AI_vehicles.path_nodes[node3].sections[section_no_index] = (tU16)new_section;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_CHEAT 0x004b2630
void C2_HOOK_FASTCALL DropElasticateyNode(void) {
    char str[256];
    tS16 old_node;
    tS16 new_node;
    tS16 section_no_index;
    br_scalar distance;
    int all_the_same_type;
    int one_wayness;
    tPath_section_type_enum section_type;
    tPath_section_type_enum original_type;

    all_the_same_type = 1;
    section_type = ePST_normal;

    if (!NewNodeOKHere()) {
        return;
    }
    if (gAlready_elasticating) {
        old_node = (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1];
        BrVector3Copy(&gProgram_state.AI_vehicles.path_nodes[old_node].pos,
            &gProgram_state.current_car.car_master_actor->t.t.translate.t);
        section_type = gProgram_state.AI_vehicles.path_sections[gMobile_section].type;
        one_wayness = gProgram_state.AI_vehicles.path_sections[gMobile_section].one_way;
        new_node = ReallocExtraPathNodes(1);
        gMobile_section = ReallocExtraPathSections(1);
    } else {
        if (!gOppo_paths_shown) {
            NewTextHeadupSlot(4, 0, 2000, -1, "You must show paths before adding to them (F5)");
            return;
        }
        if (gProgram_state.AI_vehicles.number_of_path_nodes == 0) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Not implemented yet. Go away.");
            return;
        } else {
            old_node = FindNearestPathNode(&gPlayer_car_master_actor->t.t.translate.t, &distance);
            if (distance > 10.0f) {
                NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any nodes close enough");
                return;
            }
            if (gProgram_state.AI_vehicles.path_nodes[old_node].number_of_sections >= 1) {
                original_type = gProgram_state.AI_vehicles.path_sections[(tS16)gProgram_state.AI_vehicles.path_nodes[old_node].sections[0]].type;
                for (section_no_index = 1; section_no_index < gProgram_state.AI_vehicles.path_nodes[old_node].number_of_sections; section_no_index++) {
                    if (gProgram_state.AI_vehicles.path_sections[(tS16)gProgram_state.AI_vehicles.path_nodes[old_node].sections[section_no_index]].type != original_type) {
                        all_the_same_type = 0;
                    }
                }
                if (all_the_same_type) {
                    section_type = original_type;
                }
            }
            gAlready_elasticating = 1;
            new_node = ReallocExtraPathNodes(1);
            gMobile_section = ReallocExtraPathSections(1);
            one_wayness = 0;
        }
    }
    gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[0] = (tU16)old_node;
    gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1] = (tU16)new_node;
    gProgram_state.AI_vehicles.path_sections[gMobile_section].min_speed[0] = 0;
    gProgram_state.AI_vehicles.path_sections[gMobile_section].min_speed[1] = 0;
    gProgram_state.AI_vehicles.path_sections[gMobile_section].max_speed[0] = 255;
    gProgram_state.AI_vehicles.path_sections[gMobile_section].max_speed[1] = 255;
    gProgram_state.AI_vehicles.path_sections[gMobile_section].type = (tU8)section_type;
    gProgram_state.AI_vehicles.path_sections[gMobile_section].one_way = (tU8)one_wayness;
    if (gProgram_state.AI_vehicles.path_nodes[old_node].number_of_sections != 0) {
        gProgram_state.AI_vehicles.path_sections[gMobile_section].width = gProgram_state.AI_vehicles.path_sections[(tS16)gProgram_state.AI_vehicles.path_nodes[old_node].sections[0]].width;
    } else {
        gProgram_state.AI_vehicles.path_sections[gMobile_section].width = 1.0f;
    }
    gProgram_state.AI_vehicles.path_nodes[new_node].number_of_sections = 0;
    gProgram_state.AI_vehicles.path_nodes[new_node].sections[gProgram_state.AI_vehicles.path_nodes[new_node].number_of_sections] = (tU16)gMobile_section;
    gProgram_state.AI_vehicles.path_nodes[new_node].number_of_sections++;
    gProgram_state.AI_vehicles.path_nodes[old_node].sections[gProgram_state.AI_vehicles.path_nodes[old_node].number_of_sections] = (tU16)gMobile_section;
    gProgram_state.AI_vehicles.path_nodes[old_node].number_of_sections++;
    ShowOppoPaths();
    sprintf(str, "New section #%d, new node #%d", gMobile_section, new_node);
    NewTextHeadupSlot(4, 0, 2000, -1, str);
}

// FUNCTION: CARMA2_CHEAT 0x004b2d50
void C2_HOOK_FASTCALL InsertAndElasticate(void) {
    tS16 inserted_node;
    tS16 elasticatey_node;
    tS16 section_no;
    tS16 new_section;
    br_vector3 direction_v;
    br_vector3 intersect;
    br_vector3 wank;
    br_scalar distance;
    int not_perp;
    int one_wayness;
    char str[256];
    tPath_section_type_enum section_type;

    not_perp = 0;
    section_type = ePST_normal;

    if (!NewNodeOKHere()) {
        return;
    }
    section_no = FindNearestPathSection(&gPlayer_car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
    BrVector3Sub(&wank,
        &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]].pos,
        &intersect);
    if (BrVector3Length(&wank) == 0.0f) {
        not_perp = 1;
    }
    BrVector3Sub(&wank,
        &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]].pos,
        &intersect);
    if (BrVector3Length(&wank) == 0.0f) {
        not_perp = 1;
    }
    if (not_perp || distance > 10.0f) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Get nearer to the section");
    } else {
        new_section = ReallocExtraPathSections(1);
        if (gAlready_elasticating) {
            inserted_node = (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1];
            section_type = gProgram_state.AI_vehicles.path_sections[gMobile_section].type;
            one_wayness = gProgram_state.AI_vehicles.path_sections[gMobile_section].one_way;
            elasticatey_node = ReallocExtraPathNodes(1);
            gProgram_state.AI_vehicles.path_nodes[elasticatey_node].number_of_sections = 0;
            gProgram_state.AI_vehicles.path_sections[new_section].width = gProgram_state.AI_vehicles.path_sections[gMobile_section].width;
        } else {
            inserted_node = ReallocExtraPathNodes(2);
            gProgram_state.AI_vehicles.path_nodes[inserted_node].number_of_sections = 0;
            elasticatey_node = inserted_node + 1;
            gProgram_state.AI_vehicles.path_nodes[elasticatey_node].number_of_sections = 0;
            gProgram_state.AI_vehicles.path_sections[new_section].width = gProgram_state.AI_vehicles.path_sections[section_no].width;
            section_type = gProgram_state.AI_vehicles.path_sections[section_no].type;
            one_wayness = gProgram_state.AI_vehicles.path_sections[section_no].one_way;
        }
        InsertThisNodeInThisSectionHere(inserted_node, section_no, &gPlayer_car_master_actor->t.t.translate.t);
        gMobile_section = new_section;
        gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[0] = (tU16)inserted_node;
        gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1] = (tU16)elasticatey_node;
        gProgram_state.AI_vehicles.path_sections[gMobile_section].min_speed[0] = 0;
        gProgram_state.AI_vehicles.path_sections[gMobile_section].min_speed[1] = 0;
        gProgram_state.AI_vehicles.path_sections[gMobile_section].max_speed[0] = 255;
        gProgram_state.AI_vehicles.path_sections[gMobile_section].max_speed[1] = 255;
        gProgram_state.AI_vehicles.path_sections[gMobile_section].type = (tU8)section_type;
        gProgram_state.AI_vehicles.path_sections[gMobile_section].one_way = (tU8)one_wayness;
        gProgram_state.AI_vehicles.path_nodes[inserted_node].sections[gProgram_state.AI_vehicles.path_nodes[inserted_node].number_of_sections] = (tU16)gMobile_section;
        gProgram_state.AI_vehicles.path_nodes[inserted_node].number_of_sections++;
        gProgram_state.AI_vehicles.path_nodes[elasticatey_node].sections[gProgram_state.AI_vehicles.path_nodes[elasticatey_node].number_of_sections] = (tU16)gMobile_section;
        gProgram_state.AI_vehicles.path_nodes[elasticatey_node].number_of_sections++;
        gAlready_elasticating = 1;
        ShowOppoPaths();
        sprintf(str, "New section %d, new node #%d inserted into section #%d",
            gMobile_section, inserted_node, section_no);
        NewTextHeadupSlot(4, 0, 2000, -1, str);
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b34d0
void C2_HOOK_FASTCALL InsertAndDontElasticate(void) {
    tS16 inserted_node;
    tS16 section_no;
    br_vector3 direction_v;
    br_vector3 intersect;
    br_vector3 wank;
    br_scalar distance;
    int not_perp;
    char str[256];

    not_perp = 0;
    if (!NewNodeOKHere()) {
        return;
    }
    section_no = FindNearestPathSection(&gPlayer_car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
    BrVector3Sub(&wank, &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]].pos, &intersect);
    if (BrVector3Length(&wank) == 0.0f) {
        not_perp = 1;
    }
    BrVector3Sub(&wank, &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]].pos, &intersect);
    if (BrVector3Length(&wank) == 0.0f) {
        not_perp = 1;
    }
    if (not_perp || distance > 10.0f) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Get nearer to the section");
    } else {
        if (gAlready_elasticating) {
            gAlready_elasticating = 0;
            inserted_node = (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1];
        } else {
            inserted_node = ReallocExtraPathNodes(1);
            gProgram_state.AI_vehicles.path_nodes[inserted_node].number_of_sections = 0;
        }
        InsertThisNodeInThisSectionHere(inserted_node, section_no, &gPlayer_car_master_actor->t.t.translate.t);
        ShowOppoPaths();
        sprintf(str, "New node #%d inserted into section #%d", inserted_node, section_no);
        NewTextHeadupSlot(4, 0, 2000, -1, str);
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b3760
void C2_HOOK_FASTCALL DropDeadEndNode(void) {
    char str[256];

    if (!NewNodeOKHere()) {
        return;
    }
    if (!gAlready_elasticating) {
        return;
    }
    gAlready_elasticating = 0;
    BrVector3Copy(
        &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1]].pos,
        &gPlayer_car_master_actor->t.t.translate.t);
    ShowOppoPaths();
    sprintf(str, "New section #%d, finish node #%d",
        gMobile_section,
        (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1]);
    NewTextHeadupSlot(4, 0, 4000, -1, str);
}

// FUNCTION: CARMA2_CHEAT 0x004b38c0
void C2_HOOK_FASTCALL DropNodeOnNodeAndStopElasticating(void) {
    int node_no;
    char str[256];
    br_scalar distance;

    if (!gAlready_elasticating) {
        return;
    }
    node_no = FindNearestPathNode(&gPlayer_car_master_actor->t.t.translate.t, &distance);
    if ((tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[0] == node_no || distance > 10.0f) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any nodes close enough");
    } else if (gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections >= (int)REC2_ASIZE(gProgram_state.AI_vehicles.path_nodes[node_no].sections)) {
        sprintf(str, "Sorry, node #%d already has %d sections attached", node_no, (int)REC2_ASIZE(gProgram_state.AI_vehicles.path_nodes[node_no].sections));
        NewTextHeadupSlot(4, 0, 2000, -1, str);
    } else {
        gAlready_elasticating = 0;
        gProgram_state.AI_vehicles.number_of_path_nodes--;
        gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1] = (tU16)node_no;
        gProgram_state.AI_vehicles.path_nodes[node_no].sections[gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections] = (tU16)gMobile_section;
        gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections++;
        ShowOppoPaths();
        sprintf(str, "New section #%d, attached to existing node #%d",
            gMobile_section,
            (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1]);
        NewTextHeadupSlot(4, 0, 4000, -1, str);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_CHEAT 0x004b3a80
void C2_HOOK_FASTCALL RecalcNearestPathSectionWidth(br_scalar pAdjustment) {
    tS16 section_no;
    br_vector3 direction_v;
    br_vector3 intersect;
    br_scalar distance;
    char str[128];

    if (!gOppo_paths_shown) {
        return;
    }
    if (gAlready_elasticating) {
        section_no = gMobile_section;
    } else {
        section_no = FindNearestPathSection(&gPlayer_car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any paths close enough");
            return;
        }
    }
    pAdjustment = (int)pAdjustment * pAdjustment + pAdjustment;
    gProgram_state.AI_vehicles.path_sections[section_no].width += pAdjustment;
    if (gProgram_state.AI_vehicles.path_sections[section_no].width < 0.05f) {
        gProgram_state.AI_vehicles.path_sections[section_no].width = 0.05f;
    }
    ShowOppoPaths();
    sprintf(str, "Width %2.1f BRU", 2.0 * gProgram_state.AI_vehicles.path_sections[section_no].width);
    NewTextHeadupSlot(4, 0, 2000, -1, str);
}

// FUNCTION: CARMA2_CHEAT 0x004b3c30
void C2_HOOK_FASTCALL RecalcNearestPathSectionSpeed(int pMax_not_min, int pAdjustment) {
    tS16 section_no;
    br_vector3 direction_v;
    br_vector3 intersect;
    br_vector3 wank;
    br_scalar distance;
    br_scalar dist_to_start;
    br_scalar dist_to_finish;
    char str[128];
    int new_speed;
    int nearest_end;

    if (!gOppo_paths_shown) {
        return;
    }
    if (gAlready_elasticating) {
        section_no = gMobile_section;
    } else {
        section_no = FindNearestPathSection(&gPlayer_car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any paths close enough");
            return;
        }
    }
    BrVector3Sub(&wank, &gPlayer_car_master_actor->t.t.translate.t, &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]].pos);
    dist_to_start = BrVector3Length(&wank);
    BrVector3Sub(&wank, &gPlayer_car_master_actor->t.t.translate.t, &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]].pos);
    dist_to_finish = BrVector3Length(&wank);
    if (dist_to_finish < dist_to_start) {
        nearest_end = 1;
    } else {
        nearest_end = 0;
    }
    pAdjustment *= 5;
    if (pMax_not_min) {
        new_speed = gProgram_state.AI_vehicles.path_sections[section_no].max_speed[nearest_end] + pAdjustment;
    } else {
        new_speed = gProgram_state.AI_vehicles.path_sections[section_no].min_speed[nearest_end] + pAdjustment;
    }
    if (pAdjustment < 0 && new_speed > 100) {
        new_speed = 100;
    } else if (pAdjustment > 0 && new_speed > 100) {
        new_speed = 255;
    }
    if (new_speed < 0) {
        new_speed = 0;
    } else if (new_speed > 255) {
        new_speed = 255;
    }
    if (pMax_not_min) {
        gProgram_state.AI_vehicles.path_sections[section_no].max_speed[nearest_end] = (tU8)new_speed;
    } else {
        gProgram_state.AI_vehicles.path_sections[section_no].min_speed[nearest_end] = (tU8)new_speed;
    }
    if (nearest_end != 0) {
        sprintf(str, "Towards section finish - Min Speed %d mph - Max speed %d mph",
            (int)(2.2 * gProgram_state.AI_vehicles.path_sections[section_no].min_speed[nearest_end]),
            (int)(2.2 * gProgram_state.AI_vehicles.path_sections[section_no].max_speed[nearest_end]));
    } else {
        sprintf(str, "Towards section start - Min Speed %d mph - Max speed %d mph",
            (int)(2.2 * gProgram_state.AI_vehicles.path_sections[section_no].min_speed[nearest_end]),
            (int)(2.2 * gProgram_state.AI_vehicles.path_sections[section_no].max_speed[nearest_end]));
    }
    ShowOppoPaths();
    NewTextHeadupSlot(4, 0, 2000, -1, str);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_CHEAT 0x004b3a60
void C2_HOOK_FASTCALL WidenOppoPathSection(void) {

    if (!gOppo_paths_shown) {
        return;
    }
    RecalcNearestPathSectionWidth(0.05f);
}

// FUNCTION: CARMA2_CHEAT 0x004b3bf0
void C2_HOOK_FASTCALL NarrowOppoPathSection(void) {

    if (!gOppo_paths_shown) {
        return;
    }
    RecalcNearestPathSectionWidth(-0.05f);
}

// FUNCTION: CARMA2_CHEAT 0x004b3c10
void C2_HOOK_FASTCALL IncreaseSectionMinSpeed(void) {

    if (!gOppo_paths_shown) {
        return;
    }
    RecalcNearestPathSectionSpeed(0, 1);
}

// FUNCTION: CARMA2_CHEAT 0x004b3ef0
void C2_HOOK_FASTCALL DecreaseSectionMinSpeed(void) {

    if (!gOppo_paths_shown) {
        return;
    }
    RecalcNearestPathSectionSpeed(0, -1);
}

// FUNCTION: CARMA2_CHEAT 0x004b3f10
void C2_HOOK_FASTCALL IncreaseSectionMaxSpeed(void) {

    if (!gOppo_paths_shown) {
        return;
    }
    RecalcNearestPathSectionSpeed(1, 1);
}

// FUNCTION: CARMA2_CHEAT 0x004b3f30
void C2_HOOK_FASTCALL DecreaseSectionMaxSpeed(void) {

    if (!gOppo_paths_shown) {
        return;
    }
    RecalcNearestPathSectionSpeed(1, -1);
}

// FUNCTION: CARMA2_CHEAT 0x004b3f50
void C2_HOOK_FASTCALL PullOppoPoint(void) {
    tS16 node_no;
    br_scalar distance;

    if (!gOppo_paths_shown) {
        return;
    }
    if (gAlready_elasticating) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Not while you're elasticating");
        return;
    } else {
        node_no = FindNearestPathNode(&gPlayer_car_master_actor->t.t.translate.t, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any paths close enough");
            return;
        }
        BrVector3Copy(&gProgram_state.AI_vehicles.path_nodes[node_no].pos, &gPlayer_car_master_actor->t.t.translate.t);
    }
    ShowOppoPaths();
    NewTextHeadupSlot(4, 0, 2000, -1, "Bing!");
}

// FUNCTION: CARMA2_CHEAT 0x004b4070
void C2_HOOK_FASTCALL ShowNodeInfo(void) {
    tS16 node_no;
    char str[256];
    br_scalar distance;

    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        sprintf(str, "Next point will be #%d",
            (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1]);
        NewTextHeadupSlot(4, 0, 2000, -1, str);
    } else {
        node_no = FindNearestPathNode(&gPlayer_car_master_actor->t.t.translate.t, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any nodes close enough");
        } else {
            sprintf(str, "Nearest node #%d has %d attached sections",
                node_no,
                gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections);
            NewTextHeadupSlot(4, 0, 2000, -1, str);
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b4130
void C2_HOOK_FASTCALL ShowSectionInfo1(void) {
    tS16 section_no;
    char str[256];
    br_scalar distance;
    br_vector3 direction_v;
    br_vector3 intersect;

    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        sprintf(str, "This section will be #%d attached to nodes #%d and #%d",
            gMobile_section,
            (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[0],
            (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1]);
        NewTextHeadupSlot(4, 0, 2000, -1, str);
    } else {
        section_no = FindNearestPathSection(&gPlayer_car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any sections close enough");
        } else {
            sprintf(str, "Nearest section #%d, start node #%d, finish node #%d",
                section_no,
                (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[0],
                (tS16)gProgram_state.AI_vehicles.path_sections[gMobile_section].node_indices[1]);
            NewTextHeadupSlot(4, 0, 2000, -1, str);
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b4200
void C2_HOOK_FASTCALL ShowSectionInfo2(void) {
    tS16 section_no;
    char str[256];
    br_scalar distance;
    br_vector3 direction_v;
    br_vector3 intersect;

    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        sprintf(str, "Towards start - min %d max %d, finish - min %d, max %d mph",
            (int)(2.2 * gProgram_state.AI_vehicles.path_sections[gMobile_section].min_speed[0]),
            (int)(2.2 * gProgram_state.AI_vehicles.path_sections[gMobile_section].max_speed[0]),
            (int)(2.2 * gProgram_state.AI_vehicles.path_sections[gMobile_section].min_speed[1]),
            (int)(2.2 * gProgram_state.AI_vehicles.path_sections[gMobile_section].max_speed[1]));
        NewTextHeadupSlot(4, 0, 2000, -1, str);
    } else {
        section_no = FindNearestPathSection(&gPlayer_car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any sections close enough");
        } else {
            sprintf(str, "Towards start - min %d max %d, finish - min %d, max %d mph",
                (int)(2.2 * gProgram_state.AI_vehicles.path_sections[section_no].min_speed[0]),
                (int)(2.2 * gProgram_state.AI_vehicles.path_sections[section_no].max_speed[0]),
                (int)(2.2 * gProgram_state.AI_vehicles.path_sections[section_no].min_speed[1]),
                (int)(2.2 * gProgram_state.AI_vehicles.path_sections[section_no].max_speed[1]));
            NewTextHeadupSlot(4, 0, 2000, -1, str);
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b4380
void C2_HOOK_FASTCALL DeleteOppoPathSection(void) {
    br_scalar distance;
    br_vector3 intersect;
    br_vector3 direction_v;
    tS16 section_no;

    if (gOppo_paths_shown == 0) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Not while you're creating a new section");
    } else {
        section_no = FindNearestPathSection(&gPlayer_car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any sections close enough");
        } else {
            DeleteSection(section_no);
            DeleteOrphanNodes();
            ShowOppoPaths();
            NewTextHeadupSlot(4, 0, 2000, -1, "Pop!");
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b44c0
void C2_HOOK_FASTCALL DeleteOppoPathNodeAndSections(void) {
    br_scalar distance;
    tS16 node_no;

    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Not while you're creating a new section");
    } else {
        node_no = FindNearestPathNode(&gPlayer_car_master_actor->t.t.translate.t, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any nodes close enough");
        } else {
            DeleteNode(node_no, 1);
            DeleteOrphanNodes();
            ShowOppoPaths();
            NewTextHeadupSlot(4, 0, 2000, -1, "Blam!");
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b45f0
void C2_HOOK_FASTCALL DeleteOppoPathNodeAndJoin(void) {
    br_scalar distance;
    tS16 node_no;

    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Not while you're creating a new section");
    } else {
        node_no = FindNearestPathNode(&gPlayer_car_master_actor->t.t.translate.t, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any nodes close enough");
        } else if (gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections != 2) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Node must have exactly 2 sections attached");
        } else if (((tS16)gProgram_state.AI_vehicles.path_sections[(tS16)gProgram_state.AI_vehicles.path_nodes[node_no].sections[0]].node_indices[0] != node_no
                       || (tS16)gProgram_state.AI_vehicles.path_sections[(tS16)gProgram_state.AI_vehicles.path_nodes[node_no].sections[1]].node_indices[1] != node_no)
            && ((tS16)gProgram_state.AI_vehicles.path_sections[(tS16)gProgram_state.AI_vehicles.path_nodes[node_no].sections[1]].node_indices[0] != node_no
                || (tS16)gProgram_state.AI_vehicles.path_sections[(tS16)gProgram_state.AI_vehicles.path_nodes[node_no].sections[0]].node_indices[1] != node_no)) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Sections must point in same direction");
        } else {
            ConsistencyCheck();
            DeleteNode(node_no, 0);
            ConsistencyCheck();
            DeleteOrphanNodes();
            ConsistencyCheck();
            ShowOppoPaths();
            NewTextHeadupSlot(4, 0, 2000, -1, "Blam!");
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b47a0
void C2_HOOK_FASTCALL ReverseSectionDirection(void) {
    tS16 temp;
    tU8 speed_temp;
    br_scalar distance;
    br_vector3 intersect;
    br_vector3 direction_v;
    tS16 section_no;

    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Not while you're creating a new section");
    } else {
        section_no = FindNearestPathSection(&gPlayer_car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any sections close enough");
        } else {
            temp = (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0];
            gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0] = gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1];
            gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1] = (tU16)temp;

            speed_temp = gProgram_state.AI_vehicles.path_sections[section_no].min_speed[0];
            gProgram_state.AI_vehicles.path_sections[section_no].min_speed[0] = gProgram_state.AI_vehicles.path_sections[section_no].min_speed[1];
            gProgram_state.AI_vehicles.path_sections[section_no].min_speed[1] = speed_temp;

            speed_temp = gProgram_state.AI_vehicles.path_sections[section_no].max_speed[0];
            gProgram_state.AI_vehicles.path_sections[section_no].max_speed[0] = gProgram_state.AI_vehicles.path_sections[section_no].max_speed[1];
            gProgram_state.AI_vehicles.path_sections[section_no].max_speed[1] = speed_temp;

            ShowOppoPaths();
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b48f0
void C2_HOOK_FASTCALL CycleSectionType(void) {
    br_scalar distance;
    br_vector3 intersect;
    br_vector3 direction_v;
    tS16 section_no;
    char str[256];

    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Not while you're creating a new section");
    } else {
        section_no = FindNearestPathSection(&gPlayer_car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any sections close enough");
        } else {
            gProgram_state.AI_vehicles.path_sections[section_no].type = (tU8)((gProgram_state.AI_vehicles.path_sections[section_no].type + 1) % 3);
            sprintf(str, "%s section", gPath_section_type_names[gProgram_state.AI_vehicles.path_sections[section_no].type]);
            ShowOppoPaths();
            NewTextHeadupSlot(4, 0, 2000, -1, str);
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b4a30
void C2_HOOK_FASTCALL ToggleOneWayNess(void) {
    br_scalar distance;
    br_vector3 intersect;
    br_vector3 direction_v;
    tS16 section_no;

    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Not while you're creating a new section");
    } else {
        section_no = FindNearestPathSection(&gPlayer_car_master_actor->t.t.translate.t, &direction_v, &intersect, &distance);
        if (distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "Can't find any sections close enough");
        } else {
            if (!gProgram_state.AI_vehicles.path_sections[section_no].one_way) {
                gProgram_state.AI_vehicles.path_sections[section_no].one_way = 1;
            } else {
                gProgram_state.AI_vehicles.path_sections[section_no].one_way = 0;
            }
            ShowOppoPaths();
            if (gProgram_state.AI_vehicles.path_sections[section_no].one_way) {
                NewTextHeadupSlot(4, 0, 2000, -1, "ONE-WAY");
            } else {
                NewTextHeadupSlot(4, 0, 2000, -1, "TWO-WAY");
            }
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b4b50
void C2_HOOK_FASTCALL CopStartPointInfo(void) {
    char str[256];
    int i;
    int closest;
    br_scalar closest_distance;
    br_scalar distance;
    br_vector3 car_to_point;

    closest = -1;
    closest_distance = FLT_MAX;
    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else {
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            BrVector3Sub(&car_to_point, &gPlayer_car_master_actor->t.t.translate.t, &gProgram_state.AI_vehicles.cop_start_points[i]);
            distance = BrVector3Length(&car_to_point);
            if (distance < closest_distance) {
                closest_distance = distance;
                closest = i;
            }
        }
        if (closest < 0 || closest_distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "No cop start points close enough");
        } else {
            sprintf(str, "Nearest cop start point #%d", closest);
            NewTextHeadupSlot(4, 0, 2000, -1, str);
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b4c40
void C2_HOOK_FASTCALL DropCopStartPoint(void) {
    char str[256];

    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Not while you're creating a new section");
    } else {
        if (gProgram_state.AI_vehicles.number_of_cops < (int)REC2_ASIZE(gProgram_state.AI_vehicles.cop_start_points)) {
            BrVector3Copy(&gProgram_state.AI_vehicles.cop_start_points[gProgram_state.AI_vehicles.number_of_cops], &gPlayer_car_master_actor->t.t.translate.t);
            gProgram_state.AI_vehicles.number_of_cops += 1;
            ShowOppoPaths();
            sprintf(str, "New cop start point dropped (%d of %d)", gProgram_state.AI_vehicles.number_of_cops, (int)REC2_ASIZE(gProgram_state.AI_vehicles.cop_start_points));
            NewTextHeadupSlot(4, 0, 2000, -1, str);
        } else {
            sprintf(str, "Sorry, no more than %d cop start points", (int)REC2_ASIZE(gProgram_state.AI_vehicles.cop_start_points));
            NewTextHeadupSlot(4, 0, 2000, -1, str);
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004b4d70
void C2_HOOK_FASTCALL DeleteCopStartPoint(void) {
    char str[256];
    int i;
    int closest;
    br_scalar closest_distance;
    br_scalar distance;
    br_vector3 car_to_point;

    closest = -1;
    closest_distance = FLT_MAX;
    if (!gOppo_paths_shown) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Show paths first (F5)");
    } else if (gAlready_elasticating) {
        NewTextHeadupSlot(4, 0, 2000, -1, "Not while you're creating a new section");
    } else {
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            BrVector3Sub(&car_to_point, &gPlayer_car_master_actor->t.t.translate.t, &gProgram_state.AI_vehicles.cop_start_points[i]);
            distance = BrVector3Length(&car_to_point);
            if (distance < closest_distance) {
                closest_distance = distance;
                closest = i;
            }
        }
        if (closest < 0 || closest_distance > 10.0f) {
            NewTextHeadupSlot(4, 0, 2000, -1, "No cop start points close enough");
        } else {
            for (i = closest; i < gProgram_state.AI_vehicles.number_of_cops - 1; i++) {
                BrVector3Copy(&gProgram_state.AI_vehicles.cop_start_points[i],
                    &gProgram_state.AI_vehicles.cop_start_points[i + 1]);
            }
            gProgram_state.AI_vehicles.number_of_cops -= 1;
            ShowOppoPaths();
            sprintf(str, "Deleted cop start point #%d", closest);
            NewTextHeadupSlot(4, 0, 2000, -1, str);
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x004a95f0
// FUNCTION: CARMA2_SW 0x004a5760
// FUNCTION: CARMA2_CHEAT 0x004aa910
void C2_HOOK_FASTCALL ChallengeOccurred(int pChallenger_index, int pAccepted) {

    if (pAccepted) {
        gChallenger_index__opponent = pChallenger_index;
    }
}

// FUNCTION: CARMA2_HW 0x004a9600
// FUNCTION: CARMA2_SW 0x004a5770
// FUNCTION: CARMA2_CHEAT 0x004aa920
void C2_HOOK_FASTCALL LoadCopCars(tRace_info* pRace_info) {
    (void)pRace_info;

    gProgram_state.AI_vehicles.number_of_cops = 0;
}

// FUNCTION: CARMA2_HW 0x004a9610
// FUNCTION: CARMA2_SW 0x004a5780
// FUNCTION: CARMA2_CHEAT 0x004aa930
// STUB: CARMA2_CHEAT 0x004aa930
void C2_HOOK_FASTCALL LoadInOppoPaths(FILE* pF) {
    char s[256];
    char* res;
    int section_no;
    int node_no;
    int i;
    br_scalar x;
    br_scalar y;
    br_scalar z;
    br_scalar scalars[8];
    br_scalar distance;
    tPath_node* node_ptr;
    br_vector3 section_v;
    br_vector3 positive_y_vector;
    br_vector3 intersect;
    br_vector3 cop_to_section;
#ifdef REC2_CHEAT
    int data_errors;
    int sections_to_delete;
    tS16 delete_these[1024];

    data_errors = 0;
    sections_to_delete = 0;
#endif
    DoNotDprintf("Start of LoadInOppoPaths()...");
    gProgram_state.AI_vehicles.number_of_path_nodes = 0;
    gProgram_state.AI_vehicles.number_of_path_sections = 0;
    gProgram_state.AI_vehicles.path_nodes = NULL;
    gProgram_state.AI_vehicles.path_sections = NULL;
    gBit_per_node = NULL;
    gBIG_APC_index = -1;
    do {
        res = GetALineAndDontArgue(pF, s);
    } while (res != NULL && strcmp("START OF OPPONENT PATHS", s) != 0);
    if (res != NULL) {
        ReallocExtraPathNodes(GetAnInt(pF));
        if (gProgram_state.AI_vehicles.number_of_path_nodes != 0) {
            for (node_no = 0; node_no < gProgram_state.AI_vehicles.number_of_path_nodes; node_no++) {
                GetThreeFloats(pF, &x, &y, &z);
                gProgram_state.AI_vehicles.path_nodes[node_no].pos.v[0] = x;
                gProgram_state.AI_vehicles.path_nodes[node_no].pos.v[1] = y;
                gProgram_state.AI_vehicles.path_nodes[node_no].pos.v[2] = z;
                gProgram_state.AI_vehicles.path_nodes[node_no].number_of_sections = 0;
            }
        }
        ReallocExtraPathSections(GetAnInt(pF));
        if (gProgram_state.AI_vehicles.number_of_path_sections != 0) {
            for (section_no = 0; section_no < gProgram_state.AI_vehicles.number_of_path_sections; section_no++) {
                PossibleService();
                GetNScalars(pF, 8, scalars);
                gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0] = (tU16)scalars[0];
                gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1] = (tU16)scalars[1];
                gProgram_state.AI_vehicles.path_sections[section_no].min_speed[0] = (tU8)scalars[2];
                gProgram_state.AI_vehicles.path_sections[section_no].max_speed[0] = (tU8)scalars[3];
                gProgram_state.AI_vehicles.path_sections[section_no].min_speed[1] = (tU8)scalars[4];
                gProgram_state.AI_vehicles.path_sections[section_no].max_speed[1] = (tU8)scalars[5];
                gProgram_state.AI_vehicles.path_sections[section_no].width = scalars[6];
                BrVector3Sub(&section_v,
                    &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]].pos,
                    &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]].pos);
                gProgram_state.AI_vehicles.path_sections[section_no].length = BrVector3Length(&section_v);
                if (scalars[7] >= 1000.0f) {
                    gProgram_state.AI_vehicles.path_sections[section_no].type = (tU8)(scalars[7] - 1000.0f);
                    gProgram_state.AI_vehicles.path_sections[section_no].one_way = 1;
                } else {
                    gProgram_state.AI_vehicles.path_sections[section_no].type = (tU8)scalars[7];
                    gProgram_state.AI_vehicles.path_sections[section_no].one_way = 0;
                }
                for (node_no = 0; node_no < 2; node_no++) {
                    node_ptr = &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[node_no]];
                    if (node_ptr->number_of_sections < 8) {
                        node_ptr->sections[node_ptr->number_of_sections] = section_no;
                        node_ptr->number_of_sections++;
                    } else {
                        DoNotDprintf("ERROR: Too many sections (including section #%d) attached to node #%d",
                            section_no,
                            (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[node_no]);
#ifdef REC2_CHEAT
                        data_errors = 1;
#endif
                    }
                }
#ifdef REC2_CHEAT
                BrVector3Sub(&section_v,
                    &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]].pos,
                    &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0]].pos);
                if (BrVector3LengthSquared(&section_v) == 0.0f) {
                    DoNotDprintf("ERROR: Opponent path section #%d has zero length (nodes #%d and #%d are in same position). Section and one node will be deleted.",
                        section_no,
                        (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[0],
                        (tS16)gProgram_state.AI_vehicles.path_sections[section_no].node_indices[1]);
                    delete_these[sections_to_delete] = section_no;
                    sections_to_delete++;
                }
#endif
            }
        }
#ifdef REC2_CHEAT
        if (data_errors) {
            PDFatalError("Opponent path data inconsistencies. Unable to rectumify them.");
        }
        if (sections_to_delete != 0) {
            for (i = 0; i < sections_to_delete; i++) {
                DoNotDprintf("Deleting section #%d (was #%d)", delete_these[i], i + delete_these[i]);
                DeleteSection(delete_these[i]);
                DeleteOrphanNodes();
                for (node_no = i; node_no < sections_to_delete; node_no++) {
                    delete_these[i]--;
                }
            }
            WriteOutOppoPaths();
            sprintf(s, "Errors in opponent path data. All have been corrected and written out to '%s'. Refer to diagnostic file for more details.", gOppo_path_filename);
            PDFatalError(s);
        }
#endif
        if (gAusterity_mode || gNet_mode != eNet_mode_none) {
            gProgram_state.AI_vehicles.number_of_cops = GetAnInt(pF);
            for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
                GetALineAndDontArgue(pF, s);
            }
            gProgram_state.AI_vehicles.number_of_cops = 0;
        } else {
            gProgram_state.AI_vehicles.number_of_cops = GetAnInt(pF);
            if (gProgram_state.AI_vehicles.number_of_cops != 0) {
                for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
                    PossibleService();
                    GetNScalars(pF, 6, scalars);
                    BrVector3Set(&gProgram_state.AI_vehicles.cop_start_points[i], scalars[0], scalars[1], scalars[2]);
                    if (scalars[3] == 9.0f && scalars[4] == 9.0f && scalars[5] == 9.0f) {
                        gBIG_APC_index = i;
                    }
                    FindNearestGeneralSection(NULL, &gProgram_state.AI_vehicles.cop_start_points[i], &section_v, &intersect, &distance);
                    BrVector3Set(&positive_y_vector, 0.0f, 1.0f, 0.0f);
                    BrVector3Cross(&gProgram_state.AI_vehicles.cop_start_vectors[i], &positive_y_vector, &section_v);
                    BrVector3Sub(&cop_to_section, &intersect, &gProgram_state.AI_vehicles.cop_start_points[i]);
                    if (BrVector3Dot(&gProgram_state.AI_vehicles.cop_start_vectors[i], &cop_to_section) < 0.0f) {
                        BrVector3Negate(&gProgram_state.AI_vehicles.cop_start_vectors[i], &gProgram_state.AI_vehicles.cop_start_vectors[i]);
                    }
                }
            }
        }
        do {
            GetALineAndDontArgue(pF, s);
        } while (strcmp("END OF OPPONENT PATHS", s) != 0);
        if (gProgram_state.AI_vehicles.number_of_path_sections != 0) {
            gBit_per_node = BrMemAllocate((gProgram_state.AI_vehicles.number_of_path_nodes + 7) / 8, kMem_oppo_bit_per_node);
        } else {
            gBit_per_node = NULL;
        }
        DoNotDprintf("End of LoadInOppoPaths(), totals:");
        DoNotDprintf("Nodes: %d", gProgram_state.AI_vehicles.number_of_path_nodes);
        DoNotDprintf("Sections: %d", gProgram_state.AI_vehicles.number_of_path_sections);
#ifdef REC2_CHEAT
        ConsistencyCheck();
#endif
    }
}

// FUNCTION: CARMA2_HW 0x004a9c50
// FUNCTION: CARMA2_SW 0x004a5dc0
// FUNCTION: CARMA2_CHEAT 0x004ab130
void C2_HOOK_FASTCALL DisposeOpponentPaths(void) {

    if (gProgram_state.AI_vehicles.path_nodes != NULL) {
        BrMemFree(gProgram_state.AI_vehicles.path_nodes);
    }
    if (gProgram_state.AI_vehicles.path_sections != NULL) {
        BrMemFree(gProgram_state.AI_vehicles.path_sections);
    }
    if (gBit_per_node != NULL) {
        BrMemFree(gBit_per_node);
    }

    gProgram_state.AI_vehicles.number_of_path_nodes = 0;
    gProgram_state.AI_vehicles.number_of_path_sections = 0;
    gProgram_state.AI_vehicles.path_nodes = NULL;
    gProgram_state.AI_vehicles.path_sections = NULL;
    gBit_per_node = NULL;
}

// FUNCTION: CARMA2_HW 0x004a9cb0
// FUNCTION: CARMA2_SW 0x004a5e20
// FUNCTION: CARMA2_CHEAT 0x004ab190
void C2_HOOK_FASTCALL FUN_004a9cb0(void) {
    char str[256];
    tOpponent_spec* opponent_spec;
    int section_no;

    if (gCar_to_view != NULL && gCar_to_view->driver == eDriver_oppo) {
        opponent_spec = GetOpponentSpecFromCarSpec(gCar_to_view);
        section_no = opponent_spec->follow_path_data.section_no;
        sprintf(str, "%s: obj: %d nsect: %d sect: %d(%d%s)%s%s",
            gCar_to_view->name,
            opponent_spec->current_objective,
            opponent_spec->nnext_sections,
            section_no,
            section_no >= 20000 ? opponent_spec->next_sections[section_no - 20000].section_no : section_no,
            section_no >= 15000 && section_no < 20000 ? "T" : "",
            section_no >= 20000 && !opponent_spec->next_sections[section_no - 20000].direction ? "0" : "1",
            opponent_spec->cheating ? "*" : "");
    } else {
        str[0] = '\0';
    }
    ChangeHeadupText(gProgram_state.frame_rate_headup, str);
}

// FUNCTION: CARMA2_HW 0x004a9e10
// FUNCTION: CARMA2_SW 0x004a5f80
// FUNCTION: CARMA2_CHEAT 0x004ab2f0
void C2_HOOK_FASTCALL MungeOpponents(tU32 pFrame_period) {
    /* FIXME: MungeAIWorld passes pFrame_period in ecx; the Mac version has no parameter */
    int i;
    int un_stun_flag;

    un_stun_flag = 0;
    if (gProgram_state.AI_vehicles.number_of_opponents == 0 && gNumber_of_cops_before_faffage == 0) {
        return;
    }
    if (gProgram_state.AI_vehicles.number_of_path_nodes == 0 || gProgram_state.AI_vehicles.number_of_path_sections == 0) {
        return;
    }
    gAcme_frame_count++;
    if (!gAcknowledged_start && !gCountdown) {
        gAcknowledged_start = 1;
        if (!gStart_jumped) {
            un_stun_flag = 1;
        }
    }
    if (gProgram_state.current_car.no_of_processes_recording_my_trail != 0) {
        RecordNextTrailNode(&gProgram_state.current_car);
    } else {
        StartRecordingTrail(&gProgram_state.current_car);
    }
#ifdef REC2_CHEAT
    TrackElasticateyPath();
    if (!gProcessing_opponents) {
        return;
    }
#endif
    gNum_of_opponents_pursuing = 0;
    gNum_of_opponents_getting_near = 0;
    gNum_of_opponents_completing_race = 0;
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
        if (!gProgram_state.AI_vehicles.opponents[i].finished_for_this_race) {
            if (gProgram_state.AI_vehicles.opponents[i].current_objective == eOOT_pursue_and_twat) {
                gNum_of_opponents_pursuing++;
            } else if (gProgram_state.AI_vehicles.opponents[i].current_objective == eOOT_get_near_player) {
                gNum_of_opponents_getting_near++;
            } else if (gProgram_state.AI_vehicles.opponents[i].current_objective == eOOT_complete_race) {
                gNum_of_opponents_completing_race++;
            }
        }
    }
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
        if (!gProgram_state.AI_vehicles.opponents[i].finished_for_this_race) {
            if (un_stun_flag) {
                UnStunTheBugger(&gProgram_state.AI_vehicles.opponents[i]);
            }
            CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck(&gProgram_state.AI_vehicles.opponents[i]);
            CalcPlayerConspicuousness(&gProgram_state.AI_vehicles.opponents[i]);
            ProcessThisOpponent(&gProgram_state.AI_vehicles.opponents[i]);
            ClearTwattageOccurrenceVariables(&gProgram_state.AI_vehicles.opponents[i]);
        }
    }
    for (i = 0; i < gNumber_of_cops_before_faffage; i++) {
        if (!gProgram_state.AI_vehicles.cops[i].finished_for_this_race) {
            if (un_stun_flag) {
                UnStunTheBugger(&gProgram_state.AI_vehicles.cops[i]);
            }
            CalcDistanceFromHome(&gProgram_state.AI_vehicles.cops[i]);
            CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck(&gProgram_state.AI_vehicles.cops[i]);
            CalcPlayerConspicuousness(&gProgram_state.AI_vehicles.cops[i]);
            ProcessThisOpponent(&gProgram_state.AI_vehicles.cops[i]);
            ClearTwattageOccurrenceVariables(&gProgram_state.AI_vehicles.cops[i]);
            gProgram_state.AI_vehicles.cops[i].murder_reported = 0;
        }
    }
    if (gNext_grudge_reduction < gTime_stamp_for_this_munging) {
        gNext_grudge_reduction = gTime_stamp_for_this_munging + 5000;
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
            if (!gProgram_state.AI_vehicles.opponents[i].finished_for_this_race) {
                gOpponents[gProgram_state.AI_vehicles.opponents[i].index].psyche.grudge_against_player -= MIN(gOpponents[gProgram_state.AI_vehicles.opponents[i].index].psyche.grudge_against_player, gGrudge_reduction_per_period);
            }
        }
    }
    RebuildActiveCarList();
    gFirst_frame = 0;
}

// FUNCTION: CARMA2_HW 0x004add50
// FUNCTION: CARMA2_SW 0x004a9ec0
// FUNCTION: CARMA2_CHEAT 0x004af260
void C2_HOOK_FASTCALL InitOpponents(tRace_info* pRace_info) {
    int i;
    int opponent_number;
    int rank_dependent_difficulty;
    int skill_dependent_difficulty;
    br_bounds bounds;
    tCar_spec* car_spec;
    tOpponent_spec* opponent_spec;

    gNext_grudge_reduction = gTime_stamp_for_this_munging + 10000;
    gGrudge_reduction_per_period = 3 - gProgram_state.skill_level;
#ifdef REC2_CHEAT
    gProcessing_opponents = 1;
#endif
    gFirst_frame = 1;
    gAcknowledged_start = 0;
    gStart_jumped = 0;
    gNum_viewable_cars = 0;
    gViewable_car_list[gNum_viewable_cars] = &gProgram_state.current_car;
    gNum_viewable_cars++;
    BrActorToBounds(&bounds, gProgram_state.track_spec.the_actor);
    gMinimum_yness_before_knackerisation = bounds.min.v[1] - 2.0f;
    gHead_on_cos_value = (float)cos(0.5235668420791626);
    gAcme_frame_count = 0;
    gProgram_state.current_car.no_of_processes_recording_my_trail = 0;
    gProgram_state.current_car.field_0x1540 = 0;
    gProgram_state.current_car.field_0x155c = -1;
    rank_dependent_difficulty = (int)((101.0 - (1.0 - (double)gCurrent_race.index / gNumber_of_races) * 99.0) * -0.1);
    skill_dependent_difficulty = gProgram_state.skill_level * 5;
    gBig_bang = (int)(70.0f - (2 * skill_dependent_difficulty - 3 * rank_dependent_difficulty) * gOpponent_nastyness_frigger);
    gIn_view_distance = MAX(45.0f, gCamera_yon - 10.0f);
    if (gNet_mode != eNet_mode_none) {
        gProgram_state.AI_vehicles.number_of_opponents = 0;
    } else {
        gProgram_state.AI_vehicles.number_of_opponents = pRace_info->number_of_racers - 1;
    }
    for (i = 0, opponent_number = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++, opponent_number++) {
        PossibleService();
        if (pRace_info->opponent_list[opponent_number].index < 0) {
            opponent_number++;
        }
        gProgram_state.AI_vehicles.opponents[i].car_spec = pRace_info->opponent_list[opponent_number].car_spec;
        gProgram_state.AI_vehicles.opponents[i].car_spec->car_ID = i + 0x200;
        DoNotDprintf("Car '%s', car_ID %x",
            gProgram_state.AI_vehicles.opponents[i].car_spec->driver_name,
            (tU16)gProgram_state.AI_vehicles.opponents[i].car_spec->car_ID);
        gProgram_state.AI_vehicles.opponents[i].index = pRace_info->opponent_list[opponent_number].index;
        gProgram_state.AI_vehicles.opponents[i].time_last_processed = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.opponents[i].next_repair_check = 0;
        gProgram_state.AI_vehicles.opponents[i].repair_interval = IRandomBetween(gMinTimeOpponentRepair, gMaxTimeOpponentRepair) * 60000;
        gProgram_state.AI_vehicles.opponents[i].last_repair_time = gTime_stamp_for_this_munging;
        DoNotDprintf("*** Opponent %s, repair_interval is %d",
            gProgram_state.AI_vehicles.opponents[i].car_spec->driver_name,
            gProgram_state.AI_vehicles.opponents[i].repair_interval);
        gProgram_state.AI_vehicles.opponents[i].time_this_objective_started = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.opponents[i].last_moved_ok = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.opponents[i].last_in_view = 0;
        gProgram_state.AI_vehicles.opponents[i].stun_time_ends = 0;
        gProgram_state.AI_vehicles.opponents[i].next_player_visibility_check = gTime_stamp_for_this_munging + IRandomBetween(0, 900) + 2000;
        gProgram_state.AI_vehicles.opponents[i].next_out_of_world_check = gTime_stamp_for_this_munging + 500;
        gProgram_state.AI_vehicles.opponents[i].finished_for_this_race = 0;
        gProgram_state.AI_vehicles.opponents[i].physics_me = 1;
        gProgram_state.AI_vehicles.opponents[i].pursue_from_start = 0;
        gProgram_state.AI_vehicles.opponents[i].cheating = 0;
        gProgram_state.AI_vehicles.opponents[i].knackeredness_detected = 0;
        gProgram_state.AI_vehicles.opponents[i].players_section_when_last_calced_full_path = -1;
        gProgram_state.AI_vehicles.opponents[i].car_spec->last_person_to_hit_us = NULL;
        gProgram_state.AI_vehicles.opponents[i].car_spec->last_person_we_hit = NULL;
        gProgram_state.AI_vehicles.opponents[i].car_spec->last_collision_time = 0;
        gProgram_state.AI_vehicles.opponents[i].car_spec->last_time_we_touched_a_player = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.opponents[i].car_spec->grudge_raised_recently = 1;
        gProgram_state.AI_vehicles.opponents[i].car_spec->no_of_processes_recording_my_trail = 0;
        gProgram_state.AI_vehicles.opponents[i].nnext_sections = 0;
        gProgram_state.AI_vehicles.opponents[i].new_objective_required = 1;
        gProgram_state.AI_vehicles.opponents[i].current_objective = eOOT_none;
        gProgram_state.AI_vehicles.opponents[i].has_moved_at_some_point = 0;
        gProgram_state.AI_vehicles.opponents[i].player_in_view_now = 0;
        gProgram_state.AI_vehicles.opponents[i].acknowledged_piv = 0;
        gProgram_state.AI_vehicles.opponents[i].field_0xb4 = 0;
        gProgram_state.AI_vehicles.opponents[i].nastiness = (float)(((gOpponents[gProgram_state.AI_vehicles.opponents[i].index].strength_rating - 1) * 0.25
                                                                        + gProgram_state.skill_level * 0.5
                                                                        + gCurrent_race.race_spec->opponent_nastiness_level)
            / 3.0 * gOpponent_nastyness_frigger);
        BrVector3Set(&gProgram_state.AI_vehicles.opponents[i].pos_last_frame, 0.0f, 0.0f, 0.0f);
        gOpponents[gProgram_state.AI_vehicles.opponents[i].index].psyche.grudge_against_player = 10;
        gViewable_car_list[gNum_viewable_cars] = gProgram_state.AI_vehicles.opponents[i].car_spec;
        gNum_viewable_cars++;
        StunTheBugger(&gProgram_state.AI_vehicles.opponents[i], 0xfffffff);
    }
    if (gChallenger_index__opponent >= 0) {
        car_spec = GetCarSpecFromGlobalOppoIndex(gChallenger_index__opponent);
        opponent_spec = GetOpponentSpecFromCarSpec(car_spec);
        if (opponent_spec != NULL) {
            opponent_spec->pursue_from_start = 1;
        } else {
            DoNotDprintf("ERROR - can't record dare - no opponent_spec for car_spec");
        }
        gChallenger_index__opponent = -1;
    }
    ResetPredominantJobbies();
    gActive_car_list_rebuild_required = 1;
    RebuildActiveCarList();
}

// FUNCTION: CARMA2_HW 0x004ae380
// FUNCTION: CARMA2_SW 0x004aa4f0
// FUNCTION: CARMA2_CHEAT 0x004af890
void C2_HOOK_FASTCALL FUN_004ae380(void) {
    int i;

    gNumber_of_cops_before_faffage = gProgram_state.AI_vehicles.number_of_cops;
    gDefinite_no_cop_pursuit_speed = 17.8788f;
    gDefinite_cop_pursuit_speed = 44.697f;
    gCop_pursuit_speed_percentage_multiplier = 3.728811f;
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
        PossibleService();
        gProgram_state.AI_vehicles.cops[i].car_spec->car_ID = i + 0x300;
        gProgram_state.AI_vehicles.cops[i].index = 98;
        gProgram_state.AI_vehicles.cops[i].time_last_processed = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.cops[i].time_this_objective_started = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.cops[i].last_moved_ok = gTime_stamp_for_this_munging;
        gProgram_state.AI_vehicles.cops[i].last_in_view = 0;
        gProgram_state.AI_vehicles.cops[i].stun_time_ends = 0;
        gProgram_state.AI_vehicles.cops[i].next_player_visibility_check = gTime_stamp_for_this_munging + IRandomBetween(0, 900) + 5000;
        gProgram_state.AI_vehicles.cops[i].next_out_of_world_check = gTime_stamp_for_this_munging + 500;
        gProgram_state.AI_vehicles.cops[i].finished_for_this_race = 0;
        gProgram_state.AI_vehicles.cops[i].physics_me = 1;
        gProgram_state.AI_vehicles.cops[i].pursue_from_start = 0;
        gProgram_state.AI_vehicles.cops[i].cheating = 0;
        gProgram_state.AI_vehicles.cops[i].murder_reported = 0;
        gProgram_state.AI_vehicles.cops[i].knackeredness_detected = 0;
        gProgram_state.AI_vehicles.cops[i].players_section_when_last_calced_full_path = -1;
        gProgram_state.AI_vehicles.cops[i].nnext_sections = 0;
        gProgram_state.AI_vehicles.cops[i].new_objective_required = 1;
        gProgram_state.AI_vehicles.cops[i].current_objective = eOOT_none;
        gProgram_state.AI_vehicles.cops[i].has_moved_at_some_point = 0;
        gProgram_state.AI_vehicles.cops[i].player_in_view_now = 0;
        gProgram_state.AI_vehicles.cops[i].acknowledged_piv = 0;
#ifdef REC2_FIX_BUGS
        gProgram_state.AI_vehicles.cops[i].nastiness =
#else
        gProgram_state.AI_vehicles.opponents[i].nastiness =
#endif
            (float)((gCurrent_race.race_spec->opponent_nastiness_level - gProgram_state.skill_level * -0.5 - -2.25) * 0.3333333333333333 * gOpponent_nastyness_frigger);
        BrVector3Copy(&gProgram_state.AI_vehicles.cops[i].start_pos, &gProgram_state.AI_vehicles.cop_start_points[i]);
        BrVector3Copy(&gProgram_state.AI_vehicles.cops[i].start_direction, &gProgram_state.AI_vehicles.cop_start_vectors[i]);
        BrVector3Set(&gProgram_state.AI_vehicles.cops[i].pos_last_frame, 0.0f, 0.0f, 0.0f);
        gViewable_car_list[gNum_viewable_cars] = gProgram_state.AI_vehicles.cops[i].car_spec;
        gNum_viewable_cars++;
        gProgram_state.AI_vehicles.cops[i].car_spec->last_person_to_hit_us = NULL;
        gProgram_state.AI_vehicles.cops[i].car_spec->last_person_we_hit = NULL;
        gProgram_state.AI_vehicles.cops[i].car_spec->last_collision_time = 0;
        gProgram_state.AI_vehicles.cops[i].car_spec->last_time_we_touched_a_player = 0;
        gProgram_state.AI_vehicles.cops[i].car_spec->no_of_processes_recording_my_trail = 0;
        gProgram_state.AI_vehicles.cops[i].car_spec->grudge_raised_recently = 1;
        gOpponents[gProgram_state.AI_vehicles.cops[i].index].psyche.grudge_against_player = 10;
        StunTheBugger(&gProgram_state.AI_vehicles.cops[i], 0xfffffff);
    }
    for (i = 0; i < gNumber_of_cops_before_faffage; i++) {
        PossibleService();
        BrVector3Copy(&gProgram_state.AI_vehicles.cops[i].car_spec->car_master_actor->t.t.translate.t, &gProgram_state.AI_vehicles.cop_start_points[i]);
        PointActorAlongThisBloodyVector(gProgram_state.AI_vehicles.cops[i].car_spec->car_master_actor, &gProgram_state.AI_vehicles.cop_start_vectors[i]);
        gProgram_state.AI_vehicles.cops[i].physics_me = 0;
        RematerialiseOpponent(&gProgram_state.AI_vehicles.cops[i], 0.0f);
        InitCarSkidStuff(gProgram_state.AI_vehicles.cops[i].car_spec);
    }
}

// FUNCTION: CARMA2_HW 0x004ae5d0
// FUNCTION: CARMA2_SW 0x004aa740
// FUNCTION: CARMA2_CHEAT 0x004afae0
void C2_HOOK_FASTCALL DisposeOpponents(void) {
    int i;

    if (gProgram_state.AI_vehicles.number_of_cops != 0) {
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            DisposeCar(gProgram_state.AI_vehicles.cops[i].car_spec, (i == gBIG_APC_index) ? 99 : 98);
            BrMemFree(gProgram_state.AI_vehicles.cops[i].car_spec);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ae620
// FUNCTION: CARMA2_SW 0x004aa790
// FUNCTION: CARMA2_CHEAT 0x004afb30
void C2_HOOK_FASTCALL WakeUpOpponentsToTheFactThatTheStartHasBeenJumped(int pWhat_the_countdown_was) {
    int i;
    tOpponent_spec* opponent;

    for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
        opponent = &gProgram_state.AI_vehicles.opponents[i];
        UnStunTheBugger(opponent);
        StunTheBugger(opponent, MIN(IRandomBetween(1000, 2500), 1000 * pWhat_the_countdown_was));
    }
    for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
        opponent = &gProgram_state.AI_vehicles.cops[i];
        UnStunTheBugger(opponent);
        StunTheBugger(opponent, MIN(IRandomBetween(1000, 2500), 1000 * pWhat_the_countdown_was));
    }
    gAcknowledged_start = 1;
    gStart_jumped = 1;
}

// FUNCTION: CARMA2_HW 0x004ae750
// FUNCTION: CARMA2_SW 0x004aa8c0
// FUNCTION: CARMA2_CHEAT 0x004afc60
void C2_HOOK_FASTCALL ReportMurderToPoliceDepartment(tCar_spec* pCar_spec) {
    int i;

    if (pCar_spec == &gProgram_state.current_car) {
        for (i = 0; i < gProgram_state.AI_vehicles.number_of_cops; i++) {
            gProgram_state.AI_vehicles.cops[i].murder_reported = 1;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ae790
// FUNCTION: CARMA2_SW 0x004aa900
// FUNCTION: CARMA2_CHEAT 0x004afca0
int C2_HOOK_FASTCALL GetCarCount(tVehicle_type pCategory) {
    switch (pCategory) {
    case eVehicle_self:
        return 1;
    case eVehicle_opponent:
        return gProgram_state.AI_vehicles.number_of_opponents;
    case eVehicle_net_player:
        if (gNet_mode != eNet_mode_none) {
            return gNumber_of_net_players - 1;
        } else {
            return 0;
        }
    case eVehicle_rozzer:
        return gNumber_of_cops_before_faffage;
    case eVehicle_drone:
        return 0;
    case eVehicle_not_really:
        return gNum_active_non_cars;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004ae7e0
// FUNCTION: CARMA2_SW 0x004aa950
// FUNCTION: CARMA2_CHEAT 0x004afcf0
tCar_spec* C2_HOOK_FASTCALL GetCarSpec(tVehicle_type pCategory, int pIndex) {
    int net_player_index;

    switch (pCategory) {
    case eVehicle_self:
        return &gProgram_state.current_car;
    case eVehicle_net_player:
        net_player_index = gThis_net_player_index;
        if (pIndex < net_player_index) {
            return gNet_players[pIndex].car;
        } else {
            return (gNet_players + 1)[pIndex].car;
        }
    case eVehicle_opponent:
        return gProgram_state.AI_vehicles.opponents[pIndex].car_spec;
    case eVehicle_rozzer:
        return gProgram_state.AI_vehicles.cops[pIndex].car_spec;
    case eVehicle_drone:
        PDEnterDebugger("OPPONENT.C: GetCarSpec() can't return drone car_specs");
        return NULL;
    case eVehicle_not_really:
        return (tCar_spec*)gActive_non_car_list[pIndex];
    default:
        return NULL;
    }
}

// FUNCTION: CARMA2_HW 0x004ae880
// FUNCTION: CARMA2_SW 0x004aa9f0
// FUNCTION: CARMA2_CHEAT 0x004afd90
const char* C2_HOOK_FASTCALL GetDriverName(tVehicle_type pCategory, int pIndex) {
    tCar_spec* car;
    char* name;

    switch (pCategory) {
    case eVehicle_self:
        return gProgram_state.player_name;
    case eVehicle_opponent:
        car = gProgram_state.AI_vehicles.opponents[pIndex].car_spec;
        if (car != NULL) {
            name = car->driver_name;
            if (name != NULL) {
                return name;
            }
        }
        return "???";
    case eVehicle_rozzer:
        return gCop_name;
    case eVehicle_drone:
        return gDrone_name;
    case eVehicle_not_really:
        return NULL;
    default:
        return NULL;
    }
}

// FUNCTION: CARMA2_HW 0x004ae8e0
// FUNCTION: CARMA2_SW 0x004aaa50
// FUNCTION: CARMA2_CHEAT 0x004afdf0
tOpponent_spec* C2_HOOK_FASTCALL GetOpponentSpecFromCarSpec(tCar_spec* pCar_spec) {
    int i;
    tU16 car_ID;
    int car_category;

    car_ID = pCar_spec->car_ID;
    car_category = car_ID & ~0xff;
    if (car_category == eVehicle_opponent << 8) {
        for (i = 0; i < GetCarCount(eVehicle_opponent); i++) {
            if (gProgram_state.AI_vehicles.opponents[i].car_spec == pCar_spec) {
                return &gProgram_state.AI_vehicles.opponents[i];
            }
        }
    } else if (car_category == eVehicle_rozzer << 8) {
        for (i = 0; i < GetCarCount(eVehicle_rozzer); i++) {
            if (gProgram_state.AI_vehicles.cops[i].car_spec == pCar_spec) {
                return &gProgram_state.AI_vehicles.cops[i];
            }
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x004ae970
// FUNCTION: CARMA2_SW 0x004aaae0
// FUNCTION: CARMA2_CHEAT 0x004afe80
tCar_spec* C2_HOOK_FASTCALL GetCarSpecFromGlobalOppoIndex(int pIndex) {
    int i;

    for (i = 0; i < gProgram_state.AI_vehicles.number_of_opponents; i++) {
        if (gProgram_state.AI_vehicles.opponents[i].index == pIndex) {
            return gProgram_state.AI_vehicles.opponents[i].car_spec;
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x004ae9b0
// FUNCTION: CARMA2_SW 0x004aab20
// FUNCTION: CARMA2_CHEAT 0x004afec0
int C2_HOOK_FASTCALL FUN_004ae9b0(const tOpponent_spec* pOpponent_spec) {

    if (pOpponent_spec->follow_path_data.section_no >= 20000) {
        return pOpponent_spec->next_sections[pOpponent_spec->follow_path_data.section_no - 20000].direction;
    } else {
        return 1;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ae9e0
// FUNCTION: CARMA2_SW 0x004aab50
// FUNCTION: CARMA2_CHEAT 0x004afef0
int C2_HOOK_FASTCALL GetOpponentsRealSection(tOpponent_spec* pOpponent_spec, int pSection_no) {

    if (pSection_no >= 20000) {
        return pOpponent_spec->next_sections[pSection_no - 20000].section_no;
    } else if (pSection_no >= 15000) {
        return pSection_no - 15000;
    } else {
        return pSection_no;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004aea00
// FUNCTION: CARMA2_SW 0x004aab70
// FUNCTION: CARMA2_CHEAT 0x004aff10
int C2_HOOK_FASTCALL GetOpponentsFirstSection(const tOpponent_spec* pOpponent_spec) {
    if (pOpponent_spec->current_objective == eOOT_pursue_and_twat) {
        if (pOpponent_spec->pursue_car_data.state == ePCS_following_trail) {
            return pOpponent_spec->follow_path_data.section_no;
        } else if (pOpponent_spec->pursue_car_data.state == ePCS_following_line_of_sight) {
            return 10000;
        }
    }
    return 20000;
}

// FUNCTION: CARMA2_HW 0x004aea30
// FUNCTION: CARMA2_SW 0x004aaba0
// FUNCTION: CARMA2_CHEAT 0x004aff40
int C2_HOOK_FASTCALL GetOpponentsNextSection(const tOpponent_spec* pOpponent_spec, tS16 pCurrent_section) {
    if (pCurrent_section >= 20000) {
        if (pOpponent_spec->nnext_sections > pCurrent_section - 19999
                && (pOpponent_spec->cheating || gProgram_state.AI_vehicles.path_sections[pCurrent_section - 19999].type != ePST_cheat_only)) {
            return pCurrent_section + 1;
        }
        return -1;
    }
    if (pCurrent_section >= 15000) {
        int trail_section = pCurrent_section - 15000;

        if (trail_section >= pOpponent_spec->pursue_car_data.pursuee->my_trail.number_of_nodes - 2) {
            trail_section = -1;
        } else {
            trail_section += 15001;
        }
        return (tS16)trail_section;
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x004aeab0
// FUNCTION: CARMA2_SW 0x004aac20
// FUNCTION: CARMA2_CHEAT 0x004affc0
tS16 C2_HOOK_FASTCALL GetOpponentsSectionStartNode(const tOpponent_spec* pOpponent_spec, tS16 pSection) {
    tS16 section_no;
    int node_index_index;

    if (pSection >= 20000 && pOpponent_spec->nnext_sections > pSection - 20000) {
        section_no = pOpponent_spec->next_sections[pSection - 20000].section_no;
        if (pOpponent_spec->next_sections[pSection - 20000].direction) {
            node_index_index = 0;
        } else {
            node_index_index = 1;
        }
        return gProgram_state.AI_vehicles.path_sections[section_no].node_indices[node_index_index];
    }
    DoNotDprintf("BIG ERROR - GetOpponentsSectionStartNode() - section not found in next_section array for opponent %s", pOpponent_spec->car_spec->driver_name);
    PDEnterDebugger("BIG ERROR - GetOpponentsSectionStartNode()");
    return -1;
}

// FUNCTION: CARMA2_HW 0x004aeb20
// FUNCTION: CARMA2_SW 0x004aac90
// FUNCTION: CARMA2_CHEAT 0x004b0030
tS16 C2_HOOK_FASTCALL GetOpponentsSectionFinishNode(const tOpponent_spec* pOpponent_spec, tS16 pSection) {

    if (pSection >= 20000 && pOpponent_spec->nnext_sections > pSection - 20000) {
        const tRoute_section* route = &pOpponent_spec->next_sections[pSection - 20000];
        return gProgram_state.AI_vehicles.path_sections[route->section_no].node_indices[route->direction];
    }
    DoNotDprintf("BIG ERROR - GetOpponentsSectionFinishNode() - section not found in next_section array for opponent %s", pOpponent_spec->car_spec->driver_name);
    PDEnterDebugger("BIG ERROR - GetOpponentsSectionFinishNode()");
    return -1;
}

// FUNCTION: CARMA2_HW 0x004aeb90
// FUNCTION: CARMA2_SW 0x004aad00
// FUNCTION: CARMA2_CHEAT 0x004b00a0
const br_vector3* C2_HOOK_FASTCALL GetOpponentsSectionStartNodePoint(const tOpponent_spec* pOpponent_spec, tS16 pSection) {

    if (pSection >= 20000 && pOpponent_spec->nnext_sections > pSection - 20000) {
        const tRoute_section* route = &pOpponent_spec->next_sections[pSection - 20000];
        return &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[route->section_no].node_indices[route->direction == 0]].pos;
    }
    if (pSection >= 15000) {
        return &pOpponent_spec->pursue_car_data.pursuee->my_trail.trail_nodes[pSection - 15000];
    }
    if (pSection == 10000) {
        return &pOpponent_spec->pursue_car_data.direct_line_nodes[0].pos;
    }
    DoNotDprintf("BIG ERROR - GetOpponentsSectionStartNodePoint() - section not found in next_section array for opponent %s", pOpponent_spec->car_spec->driver_name);
    PDEnterDebugger("BIG ERROR - GetOpponentsSectionStartNodePoint()");
    return NULL;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004aec40
// FUNCTION: CARMA2_SW 0x004aadb0
// FUNCTION: CARMA2_CHEAT 0x004b0150
const br_vector3* C2_HOOK_FASTCALL GetOpponentsSectionFinishNodePoint(const tOpponent_spec* pOpponent_spec, tS16 pSection) {

    if (pSection >= 20000 && pOpponent_spec->nnext_sections > pSection - 20000) {
        const tRoute_section* route = &pOpponent_spec->next_sections[pSection - 20000];
        return &gProgram_state.AI_vehicles.path_nodes[(tS16)gProgram_state.AI_vehicles.path_sections[route->section_no].node_indices[route->direction]].pos;
    }
    if (pSection >= 15000) {
        return &pOpponent_spec->pursue_car_data.pursuee->my_trail.trail_nodes[pSection + 1 - 15000];
    }
    if (pSection == 10000) {
        return &pOpponent_spec->pursue_car_data.direct_line_nodes[1].pos;
    }
    DoNotDprintf("BIG ERROR - GetOpponentsSectionFinishNodePoint() - section not found in next_section array for opponent %s", pOpponent_spec->car_spec->driver_name);
    PDEnterDebugger("BIG ERROR - GetOpponentsSectionFinishNodePoint()");
    return NULL;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004aece0
// FUNCTION: CARMA2_SW 0x004aae50
// FUNCTION: CARMA2_CHEAT 0x004b01f0
float C2_HOOK_FASTCALL GetOpponentsSectionWidth(const tOpponent_spec* pOpponent_spec, tS16 pSection) {
    if (pSection >= 20000) {
        int sections = pOpponent_spec->nnext_sections;
        int s = pSection - 20000;
        if (sections > s) {
            tS16 idx = pOpponent_spec->next_sections[pSection - 20000].section_no;
            return gProgram_state.AI_vehicles.path_sections[idx].width;
        }
    }
    if (pSection >= 15000) {
        return 0.5f;
    }
    if (pSection == 10000) {
        return pOpponent_spec->pursue_car_data.direct_line_section.width;
    }
    return gProgram_state.AI_vehicles.path_sections[(tS32)pSection].width;
}

// FUNCTION: CARMA2_HW 0x004aed50
// FUNCTION: CARMA2_SW 0x004aaec0
// FUNCTION: CARMA2_CHEAT 0x004b0260
int C2_HOOK_FASTCALL GetOpponentsSectionMinSpeed(tOpponent_spec* pOpponent_spec, tS16 pSection, int pTowards_finish) {
    if (pSection >= 20000 && pOpponent_spec->nnext_sections > pSection - 20000) {
        const tRoute_section* route = &pOpponent_spec->next_sections[pSection - 20000];
        return gProgram_state.AI_vehicles.path_sections[route->section_no].min_speed[(route->direction ^ pTowards_finish) == 0];
    } else if (pSection >= 15000) {
        return 0;
    } else if (pSection == 10000) {
        return pOpponent_spec->pursue_car_data.direct_line_section.min_speed[pTowards_finish];
    }
    DoNotDprintf("WARNING - GetOpponentsSectionMinSpeed() - section not found in next_section array for opponent %s", pOpponent_spec->car_spec->driver_name);
    PDEnterDebugger("WARNING - GetOpponentsSectionMinSpeed()");
    return 0;
}

// FUNCTION: CARMA2_HW 0x004aedf0
// FUNCTION: CARMA2_SW 0x004aaf60
// FUNCTION: CARMA2_CHEAT 0x004b0300
int C2_HOOK_FASTCALL GetOpponentsSectionMaxSpeed(tOpponent_spec* pOpponent_spec, tS16 pSection, int pTowards_finish) {
    if (pSection >= 20000 && pOpponent_spec->nnext_sections > pSection - 20000) {
        const tRoute_section* route = &pOpponent_spec->next_sections[pSection - 20000];
        return gProgram_state.AI_vehicles.path_sections[route->section_no].max_speed[(route->direction ^ pTowards_finish) == 0];
    } else if (pSection >= 15000) {
        return 255;
    } else if (pSection == 10000) {
        return pOpponent_spec->pursue_car_data.direct_line_section.max_speed[pTowards_finish];
    }
    DoNotDprintf("WARNING - GetOpponentsSectionMaxSpeed() - section not found in next_section array for opponent %s", pOpponent_spec->car_spec->driver_name);
    PDEnterDebugger("WARNING - GetOpponentsSectionMaxSpeed()");
    return 255;
}

// FUNCTION: CARMA2_HW 0x004aee90
// FUNCTION: CARMA2_SW 0x004ab000
// FUNCTION: CARMA2_CHEAT 0x004b03a0
void C2_HOOK_FASTCALL InitOpponentPsyche(int pOpponent_index) {

    gOpponents[pOpponent_index].psyche.grudge_against_player = 0;
}

// FUNCTION: CARMA2_CHEAT 0x004b03c0
inline void C2_HOOK_FASTCALL ClearTwattageOccurrenceVariables(tOpponent_spec* pOpponent_spec) {

    pOpponent_spec->car_spec->big_bang = 0;
    pOpponent_spec->car_spec->scary_bang = 0;
    pOpponent_spec->car_spec->grudge_raised_recently = 0;
    pOpponent_spec->car_spec->last_person_to_hit_us = NULL;
    pOpponent_spec->car_spec->last_person_we_hit = NULL;
}

// FUNCTION: CARMA2_HW 0x004aeeb0
// FUNCTION: CARMA2_SW 0x004ab020
// FUNCTION: CARMA2_CHEAT 0x004b0410
void C2_HOOK_FASTCALL TwoCarsHitEachOther(tCar_spec* pA_car, tCar_spec* pAnother_car) {

    if (pA_car != NULL && pA_car->driver == eDriver_local_human) {
        pAnother_car->last_time_we_touched_a_player = gTime_stamp_for_this_munging;
    }
    if (pAnother_car != NULL && pAnother_car->driver == eDriver_local_human) {
        pA_car->last_time_we_touched_a_player = gTime_stamp_for_this_munging;
    }
}

// FUNCTION: CARMA2_HW 0x004aeef0
// FUNCTION: CARMA2_SW 0x004ab060
// FUNCTION: CARMA2_CHEAT 0x004b0450
void C2_HOOK_FASTCALL RecordOpponentTwattageOccurrence(tCar_spec* pTwatter, tCar_spec* pTwattee) {
    int bangness;
    int twatter_index;
    int twattee_index;
    int grudginess_caused_by_damage;
    int new_grudge_value;
    float damage;
    tOpponent_spec* twattee_opponent_spec;
    tOpponent_spec* twatter_opponent_spec;

    if ((pTwatter == NULL || pTwatter->driver != eDriver_oppo) && (pTwattee == NULL || pTwattee->driver != eDriver_oppo)) {
        return;
    }
    damage = pTwattee->damage_magnitude_accumulator;
    bangness = (int)MIN(100.0, sqrt(damage * 300000.0));
    grudginess_caused_by_damage = bangness / 10 + 50 * CAR_SPEC_IS_ROZZER(pTwattee);
    DoNotDprintf("Frame %0.6d: %s hit %s, damage %f, bangness %d, gBig_bang %d, grudginess %d",
        gAcme_frame_count,
        pTwatter->driver_name,
        pTwattee->driver_name,
        damage,
        bangness,
        gBig_bang,
        grudginess_caused_by_damage);
    if (bangness < 5) {
        return;
    }
    pTwatter->last_collision_time = gTime_stamp_for_this_munging;
    pTwatter->last_person_we_hit = pTwattee;
    pTwattee->last_collision_time = gTime_stamp_for_this_munging;
    pTwattee->last_person_to_hit_us = pTwatter;
    pTwattee->grudge_raised_recently = 1;
    if (bangness >= gBig_bang || CAR_SPEC_IS_ROZZER(pTwattee)) {
        pTwattee->big_bang = 1;
    }
    if (bangness >= 80) {
        pTwattee->scary_bang = 1;
    }
    if (pTwatter != NULL && pTwatter->driver == eDriver_local_human) {
        twattee_opponent_spec = GetOpponentSpecFromCarSpec(pTwattee);
        if (pTwattee->scary_bang && gOpponents[twattee_opponent_spec->index].strength_rating < 5) {
            StunTheBugger(twattee_opponent_spec, 30 * MIN(100, bangness) + 1000);
        }
        twattee_index = twattee_opponent_spec->index;
        new_grudge_value = grudginess_caused_by_damage + gOpponents[twattee_index].psyche.grudge_against_player;
        if (new_grudge_value > 100) {
            new_grudge_value = 100;
        }
        gOpponents[twattee_index].psyche.grudge_against_player = new_grudge_value;
    } else if (pTwattee != NULL && pTwattee->driver == eDriver_local_human) {
        twatter_opponent_spec = GetOpponentSpecFromCarSpec(pTwatter);
        if (twatter_opponent_spec->current_objective == eOOT_pursue_and_twat && twatter_opponent_spec->pursue_car_data.pursuee == pTwattee) {
            twatter_opponent_spec->pursue_car_data.time_last_twatted_em = gTime_stamp_for_this_munging;
        }
        twatter_index = twatter_opponent_spec->index;
        new_grudge_value = gOpponents[twatter_index].psyche.grudge_against_player - (twatter_opponent_spec->current_objective == eOOT_pursue_and_twat ? 0 : 2 * grudginess_caused_by_damage);
        if (new_grudge_value < 0) {
            new_grudge_value = 0;
        }
        gOpponents[twatter_index].psyche.grudge_against_player = new_grudge_value;
    } else {
        twatter_opponent_spec = GetOpponentSpecFromCarSpec(pTwatter);
        twattee_opponent_spec = GetOpponentSpecFromCarSpec(pTwattee);
        if (pTwattee->scary_bang && gOpponents[twattee_opponent_spec->index].strength_rating < 5) {
            StunTheBugger(twattee_opponent_spec, 30 * bangness + 1000);
        }
        twatter_index = twatter_opponent_spec->index;
        twattee_index = twattee_opponent_spec->index;
        if (twatter_opponent_spec->current_objective == eOOT_pursue_and_twat && twatter_opponent_spec->pursue_car_data.pursuee == pTwattee) {
            twatter_opponent_spec->pursue_car_data.time_last_twatted_em = gTime_stamp_for_this_munging;
        }
        if (CAR_SPEC_IS_OPPONENT(pTwatter) && CAR_SPEC_IS_ROZZER(pTwattee)) {
            new_grudge_value = grudginess_caused_by_damage + gOpponents[twattee_index].psyche.grudge_against_player;
            if (new_grudge_value > 100) {
                new_grudge_value = 100;
            }
            gOpponents[twattee_index].psyche.grudge_against_player = new_grudge_value;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004af490
// FUNCTION: CARMA2_SW 0x004ab600
void C2_HOOK_FASTCALL FUN_004af490(void) {
}

// FUNCTION: CARMA2_HW 0x004af4a0
// FUNCTION: CARMA2_SW 0x004ab610
void C2_HOOK_FASTCALL FUN_004af4a0(void) {
}

// FUNCTION: CARMA2_HW 0x004af4b0
// FUNCTION: CARMA2_SW 0x004ab620
void C2_HOOK_FASTCALL FUN_004af4b0(void) {
}

// FUNCTION: CARMA2_HW 0x004af4c0
// FUNCTION: CARMA2_SW 0x004ab630
void C2_HOOK_FASTCALL FUN_004af4c0(void) {
}

// FUNCTION: CARMA2_HW 0x004af4d0
// FUNCTION: CARMA2_SW 0x004ab640
void C2_HOOK_FASTCALL FUN_004af4d0(void) {
}

// FUNCTION: CARMA2_HW 0x004af4e0
// FUNCTION: CARMA2_SW 0x004ab650
void C2_HOOK_FASTCALL FUN_004af4e0(void) {
}

// FUNCTION: CARMA2_HW 0x004af4f0
// FUNCTION: CARMA2_SW 0x004ab660
void C2_HOOK_FASTCALL FUN_004af4f0(void) {
}

// FUNCTION: CARMA2_HW 0x004af500
// FUNCTION: CARMA2_SW 0x004ab670
void C2_HOOK_FASTCALL FUN_004af500(void) {
}

// FUNCTION: CARMA2_HW 0x004af510
// FUNCTION: CARMA2_SW 0x004ab680
void C2_HOOK_FASTCALL FUN_004af510(void) {
}

// FUNCTION: CARMA2_HW 0x004af520
// FUNCTION: CARMA2_SW 0x004ab690
void C2_HOOK_FASTCALL FUN_004af520(void) {
}

// FUNCTION: CARMA2_HW 0x004af530
// FUNCTION: CARMA2_SW 0x004ab6a0
void C2_HOOK_FASTCALL FUN_004af530(void) {
}

// FUNCTION: CARMA2_HW 0x004af540
// FUNCTION: CARMA2_SW 0x004ab6b0
void C2_HOOK_FASTCALL FUN_004af540(void) {
}

// FUNCTION: CARMA2_HW 0x004af550
// FUNCTION: CARMA2_SW 0x004ab6c0
void C2_HOOK_FASTCALL FUN_004af550(void) {
}

// FUNCTION: CARMA2_HW 0x004af560
// FUNCTION: CARMA2_SW 0x004ab6d0
void C2_HOOK_FASTCALL FUN_004af560(void) {
}

// FUNCTION: CARMA2_HW 0x004af570
// FUNCTION: CARMA2_SW 0x004ab6e0
void C2_HOOK_FASTCALL FUN_004af570(void) {
}

// FUNCTION: CARMA2_HW 0x004af580
// FUNCTION: CARMA2_SW 0x004ab6f0
void C2_HOOK_FASTCALL FUN_004af580(void) {
}

// FUNCTION: CARMA2_HW 0x004af590
// FUNCTION: CARMA2_SW 0x004ab700
void C2_HOOK_FASTCALL FUN_004af590(void) {
}

// FUNCTION: CARMA2_HW 0x004af5a0
// FUNCTION: CARMA2_SW 0x004ab710
void C2_HOOK_FASTCALL FUN_004af5a0(void) {
}

// FUNCTION: CARMA2_HW 0x004af5b0
// FUNCTION: CARMA2_SW 0x004ab720
void C2_HOOK_FASTCALL FUN_004af5b0(void) {
}

// FUNCTION: CARMA2_HW 0x004af5c0
// FUNCTION: CARMA2_SW 0x004ab730
void C2_HOOK_FASTCALL FUN_004af5c0(void) {
}

// FUNCTION: CARMA2_HW 0x004af5d0
// FUNCTION: CARMA2_SW 0x004ab740
void C2_HOOK_FASTCALL FUN_004af5d0(void) {
}

// FUNCTION: CARMA2_HW 0x004af5e0
// FUNCTION: CARMA2_SW 0x004ab750
void C2_HOOK_FASTCALL FUN_004af5e0(void) {
}

// FUNCTION: CARMA2_HW 0x004af5f0
// FUNCTION: CARMA2_SW 0x004ab760
void C2_HOOK_FASTCALL FUN_004af5f0(void) {
}

// FUNCTION: CARMA2_HW 0x004af600
// FUNCTION: CARMA2_SW 0x004ab770
void C2_HOOK_FASTCALL FUN_004af600(void) {
}

// FUNCTION: CARMA2_HW 0x004af610
// FUNCTION: CARMA2_SW 0x004ab780
void C2_HOOK_FASTCALL FUN_004af610(void) {
}

// FUNCTION: CARMA2_HW 0x004af620
// FUNCTION: CARMA2_SW 0x004ab790
void C2_HOOK_FASTCALL FUN_004af620(void) {
}

// FUNCTION: CARMA2_HW 0x004af630
// FUNCTION: CARMA2_SW 0x004ab7a0
// FUNCTION: CARMA2_CHEAT 0x004b4f00
void C2_HOOK_FASTCALL FUN_004af630(void) {
}

// FUNCTION: CARMA2_HW 0x004af640
// FUNCTION: CARMA2_SW 0x004ab7b0
// FUNCTION: CARMA2_CHEAT 0x004b4f10
tOpponent_Status C2_HOOK_FASTCALL GetOpponentMood(tCar_spec* pCar_spec) {
    tOpponent_spec* opponent_spec;

    opponent_spec = GetOpponentSpecFromCarSpec(pCar_spec);
    if (pCar_spec->knackered) {
        return eOpponent_status_Wasted;
    } else if (gCountdown) {
        return eOpponent_status_On_grid;
    } else if (gTime_stamp_for_this_munging < opponent_spec->stun_time_ends) {
        return eOpponent_status_Stunned;
    } else if (opponent_spec->follow_path_data.struggle_time != 0 && opponent_spec->current_objective != eOOT_get_near_player) {
        return eOpponent_status_Confused;
    }
    switch (opponent_spec->current_objective) {
    case eOOT_complete_race:
        return eOpponent_status_Racing;
    case eOOT_pursue_and_twat:
        return eOpponent_status_Trying_to_kill_you;
    case eOOT_run_away:
        return eOpponent_status_Running_away;
    case eOOT_frozen:
        return eOpponent_status_Frozen;
    default:
        return eOpponent_status_Trying_to_get_to_you;
    }
}

// FUNCTION: CARMA2_HW 0x004af770
// FUNCTION: CARMA2_SW 0x004ab8e0
// FUNCTION: CARMA2_CHEAT 0x004b5040
void C2_HOOK_FASTCALL FUN_004af770(void) {
}

// FUNCTION: CARMA2_HW 0x004af780
// FUNCTION: CARMA2_SW 0x004ab8f0
// FUNCTION: CARMA2_CHEAT 0x004b5050
int C2_HOOK_FASTCALL FUN_004af780(char* pBuffer) {
    const char* action;
    int braking;

    if (gProgram_state.AI_vehicles.opponents[0].follow_path_data.cheating) {
        sprintf(pBuffer, "%s: Cheating %d (%d)",
            gProgram_state.AI_vehicles.opponents[0].car_spec->driver_name,
            gProgram_state.AI_vehicles.opponents[0].follow_path_data.section_no,
            GetOpponentsRealSection(&gProgram_state.AI_vehicles.opponents[0], gProgram_state.AI_vehicles.opponents[0].follow_path_data.section_no));
    } else if (gProgram_state.AI_vehicles.opponents[0].follow_path_data.struggle_time != 0) {
        braking = 0;
        if (gTime_stamp_for_this_munging > (float)(gProgram_state.AI_vehicles.opponents[0].follow_path_data.struggle_time + 2000)
                + 750 * (gProgram_state.AI_vehicles.opponents[0].follow_path_data.number_of_struggles - 1)
                - gProgram_state.AI_vehicles.opponents[0].car_spec->collision_info->M * -15.0f) {
            braking = 1;
        }
        if (braking) {
            action = "braking";
        } else {
            action = "reversing";
        }
        sprintf(pBuffer, "%s: Physics Struggling %d (%d) %s:%d",
            gProgram_state.AI_vehicles.opponents[0].car_spec->driver_name,
            gProgram_state.AI_vehicles.opponents[0].follow_path_data.section_no,
            GetOpponentsRealSection(&gProgram_state.AI_vehicles.opponents[0], gProgram_state.AI_vehicles.opponents[0].follow_path_data.section_no),
            action,
            gProgram_state.AI_vehicles.opponents[0].follow_path_data.number_of_struggles);
    } else {
#ifdef REC2_FIX_BUGS
        sprintf(pBuffer, "%s: Physics %d (%d)",
            gProgram_state.AI_vehicles.opponents[0].car_spec->driver_name,
            gProgram_state.AI_vehicles.opponents[0].follow_path_data.section_no,
            GetOpponentsRealSection(&gProgram_state.AI_vehicles.opponents[0], gProgram_state.AI_vehicles.opponents[0].follow_path_data.section_no));
#else
#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat"
#endif
        sprintf(pBuffer, "%s: Physics %d (%d)",
            gProgram_state.AI_vehicles.opponents[0].car_spec->driver_name,
            gProgram_state.AI_vehicles.opponents[0].follow_path_data.section_no);
#ifdef __GNUC__
#pragma GCC diagnostic pop
#endif
#endif
    }
    return 0;
}
