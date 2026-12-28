/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <math.h>

#include "engine/mecontrol.h"
#include "engine/mevector3.h"
#include "engine/metransform.h"
#include "engine/me3dapi.h"

// The original squares each column's z first, then y, then x: the squared
// length written out with the y and z terms grouped, per column, in its own
// MEVector3 local. name guessed
// FUNCTION: GRACHTEN 0x004980c0
void MESphere::Transform(const METransform& p_matrix)
{
    m_center = p_matrix.TransformPoint(m_center);
    MEVector3 col0(p_matrix.Get(0, 0), p_matrix.Get(1, 0), p_matrix.Get(2, 0)); // name guessed
    float x = (col0.m_y * col0.m_y + col0.m_z * col0.m_z) + col0.m_x * col0.m_x;
    MEVector3 col1(p_matrix.Get(0, 1), p_matrix.Get(1, 1), p_matrix.Get(2, 1)); // name guessed
    float y = (col1.m_y * col1.m_y + col1.m_z * col1.m_z) + col1.m_x * col1.m_x;
    MEVector3 col2(p_matrix.Get(0, 2), p_matrix.Get(1, 2), p_matrix.Get(2, 2)); // name guessed
    float z = (col2.m_y * col2.m_y + col2.m_z * col2.m_z) + col2.m_x * col2.m_x;
    float scale = x > y ? x : y;
    scale = scale > z ? scale : z;
    m_radius *= sqrt(scale);
}

// FUNCTION: GRACHTEN 0x00498180
void MESphere::TransformUniform(const METransform& p_matrix)
{
    m_center = p_matrix.TransformPoint(m_center);
    m_radius *= MEVector3(p_matrix.Get(0, 0), p_matrix.Get(1, 0), p_matrix.Get(2, 0)).Length();
}

// The local condition keeps the original loop and return-block order.
// FUNCTION: GRACHTEN 0x004981e0
bool MESphere::IsInside(const MEPlaneList& p_planes) const
{
    for (int i = 0; i < p_planes.m_count; i++) {
        bool cond = !(MEPlaneDistance(p_planes.m_planes[i], m_center) > -m_radius); // name guessed
        if (cond) {
            return false;
        }
    }
    return true;
}
