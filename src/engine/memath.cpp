// The file name is a guess.
#include <math.h>
#include <stdlib.h>

#include "engine/memath.h"
#include "engine/me3dapi.h"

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

// Effective match: the original multiplies the x terms with the operands the
// other way round and adds the y term of the origin last.

// FUNCTION: GRACHTEN 0x0046b7e0
bool MEIntersectPlane(const MEPlane& p_plane, const MELine& p_line, MEVector3* p_point)
{
    float speed = p_line.m_direction.m_y * p_plane.m_normal.m_y + p_line.m_direction.m_z * p_plane.m_normal.m_z +
                  p_plane.m_normal.m_x * p_line.m_direction.m_x;
    if (speed == 0.0f) {
        return false;
    }
    float t = (p_plane.m_distance - (p_plane.m_normal.m_x * p_line.m_origin.m_x + p_plane.m_normal.m_z * p_line.m_origin.m_z +
                                     p_plane.m_normal.m_y * p_line.m_origin.m_y)) / speed;
    *p_point = p_line.m_origin + p_line.m_direction * t;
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

// 85%: the original multiplies the x terms first; the 3D version matches.

// FUNCTION: GRACHTEN 0x0046bee0
float MEProjectOnSegment(const MEVector2& p_a, const MEVector2& p_b, const MEVector2& p_point)
{
    MEVector2 segment = p_b - p_a;
    MEVector2 offset = p_point - p_a;
    float t = offset.Dot(segment) / segment.Dot(segment);
    if (t < 0.0f) {
        return 0.0f;
    }
    if (t > 1.0f) {
        return 1.0f;
    }
    return t;
}
