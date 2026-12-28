/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PATHVECTORS_H
#define PATHVECTORS_H

#include "aicontroller.h"
#include "engine/me3dapi.h"
#include "engine/mevector3.h"

// A point or direction on the route in the XZ plane. Names guessed.
static inline MEVector3 RouteVector(const MEVector2& p_vector, float p_height)
{
    return MEVector3(p_vector.m_x, p_height, p_vector.m_y);
}

// A point or direction in the XZ plane, and a direction at length 1.
// names guessed
static inline MEVector2 OnWater(const MEVector3& p_vector)
{
    return MEVector2(p_vector.m_x, p_vector.m_z);
}

// The x and z of a position: where it lies on the water, seen from above. VC6
// inlines it or calls it; the control at 0x00463927 calls it as well. name guessed
// FUNCTION: GRACHTEN 0x0045d390
inline MEVector2 GetGroundPosition(const MEVector3& p_position)
{
    return MEVector2(p_position.m_x, p_position.m_z);
}

static inline MEVector2 Unit(const MEVector2& p_vector)
{
    float scale = 1.0f / (float) sqrt(p_vector.LengthSquared()); // name guessed
    return p_vector * scale;
}

// Both steering behaviours divide the boat axes by their length. Keep
// the reciprocal multiplication in Unit for the path vectors. Names guessed.
static inline MEVector2 AxisDirection(const MEVector2& p_axis)
{
    float length = (sqrt(p_axis.LengthSquared())); // name guessed
    return p_axis / length;
}

// The leg that contains the point on the path. Names guessed.
static inline MEVector2 Leg(const CPathPosition& p_point)
{
    return MEVector2(p_point.m_to->m_position.m_x - p_point.m_from->m_position.m_x,
                     p_point.m_to->m_position.m_y - p_point.m_from->m_position.m_y);
}

// Grouping y keeps the x87 operands in order for the projected speed
// and the steering tests. Names guessed.
static inline float Along(const MEVector2& p_a, const MEVector2& p_b)
{
    return p_a.m_x * p_b.m_x + (p_a.m_y) * p_b.m_y;
}

static inline float Cross(const MEVector2& p_a, const MEVector2& p_b)
{
    return p_a.m_x * p_b.m_y - (p_a.m_y) * p_b.m_x;
}

// Shift a point sideways along the normal. Grouping the first product
// puts the renderer load in DrawEdge and the sums in StayOnPath in
// their original order. Names guessed.
static inline MEVector2 Shift(const MEVector2& p_normal, float p_width)
{
    return MEVector2((p_normal.m_x * p_width), p_normal.m_y * p_width);
}

static inline MEVector2 Offset(const MEVector2& p_point, const MEVector2& p_delta)
{
    return MEVector2(p_point.m_x + p_delta.m_x, p_point.m_y + p_delta.m_y);
}

// Both steering behaviours call the vector copy constructor at 0x00419e20
// before projecting the spin 0.3 seconds ahead. Names guessed.
#pragma inline_depth(0)
static inline float SpinAngle(const MEVector3& p_spin)
{
    MEVector3 spin(p_spin); // name guessed
    return spin.m_y * 0.3f;
}
#pragma inline_depth()

// The two-float constructor keeps the last store of the forward vector
// between the pushes and the constructor call for the side axis. Names guessed.
static inline MEVector2 Reverse(const MEVector2& p_axis)
{
    return MEVector2(-p_axis.m_x, -p_axis.m_y);
}

// Each column calls the three-float constructor at 0x00413490. Names guessed.
#pragma inline_depth(0)
static inline MEVector3 Column(const METransform& p_matrix, int p_column)
{
    return MEVector3(p_matrix.m_values[p_column], p_matrix.m_values[4 + p_column],
                     p_matrix.m_values[8 + p_column]);
}
#pragma inline_depth()

#endif
