#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"

DECOMP_SIZE_ASSERT(MEFace, 0x30)

// STUB: GRACHTEN 0x00495660
MEFace::MEFace()
{
    // TODO
}

// STUB: GRACHTEN 0x00495920
MEFace::~MEFace()
{
    // TODO
}

inline int MEFace::GetVertexCount() const
{
    return m_vertexCount > 0 ? m_vertexCount : m_vertices->m_count - m_vertexStart;
}

// 91%: the original loads m_vertexStart once for the loop's end, before the
// test of the count; ours loads it again after.
// FUNCTION: GRACHTEN 0x00495b80
MEBoundingBox MEFace::GetBox() const
{
    if (GetVertexCount() == 0) {
        return MEBoundingBox();
    }
    m_vertices->VTable0x0c(1);
    MEBoundingBox box(m_vertices->m_vertices[m_vertexStart].m_position);
    for (int i = m_vertexStart + 1; i <= GetVertexCount() + m_vertexStart - 1; i++) {
        box.AddPoint(m_vertices->m_vertices[i].m_position);
    }
    m_vertices->VTable0x10();
    return box;
}
