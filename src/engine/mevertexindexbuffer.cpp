#include <string.h>

#include "engine/mevertexindexbuffer.h"
#include "engine/mevertexbuffer.h"

// With <new>, operator delete is throw() and the destructor needs no
// exception frame, as in the original.
#include <new>

// FUNCTION: GRACHTEN 0x00497a50
MEVertexIndexBuffer::~MEVertexIndexBuffer()
{
    delete m_indices;
}

// STUB: GRACHTEN 0x00497af0
MEVertexIndexBuffer::MEVertexIndexBuffer()
{
    // TODO
}

// The original inlines MEDefVertexBuffer's constructor here, while ours
// calls the copy at 0x004978a0.
// FUNCTION: GRACHTEN 0x00497c10
MEVertexBuffer* MECreateVertexBuffer(int p_count, bool p_unk)
{
    if (g_unk0x522e6c == NULL && p_unk) {
        return new MEDefVertexBuffer(p_count);
    }
    return g_unk0x522e6c->CreateVertexBuffer(p_count);
}

// 98%: see SetCount.
// FUNCTION: GRACHTEN 0x00497d30
MEVertexIndexBuffer* MECreateIndexBuffer(int p_count)
{
    return new MEVertexIndexBuffer(p_count);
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
