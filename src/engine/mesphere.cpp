#include <math.h>

#include "engine/mevector3.h"
#include "engine/metransform.h"
#include "engine/me3dapi.h"

// 95%: the original multiplies the first column in the order z, y, x; the
// other two columns match.
// FUNCTION: GRACHTEN 0x004980c0
void MESphere::Transform(const METransform& p_matrix)
{
    m_center = p_matrix.TransformPoint(m_center);
    float x = MEVector3(p_matrix.Get(0, 0), p_matrix.Get(1, 0), p_matrix.Get(2, 0)).LengthSquared();
    float y = MEVector3(p_matrix.Get(0, 1), p_matrix.Get(1, 1), p_matrix.Get(2, 1)).LengthSquared();
    float z = MEVector3(p_matrix.Get(0, 2), p_matrix.Get(1, 2), p_matrix.Get(2, 2)).LengthSquared();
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

// 75%: the original puts "return true" after "return false" and jumps back
// to the top of the loop.
// FUNCTION: GRACHTEN 0x004981e0
bool MESphere::IsInside(const MEPlaneList& p_planes) const
{
    for (int i = 0; i < p_planes.m_count; i++) {
        if (!(MEPlaneDistance(p_planes.m_planes[i], m_center) > -m_radius)) {
            return false;
        }
    }
    return true;
}
