/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_65_HULL_H
#define GUARD_65_HULL_H

#include "c2_hooks.h"
#include "rec2_types.h"

extern tPhysicsError C2_HOOK_FASTCALL ConvexHull2D(tCollision_shape_polyhedron_data* pPolyhedron);

extern br_scalar C2_HOOK_FASTCALL SignedTwiceAreaOf3DTriangle(const br_vector3* pV1, const br_vector3* pV2);

extern int C2_HOOK_CDECL CompareAngle(const void *pLhs, const void *pRhs);

extern int C2_HOOK_FASTCALL Collinear(const br_vector3* pV1, const br_vector3* pV2, const br_vector3* pV3);

// Left

// DRVector4Negate

extern tPhysicsError C2_HOOK_FASTCALL ConstructTetrahedron(tCollision_shape_polyhedron_data* pPolyhedron, tPolyhedron_edge_indexes* pEdge_planes);

extern void C2_HOOK_FASTCALL CheckSignOfNormal(br_vector4* pNormal, const br_vector4* pPlane1, const br_vector4* pPlane2);

extern void C2_HOOK_FASTCALL AddNewEdge(tPolyhedron_edge_indexes* pEdges, int* pCount_edges, tU8 pIndex1, tU8 pIndex2, tU8 pPlane, tPolyhedron_edge_indexes* pEdge_planes);

extern tPolyhedron_plane_side C2_HOOK_FASTCALL PointOutsidePlane(const br_vector4* pPlane, const br_vector3* pPoint);

extern void C2_HOOK_FASTCALL AdjustEdgePlanes(tCollision_shape_polyhedron_data* pPolyhedron, tU8 pOld_index, tU8 pNew_index, tPolyhedron_edge_indexes* pEdge_planes);

extern int C2_HOOK_FASTCALL AddPointToPolyhedron(tCollision_shape_polyhedron_data* pPolyhedron, br_vector3* pPoint, tU8 pPoint_index, tPolyhedron_edge_indexes* pEdge_planes);

extern tCollision_shape_polyhedron_data* C2_HOOK_FASTCALL FUN_00421fd0(int pCount_points);

extern void C2_HOOK_FASTCALL AdjustEdges(tCollision_shape_polyhedron_data* pPolyhedron, tU8 pOld_index, tU8 pNew_index);

extern int C2_HOOK_FASTCALL PointOnShape(tCollision_shape_polyhedron_data* pPolyhedron, tU8 pIndex);

extern tPhysicsError C2_HOOK_FASTCALL ConvexHull3D(tCollision_shape_polyhedron_data* pPolyhedron);

extern tPhysicsError C2_HOOK_FASTCALL GetPointSample(br_model* pModel, int pCount, int* pIndices);

extern tPhysicsError C2_HOOK_FASTCALL FUN_004222c0(int* pCount, int* pIndices, br_model* pModel, int pMin_points, int pMax_points);

extern tPhysicsError C2_HOOK_FASTCALL SampledConvexHull(tCollision_shape_polyhedron_data* pPolyhedron, int* pIndices, br_model* pModel, int pCount);

extern tPhysicsError C2_HOOK_FASTCALL NPointConvexHullUsingSample(tCollision_shape_polyhedron_data* pPolyhedron, br_model* pModel, int pMin_points, int pMax_points, int* pIndices);

#endif // GUARD_65_HULL_H
