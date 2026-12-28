/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "helicamera.h"
#include "camerautil.h"
#include "canalbounds.h"
#include "engine/memath.h"
#include "engine/metransform.h"
#include "game.h"
#include "objectlist.h"
#include "unknowns.h" // CRefHolder (0x00403f20)

// This file's angle constants.

// GLOBAL: GRACHTEN 0x005215bc
static float g_maxDownAngle = MEDegToRad(30.0f);

// The 15.0 the camera flies at and multiplies the target's matrix with; the
// exe keeps two named copies, one for the height and one for the factors.
// name guessed
// GLOBAL: GRACHTEN 0x004ed5b8
static const float g_flyHeight = 15.0f;
// GLOBAL: GRACHTEN 0x004ed5bc
static const float g_flyDistance = 15.0f;

DECOMP_SIZE_ASSERT(CHeliCamera, 0xbc)

// FUNCTION: GRACHTEN 0x00442410
CHeliCamera::CHeliCamera() : MECameraControl(NULL), m_velocity(0.0f, 0.0f, 0.0f), m_justPlaced(true)
{
}

// FUNCTION: GRACHTEN 0x00442450
CString CHeliCamera::GetName()
{
    return "CHeliCamera";
}

// FUNCTION: GRACHTEN 0x004424a0
CHeliCamera::~CHeliCamera()
{
}

// The reference swap below goes through the out-of-line MERefPtr::Clear
// (0x0041b700) and CRefHolder::AddRefHolder (0x00403f20), as in objectlist.cpp's
// DropEntries; the pragma keeps Clear a call and lets the rest inline. names guessed
#pragma inline_depth(0)
// FUNCTION: GRACHTEN 0x004424b0
void CHeliCamera::SetTarget(MEControl* p_target)
{
    if (m_target != p_target) {
        ((MERefPtr<MEReferencable>*)&m_target)->Clear();
        ((CRefHolder*)&m_target)->m_ptr = p_target;
        ((CRefHolder*)&m_target)->AddRefHolder();
    }
#pragma inline_depth()
    if (!m_target) {
        return;
    }

    // Above the target, at g_flyHeight high. names guessed
    METransform matrix = m_target->m_matrix; // name guessed
    MEVector3 eye = MEVector3(matrix.m_values[3], 0.0f, matrix.m_values[11])
        + MEVector3(matrix.m_values[2], 0.0f, matrix.m_values[10]) * g_flyDistance;
    eye.m_y = g_flyHeight;
    matrix.SetPosition(eye);
    m_matrix = matrix;
    m_velocity = MEVector3(0.0f, 0.0f, 0.0f);
    m_justPlaced = true;
    Update();
}

// The camera's numbers. names guessed

// GLOBAL: GRACHTEN 0x004ed5c0
static const float g_pull = 54.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed5c4
static const float g_turnRate = 3.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed5c8
static const float g_step = 0.1f; // name guessed

// GLOBAL: GRACHTEN 0x004ed5cc
static const float g_longestFrame = 2.0f; // name guessed

// The level's canal bounds. name guessed
static inline CCanalBounds* GetCanalBounds()
{
    return (CCanalBounds*) g_objectList.m_scenery->m_canalBounds;
}

// The update calls the three-float constructor at 0x00413490 for both
// products and the vector operations inside LengthOf and Times. Names guessed.
static inline CCameraVector ScaledBy(float p_scale, const MEVector3& p_vector)
{
    return CCameraVector(p_scale * p_vector.m_x, p_scale * p_vector.m_y, p_scale * p_vector.m_z);
}

static inline CCameraVector Scaled(const MEVector3& p_vector, float p_scale)
{
    return CCameraVector(p_vector.m_x * p_scale, p_vector.m_y * p_scale, p_vector.m_z * p_scale);
}

#pragma inline_depth(0)
static inline float LengthOf(const MEVector3& p_vector)
{
    return (float) sqrt(p_vector.LengthSquared());
}

static inline MEVector3 Times(const MEVector3& p_vector, float p_scale)
{
    return p_vector * p_scale;
}
#pragma inline_depth()

// When clamping the tilt the scale is loaded first for x and y. name guessed
static inline void NormalizeTilt(MEVector3& p_vector)
{
    float length; // name guessed
#pragma inline_depth(0)
    length = (float) sqrt(p_vector.LengthSquared());
#pragma inline_depth()
    float scale = 1.0f / length; // name guessed
    p_vector.m_x *= scale;
    p_vector.m_y *= CopyValue(scale);
    p_vector.m_z = CopyValue(p_vector.m_z) * scale;
}

// The same test, inlined in full where the update is not yet out of budget.
// name guessed
static inline bool IsTinyInline(const MEVector3& p_vector)
{
    float lengthSquared = p_vector.LengthSquared();
    return (int) ((*(const unsigned int*) &lengthSquared >> 23) & 0xff) - 0x7f <= -15;
}

// Flies after the target: in steps of at most a tenth of a second the
// velocity is pulled level towards it (harder over open water, outside the
// canal bounds) and kept below 1.1 times the target's speed. Then it looks at
// the target, at most 30 degrees down, and turns there at three times the
// frame time.
// FUNCTION: GRACHTEN 0x004425b0
void CHeliCamera::Update()
{
    if (!m_target) {
        return;
    }

    // names guessed
    float frameTime = g_game->m_frameTime * 0.001f;
    MEVector3 target = m_target->m_matrix.GetTranslation();
    MEVector3 eye = m_matrix.GetTranslation();
    float time = min(g_longestFrame, frameTime);

    // Fly after the target in steps of at most g_step. names guessed
    while (time > 0.0f) {
        float step = time > g_step ? g_step : time;
        CCameraVector level = Difference(target, eye);
        level.m_y = 0.0f;
        float distance = LengthOf(level);
        if (IsTiny(level)) {
            level = MEVector3(0.0f, 0.0f, 1.0f);
        }
        else {
            ScaleToOne(level);
        }

        MEVector3 force(0.0f, 0.0f, 0.0f);
        CCanalBounds* bounds = GetCanalBounds(); // name guessed
        if (!bounds->FindNode(MEVector2(eye.m_x, eye.m_z))) {
            force = Times(level, g_pull);
        }
        else {
            force = Times(level, (distance - g_flyDistance) * g_pull / g_flyDistance);
        }

        eye += Sum(ScaledBy(step, m_velocity), Times(force, step * step * 0.5f));
        m_velocity += Scaled(force, step);

        float speed = LengthOf(m_velocity);
        MEControl* control = m_target;
        float limit = LengthOf(control->m_velocity) * 1.1f;
        if (speed > limit) {
            m_velocity.Scale(limit / speed);
        }
        time -= g_step;
    }

    // Look at the target, at most this file's angle below level. names guessed
    MEVector3 look = target - eye;
    if (IsTiny(look)) {
        look = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        NormalizeView(look);
    }
    if (DotOf(look, MEVector3(0.0f, -1.0f, 0.0f)) > cos(g_maxDownAngle)) {
        look.m_y = 0.0f;
        if (IsTinyInline(look)) {
            look = MEVector3(0.0f, 0.0f, 1.0f);
        }
        else {
            NormalizeTilt(look);
        }
        look.m_y = -tan(g_maxDownAngle);
        NormalizeTilt(look);
    }

    MEVector3 side = MEVector3(0.0f, 1.0f, 0.0f).Cross(look); // name guessed
    CCameraVector up = CameraUp(look, side);                  // name guessed
    METransform view;                                         // name guessed
    view.m_values[0] = side.m_x;
    view.m_values[4] = side.m_y;
    view.m_values[8] = side.m_z;
    view.m_values[1] = up.m_x;
    view.m_values[5] = up.m_y;
    view.m_values[9] = up.m_z;
    view.m_values[2] = look.m_x;
    view.m_values[6] = look.m_y;
    view.m_values[10] = look.m_z;

    if (m_justPlaced) {
        view.SetPosition(eye);
        m_matrix = view;
        m_justPlaced = false;
        return;
    }

    float blend = (g_game->m_frameTime * 0.001f) * g_turnRate; // name guessed
    if (blend < 0.0f) {
        blend = 0.0f;
    }
    else if (blend > 1.0f) {
        blend = 1.0f;
    }
    view = m_matrix.Interpolate(view, blend);
    view.SetPosition(eye);
    m_matrix = view;
}
