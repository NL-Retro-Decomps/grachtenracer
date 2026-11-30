#include "engine/mevertexbuffer.h"

DECOMP_SIZE_ASSERT(MEVertex, 0x24)

// The original only jumps to ~MEDefVertexBuffer, without storing its own
// vtable first; ours keeps the store.

// FUNCTION: GRACHTEN 0x004b5b50
MEOpenGLVertexBuffer::MEOpenGLVertexBuffer(int p_count) : MEDefVertexBuffer(p_count)
{
    VTable0x04(p_count);
}

// STUB: GRACHTEN 0x004b5bd0
MEOpenGLVertexBuffer::~MEOpenGLVertexBuffer()
{
}

// FUNCTION: GRACHTEN 0x004b5be0
void MEOpenGLVertexBuffer::VTable0x0c(undefined4 p_flags)
{
    m_unk0x10 = p_flags;
    if (!(p_flags & 4)) {
        for (int i = 0; i < m_count; i++) {
            MEVertex* vertex = &m_vertices[i];
            BYTE blue = vertex->m_color.m_blue;
            BYTE red = vertex->m_color.m_red;
            vertex->m_color.m_red = blue;
            vertex->m_color.m_blue = red;
        }
    }
}

// FUNCTION: GRACHTEN 0x004b5c20
void MEOpenGLVertexBuffer::VTable0x10()
{
    for (int i = 0; i < m_count; i++) {
        MEVertex* vertex = &m_vertices[i];
        BYTE blue = vertex->m_color.m_blue;
        BYTE red = vertex->m_color.m_red;
        vertex->m_color.m_red = blue;
        vertex->m_color.m_blue = red;
    }
    m_unk0x10 = 0;
}
