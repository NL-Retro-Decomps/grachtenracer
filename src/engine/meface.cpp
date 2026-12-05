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

// The index of the last vertex it draws. name guessed
inline int LastVertex(const MEFace& p_face)
{
    int start = p_face.m_vertexStart;
    int count = p_face.m_vertexCount; // name guessed
    if (count <= 0) {
        count = p_face.m_vertices->m_count - start;
    }
    return count + start - 1;
}

// White without lights; else black, and every light of the world adds its
// part. names guessed
// FUNCTION: GRACHTEN 0x00495a70
void MEFace::Light(undefined4 p_unk)
{
    if (!m_unk0x04.m_ptr->m_unk0x1c) {
        return;
    }
    if (g_world->m_lights.empty()) {
        m_vertices->VTable0x0c(2);
        for (int i = m_vertexStart; i <= LastVertex(*this); i++) {
            m_vertices->m_vertices[i].m_color = g_colorWhite;
        }
        m_vertices->VTable0x10();
        return;
    }
    m_vertices->VTable0x0c(3);
    for (int j = m_vertexStart; j <= LastVertex(*this); j++) {
        m_vertices->m_vertices[j].m_color = g_colorBlack;
    }
    for (int k = 0; k < g_world->GetLightCount(); k++) {
        g_world->GetLight(k)->VTable0x08(this, p_unk);
    }
    m_vertices->VTable0x10();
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

// Effective match: the loop uses EAX for the index where the original uses ECX.
// FUNCTION: GRACHTEN 0x00495d70
void MEFace::FlipWinding()
{
    m_vertices->VTable0x0c(3);
    for (int i = m_start; ; i += 3) {
        int count = m_count;
        int start = m_start;
        int lastIndex = (count > 0 ? count : m_indices->m_count - start) + start - 1;
        if (i > lastIndex) {
            break;
        }
        WORD* indices = m_indices->m_indices;
        WORD last = indices[i + 2];
        WORD first = indices[i];
        indices[i] = last;
        indices[i + 2] = first;
    }
    m_vertices->VTable0x10();
}

// 79%: the loop's end has the same difference as GetBox, and the original
// keeps the address of m_unk0x24 in a register for the last multiplies too.
// FUNCTION: GRACHTEN 0x00495dd0
const MEVector3& MEFace::GetCenter()
{
    if (!m_unk0x20) {
        if (GetVertexCount() <= 0) {
            m_unk0x24 = MEVector3(0.0f, 0.0f, 0.0f);
            m_unk0x20 = true;
            return m_unk0x24;
        }
        m_vertices->VTable0x0c(1);
        m_unk0x24 = m_vertices->m_vertices[m_vertexStart].m_position;
        for (int i = m_vertexStart + 1; i <= GetVertexCount() + m_vertexStart - 1; i++) {
            m_unk0x24 += m_vertices->m_vertices[i].m_position;
        }
        m_vertices->VTable0x10();
        float scale = 1.0f / GetVertexCount();
        m_unk0x24.m_x *= scale;
        m_unk0x24.m_y *= scale;
        m_unk0x24.m_z *= scale;
        m_unk0x20 = true;
    }
    return m_unk0x24;
}

// FUNCTION: GRACHTEN 0x00496750
MEFace::MEFace(const MEFace& p_other)
    : m_unk0x00(p_other.m_unk0x00), m_unk0x04(p_other.m_unk0x04), m_vertices(p_other.m_vertices),
      m_vertexStart(p_other.m_vertexStart), m_vertexCount(p_other.m_vertexCount), m_indices(p_other.m_indices),
      m_start(p_other.m_start), m_count(p_other.m_count), m_unk0x20(p_other.m_unk0x20), m_unk0x24(p_other.m_unk0x24)
{
}
