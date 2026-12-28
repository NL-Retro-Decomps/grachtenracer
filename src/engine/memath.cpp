/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// The file name is a guess.
#include <math.h>
#include <stdlib.h>

#include "engine/memath.h"
#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x0046b670
float MEAngle(float p_x, float p_y)
{
    if (p_y == 0.0f) {
        if (p_x > 0.0f) {
            return 3.1415927f;
        }
        if (p_x < 0.0f) {
            return -3.1415927f;
        }
        return 0.0f;
    }
    float angle = atan(p_x / p_y);
    if (p_y < 0.0) {
        angle += 3.1415927f;
    }
    while (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    while (angle > 3.1415927f) {
        angle -= 6.2831855f;
    }
    return angle;
}

// FUNCTION: GRACHTEN 0x0046b720
int MERandom(int p_max)
{
    if (p_max <= 0) {
        return 0;
    }
    return rand() % p_max;
}

// FUNCTION: GRACHTEN 0x0046b740
float MERandomFloat(float p_max)
{
    if (p_max <= 0.0f) {
        return 0.0f;
    }
    return (rand() % 1000) * p_max * 0.001;
}

// FUNCTION: GRACHTEN 0x0046b780
int MECountBits(unsigned int p_value)
{
    int count = 0;
    while (p_value) {
        if (p_value & 1) {
            count++;
        }
        p_value >>= 1;
    }
    return count;
}

// FUNCTION: GRACHTEN 0x0046b7a0
int MELowestBit(unsigned int p_value)
{
    for (int i = 0; i < 32; i++) {
        if ((p_value >> i) & 1) {
            return i;
        }
    }
    return 32;
}

// FUNCTION: GRACHTEN 0x0046b7c0
int MEHighestBit(unsigned int p_value)
{
    int bit = -1;
    while (p_value) {
        bit++;
        p_value >>= 1;
    }
    return bit;
}

// The same steps as MEIntersectPlane; the segment version has them inlined.
// Calling this from MEIntersectPlane too swaps the operands of one multiply.
inline bool IntersectPlane(const MEPlane& p_plane, const MELine& p_line, MEVector3* p_point)
{
    float speed = p_plane.m_normal.Dot(p_line.m_direction);
    if (speed == 0.0f) {
        return false;
    }
    float t = (p_plane.m_distance - p_plane.m_normal.Dot(p_line.m_origin)) / speed;
    *p_point = p_line.m_origin + p_line.m_direction * t;
    return true;
}

// FUNCTION: GRACHTEN 0x0046b7e0
bool MEIntersectPlane(const MEPlane& p_plane, const MELine& p_line, MEVector3* p_point)
{
    float speed = p_plane.m_normal.Dot(p_line.m_direction);
    if (speed == 0.0f) {
        return false;
    }
    float t = (p_plane.m_distance - p_plane.m_normal.Dot(p_line.m_origin)) / speed;
    *p_point = p_line.m_origin + p_line.m_direction * t;
    return true;
}

// FUNCTION: GRACHTEN 0x0046b880
bool MEIntersectPlane(const MEPlane& p_plane, const MESegment& p_segment, MEVector3* p_point)
{
    float from = MEPlaneDistance(p_plane, p_segment.m_from);
    if (from == 0.0f) {
        *p_point = p_segment.m_from;
        return true;
    }
    if (from < 0.0f) {
        return false;
    }
    float to = MEPlaneDistance(p_plane, p_segment.m_to);
    if (to == 0.0f) {
        *p_point = p_segment.m_to;
        return true;
    }
    if (to > 0.0f) {
        return false;
    }
    return IntersectPlane(p_plane, MELine(p_segment.m_from, p_segment.m_to), p_point);
}

// FUNCTION: GRACHTEN 0x0046b9d0
bool MESplitEdge(const MEPlane& p_plane, const MEVertex& p_from, const MEVertex& p_to, MEVertex* p_out)
{
    float x = p_to.m_position.m_x - p_from.m_position.m_x;
    float y = p_to.m_position.m_y - p_from.m_position.m_y;
    float z = p_to.m_position.m_z - p_from.m_position.m_z;
    float speed = p_plane.m_normal.m_x * x + p_plane.m_normal.m_y * y + p_plane.m_normal.m_z * z;
    if (speed == 0.0f) {
        return false;
    }
    float t = (p_plane.m_distance - p_plane.m_normal.Dot(p_from.m_position)) / speed;
    p_out->m_position.m_x = p_from.m_position.m_x + x * t;
    p_out->m_position.m_y = p_from.m_position.m_y + y * t;
    p_out->m_position.m_z = p_from.m_position.m_z + z * t;
    p_out->m_color.m_red = p_from.m_color.m_red + (p_to.m_color.m_red - p_from.m_color.m_red) * t;
    p_out->m_color.m_green = p_from.m_color.m_green + (p_to.m_color.m_green - p_from.m_color.m_green) * t;
    p_out->m_color.m_blue = p_from.m_color.m_blue + (p_to.m_color.m_blue - p_from.m_color.m_blue) * t;
    p_out->m_texCoord[0] = p_from.m_texCoord[0] + (p_to.m_texCoord[0] - p_from.m_texCoord[0]) * t;
    p_out->m_texCoord[1] = p_from.m_texCoord[1] + (p_to.m_texCoord[1] - p_from.m_texCoord[1]) * t;
    return true;
}

// MEIntersectPlane's segment steps, which MEIntersectPolygon has inlined.
// MEIntersectPlane itself calling this drops it to an effective match.
inline bool IntersectSegment(const MEPlane& p_plane, const MESegment& p_segment, MEVector3* p_point)
{
    float from = MEPlaneDistance(p_plane, p_segment.m_from);
    if (from == 0.0f) {
        *p_point = p_segment.m_from;
        return true;
    }
    if (from < 0.0f) {
        return false;
    }
    float to = MEPlaneDistance(p_plane, p_segment.m_to);
    if (to == 0.0f) {
        *p_point = p_segment.m_to;
        return true;
    }
    if (to > 0.0f) {
        return false;
    }
    return IntersectPlane(p_plane, MELine(p_segment.m_from, p_segment.m_to), p_point);
}

// Where the segment crosses the polygon's plane from front to back, and
// whether that point lies inside the polygon: the test drops the axis the
// plane faces most and checks that the point is on the inner side of every
// edge. names guessed
// FUNCTION: GRACHTEN 0x0046bb00
bool MEIntersectPolygon(const MEPolygon& p_polygon, const MESegment& p_segment, MEVector3* p_point)
{
    MEPlane plane = p_polygon.GetPlane(); // name guessed
    if (!IntersectSegment(plane, p_segment, p_point)) {
        return false;
    }
    float x = fabs(plane.m_normal.m_x); // name guessed
    float y = fabs(plane.m_normal.m_y); // name guessed
    float z = fabs(plane.m_normal.m_z); // name guessed
    float largest = y > z ? y : z;      // name guessed
    largest = x > largest ? x : largest;
    if (x == largest) {
        for (int i = 0; i < p_polygon.m_count; i++) {
            int j = i + 1; // name guessed
            if (j == p_polygon.m_count) {
                j = 0;
            }
            float toAy = p_polygon.m_vertices[i].m_position.m_y - p_point->m_y; // name guessed
            float toAz = p_polygon.m_vertices[i].m_position.m_z - p_point->m_z; // name guessed
            float edgey = p_polygon.m_vertices[j].m_position.m_y - p_polygon.m_vertices[i].m_position.m_y;       // name guessed
            float edgez = p_polygon.m_vertices[j].m_position.m_z - p_polygon.m_vertices[i].m_position.m_z;       // name guessed
            if (plane.m_normal.m_x < 0.0f) {
                if (toAy * edgez - toAz * edgey > 0.0f) {
                    return false;
                }
            }
            else {
                if (toAy * edgez - toAz * edgey < 0.0f) {
                    return false;
                }
            }
        }
    }
    else if (y == largest) {
        for (int i = 0; i < p_polygon.m_count; i++) {
            int j = i + 1; // name guessed
            if (j == p_polygon.m_count) {
                j = 0;
            }
            float toAx = p_polygon.m_vertices[i].m_position.m_x - p_point->m_x; // name guessed
            float toAz = p_polygon.m_vertices[i].m_position.m_z - p_point->m_z; // name guessed
            float edgex = p_polygon.m_vertices[j].m_position.m_x - p_polygon.m_vertices[i].m_position.m_x;       // name guessed
            float edgez = p_polygon.m_vertices[j].m_position.m_z - p_polygon.m_vertices[i].m_position.m_z;       // name guessed
            if (plane.m_normal.m_y > 0.0f) {
                if (toAx * edgez - toAz * edgex > 0.0f) {
                    return false;
                }
            }
            else {
                if (toAx * edgez - toAz * edgex < 0.0f) {
                    return false;
                }
            }
        }
    }
    else {
        for (int i = 0; i < p_polygon.m_count; i++) {
            int j = i + 1; // name guessed
            if (j == p_polygon.m_count) {
                j = 0;
            }
            float toAx = p_polygon.m_vertices[i].m_position.m_x - p_point->m_x; // name guessed
            float toAy = p_polygon.m_vertices[i].m_position.m_y - p_point->m_y; // name guessed
            float edgex = p_polygon.m_vertices[j].m_position.m_x - p_polygon.m_vertices[i].m_position.m_x;       // name guessed
            float edgey = p_polygon.m_vertices[j].m_position.m_y - p_polygon.m_vertices[i].m_position.m_y;       // name guessed
            if (plane.m_normal.m_z < 0.0f) {
                if (toAx * edgey - toAy * edgex > 0.0f) {
                    return false;
                }
            }
            else {
                if (toAx * edgey - toAy * edgex < 0.0f) {
                    return false;
                }
            }
        }
    }
    return true;
}

// FUNCTION: GRACHTEN 0x0046be40
float MEProjectOnSegment(const MEVector3& p_a, const MEVector3& p_b, const MEVector3& p_point)
{
    MEVector3 segment = p_b - p_a;
    MEVector3 offset = p_point - p_a;
    float t = offset.Dot(segment) / segment.LengthSquared();
    if (t < 0.0f) {
        return 0.0f;
    }
    if (t > 1.0f) {
        return 1.0f;
    }
    return t;
}

// Separate accumulations make VC6 emit the x product first in both sums,
// matching the original's x87 instruction order.
// FUNCTION: GRACHTEN 0x0046bee0
float MEProjectOnSegment(const MEVector2& p_a, const MEVector2& p_b, const MEVector2& p_point)
{
    MEVector2 segment = p_b - p_a;
    MEVector2 offset = p_point - p_a;
    float dot = offset.m_x * segment.m_x;
    dot += offset.m_y * segment.m_y;
    float lengthSquared = segment.m_x * segment.m_x;
    lengthSquared += segment.m_y * segment.m_y;
    float t = dot / lengthSquared;
    if (t < 0.0f) {
        return 0.0f;
    }
    if (t > 1.0f) {
        return 1.0f;
    }
    return t;
}
