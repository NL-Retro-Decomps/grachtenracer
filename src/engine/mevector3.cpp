#include <math.h>

#include "engine/mevector3.h"
#include "engine/memath.h"

// FUNCTION: GRACHTEN 0x0048b700
MEVector3 MEVector3::Perpendicular() const
{
    if (fabs(m_x) > fabs(m_y)) {
        return MEVector3(-m_z, 0.0f, m_x);
    }
    return MEVector3(0.0f, -m_z, m_y);
}

// FUNCTION: GRACHTEN 0x0048b750
bool MEVector3::IsInFrontOf(const MEPlane& p_plane) const
{
    return MEPlaneDistance(p_plane, *this) >= 0.0f;
}

// FUNCTION: GRACHTEN 0x0048b780
MEVector3 MEVector3::GetAngles() const
{
    return MEVector3(MEAngle(m_x, m_z), -MEAngle(m_y, sqrt(m_x * m_x + m_z * m_z)), 0.0f);
}
