#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"

DECOMP_SIZE_ASSERT(MEPlaneList, 0x144)

// The original inlines Add here, so Add was probably inline in the header;
// its out-of-line copy (0x004a4a40) is for 0x004798f0, which is not
// decompiled yet, so Add's body is written out here for now.
// 72.09%: the original copies each plane from the temporary it passes to Add.
// FUNCTION: GRACHTEN 0x004a48d0
MEPlaneList::MEPlaneList(const MEPolygon& p_polygon, bool p_fromEye)
{
    m_count = 0;
    if (p_fromEye) {
        for (int i = 0; i < p_polygon.m_count; i++) {
            MEPlane plane( // name guessed
                MEVector3(0.0f, 0.0f, 0.0f),
                p_polygon.m_vertices[(i + 1) % p_polygon.m_count].m_position,
                p_polygon.m_vertices[i].m_position
            );
            if (m_count < 20) {
                m_planes[m_count] = plane;
                m_count++;
            }
        }
    }
    else {
        for (int i = 0; i < p_polygon.m_count; i++) {
            const MEVector3& corner = p_polygon.m_vertices[i].m_position; // name guessed
            MEPlane plane( // name guessed
                MEVector3(corner.m_x, corner.m_y, corner.m_z - 100.0f),
                p_polygon.m_vertices[(i + 1) % p_polygon.m_count].m_position,
                corner
            );
            if (m_count < 20) {
                m_planes[m_count] = plane;
                m_count++;
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x004a4a40
void MEPlaneList::Add(const MEPlane& p_plane)
{
    if (m_count < 20) {
        m_planes[m_count] = p_plane;
        m_count++;
    }
}

// FUNCTION: GRACHTEN 0x004a4a80
void MEPlaneList::Transform(const METransform& p_matrix)
{
    for (int i = 0; i < m_count; i++) {
        m_planes[i].Transform(p_matrix);
    }
}
