#ifndef PATHVECTORS_H
#define PATHVECTORS_H

#include "engine/me3dapi.h"
#include "engine/mevector3.h"

// A point or direction in the XZ plane, and a direction at length 1.
// names guessed
static inline MEVector2 OnWater(const MEVector3& p_vector)
{
    return MEVector2(p_vector.m_x, p_vector.m_z);
}

static inline MEVector2 Unit(const MEVector2& p_vector)
{
    float scale = 1.0f / (float) sqrt(p_vector.LengthSquared()); // name guessed
    return p_vector * scale;
}

#endif
