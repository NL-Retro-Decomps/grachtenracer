/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <math.h>

#include "engine/mequaternion.h"

DECOMP_SIZE_ASSERT(MEQuaternion, 0x10)

// The out-of-line subtraction used by the physics navigator sits immediately
// before the quaternion constructor. name guessed.
// FUNCTION: GRACHTEN 0x00494da0
void MEVector3::Subtract(const MEVector3& p_other)
{
    m_x -= p_other.m_x;
    m_y -= p_other.m_y;
    m_z -= p_other.m_z;
}

// FUNCTION: GRACHTEN 0x00494dc0
MEQuaternion::MEQuaternion(const METransform& p_matrix)
{
    float trace = p_matrix.Get(0, 0) + (p_matrix.Get(1, 1) + p_matrix.Get(2, 2)); // name guessed
    if (trace >= 0.0f) {
        float root = sqrt(trace + 1.0f); // name guessed
        m_w = root * 0.5f;
        root = 0.5f / root;
        m_x = (p_matrix.Get(2, 1) - p_matrix.Get(1, 2)) * root;
        m_y = (p_matrix.Get(0, 2) - p_matrix.Get(2, 0)) * root;
        m_z = (p_matrix.Get(1, 0) - p_matrix.Get(0, 1)) * root;
        return;
    }

    // The largest of the three diagonal values. name guessed
    int i = 0;
    if (p_matrix.Get(1, 1) > p_matrix.Get(0, 0)) {
        i = 1;
    }
    if (p_matrix.Get(2, 2) > p_matrix.Get(i, i)) {
        i = 2;
    }
    switch (i) {
    case 0: {
        float root = sqrt(p_matrix.Get(0, 0) - (p_matrix.Get(1, 1) + p_matrix.Get(2, 2)) + 1.0f); // name guessed
        m_x = root * 0.5f;
        root = 0.5f / root;
        m_y = (p_matrix.Get(1, 0) + p_matrix.Get(0, 1)) * root;
        m_z = (p_matrix.Get(2, 0) + p_matrix.Get(0, 2)) * root;
        m_w = (p_matrix.Get(2, 1) - p_matrix.Get(1, 2)) * root;
        break;
    }
    case 1: {
        float root = sqrt(p_matrix.Get(1, 1) - (p_matrix.Get(0, 0) + p_matrix.Get(2, 2)) + 1.0f); // name guessed
        m_y = root * 0.5f;
        root = 0.5f / root;
        m_z = (p_matrix.Get(2, 1) + p_matrix.Get(1, 2)) * root;
        m_x = (p_matrix.Get(1, 0) + p_matrix.Get(0, 1)) * root;
        m_w = (p_matrix.Get(0, 2) - p_matrix.Get(2, 0)) * root;
        break;
    }
    case 2: {
        float root = sqrt(p_matrix.Get(2, 2) - (p_matrix.Get(0, 0) + p_matrix.Get(1, 1)) + 1.0f); // name guessed
        m_z = root * 0.5f;
        root = 0.5f / root;
        m_x = (p_matrix.Get(2, 0) + p_matrix.Get(0, 2)) * root;
        m_y = (p_matrix.Get(2, 1) + p_matrix.Get(1, 2)) * root;
        m_w = (p_matrix.Get(1, 0) - p_matrix.Get(0, 1)) * root;
        break;
    }
    }
}

// FUNCTION: GRACHTEN 0x00494f50
METransform MEQuaternion::ToMatrix() const
{
    float x2 = m_x + m_x; // name guessed
    float y2 = m_y + m_y; // name guessed
    float z2 = m_z + m_z; // name guessed
    float wx = x2 * m_w;  // name guessed
    float wy = y2 * m_w;  // name guessed
    float wz = z2 * m_w;  // name guessed
    float xx = x2 * m_x;  // name guessed
    float xy = y2 * m_x;  // name guessed
    float xz = z2 * m_x;  // name guessed
    float yy = y2 * m_y;  // name guessed
    float yz = z2 * m_y;  // name guessed
    float zz = z2 * m_z;  // name guessed
    METransform result;
    result.m_values[0] = 1.0f - (zz + yy);
    result.m_values[1] = xy - wz;
    result.m_values[2] = xz + wy;
    result.m_values[4] = xy + wz;
    result.m_values[5] = 1.0f - (zz + xx);
    result.m_values[6] = yz - wx;
    result.m_values[8] = xz - wy;
    result.m_values[9] = yz + wx;
    result.m_values[10] = 1.0f - (yy + xx);
    return result;
}

// Spherical interpolation from this rotation (p_t 0) to p_to (p_t 1), the
// short way round. name guessed
// FUNCTION: GRACHTEN 0x00495070
MEQuaternion MEQuaternion::Slerp(const MEQuaternion& p_to, float p_t) const
{
    float cosine = m_x * p_to.m_x + m_y * p_to.m_y + m_z * p_to.m_z + m_w * p_to.m_w; // name guessed
    MEQuaternion to; // name guessed
    if (cosine < 0.0f) {
        to = MEQuaternion(-p_to.m_x, -p_to.m_y, -p_to.m_z, -p_to.m_w);
        cosine = -cosine;
    }
    else {
        to = p_to;
    }
    float from; // name guessed: the weights
    float weight;
    if (1.0f - cosine > 0.0001f) {
        float angle = acos(cosine); // name guessed
        float sine = sin(angle);    // name guessed
        from = sin((1.0f - p_t) * angle) / sine;
        weight = sin(p_t * angle) / sine;
    }
    else {
        from = 1.0f - p_t;
        weight = p_t;
    }
    MEQuaternion result; // name guessed
    result.m_x = from * m_x + to.m_x * weight;
    result.m_y = to.m_y * weight + from * m_y;
    result.m_z = to.m_z * weight + from * m_z;
    result.m_w = from * m_w + to.m_w * weight;
    return result;
}
