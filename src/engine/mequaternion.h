/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEQUATERNION_H
#define MEQUATERNION_H

#include <math.h>

#include "decomp.h"
#include "engine/metransform.h"

// A rotation as a quaternion. Only METransform::Interpolate (0x0046b0b0) and
// the chase camera use it, so it has no RTTI name. name guessed
struct MEQuaternion { // SIZE 0x10
    MEQuaternion() {}
    MEQuaternion(float p_x, float p_y, float p_z, float p_w) : m_x(p_x), m_y(p_y), m_z(p_z), m_w(p_w) {}
    MEQuaternion(const METransform& p_matrix); // the rotation part of the matrix

    METransform ToMatrix() const;                                   // name guessed
    float Length() const { return sqrt(m_x * m_x + m_y * m_y + m_z * m_z + m_w * m_w); } // name guessed
    MEQuaternion Slerp(const MEQuaternion& p_to, float p_t) const; // name guessed
    float LengthSquared() const;                                    // 0x0043f270, name guessed: in game/chasecamera.cpp
    MEQuaternion& Scale(float p_scale);                             // 0x0043f2a0, name guessed: in game/chasecamera.cpp

    // Only seen inlined, in METransform::Interpolate. Scaling through /= and *=
    // gives its order of loads; Scale does not.
    MEQuaternion& operator*=(float p_scale)
    {
        m_x *= p_scale;
        m_y *= p_scale;
        m_z *= p_scale;
        m_w *= p_scale;
        return *this;
    }
    MEQuaternion& operator/=(float p_divisor) { return *this *= 1.0f / p_divisor; }
    void Normalize() { *this /= Length(); } // name guessed

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_w; // 0x0c
};

// Length 1, by value. Inlined into METransform::Interpolate. name guessed
inline MEQuaternion MENormalize(const MEQuaternion& p_quaternion)
{
    MEQuaternion result = p_quaternion; // name guessed
    result.Normalize();
    return result;
}

#endif // MEQUATERNION_H
