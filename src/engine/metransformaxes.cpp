/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// Keep the out-of-line axis methods separate from memtransform.cpp, which
// calls SetAxisZ. The setters and MoveForward appear in the editor code.
// The two axis getters precede the vector methods at 0x0048b700.

#include "engine/metransform.h"
#include "engine/memath.h"

// Out of line near the end of the level editor's code; the level editor and
// 0x00440a05 call it. name guessed
// FUNCTION: GRACHTEN 0x0042c790
void METransform::SetAxisX(const MEVector3& p_axis)
{
    m_values[0] = p_axis.m_x;
    m_values[4] = p_axis.m_y;
    m_values[8] = p_axis.m_z;
}

// FUNCTION: GRACHTEN 0x0042c7b0
void METransform::SetAxisY(const MEVector3& p_axis)
{
    m_values[1] = p_axis.m_x;
    m_values[5] = p_axis.m_y;
    m_values[9] = p_axis.m_z;
}

// FUNCTION: GRACHTEN 0x0042c7d0
void METransform::SetAxisZ(const MEVector3& p_axis)
{
    m_values[2] = p_axis.m_x;
    m_values[6] = p_axis.m_y;
    m_values[10] = p_axis.m_z;
}

// Only the level editor calls it. name guessed
// FUNCTION: GRACHTEN 0x0042c7f0
void METransform::MoveForward(float p_distance)
{
    Translate(GetAxisZ() * p_distance);
}

// FUNCTION: GRACHTEN 0x0048b6c0
MEVector3 METransform::GetAxisX() const
{
    return MEVector3(m_values[0], m_values[4], m_values[8]);
}

// FUNCTION: GRACHTEN 0x0048b6e0
MEVector3 METransform::GetAxisY() const
{
    return MEVector3(m_values[1], m_values[5], m_values[9]);
}

// FUNCTION: GRACHTEN 0x0048b700
MEVector3 MEVector3::Perpendicular() const
{
    if (fabs(m_x) > fabs(m_y)) {
        return MEVector3(-m_z, 0.0f, m_x);
    }
    return MEVector3(0.0f, -m_z, m_y);
}

// FUNCTION: GRACHTEN 0x0048b750
bool MEVector3::IsInFrontOf(const MEPlane& p_plane) const
{
    return MEPlaneDistance(p_plane, *this) >= 0.0f;
}

// FUNCTION: GRACHTEN 0x0048b780
MEVector3 MEVector3::GetAngles() const
{
    return MEVector3(MEAngle(m_x, m_z), -MEAngle(m_y, sqrt(m_x * m_x + m_z * m_z)), 0.0f);
}
