/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mevector3.h"
#include "engine/metransform.h"
#include "engine/me3dapi.h"

// FUNCTION: GRACHTEN 0x0048f720
MELine::MELine(const MEVector3& p_from, const MEVector3& p_to) :
    m_origin(0.0f, 0.0f, 0.0f), m_direction(0.0f, 0.0f, 0.0f)
{
    m_origin = p_from;
    m_direction = p_to - p_from;
    m_direction.Normalize();
}

// The direction goes through the inverted rotation, transposed, as normals do.
// FUNCTION: GRACHTEN 0x0048f7d0
void MELine::Transform(const METransform& p_matrix)
{
    m_origin = p_matrix.TransformPoint(m_origin);
    m_direction = p_matrix.GetNormalTransform().TransformPoint(m_direction);
}
