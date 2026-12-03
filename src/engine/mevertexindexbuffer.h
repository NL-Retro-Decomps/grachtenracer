#ifndef MEVERTEXINDEXBUFFER_H
#define MEVERTEXINDEXBUFFER_H

#include "engine/mereferencable.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
// VTABLE: GRACHTEN 0x004eeb2c
class MEVertexIndexBuffer : public MEReferencable {
public:
    MEVertexIndexBuffer(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00497a30
    // MEVertexIndexBuffer::`scalar deleting destructor'
    virtual ~MEVertexIndexBuffer();
    virtual void SetCount(int p_count); // vtable+0x04, name guessed: keeps the indices that still fit

    int m_count;          // 0x08, name guessed
    WORD* m_indices;      // 0x0c, name guessed
};

// A new index buffer of p_count indices. name guessed
MEVertexIndexBuffer* MECreateIndexBuffer(int p_count);

#endif // MEVERTEXINDEXBUFFER_H
