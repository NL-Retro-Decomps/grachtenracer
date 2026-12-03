#include "engine/mevertexbuffer.h"

DECOMP_SIZE_ASSERT(MEPolygon, 0x2d4)

// FUNCTION: GRACHTEN 0x00499cc0
void MEFaceBuilder::Finish()
{
    m_face->m_vertices->VTable0x04(m_vertexCount);
    m_face->m_indices->SetCount(m_indexCount);
    m_face->m_vertices->VTable0x0c(3);
    for (int i = 0; i < m_vertexCount; i++) {
        m_face->m_vertices->m_vertices[i].m_normal.Normalize();
    }
    m_face->m_vertices->VTable0x10();
}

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
