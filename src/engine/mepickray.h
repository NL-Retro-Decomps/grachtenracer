/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEPICKRAY_H
#define MEPICKRAY_H

#include "engine/mevector3.h"

// The ray's direction starts at zero (0x00404520). The separate subtraction
// folds with MEVector3::operator- (0x00440a70) without moving that operator
// out of fixedcamera.obj, as in CAvoidBoatsVector. Name guessed.
struct MEPickVector : public MEVector3 { // SIZE 0x0c
    MEPickVector()
    {
        m_z = m_y = m_x = 0.0f;
    }

    __forceinline MEPickVector(float p_x, float p_y, float p_z)
    {
        m_x = p_x;
        m_y = p_y;
        m_z = p_z;
    }

    MEPickVector operator-(const MEVector3& p_other) const
    {
        return MEPickVector(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }
};

// What the models' pick functions test: the segment from m_from to m_to, and
// its direction of length 1. MEModelControl's slot 0x28 (0x0047f920) and
// MEModelPart::Pick build one inline. Struct and member names guessed.
struct MEPickRay { // SIZE 0x24
    MEPickRay() {}
    MEPickRay(const MEVector3& p_from, const MEVector3& p_to)
        : m_from(0.0f, 0.0f, 0.0f), m_to(0.0f, 0.0f, 0.0f)
    {
        m_from = p_from;
        m_to.MEVector3::operator=(p_to);
        m_direction = m_to - m_from;
#pragma inline_depth(0) // Both callers keep the call to LengthSquared.
        float length = (float) sqrt(m_direction.LengthSquared()); // name guessed
#pragma inline_depth()
        m_direction.Scale(1.0f / length);
    }

    // The first two members, as the segment tests take them.
    const MESegment& GetSegment() const { return *(const MESegment*) this; }

    MEVector3 m_from;         // 0x00
    MEPickVector m_to;        // 0x0c
    MEPickVector m_direction; // 0x18
};

#endif // MEPICKRAY_H
