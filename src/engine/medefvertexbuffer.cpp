#include "engine/mevertexbuffer.h"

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

// STUB: GRACHTEN 0x00497960
void MEDefVertexBuffer::VTable0x04(int p_count)
{
    // TODO
}
