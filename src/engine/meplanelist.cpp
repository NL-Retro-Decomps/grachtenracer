#include "engine/me3dapi.h"

DECOMP_SIZE_ASSERT(MEPlaneList, 0x144)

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
