#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x004975d0
void MEVertexBuffer::Transform(const METransform& p_matrix)
{
    VTable0x0c(3);
    for (int i = 0; i < m_count; i++) {
        MEVector3& position = m_vertices[i].m_position; // name guessed
        position = p_matrix.TransformPoint(m_vertices[i].m_position);
    }
    VTable0x10();
}

// FUNCTION: GRACHTEN 0x00497630
void MEVertexBuffer::SetNormal(const MEVector3& p_normal, int p_start, int p_count)
{
    bool locked = m_unk0x10 != 0; // name guessed
    if (!locked) {
        VTable0x0c(2);
    }
    if (p_count <= 0) {
        p_count = m_count - p_start;
    }
    for (int i = p_start; i < p_start + p_count; i++) {
        m_vertices[i].m_normal = p_normal;
    }
    if (!locked) {
        VTable0x10();
    }
}

// FUNCTION: GRACHTEN 0x004976b0
void MEVertexBuffer::SetColor(const MEColor& p_color, int p_start, int p_count)
{
    bool locked = m_unk0x10 != 0; // name guessed
    if (!locked) {
        VTable0x0c(2);
    }
    if (p_count <= 0) {
        p_count = m_count - p_start;
    }
    for (int i = p_start; i < p_start + p_count; i++) {
        m_vertices[i].m_color = p_color;
    }
    if (!locked) {
        VTable0x10();
    }
}

// FUNCTION: GRACHTEN 0x00497900
void MEDefVertexBuffer::VTable0x0c(undefined4 p_unk)
{
    m_unk0x10 = p_unk;
}

// FUNCTION: GRACHTEN 0x00497910
void MEDefVertexBuffer::VTable0x10()
{
    m_unk0x10 = 0;
}

// FUNCTION: GRACHTEN 0x00497940
MEDefVertexBuffer::~MEDefVertexBuffer()
{
    delete[] m_vertices;
}

// FUNCTION: GRACHTEN 0x00497960
void MEDefVertexBuffer::VTable0x04(int p_count)
{
    if (!p_count) {
        delete[] m_vertices;
        m_vertices = NULL;
    }
    else {
        MEVertex* vertices = new MEVertex[p_count]; // name guessed
        if (m_vertices) {
            memcpy(vertices, m_vertices, (m_count < p_count ? m_count : p_count) * sizeof(MEVertex));
            delete[] m_vertices;
        }
        m_vertices = vertices;
    }
    m_count = p_count;
}
