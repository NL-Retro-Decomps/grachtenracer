#include "engine/mevertexindexbuffer.h"

// Ours sets up an exception frame around the body; the original has none.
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
