/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "21-mainloop.h"

#include "16-graphics1.h"
#include "41-utility.h"
#include "42-input.h"
#include "69-sound.h"
#include "globvars.h"
#include "globvrpb.h"
#include "platform.h"
#include "rec2_macros.h"
#include <stdlib.h>

#ifdef REC2_MATCHING
#include <windows.h>

extern SYSTEM_INFO gSystem_info;
extern DWORD gPD_page_size;
#endif

// GLOBAL: CARMA2_HW 0x0068c814
// GLOBAL: CARMA2_SW 0x00686868
// GLOBAL: CARMA2_CHEAT 0x006940b4
tU32 gOld_camera_time;

// GLOBAL: CARMA2_CHEAT 0x006940bc
int gInfo_mode;

// GLOBAL: CARMA2_HW 0x0068c820
// GLOBAL: CARMA2_SW 0x00686874
// GLOBAL: CARMA2_CHEAT 0x006940c0
tU32 gActual_last_tick_count;

// GLOBAL: CARMA2_HW 0x0068c824
// GLOBAL: CARMA2_SW 0x00686878
// GLOBAL: CARMA2_CHEAT 0x006940c4
tU32 gAverage_frame_period;

// GLOBAL: CARMA2_HW 0x00761ef0
// GLOBAL: CARMA2_SW 0x00758450
// GLOBAL: CARMA2_CHEAT 0x00769590
int gCredits_per_second_time_bonus[3];  /* FIXME: rename to gPoints_per_second */

// GLOBAL: CARMA2_HW 0x0074b740
// GLOBAL: CARMA2_SW 0x00741e00
// GLOBAL: CARMA2_CHEAT 0x00752de0
int gAuto_increase_credits_dt[3];

// GLOBAL: CARMA2_HW 0x0074b720
// GLOBAL: CARMA2_SW 0x00741de0
// GLOBAL: CARMA2_CHEAT 0x00752dc0
tU32 gNet_auto_increase_credits_dt[8];

// GLOBAL: CARMA2_HW 0x0074abf0
// GLOBAL: CARMA2_SW 0x0074129c
// GLOBAL: CARMA2_CHEAT 0x00752290
tU32 gCamera_period;

// GLOBAL: CARMA2_HW 0x007447d4
// GLOBAL: CARMA2_SW 0x0073b294
// GLOBAL: CARMA2_CHEAT 0x0074be74
int gPed_count;

// GLOBAL: CARMA2_HW 0x0068c748
// GLOBAL: CARMA2_SW 0x00686798
// GLOBAL: CARMA2_CHEAT 0x00693fe8
int gQueued_wasted_messages[5] = { 0 };

// GLOBAL: CARMA2_HW 0x0068c75c
// GLOBAL: CARMA2_SW 0x006867ac
// GLOBAL: CARMA2_CHEAT 0x00693ffc
int gCompletion_bonus_post_race = 0;

// GLOBAL: CARMA2_HW 0x0068c760
// GLOBAL: CARMA2_SW 0x006867b0
// GLOBAL: CARMA2_CHEAT 0x00694000
int gQueued_wasted_messages_count;

// GLOBAL: CARMA2_HW 0x0068c77c
// GLOBAL: CARMA2_SW 0x006867d0
// GLOBAL: CARMA2_CHEAT 0x0069401c
tU32 gLast_wasted_message_start;

#ifdef REC2_CHEAT
// FUNCTION: CARMA2_CHEAT 0x00492560
void C2_HOOK_FASTCALL ToggleInfo(void) {

    if (KeyIsDown(7)) {
        gAR_fudge_headups = !gAR_fudge_headups;
    } else {
        gInfo_on = !gInfo_on;
        if (gInfo_on) {
            gInfo_mode = PDKeyDown(0);
        }
    }
}

// FUNCTION: CARMA2_CHEAT 0x004925b0
void C2_HOOK_FASTCALL FUN_004925b0(void) {

}
#endif

// CalculateFrameRate

void C2_HOOK_FASTCALL LoseOldestWastedMassage(void) {
    int i;

    for (i = 1; i < gQueued_wasted_messages_count; i++) {
        gQueued_wasted_messages[i - 1] = gQueued_wasted_messages[i];
    }
    gQueued_wasted_messages_count--;
    gLast_wasted_message_start = GetTotalTime();
}

// FUNCTION: CARMA2_HW 0x00492620
// FUNCTION: CARMA2_SW 0x0048f840
// FUNCTION: CARMA2_CHEAT 0x004925c0
void C2_HOOK_FASTCALL QueueWastedMassage(int pIndex) {

    if (gQueued_wasted_messages_count == (int)REC2_ASIZE(gQueued_wasted_messages)) {
        LoseOldestWastedMassage();
    }
    if (gQueued_wasted_messages_count == 0) {
        gLast_wasted_message_start = GetTotalTime();
    }
    gQueued_wasted_messages[gQueued_wasted_messages_count] = pIndex;
    gQueued_wasted_messages_count++;
}

// MungeHeadups

// FUNCTION: CARMA2_HW 0x00492680
// FUNCTION: CARMA2_SW 0x0048f8a0
// FUNCTION: CARMA2_CHEAT 0x00492620
void C2_HOOK_FASTCALL UpdateFramePeriod(tU32* pCamera_period) {
    tU32 new_tick_count;
    tU32 new_camera_tick_count;
    int error;

    if (gAction_replay_mode) {
        tU32 camera_period;

        gFrame_period = abs((int)(gLast_replay_frame_time - gLast_tick_count));
        gLast_tick_count = gLast_replay_frame_time;
        new_camera_tick_count = PDGetTotalTime();
        new_tick_count = GetTotalTime();
        if (gOld_camera_time != 0) {
            camera_period = new_camera_tick_count - gOld_camera_time;
        } else {
            camera_period = 0;
        }
        *pCamera_period = camera_period;
        gOld_camera_time = new_camera_tick_count;
        if (gFrame_period != 0) {
            *pCamera_period = gFrame_period;
        }
    } else {
        int new_period;

        new_tick_count = PDGetTotalTime();
        gLast_tick_count += gFrame_period;
        error = new_tick_count - gLast_tick_count;
        gFrame_period = new_tick_count - gActual_last_tick_count;
        if (gFrame_period > 500 && new_tick_count - gRace_start > 2000) {
            gFrame_period = gAverage_frame_period / 10;
            gLast_tick_count = new_tick_count;
            if (gNet_mode != eNet_mode_none) {
                switch (gNet_mode) {
                case eNet_mode_client:
                    gProgram_state.current_car.collision_info->field_0x49c = 0;
                    break;
                case eNet_mode_host:
                    break;
                default:
                    break;
                }
            }
        }
        gAverage_frame_period = 9 * gAverage_frame_period / 10 + gFrame_period;
        if (new_tick_count - gRace_start > 2000) {
            gFrame_period = gAverage_frame_period / 10;
        }
        new_period = gFrame_period + error;
        if (new_period <= 0) {
            gLast_tick_count = new_tick_count;
        } else {
            gFrame_period = new_period;
        }
        *pCamera_period = gFrame_period;
        gActual_last_tick_count = new_tick_count;
    }
    if (gFrame_period < 10) {
        gFrame_period = 10;
        gLast_tick_count = new_tick_count;
    } else if (gFrame_period > 1000) {
        gFrame_period = 1000;
        gLast_tick_count = new_tick_count;
    }
    if (*pCamera_period < 10) {
        *pCamera_period = 10;
    } else if (*pCamera_period > 1000) {
        *pCamera_period = 1000;
    }
}

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00492830
// FUNCTION: CARMA2_SW 0x0048fa50
tU32 C2_HOOK_FASTCALL GetLastTickCount(void) {

    return gLast_tick_count;
}
#endif

// FUNCTION: CARMA2_HW 0x00492840
// FUNCTION: CARMA2_SW 0x0048fa60
// FUNCTION: CARMA2_CHEAT 0x004927e0
void C2_HOOK_FASTCALL PrecacheData(void* pData, tU32 pSize) {
#ifdef REC2_MATCHING
    tU32 offset;

    /* Win32: touches every page of the block so that it is paged in */
    if (gPD_page_size == 0) {
        GetSystemInfo(&gSystem_info);
        gPD_page_size = gSystem_info.dwPageSize;
    }
    for (offset = gPD_page_size * 16; offset < pSize; offset += gPD_page_size) {
        *((volatile tU8*)pData + (offset - 16 * gPD_page_size)) = *((volatile tU8*)pData + (offset - 16 * gPD_page_size));
        *((volatile tU8*)pData + offset) = *((volatile tU8*)pData + offset);
    }
#else
    (void)pData;
    (void)pSize;
#endif
}

// CheckTimer

// MungeRaceFinished

// CalculateCameraStuff

// CheckActiveCarList

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x00492980
// STUB: CARMA2_SW 0x0048fbf0
// STUB: CARMA2_CHEAT 0x00492920
tRace_result C2_HOOK_FASTCALL MainGameLoop(void) {

    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00492950
// FUNCTION: CARMA2_SW 0x0048fbc0
// FUNCTION: CARMA2_CHEAT 0x004928f0
tRace_result C2_HOOK_FASTCALL DoRace(void) {
    tRace_result result;

    if (PercentageChance(50)) {
        StartMusicTrack(9998);
    } else {
        StartMusicTrack(9997);
    }
    gRace_start = PDGetTotalTime();
    result = MainGameLoop();
    return result;
}
