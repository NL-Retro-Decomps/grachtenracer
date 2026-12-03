#ifndef MEVERTEXINDEXBUFFER_H
#define MEVERTEXINDEXBUFFER_H

#include <string.h>

#include "engine/mereferencable.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
// VTABLE: GRACHTEN 0x004eeb2c
class MEVertexIndexBuffer : public MEReferencable {
public:
    MEVertexIndexBuffer(); // not decompiled yet
    // MECreateIndexBuffer inlines it, and SetCount with it.
    MEVertexIndexBuffer(int p_count) : m_count(p_count), m_indices(NULL) { SetCount(p_count); }
    // FUNCTION: GRACHTEN 0x00497a30
    // MEVertexIndexBuffer::`scalar deleting destructor'
    virtual ~MEVertexIndexBuffer();

    // Defined here: MECreateIndexBuffer inlines it. The original uses p_count
    // for the zeros in the first branch and never puts zero in a register;
    // ours does, in the out-of-line copy (76%) and in MECreateIndexBuffer (98%).
    // FUNCTION: GRACHTEN 0x00497a70
    virtual void SetCount(int p_count) // vtable+0x04, name guessed: keeps the indices that still fit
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

    int m_count;          // 0x08, name guessed
    WORD* m_indices;      // 0x0c, name guessed
};

// A new index buffer of p_count indices. name guessed
MEVertexIndexBuffer* MECreateIndexBuffer(int p_count);

#endif // MEVERTEXINDEXBUFFER_H
