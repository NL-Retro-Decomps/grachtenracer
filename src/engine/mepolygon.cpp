/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mevertexbuffer.h"
#include "engine/memath.h"
#include "engine/methreedwords.h"

DECOMP_SIZE_ASSERT(MEPolygon, 0x2d4)

// FUNCTION: GRACHTEN 0x00499e40
MEPlane MEPolygon::GetPlane() const
{
    return MEPlane(m_vertices[0].m_position, m_vertices[1].m_position, m_vertices[2].m_position);
}

// FUNCTION: GRACHTEN 0x00499e60
void MEPolygon::AddVertex(const MEVertex& p_vertex)
{
    if (m_count < 20) {
        m_vertices[m_count] = p_vertex;
        m_count++;
    }
}

// FUNCTION: GRACHTEN 0x00499e90
bool MEPolygon::ClipAll(const MEPlaneList& p_planes)
{
    for (int i = 0; i < p_planes.m_count; i++) {
        if (!Clip(p_planes.m_planes[i])) {
            return false;
        }
    }
    return true;
}

// Which corners of the polygon Clip works on lie in front of the plane, the
// first one again at the end. name guessed
// GLOBAL: GRACHTEN 0x00523ed8
static bool g_inFront[21];

float MEPlaneDistance(const MEPlane& p_plane, const MEVector3& p_point); // 0x00498080, in engine/meplane.cpp

// MEPolygon's layout for the static Clip works on. Its constructor zeroes the
// position and the texture coordinate inline and calls the normal's and the
// colour's constructors (0x00404520, 0x0043ad70). names guessed
struct CClippedVertex { // SIZE 0x24
    CClippedVertex() : m_position(0.0f, 0.0f, 0.0f), m_texCoord(0.0f, 0.0f) {}

    MEVector3 m_position;  // 0x00
    CThreeDwords m_normal; // 0x0c
    MEColor m_color;       // 0x18
    MEVector2 m_texCoord;  // 0x1c
};

struct CClippedPolygon { // SIZE 0x2d4
    CClippedPolygon() { m_count = 0; }

    int m_count;                   // 0x00
    CClippedVertex m_vertices[20]; // 0x04
};

DECOMP_SIZE_ASSERT(CClippedVertex, 0x24)
DECOMP_SIZE_ASSERT(CClippedPolygon, 0x2d4)

// The polygon CutPolygon builds, and the guard byte for its first use. VC6 names
// a function's static in the PDB only when that function is file-local and
// inlined, so these have names while CutPolygon is a function of its own.
// GLOBAL: GRACHTEN 0x00523c00
// ?s_polygon@?1??CutPolygon@@YA_NAAUMEPolygon@@ABUMEPlane@@@Z@4UCClippedPolygon@@A

// GLOBAL: GRACHTEN 0x00523ed4
// ?$S41@?1??CutPolygon@@YA_NAAUMEPolygon@@ABUMEPlane@@@Z@4EA

// name guessed
static inline bool SamePoint(const MEVector3& p_a, const MEVector3& p_b)
{
    return p_a.m_x == p_b.m_x && p_a.m_y == p_b.m_y && p_a.m_z == p_b.m_z;
}

// Replaces the polygon by its part in front of p_plane: false when less than a
// triangle is left. Each edge that crosses the plane gives the corner where it
// does (MESplitEdge). The corners are added here and not with AddVertex: with
// more calls to inline, VC6 expands less of the static's constructor. names
// guessed
static inline bool CutPolygon(MEPolygon& p_polygon, const MEPlane& p_plane)
{
    static CClippedPolygon s_polygon; // name guessed
    MEPolygon& clipped = (MEPolygon&) s_polygon; // name guessed
    int i; // name guessed
    clipped.m_count = 0;
    if (g_inFront[0]) {
        if (clipped.m_count < 20) {
            clipped.m_vertices[clipped.m_count] = p_polygon.m_vertices[0];
            clipped.m_count++;
        }
    }
    for (i = 1; i <= p_polygon.m_count; i++) {
        if (g_inFront[i - 1]) {
            if (g_inFront[i]) {
                if (clipped.m_count < 20) {
                    clipped.m_vertices[clipped.m_count] = p_polygon.m_vertices[i];
                    clipped.m_count++;
                }
            }
            else {
                if (clipped.m_count < 19) {
                    MESplitEdge(p_plane, p_polygon.m_vertices[i - 1], p_polygon.m_vertices[i], &clipped.m_vertices[clipped.m_count]);
                    clipped.m_count++;
                }
            }
        }
        else if (g_inFront[i]) {
            if (clipped.m_count < 19) {
                MESplitEdge(p_plane, p_polygon.m_vertices[i - 1], p_polygon.m_vertices[i], &clipped.m_vertices[clipped.m_count]);
                clipped.m_count++;
            }
            if (clipped.m_count < 20) {
                clipped.m_vertices[clipped.m_count] = p_polygon.m_vertices[i];
                clipped.m_count++;
            }
        }
    }
    if (clipped.m_count > 2) {
        const MEVector3& first = clipped.m_vertices[0].m_position;                    // name guessed
        const MEVector3& last = clipped.m_vertices[clipped.m_count - 1].m_position; // name guessed
        if (SamePoint(first, last)) {
            clipped.m_count--;
        }
    }
    if (clipped.m_count < 3) {
        return false;
    }
    p_polygon.m_count = clipped.m_count;
    for (i = 0; i < p_polygon.m_count; i++) {
        p_polygon.m_vertices[i] = (const MEVertex&) s_polygon.m_vertices[i];
    }
    return true;
}

// Keeps the part of the polygon in front of p_plane: false when nothing, or
// less than a triangle, is left. names guessed
#pragma auto_inline(off) // ClipAll calls it
// FUNCTION: GRACHTEN 0x00499ed0
bool MEPolygon::Clip(const MEPlane& p_plane)
{
    m_vertices[m_count] = m_vertices[0];
    int inFront = 0; // name guessed
    int i;           // name guessed
    for (i = 0; i < m_count; i++) {
        if (MEPlaneDistance(p_plane, m_vertices[i].m_position) > 0.0f) {
            g_inFront[i] = true;
            inFront++;
        }
        else {
            g_inFront[i] = false;
        }
    }
    g_inFront[m_count] = g_inFront[0];
    if (inFront == 0) {
        return false;
    }
    if (inFront != m_count) {
        return CutPolygon(*this, p_plane);
    }
    return true;
}
#pragma auto_inline(on)
