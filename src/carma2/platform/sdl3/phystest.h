/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

/*
 * Physics test mode (SDL3 build only, REC2_PHYSTEST): -PHYSTEST <script> -PHYSOUT <prefix>.
 * Loads one race and car straight from the command line, runs the game on a fixed 20 ms frame clock,
 * places the player's car for each scripted scenario, presses its scripted keys, and logs the car's
 * state after every 40 ms physics tick, every crush (CrushAndDamageCar), and the body's crushed
 * vertices at the end of each scenario. See tools/phystest/README.md.
 */
#ifndef REC2_PHYSTEST_H
#define REC2_PHYSTEST_H

#include "rec2_types.h"

int PhysTest_ParseArgs(int* pIndex, int argc, char* argv[]);
int PhysTest_Active(void);

/* Clock: non-zero while the test steps time itself; then *pNow is the time in ms. */
int PhysTest_Clock(tU32* pNow);

/* The seed of the crush being queued: the game takes the race's time, so the same hit later in a script buckled and
 * bent another way. Here it's the scenario's own time and seed. */
int PhysTest_CrushSeed(void);
int PhysTest_DiceSeed(void);
int PhysTest_ObjectBefore(tPhysics_object* pA, tPhysics_object* pB);

/* Hooks the game calls (guarded by REC2_PHYSTEST). */
int PhysTest_StartGame(void);
/* Whether this frame is drawn: not with -PHYSBLIND, which is faster. */
int PhysTest_Renders(void);
/* What drawing would change that the physics goes by: the bounds of the crushed models. */
void PhysTest_UpdateModels(void);
void PhysTest_Frame(void);
void PhysTest_OverrideKeys(tCar_spec* pCar);
void PhysTest_AfterPhysicsTick(tU32 pTick_time);
/* The player's car as its engine and tyres are about to work out its tick, and as they've left it (before any contact). */
void PhysTest_State(tCar_spec* pCar, int pAfter);
/* The contacts a pass of the solve answered, with their impulses. */
void PhysTest_Contacts(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount);

/* A push on a face that can be smashed, and what it came to. */
void PhysTest_Smash(tPhysics_object* pObject, tFace_ref* pFace, float pPush, br_vector3* pPosition, float pResult);

/* With PHYSTEST_TRACE set: each push that rubs, before and after, with how both objects are and move (trace.csv). */
void PhysTest_Friction(tPhysics_joint_force* pForce, int pAfter);
void PhysTest_Walls(tPhysics_object* pObject, tPhysics_joint_force* pForces, int pCount, int pUsed);
/* A thrown ped knocked, before the game deals with it and after. */
void PhysTest_PedKnock(tPhysics_object* pObject, tPhysics_object* pOther, tFace_ref* pFace, float pForce, int pAfter);
void PhysTest_Probe(tCar_spec* pCar, const float* pValues, int pCount);
void PhysTest_Crush(tCar_spec* pCar, br_vector3* pPosition, br_vector3* pForce_car_space, tCar_spec* pCar2, int pCount_points, br_vector3* pPoints);
/* What a mine drew for the car it went off on (its speed up, and its spin about its length and across it). */
void PhysTest_Mined(tCar_spec* pCar, float pUp, float pRoll, float pPitch);

#endif
