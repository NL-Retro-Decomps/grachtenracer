#include "engine/mevertexbuffer.h"
#include "engine/memath.h"

DECOMP_SIZE_ASSERT(MEPolygon, 0x2d4)

// FUNCTION: GRACHTEN 0x00499890
MEFaceBuilder::MEFaceBuilder(MEFace* p_face)
    : m_face(p_face), m_vertexCount(0), m_indexCount(0), m_unk0x0c(cos(3.1415927f / 2 - 0.001))
{
    m_face->m_vertices = MECreateVertexBuffer(16, true);
    m_face->m_vertices->SetNormal(MEVector3(0.0f, 0.0f, 0.0f), 0, 0);
    m_face->m_indices = MECreateIndexBuffer(16);
}

MEFaceBuilder::~MEFaceBuilder()
{
}

// FUNCTION: GRACHTEN 0x00499970
void MEFaceBuilder::AddTriangle(MEVertex& p_a, MEVertex& p_b, MEVertex& p_c)
{
    Reserve(3);
    MEVector3 normal = (p_b.m_position - p_a.m_position).Cross(p_c.m_position - p_a.m_position);
    normal.Normalize();
    float error = normal.LengthSquared() - 1.0f;
    if (MEExponent(error) <= -15) {
        p_c.m_normal = normal;
        p_b.m_normal = normal;
        p_a.m_normal = normal;
        m_face->m_vertices->VTable0x0c(3);
        AddVertex(p_a);
        AddVertex(p_b);
        AddVertex(p_c);
        m_face->m_vertices->VTable0x10();
    }
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x00499ae0
void MEFaceBuilder::AddVertex(const MEVertex& p_vertex)
{
    // TODO
}
#pragma auto_inline(on)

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

// FUNCTION: GRACHTEN 0x00499d60
void MEFaceBuilder::Reserve(int p_count)
{
    if (m_vertexCount + p_count > m_face->m_vertices->m_count) {
        m_face->m_vertices->VTable0x04(m_face->m_vertices->m_count * 2);
        m_face->m_vertices->VTable0x0c(2);
        for (int i = m_vertexCount; i < m_vertexCount + p_count; i++) {
            m_face->m_vertices->m_vertices[i].m_normal = MEVector3(0.0f, 0.0f, 0.0f);
        }
        m_face->m_vertices->VTable0x10();
    }
    if (m_indexCount + p_count > m_face->m_indices->m_count) {
        m_face->m_indices->SetCount(m_face->m_indices->m_count * 2);
    }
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

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x00499ed0
bool MEPolygon::Clip(const MEPlane& p_plane)
{
    // TODO
    return true;
}
#pragma auto_inline(on)
