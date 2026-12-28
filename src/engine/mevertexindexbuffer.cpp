/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
    SetCount(p_count);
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
MEVertexBuffer* MECreateVertexBuffer(int p_count, bool p_allowDefault)
{
    if (g_3dAPI == NULL && p_allowDefault) {
        return new MEDefVertexBuffer(p_count);
    }
    return g_3dAPI->CreateVertexBuffer(p_count);
}

// FUNCTION: GRACHTEN 0x00497cc0
MEVertexBuffer* MECopyVertexBuffer(MEVertexBuffer* p_source, bool p_allowDefault)
{
    int count = p_source->m_count;
    MEVertexBuffer* copy = MECreateVertexBuffer(count, p_allowDefault);
    p_source->Lock(1);
    copy->Lock(6);
    memcpy(copy->m_vertices, p_source->m_vertices, p_source->m_count * sizeof(MEVertex));
    copy->Unlock();
    p_source->Unlock();
    return copy;
}

// FUNCTION: GRACHTEN 0x00497d30
MEVertexIndexBuffer* MECreateIndexBuffer(int p_count)
{
    return new MEVertexIndexBuffer(p_count);
}
