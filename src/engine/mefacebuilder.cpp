/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mevertexbuffer.h"
#include "engine/memath.h"

DECOMP_SIZE_ASSERT(MEFaceBuilder, 0x10)

// FUNCTION: GRACHTEN 0x00499890
MEFaceBuilder::MEFaceBuilder(MEFace* p_face)
    : m_face(p_face), m_vertexCount(0), m_indexCount(0), m_smoothingCosine(cos(3.1415927f / 2 - 0.001))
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
        m_face->m_vertices->Lock(3);
        AddVertex(p_a);
        AddVertex(p_b);
        AddVertex(p_c);
        m_face->m_vertices->Unlock();
    }
}

// A vertex at the same place with the same texture coordinates and a normal
// no more than the builder's angle away is shared: its normal adds this one's.
// Otherwise the vertex is appended. The length is a call to the out-of-line
// LengthSquared (0x00423230) in the exe. names guessed
// FUNCTION: GRACHTEN 0x00499ae0
void MEFaceBuilder::AddVertex(const MEVertex& p_vertex)
{
    for (int i = 0; i < m_vertexCount; i++) {
        const MEVertex& vertex = m_face->m_vertices->m_vertices[i]; // name guessed
        const MEVector3& position = m_face->m_vertices->m_vertices[i].m_position; // name guessed
        if (MEExponent(position.m_x - p_vertex.m_position.m_x) > -15) continue;
        if (MEExponent(position.m_y - p_vertex.m_position.m_y) > -15) continue;
        if (MEExponent(position.m_z - p_vertex.m_position.m_z) > -15) continue;
        if (MEExponent(vertex.m_texCoord[0] - p_vertex.m_texCoord[0]) > -15) continue;
        if (MEExponent(vertex.m_texCoord[1] - p_vertex.m_texCoord[1]) > -15) continue;
        MEVector3 normal = vertex.m_normal; // name guessed
#pragma inline_depth(0)
        float length = (float) sqrt(normal.LengthSquared()); // name guessed
#pragma inline_depth()
        normal.Scale(1.0f / length);
        if (normal.Dot(p_vertex.m_normal) >= m_smoothingCosine) {
            m_face->m_vertices->m_vertices[i].m_normal += p_vertex.m_normal;
            m_face->m_indices->IndexAt(m_indexCount++) = i;
            return;
        }
    }
    m_face->m_vertices->m_vertices[m_vertexCount] = p_vertex;
    m_face->m_indices->IndexAt(m_indexCount++) = m_vertexCount;
    m_vertexCount++;
}

// FUNCTION: GRACHTEN 0x00499cc0
void MEFaceBuilder::Finish()
{
    m_face->m_vertices->SetCount(m_vertexCount);
    m_face->m_indices->SetCount(m_indexCount);
    m_face->m_vertices->Lock(3);
    for (int i = 0; i < m_vertexCount; i++) {
        m_face->m_vertices->m_vertices[i].m_normal.Normalize();
    }
    m_face->m_vertices->Unlock();
}

// FUNCTION: GRACHTEN 0x00499d60
void MEFaceBuilder::Reserve(int p_count)
{
    if (m_vertexCount + p_count > m_face->m_vertices->m_count) {
        m_face->m_vertices->SetCount(m_face->m_vertices->m_count * 2);
        m_face->m_vertices->Lock(2);
        for (int i = m_vertexCount; i < m_vertexCount + p_count; i++) {
            m_face->m_vertices->m_vertices[i].m_normal = MEVector3(0.0f, 0.0f, 0.0f);
        }
        m_face->m_vertices->Unlock();
    }
    if (m_indexCount + p_count > m_face->m_indices->m_count) {
        m_face->m_indices->SetCount(m_face->m_indices->m_count * 2);
    }
}
