/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "fixedcamera.h"
#include "camerautil.h"
#include "engine/memath.h"
#include "engine/metransform.h"
#include "game.h"
#include "objectlist.h"
#include "bridgebounds.h"
#include "canalbounds.h"
#include "unknowns.h"

DECOMP_SIZE_ASSERT(CFixedCamera, 0xb0)
DECOMP_SIZE_ASSERT(CCameraHit, 0x20)
DECOMP_SIZE_ASSERT(MEHit, 0x20)
DECOMP_SIZE_ASSERT(CCameraVector, 0x0c)

// This file's angle constants.

// GLOBAL: GRACHTEN 0x0052139c
static float g_maxSideAngle = MEDegToRad(60.0f);

// GLOBAL: GRACHTEN 0x00521398
static float g_maxDownAngle = MEDegToRad(30.0f);

// The exe keeps an out-of-line copy of MEVector3::operator- (claimed in
// engine/mevector3.h at 0x00440a70) in this file, between the locale
// initializer at 0x00440a50 and the cross product below. This unused call emits
// a copy here; without it reccmp no longer pairs the locale initializers at
// 0x0043fba0 and 0x00440a50. name guessed
#pragma inline_depth(0)
MEVector3 FUN_vector_sub_holder(const MEVector3& p_a, const MEVector3& p_b) // name guessed
{
    return p_a - p_b;
}
#pragma inline_depth()

// The cross product, returned by value; CFakeFloatingControl (0x00440540)
// and the function at 0x00494250 call it out of line. It is MEVector3::Cross
// inlined into a free function. name guessed
// FUNCTION: GRACHTEN 0x00440aa0
MEVector3 Cross(const MEVector3& p_a, const MEVector3& p_b) // name guessed
{
    return p_a.Cross(p_b);
}

// FUNCTION: GRACHTEN 0x00440b00
CFixedCamera::CFixedCamera() : MECameraControl(NULL), m_justPlaced(true), m_targetInSight(false)
{
}

// FUNCTION: GRACHTEN 0x00440b30
CString CFixedCamera::GetName()
{
    return "CFixedCamera";
}

// FUNCTION: GRACHTEN 0x00440b80
CFixedCamera::~CFixedCamera()
{
}

// The camera's distances. names guessed

// GLOBAL: GRACHTEN 0x004ed4ec
static const float g_minHeight = 3.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed4f0
static const float g_maxHeight = 10.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed4f4
static const float g_minDistance = 10.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed4f8
static const float g_maxDistance = 50.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed500
static const float g_nearest = 2.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed4fc
static const float g_sightDistance = 60.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed504
static const float g_turnRate = 3.0f; // name guessed

// The level's two collision controls. names guessed
static inline MEControl* GetCanalBounds()
{
    return g_objectList.m_scenery->m_canalBounds;
}

static inline MEControl* GetBridgeBounds()
{
    return g_objectList.m_scenery->m_bridgeBounds;
}

// The camera inlines these operations but calls the three-float constructor
// at 0x00413490 for their results. Names guessed.
static inline CCameraVector AxisZOf(const METransform& p_matrix)
{
    return CCameraVector(p_matrix.m_values[2], p_matrix.m_values[6], p_matrix.m_values[10]);
}

static inline CCameraVector PositionOf(const METransform& p_matrix)
{
    return CCameraVector(p_matrix.m_values[3], p_matrix.m_values[7], p_matrix.m_values[11]);
}

static inline CCameraVector CrossOf(const MEVector3& p_a, const MEVector3& p_b)
{
    return CCameraVector(
        p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y,
        p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x
    );
}

static inline CCameraVector Negated(const MEVector3& p_vector)
{
    return CCameraVector(-p_vector.m_x, -p_vector.m_y, -p_vector.m_z);
}

// The original inlines MECameraControl::SetTarget but calls its pointer
// assignment (0x00441410). m_target is probably a MERefPtr<MEControl>.
// FUNCTION: GRACHTEN 0x00440b90
void CFixedCamera::SetTarget(MEControl* p_target)
{
    ((CRefHolder*) &m_target)->SetRef(p_target);
    if (!m_target) {
        return;
    }

    // Away from the target's heading, level. names guessed
    CCameraVector back = Negated(AxisZOf(m_target->m_matrix));
    back.m_y = 0.0f;
    if (IsTiny(back)) {
        back = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        NormalizeView(back);
    }

    MEVector3 target = m_target->m_matrix.GetPosition(); // name guessed
    target.m_y = g_minHeight;
    MEVector3 direction = // name guessed
        METransform(MEVector3(MERandomFloat(g_maxSideAngle * 2) - g_maxSideAngle, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f))
            .TransformPoint(back);
    float distance = MERandomFloat(g_maxDistance - g_minDistance) + g_minDistance; // name guessed
    float height = MERandomFloat(g_maxHeight - g_minHeight) + g_minHeight;         // name guessed
    MEVector3 eye = distance * direction + target; // name guessed
    eye.m_y = height;

    CCameraHit hit; // name guessed
    if (GetCanalBounds()->IntersectsLine(target, eye, (MEHit*) &hit, NULL)) {
        eye = hit.m_point;
    }
    if (GetBridgeBounds()->IntersectsLine(target, eye, (MEHit*) &hit, NULL)) {
        eye = hit.m_point;
    }

    // At least g_nearest from the target, then g_nearest closer. names guessed
    distance = Difference(target, eye).Length();
    if (distance < g_nearest) {
        distance = g_nearest;
    }
    eye = Sum((distance - g_nearest) / distance * Difference(eye, target), target);

    METransform matrix = m_matrix; // name guessed
    matrix.SetPosition(eye);
    m_matrix = matrix;
    m_justPlaced = true;
    Update();
}

// FUNCTION: GRACHTEN 0x00440f80
void CFixedCamera::Update()
{
    if (!m_target) {
        return;
    }

    // names guessed
    CCameraVector eye = PositionOf(m_matrix);
    CCameraVector target = PositionOf(m_target->m_matrix);
    CCameraVector forward = Difference(target, eye);
    if (IsTiny(forward)) {
        forward = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        ScaleToOne(forward);
    }

    // No steeper than g_maxDownAngle downwards.
    if (DotOf(forward, MEVector3(0.0f, -1.0f, 0.0f)) > cos(g_maxDownAngle)) {
        forward.m_y = 0.0f;
        if (IsTiny(forward)) {
            forward = MEVector3(0.0f, 0.0f, 1.0f);
        }
        else {
            NormalizeView(forward);
        }
        forward.m_y = -tan(g_maxDownAngle);
        NormalizeView(forward);
    }

    CCameraVector side = CrossOf(MEVector3(0.0f, 1.0f, 0.0f), forward); // name guessed
    CCameraVector up = CameraUp(forward, side); // name guessed
    METransform view; // name guessed
    view.m_values[0] = side.m_x;
    view.m_values[4] = side.m_y;
    view.m_values[8] = side.m_z;
    view.m_values[1] = up.m_x;
    view.m_values[5] = up.m_y;
    view.m_values[9] = up.m_z;
    view.m_values[2] = forward.m_x;
    view.m_values[6] = forward.m_y;
    view.m_values[10] = forward.m_z;

    if (m_justPlaced) {
        view.SetPosition(eye);
        m_matrix = view;
        m_justPlaced = false;
    }
    else {
        float time = g_game->m_frameTime * 0.001f; // name guessed
        float t = time * g_turnRate;               // name guessed
        if (t < 0.0f) {
            t = 0.0f;
        }
        else if (t > 1.0f) {
            t = 1.0f;
        }
        view = m_matrix.Interpolate(view, t);
        view.SetPosition(eye);
        m_matrix = view;
    }

    CCameraHit hit; // name guessed: built but not used
    m_targetInSight = !GetCanalBounds()->IntersectsLine(target, eye, NULL, NULL);
    if (m_targetInSight) {
        m_targetInSight = !GetBridgeBounds()->IntersectsLine(target, eye, NULL, NULL);
    }
    if (m_targetInSight) {
        m_targetInSight = (target - eye).Length() < g_sightDistance;
    }
}
