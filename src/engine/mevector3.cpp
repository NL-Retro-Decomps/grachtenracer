#include <math.h>

#include "engine/mevector3.h"
#include "engine/memath.h"
#include "engine/metransform.h"

// Bounce gives the second body the opposite impulse. This folds with
// unary minus at 0x00459d40 and leaves that copy in waterphysics.obj.
// name guessed
MEVector3 MEVector3::Negated() const
{
    return -*this;
}

// The draw list calls this out of line. It folds with operator- without
// moving the operator's own copy out of fixedcamera.obj. name guessed
MEVector3 MEVector3::Difference(const MEVector3& p_other) const
{
    return *this - p_other;
}

// name guessed: the twin MEVector2::operator/ at 0x0042c750 has the same
// shape; the callers pass the length they measured with 0x00423230 and fsqrt
// FUNCTION: GRACHTEN 0x004332e0
MEVector3 MEVector3::operator/(float p_divisor) const
{
    float scale = 1.0f / p_divisor;
    return MEVector3(m_x * scale, m_y * scale, m_z * scale);
}

// FUNCTION: GRACHTEN 0x0048b6c0
MEVector3 METransform::GetAxisX() const
{
    return MEVector3(m_unk0x00[0], m_unk0x00[4], m_unk0x00[8]);
}

// FUNCTION: GRACHTEN 0x0048b6e0
MEVector3 METransform::GetAxisY() const
{
    return MEVector3(m_unk0x00[1], m_unk0x00[5], m_unk0x00[9]);
}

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

// The physics navigator calls this out of line; the copy sits before the
// quaternion code at 0x00494dc0, so its own file is not known.
// FUNCTION: GRACHTEN 0x00494da0
void MEVector3::Subtract(const MEVector3& p_other)
{
    m_x -= p_other.m_x;
    m_y -= p_other.m_y;
    m_z -= p_other.m_z;
}
