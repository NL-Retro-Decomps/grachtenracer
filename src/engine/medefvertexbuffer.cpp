#include "engine/mevertexbuffer.h"

// 63%: the original takes the address of the result first and reads
// p_matrix after the vertex.
// FUNCTION: GRACHTEN 0x004975d0
void MEVertexBuffer::Transform(const METransform& p_matrix)
{
    VTable0x0c(3);
    for (int i = 0; i < m_count; i++) {
        MEVector3& position = m_vertices[i].m_position;
        position = p_matrix.TransformPoint(position);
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

// FUNCTION: GRACHTEN 0x004978a0
MEDefVertexBuffer::MEDefVertexBuffer(int p_count) : MEVertexBuffer(p_count)
{
    VTable0x04(p_count);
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
    delete m_vertices;
}

// 95.18%. When the count is 0 the original stores the count from its register,
// ours stores a zero; and the original works out the smaller count in the
// count's register. An early return, one shared ending, and several ways of
// writing the smaller count were tried.
// FUNCTION: GRACHTEN 0x00497960
void MEDefVertexBuffer::VTable0x04(int p_count)
{
    if (p_count == 0) {
        delete[] m_vertices;
        m_count = p_count;
        m_vertices = NULL;
        return;
    }
    MEVertex* vertices = new MEVertex[p_count];
    if (m_vertices) {
        memcpy(vertices, m_vertices, (p_count < m_count ? p_count : m_count) * sizeof(MEVertex));
        delete[] m_vertices;
    }
    m_count = p_count;
    m_vertices = vertices;
}
