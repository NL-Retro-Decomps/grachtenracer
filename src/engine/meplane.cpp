#include <math.h>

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
    m_direction = p_matrix.FUN_0046b030().TransformPoint(m_direction);
}

// FUNCTION: GRACHTEN 0x00497e40
MEPlane::MEPlane(const MEVector3& p_a, const MEVector3& p_b, const MEVector3& p_c) : m_normal(0.0f, 0.0f, 0.0f)
{
    m_normal = (p_b - p_a).Cross(p_c - p_b);
    float scale = 1.0f / m_normal.Length();
    m_normal.m_x *= scale;
    m_normal.m_y *= scale;
    m_normal.m_z *= scale;
    m_distance = m_normal.m_x * p_a.m_x + m_normal.m_y * p_a.m_y + m_normal.m_z * p_a.m_z;
}

// FUNCTION: GRACHTEN 0x00497f30
MEVector3 MEPlane::GetPoint() const
{
    // On the axis where the normal is largest.
    return fabs(m_normal.m_x) > fabs(m_normal.m_y)
        ? (fabs(m_normal.m_x) > fabs(m_normal.m_z) ? MEVector3(m_distance / m_normal.m_x, 0.0f, 0.0f)
                                                   : MEVector3(0.0f, 0.0f, m_distance / m_normal.m_z))
        : (fabs(m_normal.m_y) > fabs(m_normal.m_z) ? MEVector3(0.0f, m_distance / m_normal.m_y, 0.0f)
                                                   : MEVector3(0.0f, 0.0f, m_distance / m_normal.m_z));
}

// FUNCTION: GRACHTEN 0x00498010
void MEPlane::Transform(const METransform& p_matrix)
{
    MEVector3 point = p_matrix.TransformPoint(GetPoint());
    m_normal = p_matrix.FUN_0046b030().TransformPoint(m_normal);
    m_distance = m_normal.m_x * point.m_x + m_normal.m_z * point.m_z + m_normal.m_y * point.m_y;
}

// FUNCTION: GRACHTEN 0x00498080
float MEPlaneDistance(const MEPlane& p_plane, const MEVector3& p_point)
{
    return p_plane.m_normal.m_x * p_point.m_x + p_plane.m_normal.m_y * p_point.m_y + p_plane.m_normal.m_z * p_point.m_z
         - p_plane.m_distance;
}
