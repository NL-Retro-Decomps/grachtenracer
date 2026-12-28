/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "decomp.h"

#include <math.h>

#include "engine/memath.h" // MEExponent
#include "engine/metransform.h"
#include "engine/mevector3.h"
#include "engine/meround.h"

// In the exe this function is a source file of its own, between the pick-ups
// and MEIFFReader; its guard initializer (0x00464cb0) comes before it.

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
// Taking both components from GetAxisZ lets VC6 load z before x and
// keep z on the FPU stack while it stores x.
// FUNCTION: GRACHTEN 0x00464cd0
METransform MakeUpright(const METransform& p_transform)
{
    MEVector3 axis(p_transform.GetAxisZ().m_x, 0.0f, p_transform.GetAxisZ().m_z); // name guessed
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
    result.m_values[0] = right.m_x;
    result.m_values[4] = right.m_y;
    result.m_values[8] = right.m_z;
    result.m_values[1] = 0.0f;
    result.m_values[5] = 1.0f;
    result.m_values[9] = 0.0f;
    result.m_values[2] = axis.m_x;
    result.m_values[6] = axis.m_y;
    result.m_values[10] = axis.m_z;
    return result;
}

// Splits a time in seconds into minutes, seconds and hundredths. names guessed
// FUNCTION: GRACHTEN 0x00464e20
void SplitTime(float p_time, int& p_minutes, int& p_seconds, int& p_hundredths)
{
    p_minutes = MERound(floor(p_time / 60.0));
    p_seconds = MERound(floor(fmod(p_time, 60.0)));
    p_hundredths = MERound(fmod(p_time, 0.99) * 100.0);
}
