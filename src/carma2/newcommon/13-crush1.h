/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_13_CRUSH1_H
#define GUARD_13_CRUSH1_H

#include "c2_hooks.h"
#include "rec2_types.h"

#include <stdio.h>

extern undefined4 gCrush_array_0067a190[10];
extern int gCount_net_crush_reattach_bit_list;
extern tCrush_net_reattach_bit_list_item gNet_crush_reattach_bit_list[8];
extern undefined4 gDAT_00679440;
extern br_vertex* gDAT_00679444;
extern br_vertex* gDAT_006796c0;
extern br_vertex* gDAT_006796c4;
extern br_face* gDAT_0067be70;
extern tU16 gUnique_id;
extern tCrush_info_buffer gDetached_bit_crush_info_buffer;
extern tPhysics_object* gDetached_bit_collision_infos;
extern tPhysics_joint* gTrack_crush_joints[32];
extern tCrush_info_buffer gSplit_car_crush_info_buffer;
extern tPhysics_object* gSplit_car_collision_infos;
extern tPhysics_shape* gGonad_sphere_collision_shape;
extern int gCount_toggled_doors;
extern tCrush_list_item gCrush_lists[8];
extern int gCount_queued_drone_crushes;
extern tQueued_drone_crush gQueued_drone_crushes[4];
extern int gCount_crush_detach_list;
extern int gINT_0067bdfc;
extern tU8 gCrush_data_entry_counter;
extern int gCount_net_crush_detach_list;
extern int gCount_net_crush_semi_detach_bit_list;
extern tU16 gBend_counter;
extern int gCount_net_crush_full_detach_bit_list;
extern int gCount_car_damage_crush_list;
extern tToggled_door gToggled_doors[16];
extern tCrush_detach_list_item gCrush_detach_list[16];
extern tU32 gUINT_0067be84;

extern void C2_HOOK_FASTCALL ReadCrushSettings(FILE* pF);

extern void C2_HOOK_FASTCALL ClearCrushLists(void);

extern void C2_HOOK_FASTCALL RemoveCarFromCrushLists(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL InitCrushSystems(void);

extern void C2_HOOK_FASTCALL ResetCrushSystems(void);

extern void C2_HOOK_FASTCALL ReadCrushData(FILE* pF, tCar_crush_buffer_entry* pCar_crush_buffer_entry, tBrender_storage* pBrender_storage);

extern intptr_t C2_HOOK_CDECL CreateDefaultCrushDataCB(br_actor* pActor, void* pData);

extern void C2_HOOK_FASTCALL CreateDefaultCrushData(br_actor* pActor, tCar_spec* pCar_spec);

// ReadMasterCrushData

extern int C2_HOOK_FASTCALL LoadCrushDataFile(tCar_crush_buffer* pCar_crush_buffer, const char* pPath, tBrender_storage* pBrender_storage, tCar_crush_spec** pCar_crush_spec);

// LinkCrushDataToActor

// LinkCrushDataToActors

extern void C2_HOOK_FASTCALL LinkCarCrushDatas(br_actor* pActor, tCar_crush_buffer* pBuffer);

extern intptr_t C2_HOOK_CDECL LinkCarCrushData(br_actor* pActor, void* pData);

extern intptr_t C2_HOOK_CDECL AccumulateSquashVertices(br_actor* pActor, void* pData);

extern void C2_HOOK_FASTCALL InitModelMasterCrushData(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL InitNetworkShapesStuff(tCar_crush_spec* pCar_crush);

extern int C2_HOOK_CDECL IncreasingCompare(const void* pValue1, const void* pValue2);

extern int C2_HOOK_CDECL DecreasingCompare(const void* pValue1, const void* pValue2);

extern tU16 C2_HOOK_FASTCALL CrushLimitNumber(const br_vector3* pPoint, const tCar_crush_limits* pLimits, const tCar_crush_count_limits* pCount_limits, int* pInvalid);

extern intptr_t C2_HOOK_FASTCALL SoftnessOfNearestPointCB(br_actor* pActor, br_vector3* pPoint, void* pContext);

extern intptr_t C2_HOOK_FASTCALL DRActorEnumRecurseWithTranslation(br_actor* pActor, br_vector3* pDelta, tDRActorEnumRecurseWithTranslation_cbfn* pCallback, void* pContext);

extern float C2_HOOK_FASTCALL SoftnessOfNearestPoint(tCar_spec* pCar_spec, br_vector3* pPoint);

extern void C2_HOOK_FASTCALL SetUpShapeLimitingStuff(tCar_crush_spec* pCar_crush, tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL CopyShapePolyhedron(tCollision_shape_polyhedron* pDest, const tCollision_shape_polyhedron* pSource);

extern void C2_HOOK_FASTCALL InitShapeStuff(tCar_crush_spec* pCar_crush, tPhysics_object* pCollision_info, tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL InitPhysMasterCrushData(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL CheckHingePointOrder(tCar_crush_flap_data* pFlap_data, const br_model* pModel, const br_vector3* pCentre);

extern tU16 C2_HOOK_FASTCALL FindNearestVertex(const br_vector3* pPoint, const br_model* pModel);

extern float C2_HOOK_FASTCALL DistanceToBounds(const br_vector3* pPoint, const br_bounds3* pBounds);

extern tU16 C2_HOOK_FASTCALL FindNearestParentVertex(br_actor* pActor, const br_vector3* pPoint);

extern void C2_HOOK_FASTCALL SetUpSemiDetachJointStuff(tCar_crush_detach_data* pDetach_data, const br_model* pModel, const br_bounds3* pBounds);

extern intptr_t C2_HOOK_CDECL InitPhysCrushDataCB(br_actor* pActor, void* pContext);

extern void C2_HOOK_FASTCALL InitPhysCrushData(tCar_spec* pCar_spec);

// CalculateReferencePoints

extern intptr_t C2_HOOK_CDECL InitModelCrushDataCB(br_actor* pActor, void* pData);

extern void C2_HOOK_FASTCALL InitModelCrushData(tCar_spec* pCar_spec);

// PointEdgeDistSq

extern void C2_HOOK_FASTCALL SetFlapCheckVertices(tCar_crush_flap_data* pFlap_data, const br_model* pModel, tModel_detail_vertex_data* pVertex_data);

extern void C2_HOOK_FASTCALL InitModelVertexData(tModel_detail_vertex_data* pVertex_data, br_model* pModel, int pDetail_level, tCar_crush_buffer_entry* pCrush_data, tCar_crush_spec* pCar_crush_spec);

extern intptr_t C2_HOOK_CDECL InitVertexDataCB(br_actor* pActor, void* pData);

extern void C2_HOOK_FASTCALL InitVertexData(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL CheckWheelPositions(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL InitPhysModCrushData(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL DisposeMasterCrushData(tCar_crush_spec* pCar_crush, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL DisposeCrushData(tCar_crush_buffer_entry* pCrush_data);

extern void C2_HOOK_FASTCALL DisposeVertexData(tModel_detail_vertex_data* pVertex_data);

extern void C2_HOOK_FASTCALL BuckleTheBugger(tCar_spec* pCar, br_actor* pActor, const br_vector3* pDirection, br_scalar pForce, tU16 pVertex, int pSeed);

// OutsideEdgeLine

// PointTriangleDistSq

// PointRectDistSq

// PointSimplexDistSq

extern float C2_HOOK_FASTCALL DistSq(const br_vector3* pP, int pCount, const br_vector3* pVertices);

extern void C2_HOOK_FASTCALL LimitImpactScale(float* pScale, int pAxis, float pPos, float pDirection, tU16 pLimit_number, const tCar_crush_limits* pLimits, int pMax_index);

extern float C2_HOOK_FASTCALL GetImpactScale(const br_vector3* pP, int pCount, const br_vector3* pVertices, float pMax_dist_sq);

extern int C2_HOOK_FASTCALL TooFarToCrush(const br_model* pModel, int pCount, const br_vector3* pVertices, float pMax_dist_sq);

extern int C2_HOOK_FASTCALL NearestAxis(const br_vector3* pVector);

extern void C2_HOOK_FASTCALL CrushModel(br_model* pModel, int pCount, const br_vector3* pVertices, br_vector3* pEnergy, br_scalar pForce, const tCar_crush_limits* pLimits, int pAxis, int pMax_level, br_scalar* pMax_scale, br_scalar* pScale, tU16* pIndex);

extern void C2_HOOK_FASTCALL PossibleShockSmash(tCar_spec* pCar, br_actor* pActor, int pCount, tCar_crush_smashable_part* pSmashables, const br_vector3* pPoint, br_scalar pForce);

extern intptr_t C2_HOOK_FASTCALL CrushModels(br_actor* pActor, br_matrix34* pMat, void* pContext);

extern void C2_HOOK_FASTCALL CrushPoint(br_vector3* pPoint, int pCount, const br_vector3* pVertices, const br_vector3* pDirection, br_scalar pForce, tU16 pLimit_number, const tCar_crush_limits* pLimits, int pMax_index);

extern void C2_HOOK_FASTCALL ClipPointToLimits(br_vector3* pPoint, tU16 pLimit_bits, const tCar_crush_limits* pLimits);

extern void C2_HOOK_FASTCALL CrushCollisionShapes(tCar_spec* pCar, tSpam_userdata* pContext);

extern intptr_t C2_HOOK_FASTCALL SimpleCrushCarModelsCB(br_actor* pActor, br_matrix34* pMat, void* pContext);

extern void C2_HOOK_FASTCALL SimpleCrushCar(tCar_spec* pCar, tSpam_userdata* pContext);

extern void C2_HOOK_FASTCALL CrushCar(tCar_spec* pCar, br_actor* pActor, tCar_crush* pCrush);

extern void C2_HOOK_FASTCALL SendCrush(tCar_spec* pCar, const tCompressed_car_crush* pCrush);

extern void C2_HOOK_FASTCALL CompressCrush(tCompressed_car_crush* pDest, const tCar_crush* pSrc);

extern void C2_HOOK_FASTCALL ExpandCrush(tCar_crush* pDest, const tCompressed_car_crush* pSrc);

extern void C2_HOOK_FASTCALL RemoveDuplicatePoints(int* pUnique_count, br_vector3* pUnique, int pCount, const br_vector3* pPoints);

extern void C2_HOOK_FASTCALL SimpleCrushModel(br_model* pModel, int pCount, const br_vector3* pPoints, const br_vector3* pForce, const br_bounds3* pBounds);

extern void C2_HOOK_FASTCALL CrushDrone(tDrone_crush_data* pCrush_data, int pCount, const br_vector3* pPoints, const br_vector3* pForce);

extern void C2_HOOK_FASTCALL CrushDroneObject(tPhysics_object* pObject, int pCount, const br_vector3* pPoints, const br_vector3* pForce);

extern void C2_HOOK_FASTCALL DoDroneCrushing(void);

extern void C2_HOOK_FASTCALL AddDroneCrush(tQueued_drone_crush_item* pCrush, const br_vector3* pVector, float pScale, int pCount, const br_vector3* pPoints);

extern void C2_HOOK_FASTCALL QueueDroneCrush(tPhysics_object* pObject, int pCount, const br_vector3* pPoints, const br_vector3* pForce);

extern void C2_HOOK_FASTCALL DoCrushing(void);

extern void C2_HOOK_FASTCALL SetCrush(tCar_crush* pCrush, int pCount_vectors, br_vector3* pVectors, br_vector3* pVector1, br_vector3* pVector2, float pScalar, tU32 pValue);

extern void C2_HOOK_FASTCALL QueueCarCrush(tCar_spec* pCar_spec, int pCount_points, const br_vector3* pPoints, const br_vector3* pForce, tU32 pValue);

extern void C2_HOOK_FASTCALL SetBitForDetachment(br_actor* pActor, tCar_spec* pCar, float pArg3, int pArg4);

extern void C2_HOOK_FASTCALL SetFlappage(br_actor* pActor, tCar_spec* pCar, int pFlags, float pScalar);

extern tU16 C2_HOOK_FASTCALL GetUniqueID(void);

extern void C2_HOOK_FASTCALL InitializeCollisionInfo(tNon_car_spec* pNon_car, br_actor* pActor, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL RemoveBit(br_actor* pActor, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL RemoveNonCarChildren(tNon_car_spec* pNon_car);

extern void C2_HOOK_FASTCALL RemoveNonCar(tNon_car_spec* pNon_car);

extern tNon_car_spec* C2_HOOK_FASTCALL GetNonCar(tCrush_info_buffer* pBuffer, br_actor* pActor, tCar_spec* pCar);

extern tPhysics_object* C2_HOOK_FASTCALL GetNonCarObject(tCrush_info_buffer* pBuffer, br_actor* pActor, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL SetRelationsDoingNothingFlags(tPhysics_object* pObject, int pFlag);

extern void C2_HOOK_FASTCALL SetUpDetachedBitObject(tPhysics_object* pObject, br_actor* pActor, br_model* pModel, tCar_crush_detach_data* pDetach_data, tCar_crush_spec* pCar_crush, br_bounds3* pBounds, tPhysics_object* pCar_object);

extern void C2_HOOK_FASTCALL SetUpSemiDetachedBitJoint(tPhysics_joint* pJoint, tCar_crush_detach_data* pDetach_data, tCar_crush_flap_data* pFlap_data, br_model* pModel, tPhysics_object* pObject, const br_vector3* pPoint);

extern int C2_HOOK_FASTCALL BitIsInBentPartOfCar(br_actor* pActor, br_scalar pBend_z, br_scalar pPivot_z);

extern void C2_HOOK_FASTCALL SetUpFlapJoint(tPhysics_joint* pJoint, tCar_crush_flap_data* pFlap_data, br_model* pModel, tPhysics_object* pObject, const br_vector3* pP1, const br_vector3* pP2, const br_vector3* pP3);

extern void C2_HOOK_FASTCALL MakeModelMaterialsDoubleSided(br_model* pModel);

extern intptr_t C2_HOOK_CDECL CheckFlapAngles(br_actor* pActor, void* pContext);

extern void C2_HOOK_FASTCALL MakeModelMaterialsSingleSided(br_model* pModel);

extern void C2_HOOK_FASTCALL ReAttachBit(tCar_spec* pCar_spec, br_actor* pActor_arg2, br_actor* pActor_arg3, tPhysics_object* pObject);

extern void C2_HOOK_FASTCALL CentreModelOnPoint(br_model* pModel, const br_vector3* pPoint);

extern tPhysics_object* C2_HOOK_FASTCALL SemiDetachBit(tCar_spec* pCar, br_actor* pActor, float pArg3, int* pArg4, br_vector3* pP1, br_bounds3* pBounds, br_vector3* pP2, br_vector3* pP3);

extern int C2_HOOK_FASTCALL GetSDBJointPosAndBounds(br_vector3* pP1, br_vector3* pP2, br_vector3* pP3, br_bounds3* pBounds, br_actor* pActor);

extern void C2_HOOK_FASTCALL SendSemiDetachBit(tCar_spec* pCar, br_actor* pActor, float pArg3, tNet_game_player_info* pPlayer);

extern void C2_HOOK_FASTCALL SendDetachBit(tCar_spec* pCar, br_actor* pActor);

extern void C2_HOOK_FASTCALL SendAllSemiDetachedBits(tNet_game_player_info* pPlayer);

extern void C2_HOOK_FASTCALL AddNonCar(tNon_car_spec* pNon_car, const tDriver* pDriver);

extern tPhysics_object* C2_HOOK_FASTCALL DetachBit(tCar_spec* pCar, br_actor* pActor, br_bounds3* pBounds);

extern void C2_HOOK_FASTCALL DoDetaching(void);

// FlapBit

extern void C2_HOOK_FASTCALL FlapBits(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL StartFlapping(br_actor* pActor, tCar_spec* pCar, tU8 pBits, float pForce);

extern void C2_HOOK_FASTCALL MungeDetachLists(tCar_crush_spec* pCar_crush);

extern void C2_HOOK_FASTCALL SendReAttachBit(tCar_spec* pCar, tPhysics_object* pObject);

extern void C2_HOOK_FASTCALL StopFlapping(br_actor* pActor, tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL DoFlapping(void);

extern intptr_t C2_HOOK_CDECL ToggleFlapsCB2(br_actor* pActor, void* pCar);

extern int C2_HOOK_FASTCALL ToggleFlapsCB(tPhysics_object* pCollision_info, void* pCar);

extern void C2_HOOK_FASTCALL SendToggleFlaps(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ToggleFlaps(void);

extern int C2_HOOK_FASTCALL BitObjectIsSufficientlyOutsideCarObjectToDetach(tPhysics_object* pObject);

extern void C2_HOOK_FASTCALL FullyDetachBit(tCar_spec* pCar, tPhysics_object* pObject);

extern void C2_HOOK_FASTCALL SendFullyDetachBit(tCar_spec* pCar, tPhysics_object* pObject);

extern void C2_HOOK_FASTCALL DoFullyDetaching(void);

extern void C2_HOOK_FASTCALL CalculateCollisionObjectStuffForSplitHalves(br_scalar pSplit_pos, const tCar_vital_bits* pVital_bits, tPhysics_object* pObject1, tPhysics_object* pObject2, int pAxis, int pSwap);

extern void C2_HOOK_FASTCALL SetUpCollisionInfoStuffForSplitHalf(tNon_car_spec* pNon_car, const tCar_spec* pCar);

extern void C2_HOOK_FASTCALL SetFace(br_face* pFace, tU16 pVertex1, tU16 pVertex2, tU16 pVertex3);

extern int C2_HOOK_FASTCALL AddSplitVertexIndex(tU16 pVertex1, tU16 pVertex2, tU16 pSplit_vertex1, tU16 pSplit_vertex2);

// CreateSplitVertex

extern void C2_HOOK_FASTCALL GetSplitVertex(tU16 pVertex1, tU16 pVertex2, tU16* pSplit_vertex1, tU16* pSplit_vertex2, const float* pDistances);

extern void C2_HOOK_FASTCALL SplitModel(br_model* pModel, br_model** pModel_1, br_model** pModel_2, const br_vector4* pPlane, int pFlags);

extern void C2_HOOK_FASTCALL CreateSplitPoints(br_vector3* pDest1, br_vector3* pDest2, const br_vector3* pV1, const br_vector3* pV2, float pMin, float pMax);

extern void C2_HOOK_FASTCALL SplitCollisionShape(tPhysics_shape* pShape, tCollision_shape_polyhedron* pPositive, tCollision_shape_polyhedron* pNegative, const br_vector4* pPlane);

extern void C2_HOOK_FASTCALL SplitCarCollisionShapes(tCar_spec* pCar, tPhysics_object* pNon_car_object, const tSplit_info* pSplit_info);

// QuantizeWithinBounds

extern void C2_HOOK_FASTCALL SaveVitalBitsOfObject(tCar_vital_bits* pVital_bits, const tPhysics_object* pObject, const tCar_spec* pCar);

extern intptr_t C2_HOOK_CDECL MakeCarModelsMaterialsDoubleSided(br_actor* pActor, void* pArg);

extern void C2_HOOK_FASTCALL SwapCarShapes(tCar_spec* pCar, tPhysics_shape* pShape);

extern int C2_HOOK_FASTCALL IsAWheelOrPivotActor(br_actor* pActor, tCar_spec* pCar);

extern intptr_t C2_HOOK_CDECL MakeCarModelsMaterialsSingleSided(br_actor* pActor, void* pArg);

extern int C2_HOOK_FASTCALL IsOnNonCarHalf(tCar_spec* pCar, const br_vector3* pPos);

extern void C2_HOOK_FASTCALL SplitCar(tCar_spec* pCar, const tSplit_info* pSplit_info, int pArg3);

extern void C2_HOOK_FASTCALL QuantizePlane(tSplit_info* pPlane);

extern int C2_HOOK_FASTCALL WithinBounds(br_scalar pValue, br_scalar pMin, br_scalar pMax);

extern int C2_HOOK_FASTCALL SplitCheck(tCar_spec* pCar, int pArg2, const br_vector3* pPlane, float pArg4, tSplit_info* pSplit_info);

extern int C2_HOOK_FASTCALL FindForceEdge(const br_vector3* pPoint, const tPhysics_object* pObject, br_vector3* pEdge, br_scalar* pDot);

extern int C2_HOOK_FASTCALL DoXZSplitting(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount);

extern int C2_HOOK_FASTCALL DoYSplitting(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount);

extern int C2_HOOK_FASTCALL DoSplitting(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount);

extern int C2_HOOK_FASTCALL DoJointSnapping(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount);

extern int C2_HOOK_FASTCALL PointIsOutsideShape(const br_vector3* pPoint, const tCollision_shape_polyhedron_data* pPolyhedron);

extern int C2_HOOK_FASTCALL PointIsOutsideLimits(const tCar_crush_shape_info* pShape, int pPoint_index, const tCar_crush_limits* pLimits);

extern void C2_HOOK_FASTCALL ClipPointToPolyhedron(br_vector3* pPoint, const tCollision_shape_polyhedron_data* pPolyhedron);

extern void C2_HOOK_FASTCALL QuantizeVector3(br_vector3* pV);

extern int C2_HOOK_FASTCALL MoveCarToSensiblePlace(tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SwapShapesIfPossible(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL DoShapeSwapping(void);

extern void C2_HOOK_FASTCALL BendPoint(br_vector3* pPoint, const tBend_point_context* pContext);

extern int C2_HOOK_FASTCALL EdgeCrossesZPlane(br_scalar pZ, const br_vector3* pP1, const br_vector3* pP2);

// BendCollisionShape

extern void C2_HOOK_FASTCALL BendCollisionShapes(tCar_spec* pCar, const tBend_point_context* pContext);

// BendModel

extern intptr_t C2_HOOK_FASTCALL BendModels(br_actor* pActor, br_vector3* pTranslation, void* pContext);

extern br_scalar C2_HOOK_FASTCALL BrAngleToSignedDegree(br_angle pAngle);

// BendWheels

extern void C2_HOOK_FASTCALL BendActor(tCar_spec* pCar, br_actor* pActor, br_angle pAngle_x, br_angle pAngle_y, br_angle pAngle_z, const br_vector3* pPivot, br_scalar pZ, tBend_point_spec* pSpec);

extern void C2_HOOK_FASTCALL BendOtherThings(tCar_spec* pCar, tBend_point_spec* pSpec);

extern void C2_HOOK_FASTCALL ReAttachOrFullyDetachDifficultBits(tCar_spec* pCar, br_scalar pBend_z, br_scalar pPivot_z);

extern void C2_HOOK_FASTCALL BendCar(tCar_spec* pCar, br_angle pAngle_x, br_angle pAngle_y, br_angle pAngle_z, const br_vector3* pPivot, br_scalar pZ, int pArg7);

extern br_angle C2_HOOK_FASTCALL QuantizeAngle(br_angle pAngle, br_angle pMin, br_angle pMax, br_angle pStep);

extern int C2_HOOK_FASTCALL BendCarOneForce(tCar_spec* pCar, tCar_crush* pCar_crush);

extern void C2_HOOK_FASTCALL DoBending(void);

extern void C2_HOOK_CDECL JitModelUpdate(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pOrder_table, br_uint_8 pStyle, int pOn_screen);

extern void C2_HOOK_FASTCALL SetModelForUpdate(br_model* pModel);

extern void C2_HOOK_FASTCALL RandomlyXZSplitCar(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL RandomlyBendCar(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL TotallySpamTheCar(tCar_spec* pCar, br_scalar pDamage);

extern intptr_t C2_HOOK_FASTCALL DRActorEnumRecurseUltraPlus(br_actor* pActor, br_actor_enum_cbfn* pCallback, void* pArg);

extern intptr_t C2_HOOK_CDECL FireOffBitsCB(br_actor* pActor, void* pContext);

extern void C2_HOOK_FASTCALL FireSomeBitsOffCar(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL DoSpams(void);

extern void C2_HOOK_FASTCALL CrushBendFlapRend(void);

extern void C2_HOOK_FASTCALL SphericizeModel(br_model* pModel, br_vector3* pCenter, br_scalar pRadius);

extern void C2_HOOK_FASTCALL SphericizePhysics(tCar_spec* pCar, br_vector3* pCenter, br_scalar pRadius);

extern void C2_HOOK_FASTCALL SphericizeCar(tCar_spec* pCar);

extern intptr_t C2_HOOK_CDECL BattenDownTheHatches(br_actor* pActor, void* pUser);

extern int C2_HOOK_FASTCALL BattenDownTheObjects(tPhysics_object* pCollision_info, void* pUser_data);

extern void C2_HOOK_FASTCALL CompletelyUnBendCollisionShape(tCar_crush_shape_info* pShape);

extern void C2_HOOK_FASTCALL CompletelyUnBendCollisionShapes(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL CompletelyUnBendWheels(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL CompletelyUnBendOtherThings(tCar_spec* pCar_spec);

extern intptr_t C2_HOOK_CDECL EnableGroovers(br_actor* pActor, void* pData);

extern void C2_HOOK_FASTCALL DoCompletelyUnBentThings(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL TotallyRepairCarCollisionShapes(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL TotallyRepairModel(br_model* pModel);

extern intptr_t C2_HOOK_CDECL TotallyRepairModels(br_actor* pActor, void* pUser);

extern int C2_HOOK_FASTCALL TotallyRepairObject(tPhysics_object* pCollision_info, void* pUser_data);

extern void C2_HOOK_FASTCALL SendReAttachAllBits(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL TotallyRepairACar(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL TotallyRepairCar(void);

extern void C2_HOOK_FASTCALL AddTotalDeflectionOfModel(br_model* pModel, float* pDeflection);

extern intptr_t C2_HOOK_CDECL AddTotalDeflection(br_actor* pActor, void* pContext);

// RepairModel

extern intptr_t C2_HOOK_CDECL RepairModels2(br_actor* pActor, void* pContext);

// UnBendModel

extern intptr_t C2_HOOK_FASTCALL UnBendModels(br_actor* pActor, br_vector3* pTranslation, void* pContext);

extern void C2_HOOK_FASTCALL UnBendActor(br_actor* pActor, tBend_point_spec* pSpec, br_angle pAngle_x, br_angle pAngle_y, br_angle pAngle_z, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL UnBendCollisionShape(tCar_crush_shape_info* pShape, const tBend_point_context* pContext);

extern void C2_HOOK_FASTCALL UnBendCollisionShapes(tCar_spec* pCar, const tBend_point_context* pContext);

// UnBendWheels

extern void C2_HOOK_FASTCALL UnBendOtherThings(tCar_spec* pCar, tBend_point_spec* pSpec);

extern br_scalar C2_HOOK_FASTCALL NormalizedAngle(br_angle pAngle);

extern br_scalar C2_HOOK_FASTCALL CalculateAmountRepairedFraction(br_angle pAngle_x, br_angle pAngle_y, br_angle pAngle_z, br_angle pDelta_x, br_angle pDelta_y, br_angle pDelta_z, br_scalar* pOriginal_amount);

extern br_scalar C2_HOOK_FASTCALL UnBendCar(tCar_spec* pCar_spec, tU32 pDelta_time, br_scalar* pOriginal_amount);

extern void C2_HOOK_FASTCALL CompletelyUnBendCar(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL ReAttachBits(tCar_spec* pCar);

extern int C2_HOOK_FASTCALL RepairObject(tPhysics_object* pObject, void* pContext);

extern void C2_HOOK_FASTCALL RepairCarCollisionShapes(tCar_spec* pCar, float pStep);

extern float C2_HOOK_FASTCALL RepairCar2(tCar_spec* pCar, tU32 pFrame_period, br_scalar* pTotal_deflection);

extern float C2_HOOK_FASTCALL RepairCar(tU16 pCar_ID, tU32 pFrame_period, br_scalar* pTotal_deflection);

extern void C2_HOOK_FASTCALL RestoreVitalBitsOfObject(tPhysics_object* pObject, const tCar_vital_bits* pVital_bits);

extern void C2_HOOK_FASTCALL WeldCar(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL ARCompressCrush(tCompressed_vector3* pDirection, tU16* pDest, br_model* pModel, const br_vector3* pVector, const float* pValues);

extern void C2_HOOK_FASTCALL ARApplyCrush(br_model* pModel, const tCompressed_vector3* pDirection, const tU16* pValues);

extern void C2_HOOK_FASTCALL ARUndoCrush(br_model* pModel, const tCompressed_vector3* pDirection, const tU16* pValues);

extern void C2_HOOK_FASTCALL ARCompressModelMash(tCompressed_vector3* pDest, br_model* pModel, br_vector3* pSrc);

extern void C2_HOOK_FASTCALL ARApplyModelMash(br_model* pModel, tCompressed_vector3* pSrc);

extern void C2_HOOK_FASTCALL ARUndoModelMash(br_model* pModel, tCompressed_vector3* pSrc);

extern void C2_HOOK_FASTCALL ARApplyFlap(br_actor* pActor, br_angle pAngle);

extern void C2_HOOK_FASTCALL ARApplySplitWeld(tCar_spec* pCar, const br_vector4* pPlane);

extern void C2_HOOK_FASTCALL ARUndoSplitWeld(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ReceivedCrush(tNet_message_chunk* pContents);

extern intptr_t C2_HOOK_CDECL FindBitWithID(br_actor* pActor, void* pContext);

extern br_actor* C2_HOOK_FASTCALL AttachedBitFromID(tCar_spec* pCar, tU8 pID);

extern void C2_HOOK_FASTCALL ReceivedSemiDetachBit(tNet_message_chunk* pContents);

extern void C2_HOOK_FASTCALL ReceivedDetachBit(tNet_message_chunk* pContents);

extern tPhysics_object* C2_HOOK_FASTCALL SemiDetachedBitObjectFromID(tCar_spec* pCar, tU8 pID);

extern void C2_HOOK_FASTCALL ReceivedFullyDetachBit(tNet_message_chunk* pContents);

extern br_actor* C2_HOOK_FASTCALL DetachedBitFromID(tCar_spec* pCar, tU8 pID);

extern br_actor* C2_HOOK_FASTCALL SemiDetachedBitFromID(tCar_spec* pCar, tU8 pID);

extern void C2_HOOK_FASTCALL ReceivedReAttachBit(tNet_message_chunk* pContents);

extern void C2_HOOK_FASTCALL ReceivedReAttachAllBits(tNet_message_chunk* pContents);

extern void C2_HOOK_FASTCALL DoQueuedNetDetaching(void);

extern tCar_spec* C2_HOOK_FASTCALL DBNonCarOwner(tNon_car_spec* pNon_car);

extern void C2_HOOK_FASTCALL SendDBNonCar(tNon_car_spec* pNon_car, tU32 pTime, tNet_game_player_info* pPlayer);

extern void C2_HOOK_FASTCALL ReceivedDBNonCar(tNet_message_chunk* pContents);

extern void C2_HOOK_FASTCALL SendAllDBNonCars(tNet_game_player_info* pPlayer);

extern void C2_HOOK_FASTCALL ReceivedDBNonCarPosition(tNet_message_chunk* pContents);

extern void C2_HOOK_FASTCALL ReceivedToggleFlaps(tNet_message_chunk* pContents);

extern tCar_spec* C2_HOOK_FASTCALL SHNonCarOwner(tNon_car_spec* pNon_car);

extern void C2_HOOK_FASTCALL SendSHNonCar(tNon_car_spec* pNon_car, tU32 pTime, tNet_game_player_info* pPlayer);

extern void C2_HOOK_FASTCALL SendAllSHNonCars(tNet_game_player_info* pPlayer);

extern void C2_HOOK_FASTCALL ReceivedSHNonCar(tNet_message_chunk* pContents);

extern int C2_HOOK_FASTCALL GetNetShapeDataLengthFromShape(tCar_spec* pCar);

extern int C2_HOOK_FASTCALL GetNetShapeDataLengthFromData(tU8* pData);

extern void C2_HOOK_FASTCALL EncodeNetShapeData(tU8* pData, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL DecodeNetShapeData(tCar_spec* pCar, tU8* pData);

extern void C2_HOOK_FASTCALL CopyBendInMessage(tCar_spec* pCar);

extern int C2_HOOK_FASTCALL Vector4Equal(const br_vector4* pV1, const br_vector4* pV2);

extern void C2_HOOK_FASTCALL CompressPlane(tCompressed_vector4* pDest, const br_vector4* pSrc);

extern void C2_HOOK_FASTCALL ExpandPlane(br_vector4* pDest, const tCompressed_vector4* pSrc);

extern void C2_HOOK_FASTCALL CopySplitInMessage(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL SetAllShapeStatusFlags(tCar_crush_network_shapes* pShapes);

#ifdef REC2_CHEAT
extern void C2_HOOK_FASTCALL TestBendCar(void);

extern void C2_HOOK_FASTCALL FireSomeBitsOffViewedCar(void);

extern void C2_HOOK_FASTCALL RandomlyXZSplitViewedCar(void);
#endif

#endif // GUARD_13_CRUSH1_H
