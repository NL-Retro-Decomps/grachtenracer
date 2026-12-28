/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEVERTEXINDEXBUFFER_H
#define MEVERTEXINDEXBUFFER_H

#include "engine/mereferencable.h"

// The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004eeb2c
class MEVertexIndexBuffer : public MEReferencable { // SIZE 0x10
public:
    // Both ReadIndexBuffer and MECreateIndexBuffer inline this constructor.
    MEVertexIndexBuffer(int p_count) : m_count(p_count), m_indices(NULL) { SetCount(p_count); }
    // FUNCTION: GRACHTEN 0x00497a30
    // MEVertexIndexBuffer::`scalar deleting destructor'
    virtual ~MEVertexIndexBuffer();

    virtual void SetCount(int p_count); // vtable+0x04, name guessed: keeps the indices that still fit

    WORD& IndexAt(int p_index) { return m_indices[p_index]; } // name guessed
    WORD* GetIndices() { return m_indices; } // name guessed

    int m_count;          // 0x08, name guessed
    WORD* m_indices;      // 0x0c, name guessed
};

// A new index buffer of p_count indices. name guessed
MEVertexIndexBuffer* MECreateIndexBuffer(int p_count);

#endif // MEVERTEXINDEXBUFFER_H
