#include "decomp.h"

#include <math.h>

#include "engine/memath.h" // MEExponent
#include "engine/metransform.h"
#include "engine/mevector3.h"

// In the exe this function is a source file of its own, between the pick-ups
// and CGameInfoParams; its guard initializer (0x00464cb0) comes before it.

// The value through a local copy; it fixes the x87 operand order of a
// product (docs/COMPILER.md). name guessed
static inline float CopyValue(float p_value)
{
    float value = p_value;
    return value;
}

// The transform turned upright: the same position, the Y axis straight up
// and the Z axis the old one laid flat on the water (straight ahead when it
// pointed up). CBoatControl's jet uses it. names guessed
// Effective (98.8%): the exe loads m_unk0x00[10] before m_unk0x00[2] for the
// axis; the members, locals in either order, a named length and the sum
// written out did not change that.
// FUNCTION: GRACHTEN 0x00464cd0
METransform FUN_00464cd0(const METransform& p_transform)
{
    MEVector3 axis(p_transform.m_unk0x00[2], 0.0f, p_transform.m_unk0x00[10]); // name guessed
    if (MEExponent(axis.LengthSquared()) <= -15) {
        axis = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
#pragma inline_depth(0)
        float scale = 1.0f / (float) sqrt(axis.LengthSquared()); // name guessed
#pragma inline_depth()
        axis.m_x = CopyValue(scale) * axis.m_x;
        axis.m_y *= scale;
        axis.m_z *= scale;
    }
    MEVector3 right = MEVector3(0.0f, 1.0f, 0.0f).Cross(axis); // name guessed

    METransform result(p_transform.GetPosition()); // name guessed
    result.m_unk0x00[0] = right.m_x;
    result.m_unk0x00[4] = right.m_y;
    result.m_unk0x00[8] = right.m_z;
    result.m_unk0x00[1] = 0.0f;
    result.m_unk0x00[5] = 1.0f;
    result.m_unk0x00[9] = 0.0f;
    result.m_unk0x00[2] = axis.m_x;
    result.m_unk0x00[6] = axis.m_y;
    result.m_unk0x00[10] = axis.m_z;
    return result;
}
