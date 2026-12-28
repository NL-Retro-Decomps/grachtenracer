/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef CAMERAUTIL_H
#define CAMERAUTIL_H

#include "engine/mecontrol.h"
#include "engine/methreedwords.h"

// The cameras use MEHit's layout but call CThreeDwords() to zero the
// second vector (0x00404520). The MEHit* casts rely on VC6 giving both
// vector types the same layout of three floats. Names guessed.
struct CCameraHit { // SIZE 0x20
    MEVector3 m_point;
    CThreeDwords m_normal;
    float m_depth;
    MEControl* m_control;
    CCameraHit() : m_point(0.0f, 0.0f, 0.0f), m_normal(), m_depth(0.0f), m_control(NULL) {}
};

// The cameras use MEVector3 with the out-of-line constructor at 0x00413490
// and the scale operation at 0x00441470. Names guessed.
struct CCameraVector : public MEVector3 { // SIZE 0x0c
    CCameraVector(float p_x, float p_y, float p_z);
    CCameraVector& operator=(const MEVector3& p_other)
    {
        MEVector3::operator=(p_other);
        return *this;
    }

    void Scale(float p_scale); // 0x00441470
};

// Names guessed
static inline CCameraVector Sum(const MEVector3& p_a, const MEVector3& p_b)
{
    return CCameraVector(p_a.m_x + p_b.m_x, p_a.m_y + p_b.m_y, p_a.m_z + p_b.m_z);
}

static inline CCameraVector Difference(const MEVector3& p_a, const MEVector3& p_b)
{
    return CCameraVector(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

// name guessed: returns its argument through a local copy. VC6 then loads
// this operand first in the commutative x87 operations below, as in the exe.
static inline float CopyValue(float p_value)
{
    float value = p_value;
    return value;
}

// The up vector is the cross product of the view direction and the side
// vector. Five of the six products load the side component first. name guessed
static inline CCameraVector CameraUp(const MEVector3& p_forward, const MEVector3& p_side)
{
    return CCameraVector(
        p_forward.m_y * CopyValue(p_side.m_z) - p_forward.m_z * CopyValue(p_side.m_y),
        p_forward.m_z * p_side.m_x - p_forward.m_x * CopyValue(p_side.m_z),
        p_forward.m_x * CopyValue(p_side.m_y) - p_forward.m_y * CopyValue(p_side.m_x)
    );
}

// The camera updates inline these helpers and keep the vector operations
// inside them as calls. Names guessed.
#pragma inline_depth(0)
static inline bool IsTiny(const MEVector3& p_vector)
{
    float lengthSquared = p_vector.LengthSquared();
    return (int) ((*(const unsigned int*) &lengthSquared >> 23) & 0xff) - 0x7f <= -15;
}

static inline float DotOf(const MEVector3& p_a, const MEVector3& p_b)
{
    return p_a.Dot(p_b);
}

static inline void ScaleToOne(CCameraVector& p_vector)
{
    float length = (float) sqrt(p_vector.LengthSquared()); // name guessed
    p_vector.Scale(1.0f / length);
}
#pragma inline_depth()

// In the view direction only LengthSquared stays out of line. name guessed
static inline void NormalizeView(MEVector3& p_vector)
{
    float length; // name guessed
#pragma inline_depth(0)
    length = (float) sqrt(p_vector.LengthSquared());
#pragma inline_depth()
    float scale = 1.0f / length; // name guessed
    p_vector.m_x = CopyValue(p_vector.m_x) * scale;
    p_vector.m_y *= CopyValue(scale);
    p_vector.m_z = CopyValue(p_vector.m_z) * scale;
}

#endif // CAMERAUTIL_H
