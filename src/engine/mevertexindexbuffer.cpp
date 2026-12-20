#include <string.h>

#include "engine/mevertexindexbuffer.h"
#include "engine/mevertexbuffer.h"

// With <new>, operator delete is throw() and the destructor needs no
// exception frame, as in the original.
#include <new>

DECOMP_SIZE_ASSERT(MEVertexIndexBuffer, 0x10)

// Defined here, not in medefvertexbuffer.cpp: the original inlines the
// constructor into MECreateVertexBuffer below, and /Ob2 only inlines the
// plain functions of the same file. The out-of-line copy at 0x004978a0 stays
// for the other files that construct one.
// FUNCTION: GRACHTEN 0x004978a0
MEDefVertexBuffer::MEDefVertexBuffer(int p_count) : MEVertexBuffer(p_count)
{
    VTable0x04(p_count);
}

// FUNCTION: GRACHTEN 0x00497a50
MEVertexIndexBuffer::~MEVertexIndexBuffer()
{
    delete[] m_indices;
}

// Keeping the body here lets MECreateIndexBuffer inline it while
// ReadIndexBuffer in ids_00497170.cpp calls it. The final assignment
// lets VC6 reuse p_count in the zero path. names guessed
// FUNCTION: GRACHTEN 0x00497a70
void MEVertexIndexBuffer::SetCount(int p_count)
{
    if (!p_count) {
        delete[] m_indices;
        m_indices = NULL;
    }
    else {
        WORD* indices = new WORD[p_count];
        if (m_indices) {
            memcpy(indices, m_indices, (m_count < p_count ? m_count : p_count) * sizeof(WORD));
            delete[] m_indices;
        }
        m_indices = indices;
    }
    m_count = p_count;
}

// FUNCTION: GRACHTEN 0x00497c10
MEVertexBuffer* MECreateVertexBuffer(int p_count, bool p_unk)
{
    if (g_unk0x522e6c == NULL && p_unk) {
        return new MEDefVertexBuffer(p_count);
    }
    return g_unk0x522e6c->CreateVertexBuffer(p_count);
}

// FUNCTION: GRACHTEN 0x00497cc0
MEVertexBuffer* MECopyVertexBuffer(MEVertexBuffer* p_source, bool p_unk)
{
    int count = p_source->m_count;
    MEVertexBuffer* copy = MECreateVertexBuffer(count, p_unk);
    p_source->VTable0x0c(1);
    copy->VTable0x0c(6);
    memcpy(copy->m_vertices, p_source->m_vertices, p_source->m_count * sizeof(MEVertex));
    copy->VTable0x10();
    p_source->VTable0x10();
    return copy;
}

// FUNCTION: GRACHTEN 0x00497d30
MEVertexIndexBuffer* MECreateIndexBuffer(int p_count)
{
    return new MEVertexIndexBuffer(p_count);
}
