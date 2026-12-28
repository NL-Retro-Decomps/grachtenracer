/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <algorithm>

#include "engine/mevertexbuffer.h"

DECOMP_SIZE_ASSERT(MEVertex, 0x24)

// FUNCTION: GRACHTEN 0x004b5b50
MEOpenGLVertexBuffer::MEOpenGLVertexBuffer(int p_count) : MEDefVertexBuffer(p_count)
{
    SetCount(p_count);
}

// FUNCTION: GRACHTEN 0x004b5be0
void MEOpenGLVertexBuffer::Lock(undefined4 p_flags)
{
    m_lockFlags = p_flags;
    if (!(p_flags & 4)) {
        for (int i = 0; i < m_count; i++) {
            MEVertex* vertex = &m_vertices[i];
            std::swap(vertex->m_color.m_red, vertex->m_color.m_blue);
        }
    }
}

// FUNCTION: GRACHTEN 0x004b5c20
void MEOpenGLVertexBuffer::Unlock()
{
    for (int i = 0; i < m_count; i++) {
        MEVertex* vertex = &m_vertices[i];
        std::swap(vertex->m_color.m_red, vertex->m_color.m_blue);
    }
    m_lockFlags = 0;
}
