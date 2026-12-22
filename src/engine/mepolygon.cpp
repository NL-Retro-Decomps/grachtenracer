#include "engine/mevertexbuffer.h"
#include "engine/memath.h"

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

// Keeps the part of the polygon in front of p_plane: false when nothing, or
// less than a triangle, is left. Each edge that crosses the plane gives the
// corner where it does (MESplitEdge). names guessed
// 79.7%: the exe builds the static polygon's corners with the normal and the
// colour through out-of-line constructors (0x00404520, 0x0043ad70), the
// CThreeDwords question of engine/methreedwords.h; ours inlines them.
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
        static MEPolygon s_clipped; // name guessed
        s_clipped.m_count = 0;
        if (g_inFront[0]) {
            s_clipped.AddVertex(m_vertices[0]);
        }
        for (i = 1; i <= m_count; i++) {
            if (g_inFront[i - 1]) {
                if (g_inFront[i]) {
                    s_clipped.AddVertex(m_vertices[i]);
                }
                else if (s_clipped.m_count < 19) {
                    MESplitEdge(p_plane, m_vertices[i - 1], m_vertices[i], &s_clipped.m_vertices[s_clipped.m_count]);
                    s_clipped.m_count++;
                }
            }
            else if (g_inFront[i]) {
                if (s_clipped.m_count < 19) {
                    MESplitEdge(p_plane, m_vertices[i - 1], m_vertices[i], &s_clipped.m_vertices[s_clipped.m_count]);
                    s_clipped.m_count++;
                }
                s_clipped.AddVertex(m_vertices[i]);
            }
        }
        if (s_clipped.m_count > 2) {
            const MEVector3& first = s_clipped.m_vertices[0].m_position;                    // name guessed
            const MEVector3& last = s_clipped.m_vertices[s_clipped.m_count - 1].m_position; // name guessed
            if (first.m_x == last.m_x && first.m_y == last.m_y && first.m_z == last.m_z) {
                s_clipped.m_count--;
            }
        }
        if (s_clipped.m_count < 3) {
            return false;
        }
        m_count = s_clipped.m_count;
        for (i = 0; i < m_count; i++) {
            m_vertices[i] = s_clipped.m_vertices[i];
        }
    }
    return true;
}
#pragma auto_inline(on)
