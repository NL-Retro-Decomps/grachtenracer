#include <string.h>

#include "engine/mevertexindexbuffer.h"

// With <new>, operator delete is throw() and the destructor needs no
// exception frame, as in the original.
#include <new>

// FUNCTION: GRACHTEN 0x00497a50
MEVertexIndexBuffer::~MEVertexIndexBuffer()
{
    delete m_indices;
}

// The original uses p_count for the zeros in the first branch and never puts
// zero in a register; ours does (76%).
// FUNCTION: GRACHTEN 0x00497a70
void MEVertexIndexBuffer::SetCount(int p_count)
{
    if (!p_count) {
        delete m_indices;
        m_indices = NULL;
        m_count = 0;
        return;
    }
    WORD* indices = new WORD[p_count];
    if (m_indices) {
        memcpy(indices, m_indices, (m_count < p_count ? m_count : p_count) * sizeof(WORD));
        delete m_indices;
    }
    m_count = p_count;
    m_indices = indices;
}

// STUB: GRACHTEN 0x00497af0
MEVertexIndexBuffer::MEVertexIndexBuffer()
{
    // TODO
}
