/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef REC2_JOYSTICK_H
#define REC2_JOYSTICK_H

#include "c2_hooks.h"

#include "rec2_types.h"

extern int gJoystick_index;
extern int gForceFeedbackAvailable;
extern float gJoystick_x_steering;
extern float gJoystick_y_throttle;
extern int gINT_00595f84;
extern int gCurrent_exclusive_ffb_effect;
extern int gINT_00596310;
extern float gForce_feedback_upper_limit;
extern float gForce_feedback_lower_limit;
extern int gJoystick_preferences_backup_valid;
extern tButtonJoystickInfo gJoystick_preferences_backup;

extern int C2_HOOK_FASTCALL FindJoystickPreferences(FILE* pF, const char* pJoystick_name);

extern int C2_HOOK_FASTCALL ReadJoystickPreferences(FILE* pF, tButtonJoystickInfo* pInfo);

extern void C2_HOOK_FASTCALL MungeJoystickHeadups(void);

extern void C2_HOOK_FASTCALL EnableJoysticks(void);

extern void C2_HOOK_FASTCALL DisableJoysticks(void);

extern int C2_HOOK_FASTCALL LoadJoystickPreferences(void);
extern int C2_HOOK_FASTCALL SaveJoystickPreferences(void);
extern void C2_HOOK_FASTCALL BackupJoystickPreferences(void);
extern void C2_HOOK_FASTCALL RestoreJoystickPreferences(void);

extern int C2_HOOK_FASTCALL HasCurrentJoystick(void);

extern void C2_HOOK_FASTCALL FUN_0045a670(void);

extern int C2_HOOK_FASTCALL AddToTextBufferCallback(const char* pPath, void* pContext);

extern int C2_HOOK_FASTCALL StoreTextHeadup(tHeadup_text_buffer* pTexts, tHeadup_text* pNew, int pSorted);

#ifdef REC2_HW
extern void C2_HOOK_FASTCALL CreateAccentPolyActor(float pX, float pY, float pWidth, float pHeight);
#endif

extern void C2_HOOK_FASTCALL FUN_0045acf0(void);

extern void C2_HOOK_FASTCALL HeadupTextBufferSelectPrevious(tHeadup_text_buffer* pBuffer);

extern void C2_HOOK_FASTCALL HeadupTextBufferSelectNext(tHeadup_text_buffer* pBuffer);

extern void C2_HOOK_FASTCALL FUN_0045ae20(void);

extern void C2_HOOK_FASTCALL FUN_0045b0a0(tHeadup_text_buffer* pText_buffer);

extern void C2_HOOK_FASTCALL FUN_0045b150(void);

extern int C2_HOOK_FASTCALL ResetJoystickHeadupSelection(tButtonJoystickInfo** pJoystick_info);

extern void C2_HOOK_FASTCALL MungeJoystickHeadups(void);

extern void C2_HOOK_FASTCALL CreateKeyConfigurationHeadups(tHeadup_text_buffer* pBuffer);

extern void C2_HOOK_FASTCALL PeekCharacter(FILE* pF);

extern int C2_HOOK_FASTCALL ReadUntilCharacter(FILE* pF, char* pBuffer, int pBuffer_size, char pLimit_char);

extern int C2_HOOK_FASTCALL WriteJoystickPreferences(FILE* pF, const tButtonJoystickInfo* pInfo);

extern int C2_HOOK_FASTCALL CountJoystickPreferences(FILE* pF);

extern void C2_HOOK_FASTCALL PDCycleJoystick(void);

extern void C2_HOOK_FASTCALL FUN_0045c420(void);

extern void C2_HOOK_FASTCALL FUN_0045c240(void);

extern int C2_HOOK_FASTCALL ToggleJoystickThrottle(void);

extern int C2_HOOK_FASTCALL FUN_0045c590(int pKey);

extern void C2_HOOK_FASTCALL FUN_0045c5d0(void);

extern void C2_HOOK_FASTCALL FUN_0045c5f0(const char* pEffect_name);

extern void C2_HOOK_FASTCALL FUN_0045c680(void);

extern void C2_HOOK_FASTCALL StopDinputEffect(int pIndex);

extern void C2_HOOK_FASTCALL UnloadDinputFFBEffectAtIndex(int index);

extern int C2_HOOK_FASTCALL FUN_004583a0(const char* pEffect_name, int pTrigger_button);

extern void C2_HOOK_FASTCALL SetJoystickDPadEnabled(int pEnabled);

extern void C2_HOOK_FASTCALL PlayExclusiveFFBEffect(const char* pEffect_name, int pArg2);

extern void C2_HOOK_FASTCALL StopExclusiveFFBEffect(void);

extern int C2_HOOK_FASTCALL CycleJoystickFFBGain(void);

extern void C2_HOOK_FASTCALL SetJoystickFFBGain(int pValue);

extern int C2_HOOK_FASTCALL GetJoystickFBBGain(void);

extern void C2_HOOK_FASTCALL SetJoystickX(float pValue);

extern void C2_HOOK_FASTCALL SetJoystickY(float pValue);

extern float C2_HOOK_FASTCALL GetJoystickX(void);

extern float C2_HOOK_FASTCALL GetJoystickY(void);

extern void C2_HOOK_FASTCALL FUN_0045c910(tCar_spec* pCar, br_vector3* pPosition, br_vector3* pForce, br_scalar pMagnitude);

#endif /* REC2_JOYSTICK_H */
