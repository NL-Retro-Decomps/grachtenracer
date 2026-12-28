/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"

DECOMP_SIZE_ASSERT(MEPlaneList, 0x144)

// Appends a plane while the fixed-size list has room. name guessed
static inline void AddPlane(MEPlaneList* p_list, const MEPlane& p_plane)
{
    if (p_list->m_count < 20) {
        p_list->m_planes[p_list->m_count] = p_plane;
        p_list->m_count++;
    }
}

// The constructor passes temporary planes through the inline append helper;
// Add's separate out-of-line copy remains available below.
// FUNCTION: GRACHTEN 0x004a48d0
MEPlaneList::MEPlaneList(const MEPolygon& p_polygon, bool p_fromEye)
{
    m_count = 0;
    if (p_fromEye) {
        for (int i = 0; i < p_polygon.m_count; i++) {
            AddPlane(this, MEPlane(
                MEVector3(0.0f, 0.0f, 0.0f),
                p_polygon.m_vertices[(i + 1) % p_polygon.m_count].m_position,
                p_polygon.m_vertices[i].m_position
            ));
        }
    }
    else {
        for (int i = 0; i < p_polygon.m_count; i++) {
            const MEVector3& corner = p_polygon.m_vertices[i].m_position; // name guessed
            AddPlane(this, MEPlane(
                MEVector3(corner.m_x, corner.m_y, corner.m_z - 100.0f),
                p_polygon.m_vertices[(i + 1) % p_polygon.m_count].m_position,
                corner
            ));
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
