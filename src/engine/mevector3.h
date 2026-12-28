/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEVECTOR3_H
#define MEVECTOR3_H

#include <math.h>

// Class name not known yet. Three floats, passed by value.
struct MEVector3 {
    MEVector3() {}
    MEVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    MEVector3(const MEVector3& p_other) : m_x(p_other.m_x), m_y(p_other.m_y), m_z(p_other.m_z) {}

    // CWaterActuator::Apply calls the unary minus for its final pair of forces.
    // FUNCTION: GRACHTEN 0x00459d40
    MEVector3 operator-() const { return MEVector3(-m_x, -m_y, -m_z); }
    // The out-of-line subtraction is in game/fixedcamera.cpp.
    // FUNCTION: GRACHTEN 0x00440a70
    MEVector3 operator-(const MEVector3& p_other) const
    {
        return MEVector3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    float Length() const { return sqrt(LengthSquared()); } // name guessed
    // The out-of-line copy is the chase camera's (game/chasecamera.cpp).
    // FUNCTION: GRACHTEN 0x00423230
    float LengthSquared() const { return m_x * m_x + m_y * m_y + m_z * m_z; } // name guessed
    // Scales to length 1. name guessed
    void Normalize()
    {
        float scale = 1.0f / Length();
        m_x *= scale;
        m_y *= scale;
        m_z *= scale;
    }
    // The normalized copy, returned by value; the out-of-line copy is at
    // 0x0041c460 in game/newprofilemenu.cpp. name guessed
    MEVector3 GetNormalized() const; // name guessed
    // The out-of-line copy is CFixedCamera::Update's (game/fixedcamera.cpp).
    // FUNCTION: GRACHTEN 0x00433310
    float Dot(const MEVector3& p_other) const { return m_x * p_other.m_x + m_y * p_other.m_y + m_z * p_other.m_z; } // name guessed

    // Multiplies in place. The cameras call an out-of-line copy at
    // 0x00441470 (game/floatingcontrol.cpp). name guessed
    void Scale(float p_scale)
    {
        m_x *= p_scale;
        m_y *= p_scale;
        m_z *= p_scale;
    }

    // FUNCTION: GRACHTEN 0x0041f070
    MEVector3 operator*(float p_scale) const
    {
        return MEVector3(m_x * p_scale, m_y * p_scale, m_z * p_scale);
    }

    // FUNCTION: GRACHTEN 0x00415a20
    MEVector3 operator+(const MEVector3& p_other) const
    {
        return MEVector3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    MEVector3& operator+=(const MEVector3& p_other)
    {
        m_x += p_other.m_x;
        m_y += p_other.m_y;
        m_z += p_other.m_z;
        return *this;
    }

    // name guessed
    MEVector3 Cross(const MEVector3& p_other) const
    {
        return MEVector3(
            m_y * p_other.m_z - m_z * p_other.m_y,
            m_z * p_other.m_x - m_x * p_other.m_z,
            m_x * p_other.m_y - m_y * p_other.m_x
        );
    }

    MEVector3& SetZero();                                // name guessed: in engine/meface.cpp
    MEVector3 Difference(const MEVector3& p_other) const; // name guessed: out-of-line subtraction
    MEVector3 Negated() const;                           // name guessed, out-of-line unary minus
    void Subtract(const MEVector3& p_other);             // name guessed: this -= p_other, in engine/mevector3.cpp
    MEVector3 operator/(float p_divisor) const;          // name guessed: like MEVector2::operator/, in engine/mevector3.cpp
    MEVector3 Perpendicular() const;                     // name guessed: a vector at right angles, in the plane of the larger of x and y
    bool IsInFrontOf(const struct MEPlane& p_plane) const; // name guessed
    MEVector3 GetAngles() const;                         // name guessed: yaw, pitch and 0

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

// The scale first. The strafing camera (0x0048b260) inlines this but calls
// the member operator* inside it; defining it under inline_depth(0) gives
// that. name guessed
#pragma inline_depth(0)
inline MEVector3 operator*(float p_scale, const MEVector3& p_vector)
{
    return p_vector * p_scale;
}
#pragma inline_depth()

class METransform;

// Name guessed. A point is in the plane when the normal times the point is
// m_distance. The functions are in engine/meplane.cpp.
struct MEPlane {
    // Inline: MEPlaneList's constructor (0x004a48d0) inlines it. ME3DAPI's
    // constructor reaches it through MEPlaneList's inline default constructor,
    // and VC6 does not inline that second level, so this copy stays.
    // FUNCTION: GRACHTEN 0x0047c480
    MEPlane() : m_normal(0.0f, 0.0f, 0.0f)
    {
        m_normal = MEVector3(0.0f, 1.0f, 0.0f);
        m_distance = 0.0f;
    }
    MEPlane(const MEVector3& p_a, const MEVector3& p_b, const MEVector3& p_c); // through three points

    // UpdateClipPlanes calls this constructor. MEBoundingBox::Intersects
    // inlines it for the six axis-aligned faces. Parameter names guessed.
    // FUNCTION: GRACHTEN 0x0047c4c0
    MEPlane(const MEVector3& p_point, const MEVector3& p_normal) : m_normal(0.0f, 0.0f, 0.0f)
    {
        m_normal = p_normal;
        m_distance = p_point.m_z * p_normal.m_z + p_point.m_y * p_normal.m_y + p_point.m_x * p_normal.m_x;
    }

    MEPlane(const MEVector3& p_normal, float p_distance) : m_distance(p_distance) { m_normal = p_normal; }

    MEVector3 GetPoint() const;                  // name guessed: a point of the plane on one of the axes
    void Transform(const METransform& p_matrix); // name guessed

    MEVector3 m_normal; // 0x00
    float m_distance;   // 0x0c
};

// name guessed: how far the point lies in front of the plane
float MEPlaneDistance(const MEPlane& p_plane, const MEVector3& p_point);

struct MEPlaneList;

// A line through m_origin along m_direction. name guessed; the functions
// are in engine/meplane.cpp. ME3DAPI::Unproject makes one for the level
// editor's mouse picking.
struct MELine {
    MELine() {}
    MELine(const MEVector3& p_from, const MEVector3& p_to); // from p_from towards p_to, the direction of length 1
    void Transform(const METransform& p_matrix);            // name guessed

    MEVector3 m_origin;    // 0x00
    MEVector3 m_direction; // 0x0c
};

// The straight piece from m_from to m_to. name guessed
struct MESegment {
    MEVector3 m_from; // 0x00
    MEVector3 m_to;   // 0x0c
};

// A bounding sphere. Name guessed; the functions are in engine/meplane.cpp.
struct MESphere {
    MESphere() : m_center(0.0f, 0.0f, 0.0f), m_radius(0.0f) {}
    explicit MESphere(const class MEBoundingBox& p_box);

    void Transform(const METransform& p_matrix);         // name guessed: scales by the longest axis
    void TransformUniform(const METransform& p_matrix);  // name guessed: scales by the x axis
    bool IsInside(const MEPlaneList& p_planes) const;    // name guessed: not behind any of the planes

    MEVector3 m_center; // 0x00
    float m_radius;     // 0x0c
};

// SYNTHETIC: GRACHTEN 0x00493db0
// ??0MESphere@@QAE@ABU0@@Z

#endif // MEVECTOR3_H
