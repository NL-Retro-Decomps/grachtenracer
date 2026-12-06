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
    void Scale(float p_scale);                                      // 0x0043f2a0, name guessed: in game/chasecamera.cpp

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
    float m_w; // 0x0c
};

// Length 1, by value. Inlined into METransform::Interpolate. name guessed
inline MEQuaternion MENormalize(MEQuaternion p_quaternion)
{
    float length = p_quaternion.Length(); // name guessed
    float scale = 1.0f / length;          // name guessed
    p_quaternion.m_x *= scale;
    p_quaternion.m_y *= scale;
    p_quaternion.m_z *= scale;
    p_quaternion.m_w *= scale;
    return p_quaternion;
}

#endif // MEQUATERNION_H
