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

// The guard byte for the first use of Clip's static polygon. The polygon
// itself starts at 0x00523c00 and has no symbol in our PDB to annotate.
// GLOBAL: GRACHTEN 0x00523ed4
// ?$S41@?P@??Clip@MEPolygon@@QAE_NABUMEPlane@@@Z@4EA

// Adds the corner where the edge crosses the plane. As a helper it takes the
// inline budget that leaves the static's constructors calls. names guessed
static inline void AddSplit(MEPolygon& p_polygon, const MEPlane& p_plane, const MEVertex& p_from, const MEVertex& p_to)
{
    if (p_polygon.m_count < 19) {
        MESplitEdge(p_plane, p_from, p_to, &p_polygon.m_vertices[p_polygon.m_count]);
        p_polygon.m_count++;
    }
}

// Keeps the part of the polygon in front of p_plane: false when nothing, or
// less than a triangle, is left. Each edge that crosses the plane gives the
// corner where it does (MESplitEdge). names guessed
// The instructions are the exe's; what still differs are operands that point
// into the static, which reccmp cannot name on our side.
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
        static CClippedPolygon s_polygon; // name guessed
        MEPolygon& clipped = (MEPolygon&) s_polygon; // name guessed
        clipped.m_count = 0;
        if (g_inFront[0]) {
            clipped.AddVertex(m_vertices[0]);
        }
        for (i = 1; i <= m_count; i++) {
            if (g_inFront[i - 1]) {
                if (g_inFront[i]) {
                    clipped.AddVertex(m_vertices[i]);
                }
                else {
                    AddSplit(clipped, p_plane, m_vertices[i - 1], m_vertices[i]);
                }
            }
            else if (g_inFront[i]) {
                AddSplit(clipped, p_plane, m_vertices[i - 1], m_vertices[i]);
                clipped.AddVertex(m_vertices[i]);
            }
        }
        if (clipped.m_count > 2) {
            const MEVector3& first = clipped.m_vertices[0].m_position;                    // name guessed
            const MEVector3& last = clipped.m_vertices[clipped.m_count - 1].m_position; // name guessed
            if (first.m_x == last.m_x && first.m_y == last.m_y && first.m_z == last.m_z) {
                clipped.m_count--;
            }
        }
        if (clipped.m_count < 3) {
            return false;
        }
        m_count = clipped.m_count;
        for (i = 0; i < m_count; i++) {
            m_vertices[i] = (const MEVertex&) s_polygon.m_vertices[i];
        }
    }
    return true;
}
#pragma auto_inline(on)
