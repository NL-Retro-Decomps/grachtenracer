/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEMATH_H
#define MEMATH_H

// Small number helpers. The names are guessed.

int MERandom(int p_max);           // 0 to p_max - 1, or 0
float MERandomFloat(float p_max);  // 0 to p_max in steps of a thousandth
int MECountBits(unsigned int p_value);
int MELowestBit(unsigned int p_value);  // 32 when no bit is set
int MEHighestBit(unsigned int p_value); // -1 when no bit is set
float MEAngle(float p_x, float p_y);    // the angle of (p_y, p_x), from -pi to pi

// Degrees to radians. Inline: the game's angle constants call it at start-up,
// and VC6 folds the result into a single store.
inline float MEDegToRad(float p_degrees)
{
    return p_degrees * 3.1415927f / 180.0f;
}

struct MEVector2;
struct MEVector3;
struct MEPlane;
struct MELine;
struct MESegment;
struct MEVertex;
struct MEPolygon;

// name guessed: where the line meets the plane; false when they are parallel
bool MEIntersectPlane(const MEPlane& p_plane, const MELine& p_line, MEVector3* p_point);
// name guessed: where the segment crosses the plane going from its front to its
// back; false when it doesn't
bool MEIntersectPlane(const MEPlane& p_plane, const MESegment& p_segment, MEVector3* p_point);
// name guessed: the vertex where the edge meets the plane, colour and texture
// coordinates in between; false when the edge is parallel to it
bool MESplitEdge(const MEPlane& p_plane, const MEVertex& p_from, const MEVertex& p_to, MEVertex* p_out);
// name guessed: where the segment crosses the polygon's plane from front to
// back, and false when it doesn't or the point is outside the polygon
bool MEIntersectPolygon(const MEPolygon& p_polygon, const MESegment& p_segment, MEVector3* p_point);
// name guessed: how far along p_a to p_b the point nearest p_point lies, 0 to 1
float MEProjectOnSegment(const MEVector3& p_a, const MEVector3& p_b, const MEVector3& p_point);
float MEProjectOnSegment(const MEVector2& p_a, const MEVector2& p_b, const MEVector2& p_point);

// name guessed: the exponent of a float, read from its bits
inline int MEExponent(const float& p_value)
{
    return ((*(const unsigned int*) &p_value >> 23) & 0xff) - 0x7f;
}

// name guessed: the sign bit is set when the two floats differ in sign
inline unsigned int MESignDiff(const float& p_a, const float& p_b)
{
    return (*(const unsigned int*) &p_a ^ *(const unsigned int*) &p_b) & 0x80000000;
}

#endif // MEMATH_H
