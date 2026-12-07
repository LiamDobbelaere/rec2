/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "07-structur.h"

#include "01-network.h"
#include "04-netgame.h"
#include "13-crush1.h"
#include "15-displays.h"
#include "18b-graphics2.h"
#include "30-opponent.h"
#include "34-finteray.h"
#include "38-flicplay.h"
#include "41-utility.h"
#include "43-pratcam.h"
#include "53-controls.h"
#include "66-tintedpoly.h"
#include "69-sound.h"
#include "globvars.h"
#include "globvrpb.h"
#include "c2_stdio.h"

// GLOBAL: CARMA2_HW 0x00655e48
// GLOBAL: CARMA2_SW 0x00650d30
// GLOBAL: CARMA2_CHEAT 0x0065c6d0
int gHud_tinted1 = -1;

// GLOBAL: CARMA2_HW 0x00655e4c
// GLOBAL: CARMA2_SW 0x00650d34
// GLOBAL: CARMA2_CHEAT 0x0065c6d4
int gHud_tinted2 = -1;

#ifdef REC2_HW
// GLOBAL: CARMA2_HW 0x00655e50
// GLOBAL: CARMA2_CHEAT 0x0065c6d8
int gHud_tinted3 = -1;
#endif

// GLOBAL: CARMA2_HW 0x00762140
// GLOBAL: CARMA2_SW 0x007586a0
// GLOBAL: CARMA2_CHEAT 0x007697e0
int gCredits_checkpoint[3];

// GLOBAL: CARMA2_HW 0x006aaa34
// GLOBAL: CARMA2_SW 0x006a4484
// GLOBAL: CARMA2_CHEAT 0x006b25ac
tU32 gLast_checkpoint_time;

// GLOBAL: CARMA2_HW 0x006aaa38
// GLOBAL: CARMA2_SW 0x006a4488
// GLOBAL: CARMA2_CHEAT 0x006b25b0
int gHud_tinted1_visible;

// GLOBAL: CARMA2_HW 0x006aaa3c
// GLOBAL: CARMA2_SW 0x006a448c
// GLOBAL: CARMA2_CHEAT 0x006b25b4
int gHud_tinted2_visible;

// GLOBAL: CARMA2_HW 0x00660cdc
// GLOBAL: CARMA2_SW 0x0065b650
// GLOBAL: CARMA2_CHEAT 0x00668524
int gLast_wrong_checkpoint = -1;

// FUNCTION: CARMA2_HW 0x00503050
// FUNCTION: CARMA2_SW 0x004fe9a0
// FUNCTION: CARMA2_CHEAT 0x00508cf0
int C2_HOOK_FASTCALL NumberOfOpponentsLeft(void) {
    int result;
    int count;
    int i;
    tCar_spec* car_spec;

    result = 0;
    count = GetCarCount(eVehicle_opponent);
    for (i = 0; i < count; i++) {
        car_spec = GetCarSpec(eVehicle_opponent, i);

        if (!car_spec->knackered && (gCurrent_race.race_spec->race_type == kRaceType_Carma1 || (gCurrent_race.race_spec->race_type == kRaceType_Cars && car_spec->is_race_goal))) {
            result += 1;
        }
    }
    return result;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x005030b0
// FUNCTION: CARMA2_SW 0x004fea00
// FUNCTION: CARMA2_CHEAT 0x00508d50
void C2_HOOK_FASTCALL RaceCompleted(tRace_over_reason pReason) {

    if (!gRace_finished) {
        if (gNet_mode == eNet_mode_host && pReason < eRace_over_8) {
            NetFinishRace(gCurrent_net_game, pReason);
        }
        if (pReason == eRace_over_out_of_time || pReason == eRace_over_7) {
            ChangeAmbientPratcam(35);
        } else if (pReason < eRace_over_abandoned) {
            ChangeAmbientPratcam(34);
        }
        gRace_over_reason = pReason;
        if (gMap_view == 2) {
            ToggleMap();
        }
        switch (gRace_over_reason) {
        case eRace_over_8:
            ChangeAmbientPratcam(34);
            DoFancyHeadup(29);
            break;
        case eRace_over_9:
            ChangeAmbientPratcam(36);
            DoFancyHeadup(26);
            break;
        case eRace_over_out_of_time:
            ChangeAmbientPratcam(35);
            if (gCurrent_race.race_spec->is_boundary) {
                DoFancyHeadup(33);
            } else {
                DoFancyHeadup(22);
            }
            DRS3StartSound(gPedestrians_outlet, eSoundId_OutOfTime2);
            break;
        case eRace_over_7:
            ChangeAmbientPratcam(35);
            DoFancyHeadup(35);
            break;
        case eRace_over_0:
        case eRace_over_1:
        case eRace_over_2:
        case eRace_over_3:
            ChangeAmbientPratcam(34);
            if (gCurrent_race.race_spec->is_boundary) {
                DoFancyHeadup(34);
            } else {
                DoFancyHeadup(23);
            }
            DRS3StartSound(gPedestrians_outlet, eSoundId_RaceComplete);
            break;
        case eRace_over_abandoned:
            if (gNet_mode == eNet_mode_client) {
                gHost_abandon_game = 1;
                NetFullScreenMessage(eMiscString_host_abandoned_race, 0);
            }
            break;
        case eRace_over_6:
            ChangeAmbientPratcam(36);
            if (gCurrent_race.race_spec->is_boundary) {
                DoFancyHeadup(33);
            } else {
                DoFancyHeadup(24);
            }
            break;
        default:
            break;
        }
        if (gNet_mode != eNet_mode_none) {
            gRace_finished = 8000;
        } else {
            gRace_finished = 10000;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00503270
// FUNCTION: CARMA2_SW 0x004febc0
// FUNCTION: CARMA2_CHEAT 0x00508f10
void C2_HOOK_FASTCALL Checkpoint(int pCheckpoint_index, int pDo_sound) {
    (void)pCheckpoint_index;

    PratcamEvent(33);
    DoFancyHeadup(21);
    if (pDo_sound) {
        DRS3StartSound(gPedestrians_outlet, eSoundId_Checkpoint);
    }
}

// FUNCTION: CARMA2_HW 0x005032a0
// FUNCTION: CARMA2_SW 0x004febf0
// FUNCTION: CARMA2_CHEAT 0x00508f40
void C2_HOOK_FASTCALL IncrementCheckpoint(void) {
    int done_voice;

    done_voice = 0;
    if (gRace_finished) {
        return;
    }
    if (gCurrent_race.race_spec->race_type != kRaceType_Carma1
            && gCurrent_race.race_spec->race_type != kRaceType_Checkpoints) {
        return;
    }
    gLast_checkpoint_time = GetTotalTime();
    if (gCheckpoint >= gCheckpoint_count) {
        gCheckpoint = 1;
        if (gLap++ >= gTotal_laps) {
            gLap = gTotal_laps;
            gCheckpoint = gCheckpoint_count;
            RaceCompleted(eRace_over_0);
        } else if (gLap == gTotal_laps) {
            PratcamEvent(33);
            NewTextHeadupSlot(4, 0, 1000, -4, GetMiscString(eMiscString_final_lap));
            DRS3StartSound(gPedestrians_outlet, eSoundId_FinalLap);
            done_voice = 1;
        }
    } else {
        gCheckpoint += 1;
    }
    if (!gRace_finished) {
        PratcamEvent(33);
        DoFancyHeadup(21);
        if (!done_voice) {
            DRS3StartSound(gPedestrians_outlet, eSoundId_Checkpoint);
        }
        if (gCredits_checkpoint[gProgram_state.skill_level] != 0) {
            EarnCredits(gCredits_checkpoint[gProgram_state.skill_level]);
        }
    }
}

// FUNCTION: CARMA2_HW 0x005033b0
// FUNCTION: CARMA2_SW 0x004fed00
// FUNCTION: CARMA2_CHEAT 0x00509050
void C2_HOOK_FASTCALL IncrementLap(void) {
    int i;

    for (i = gCheckpoint; i <= gCheckpoint_count; i++) {
        IncrementCheckpoint();
    }
}

inline int C2_HOOK_FASTCALL RayHitFace(br_vector3* pV0, br_vector3* pV1, br_vector3* pV2, br_vector3* pNormal, br_vector3* pStart, br_vector3* pDir) {
    tFace_ref the_face;
    br_scalar rt;
    br_vector3 rp;

    the_face.material = NULL;
    the_face.v[0] = *pV0;
    the_face.v[1] = *pV1;
    the_face.v[2] = *pV2;
    the_face.normal = *pNormal;
    CheckSingleFace(&the_face, pStart, pDir, &the_face.normal, &rt, &rp);
    return rt >= 0.0f && rt <= 1.0f;
}

// FUNCTION: CARMA2_HW 0x005033e0
// FUNCTION: CARMA2_SW 0x004fed30
// FUNCTION: CARMA2_CHEAT 0x00509080
void C2_HOOK_FASTCALL WrongCheckpoint(int pCheckpoint_index) {
    int next_checkpoint;

    if (gRace_finished) {
        return;
    }
    if (gCurrent_race.race_spec->race_type != kRaceType_Carma1
            && gCurrent_race.race_spec->race_type != kRaceType_Checkpoints) {
        return;
    }
    if ((gLast_wrong_checkpoint == pCheckpoint_index && GetTotalTime() - gLast_checkpoint_time > 20000)
            || (gLast_wrong_checkpoint != pCheckpoint_index && GetTotalTime() - gLast_checkpoint_time > 2000)) {
        if (gNet_mode == eNet_mode_none) {
            next_checkpoint = pCheckpoint_index + 2;
            if (next_checkpoint > gCurrent_race.check_point_count) {
                if (gLap == 1) {
                    next_checkpoint = -1;
                } else {
                    next_checkpoint = 1;
                }
            }
            if (next_checkpoint == gCheckpoint) {
                return;
            }
        }
        NewTextHeadupSlot(4, 0, 1000, -4, GetMiscString(eMiscString_wrong_checkpoint));
        DRS3StartSound(gPedestrians_outlet, eSoundId_WrongCheckpoint);
        gLast_checkpoint_time = GetTotalTime();
        gLast_wrong_checkpoint = pCheckpoint_index;
    }
}

// FUNCTION: CARMA2_HW 0x005034b0
// FUNCTION: CARMA2_SW 0x004fee00
// FUNCTION: CARMA2_CHEAT 0x00509150
void C2_HOOK_FASTCALL CheckCheckpoints(void) {
    tCar_spec* car;
    br_vector3 orig;
    br_vector3 dir;
    int i;
    int j;
    int cat;
    int car_count;
    int car_index;
    tNet_game_player_info* net_player;

    if (gNet_mode == eNet_mode_client) {
        return;
    }
    if (gNet_mode == eNet_mode_host
            && gCurrent_net_game->type != eNet_game_type_5
            && gCurrent_net_game->type != eNet_game_type_checkpoint
            && gCurrent_net_game->type != eNet_game_type_4) {
        return;
    }
    for (cat = eVehicle_self; cat <= gNet_mode; cat++) {
        if (cat == eVehicle_self) {
            car_count = 1;
        } else {
            car_count = GetCarCount(cat);
        }
        for (car_index = 0; car_index < car_count; car_index++) {
            if (cat == eVehicle_self) {
                car = &gProgram_state.current_car;
            } else {
                car = GetCarSpec(cat, car_index);
            }
            orig = *(br_vector3*)car->old_frame_mat.m[3];
            BrVector3Sub(&dir, &car->car_master_actor->t.t.translate.t, &orig);
            for (i = 0; i < gCurrent_race.check_point_count; i++) {
                for (j = 0; j < gCurrent_race.checkpoints[i].count_quads; j++) {
                    if (RayHitFace(&gCurrent_race.checkpoints[i].quads[j].points[0],
                            &gCurrent_race.checkpoints[i].quads[j].points[1],
                            &gCurrent_race.checkpoints[i].quads[j].points[2],
                            &gCurrent_race.checkpoints[i].normals[j],
                            &orig, &dir)
                        || RayHitFace(&gCurrent_race.checkpoints[i].quads[j].points[0],
                            &gCurrent_race.checkpoints[i].quads[j].points[2],
                            &gCurrent_race.checkpoints[i].quads[j].points[3],
                            &gCurrent_race.checkpoints[i].normals[j],
                            &orig, &dir)) {
                        if (gNet_mode != eNet_mode_none) {
                            net_player = NetPlayerFromCar(car);
                            if (gCurrent_net_game->type == eNet_game_type_checkpoint) {
                                if (net_player->score2 & (1 << i)) {
                                    net_player->score2 &= ~(1 << i);
                                    SendGameplay(net_player->ID, eNet_gameplay_checkpoint, i, 0, 0, 0);
                                } else {
                                    SendGameplay(net_player->ID, eNet_gameplay_wrong_checkpoint, i, 0, 0, 0);
                                }
                            } else if (gCurrent_net_game->type == eNet_game_type_5) {
                                if (net_player->score2 % gCurrent_race.check_point_count == i) {
                                    net_player->score2++;
                                    SendGameplay(net_player->ID, eNet_gameplay_checkpoint, i, 0, 0, 0);
                                    gLast_checkpoint_time = GetTotalTime();
                                    if (net_player->score2 >= gCurrent_net_game->options.starting_target * gCurrent_race.check_point_count) {
                                        DeclareWinner(net_player - gNet_players);
                                    }
                                } else {
                                    SendGameplay(net_player->ID, eNet_gameplay_wrong_checkpoint, i, 0, 0, 0);
                                }
                            } else {
                                if (net_player->score2 % gCurrent_race.check_point_count == i) {
                                    net_player->score2++;
                                    SendGameplay(net_player->ID, eNet_gameplay_checkpoint, i, 0, 0, 0);
                                } else {
                                    SendGameplay(net_player->ID, eNet_gameplay_wrong_checkpoint, i, 0, 0, 0);
                                }
                            }
                        } else {
                            if (i + 1 == gCheckpoint) {
                                IncrementCheckpoint();
                            } else {
                                WrongCheckpoint(i);
                            }
                        }
                        break;
                    }
                }
            }
            car->old_frame_mat = car->car_master_actor->t.t.mat;
        }
    }
}

// FUNCTION: CARMA2_HW 0x005039b0
// FUNCTION: CARMA2_SW 0x004ff300
// FUNCTION: CARMA2_CHEAT 0x00509650
void C2_HOOK_FASTCALL TotalRepair(void) {

    TotallyRepairCar();
    NewTextHeadupSlot(4, 0, 1000, -4, GetMiscString(eMiscString_instant_repair));
}

// DoLogos

// DoProgOpeningAnimation

// DoProgramDemo

// FUNCTION: CARMA2_HW 0x00503b00
// FUNCTION: CARMA2_SW 0x004ff450
// FUNCTION: CARMA2_CHEAT 0x005097a0
int C2_HOOK_FASTCALL ChooseOpponent(int pNastiness) {
    int i;
    int count;
    int temp_array[40];

    while (1) {
        count = 0;
        for (i = 0; i < gNumber_of_racers; i++) {
            if ((pNastiness == 0 || gOpponents[i].strength_rating == pNastiness)
                && gProgram_state.current_car_index != i
                && !gOpponents[i].picked
                && gOpponents[i].strength_rating <= 5
                && gOpponents[i].strength_rating >= 1) {
                temp_array[count++] = i;
            }
        }
        if (count != 0) {
            break;
        }
        if (pNastiness < 5) {
            pNastiness++;
        } else {
            pNastiness = 0;
        }
    }
    i = temp_array[IRandomBetween(0, count - 1)];
    gOpponents[i].picked = 1;
    return i;
}

// FUNCTION: CARMA2_HW 0x005039e0
// FUNCTION: CARMA2_SW 0x004ff330
// FUNCTION: CARMA2_CHEAT 0x00509680
void C2_HOOK_FASTCALL SelectOpponents(tRace_info* pRace_info) {
    int i;

    if (gNet_mode == eNet_mode_none) {
        pRace_info->number_of_racers = pRace_info->race_spec->count_explicit_opponents;
        for (i = 0; i < gNumber_of_racers; i++) {
            gOpponents[i].picked = 0;
        }
        for (i = 0; i < pRace_info->race_spec->count_explicit_opponents; i++) {
            if (pRace_info->race_spec->explicit_opponents[i] >= 0) {
                gOpponents[pRace_info->race_spec->explicit_opponents[i]].picked = 1;
                pRace_info->opponent_list[i].index = pRace_info->race_spec->explicit_opponents[i];
                pRace_info->opponent_list[i].ranking = -(i + 1);
            }
        }
        for (i = 0; i < pRace_info->race_spec->count_explicit_opponents; i++) {
            if (pRace_info->race_spec->explicit_opponents[i] < 0) {
                pRace_info->opponent_list[i].index = ChooseOpponent(-pRace_info->race_spec->explicit_opponents[i]);
                pRace_info->opponent_list[i].ranking = IRandomBetween(0, 99);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x00503ba0
// FUNCTION: CARMA2_SW 0x004ff4f0
// FUNCTION: CARMA2_CHEAT 0x00509840
int C2_HOOK_FASTCALL PickNetRace(int pCurrent_race, tNet_sequence_type pNet_race_sequence) {
    int i;
    int new_index;
    int races_count;
    int most_seldom_seen;
    int races_to_pick_from[50];

    if (pNet_race_sequence == eNet_sequence_sequential) {
        pCurrent_race++;
        if (pCurrent_race >= gNumber_of_races) {
            pCurrent_race = 0;
        }
        return pCurrent_race;
    } else {
        most_seldom_seen = 10000;
        for (i = 0; i < gNumber_of_races; i++) {
            if (gRace_list[i].count_opponents < most_seldom_seen) {
                most_seldom_seen = gRace_list[i].count_opponents;
            }
        }
        races_count = 0;
        for (i = 0; i < gNumber_of_races; i++) {
            if (gRace_list[i].count_opponents == most_seldom_seen && i != pCurrent_race) {
                races_to_pick_from[races_count] = i;
                races_count++;
            }
        }
        new_index = races_to_pick_from[IRandomBetween(0, races_count - 1)];
        gRace_list[new_index].count_opponents++;
        return new_index;
    }
}

// SwapNetCarsLoad

// SwapNetCarsDispose

// DoGame

// InitialiseProgramState

// STUB: CARMA2_HW 0x00503c50
// STUB: CARMA2_SW 0x004ff5a0
// STUB: CARMA2_CHEAT 0x005098f0
void C2_HOOK_FASTCALL DoProgram(void) {
    NOT_IMPLEMENTED();
}

// FUNCTION: CARMA2_HW 0x00504170
// FUNCTION: CARMA2_SW 0x004ffac0
// FUNCTION: CARMA2_CHEAT 0x00509e10
void C2_HOOK_FASTCALL JumpTheStart(void) {
    char s[256];

    if (gNet_mode != eNet_mode_none && gProgram_state.credits < gJump_start_fine[gProgram_state.skill_level]) {
        return;
    }
    WakeUpOpponentsToTheFactThatTheStartHasBeenJumped(gCountdown);
    gCountdown = 0;
    DRS3StopOutletSound(gPedestrians_outlet);
    DRS3StartSound(gPedestrians_outlet, eSoundId_HeyYou);
    SpendCredits(gJump_start_fine[gProgram_state.skill_level]);
    sprintf(s, "%s %d %s", GetMiscString(eMiscString_bad_boy), gJump_start_fine[gProgram_state.skill_level], GetMiscString(eMiscString_credit_fine));
    NewTextHeadupSlot(4, 0, 1000, -4, s);
}

// FUNCTION: CARMA2_HW 0x00504230
// FUNCTION: CARMA2_SW 0x004ffb80
// FUNCTION: CARMA2_CHEAT 0x00509ed0
void C2_HOOK_FASTCALL GoingToInterfaceFromRace(void) {

    gInterface_within_race_mode = 1;
    gHud_tinted1_visible = !!TintedPolyIsOn(gHud_tinted1);
    gHud_tinted2_visible = !!TintedPolyIsOn(gHud_tinted2);
    TurnTintedPolyOff(gHud_tinted1);
    TurnTintedPolyOff(gHud_tinted2);
    PlayFlicsFromDisk();
    if (gNet_mode == eNet_mode_host) {
        SendGameplayToAllPlayers(eNet_gameplay_host_paused, 0, 0, 0, 0);
    }
}

// FUNCTION: CARMA2_HW 0x005042a0
// FUNCTION: CARMA2_SW 0x004ffbf0
// FUNCTION: CARMA2_CHEAT 0x00509f40
void C2_HOOK_FASTCALL GoingBackToRaceFromInterface(void) {

    gInterface_within_race_mode = 0;
    if (gHud_tinted1_visible) {
        TurnTintedPolyOn(gHud_tinted1);
    }
    if (gHud_tinted2_visible) {
        TurnTintedPolyOn(gHud_tinted2);
    }
    SwitchToLoresMode();
    if (gNet_mode == eNet_mode_host) {
        SendGameplayToAllPlayers(eNet_gameplay_host_unpaused, 0, 0, 0, 0);
    }
}

