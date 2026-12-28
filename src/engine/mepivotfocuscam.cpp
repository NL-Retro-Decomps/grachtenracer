/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mecontrol.h"
#include "engine/audio/meaudio.h"
#include "engine/memath.h"
#include "game/game.h"

#include <math.h>

// The original's CThreeDwords constructor is inline: the cameras whose inline
// budget ran out call its out-of-line copy (0x00404520, game/unknowns.cpp),
// this constructor zeroes the four members in place. This file gets the
// inline body; the others keep calling the copy, as their budgets do.
inline CThreeDwords::CThreeDwords() : m_x(0), m_y(0), m_z(0)
{
}

// FUNCTION: GRACHTEN 0x0041e7d0
MEPivotFocusCam::MEPivotFocusCam(CThreeDwords p_focus, CThreeDwords p_pivot, float p_distance)
    : MECameraControl(NULL), m_speed(0.001f), m_turnSound(NULL), m_arrived(false)
{
    SetFocus(p_focus, 0);
    m_targetDistance = p_distance;
    UpdateTargetAngles();
    m_distance = p_distance;
    SetPivot(p_pivot, false);
    m_turnSound = g_audioManager->GetStereoSource("Media\\Menu\\Main\\MainSel.wav", (MEObject*) this, false);
}

// FUNCTION: GRACHTEN 0x0041e8e0
CString MEPivotFocusCam::GetName()
{
    return "Pivot/Focus Camera";
}

// FUNCTION: GRACHTEN 0x0041e930
MEPivotFocusCam::~MEPivotFocusCam()
{
    if (m_turnSound) {
        delete m_turnSound;
    }
}

// FUNCTION: GRACHTEN 0x0041e990
void MEPivotFocusCam::SetFocus(CThreeDwords p_focus, undefined4 p_now)
{
    m_arrived = false;
    MEVector3 position = m_matrix.GetPosition();
    position.m_y = p_focus.m_y;
    m_matrix.SetPosition(position);
    m_focus = p_focus;
    UpdateTargetAngles();
}

// FUNCTION: GRACHTEN 0x0041e9f0
void MEPivotFocusCam::SetDistance(float p_distance, bool p_now)
{
    m_targetDistance = p_distance;
    UpdateTargetAngles();
    if (p_now) {
        m_distance = p_distance;
    }
    else {
        m_arrived = false;
    }
}

// FUNCTION: GRACHTEN 0x0041ea30
void MEPivotFocusCam::SetPivot(CThreeDwords p_pivot, bool p_now)
{
    m_pivot = p_pivot;
    UpdateTargetAngles();
    if (p_now) {
        m_angles = m_targetAngles;
        return;
    }
    m_arrived = false;
    if (fabs(m_angles.m_x - m_targetAngles.m_x) > MEDegToRad(0.5f) ||
        fabs(m_angles.m_y - m_targetAngles.m_y) > MEDegToRad(0.5f)) {
        if (m_turnSound) {
            m_turnSound->Rewind();
            m_turnSound->Play(false);
        }
    }
}

// Brings the angle into 0 to 2 pi, in place. name guessed
static inline float WrapAngle(float& p_angle)
{
    while (p_angle < 0.0f) {
        p_angle += 6.2831855f;
    }
    while (p_angle > 6.2831855f) {
        p_angle -= 6.2831855f;
    }
    return p_angle;
}

// The angles the camera turns to: the yaw from the pivot
// towards the focus, and the pitch from where the camera would be at the
// distance it moves to.
// FUNCTION: GRACHTEN 0x0041eae0
void MEPivotFocusCam::UpdateTargetAngles()
{
    MEVector3 direction = (const MEVector3&) m_pivot - (const MEVector3&) m_focus; // name guessed
    (MEVector3&) m_targetAngles = direction.GetAngles();
    m_targetAngles.m_x = WrapAngle(m_targetAngles.m_x);

    METransform matrix; // name guessed
    matrix.SetPosition((const MEVector3&) m_focus);
    matrix.SetAngles(MEVector3(m_targetAngles.m_x, 0.0f, 0.0f));
    float distance = m_targetDistance;
    matrix.Translate(matrix.GetAxisZ() * distance);
    MEVector3 offset = (const MEVector3&) m_pivot - matrix.GetPosition(); // name guessed
    m_targetAngles.m_y = offset.GetAngles().m_y;
    m_targetAngles.m_z = 0.0f;
}

// FUNCTION: GRACHTEN 0x0041ec70
void MEPivotFocusCam::SetSpeed(float p_speed)
{
    m_speed = p_speed;
}

// True when either of the two angles is still more than half a degree
// away from the one it is turning to.
// FUNCTION: GRACHTEN 0x0041ec80
bool MEPivotFocusCam::IsTurning()
{
    return fabs(m_angles.m_x - m_targetAngles.m_x) > MEDegToRad(0.5f) ||
           fabs(m_angles.m_y - m_targetAngles.m_y) > MEDegToRad(0.5f);
}

// True when the distance is more than 0.01 away from its target.
// FUNCTION: GRACHTEN 0x0041ecc0
bool MEPivotFocusCam::IsZooming()
{
    return fabs(m_distance - m_targetDistance) > 0.01f;
}

// The float's bits without the sign. name guessed
static inline float AbsOf(float p_value)
{
    unsigned int bits = *(unsigned int*) &p_value & 0x7fffffff;
    return *(float*) &bits;
}

// The same turn the shorter way round, -pi to pi. name guessed
static inline float ShorterWay(float p_angle)
{
    if (p_angle > 3.1415927f) {
        p_angle -= 6.2831855f;
    }
    if (p_angle < -3.1415927f) {
        p_angle += 6.2831855f;
    }
    return p_angle;
}

// Moves the distance and turns the angles towards their targets, the angles the
// shorter way round, then places the camera
// behind the focus. Once all are close it stops until something new is set.
// FUNCTION: GRACHTEN 0x0041ecf0
void MEPivotFocusCam::Update()
{
    if (m_arrived) {
        return;
    }

    int frameTime = g_game->m_frameTime; // name guessed
    if (m_distance != m_targetDistance) {
        m_distance += (m_targetDistance - m_distance) * min(1.0f, frameTime * m_speed);
    }

    float turn = ShorterWay(m_targetAngles.m_x - WrapAngle(m_angles.m_x)); // name guessed
    m_angles.m_x += min(1.0f, frameTime * m_speed) * turn;
    m_turnSpeed = AbsOf(turn * m_speed * 1000.0f);

    turn = ShorterWay(m_targetAngles.m_y - WrapAngle(m_angles.m_y));
    m_angles.m_y += min(1.0f, frameTime * m_speed) * turn;
    m_angles.m_z = 0.0f;

    METransform matrix; // name guessed
    matrix.SetPosition((const MEVector3&) m_focus);
    matrix.SetAngles(MEVector3(m_angles.m_x, 0.0f, m_angles.m_z));
    matrix.Translate(m_distance * matrix.GetAxisZ());
    if (m_distance > 0.0f) {
        matrix.SetAngles(MEVector3(m_angles.m_x - 3.1415927f, m_angles.m_y, m_angles.m_z));
    }
    else {
        matrix.SetAngles((const MEVector3&) m_angles);
    }

    if (!IsTurning() && !IsZooming()) {
        m_targetDistance = m_distance;
        m_targetAngles.m_x = m_angles.m_x;
        m_arrived = true;
    }
    m_matrix = matrix;
}
