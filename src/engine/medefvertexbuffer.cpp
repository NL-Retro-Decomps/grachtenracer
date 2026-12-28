/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x004975d0
void MEVertexBuffer::Transform(const METransform& p_matrix)
{
    Lock(3);
    for (int i = 0; i < m_count; i++) {
        MEVector3& position = m_vertices[i].m_position;
        position = p_matrix.TransformPoint(m_vertices[i].m_position);
    }
    Unlock();
}

// FUNCTION: GRACHTEN 0x00497630
void MEVertexBuffer::SetNormal(const MEVector3& p_normal, int p_start, int p_count)
{
    bool locked = m_lockFlags != 0;
    if (!locked) {
        Lock(2);
    }
    if (p_count <= 0) {
        p_count = m_count - p_start;
    }
    for (int i = p_start; i < p_start + p_count; i++) {
        m_vertices[i].m_normal = p_normal;
    }
    if (!locked) {
        Unlock();
    }
}

// FUNCTION: GRACHTEN 0x004976b0
void MEVertexBuffer::SetColor(const MEColor& p_color, int p_start, int p_count)
{
    bool locked = m_lockFlags != 0;
    if (!locked) {
        Lock(2);
    }
    if (p_count <= 0) {
        p_count = m_count - p_start;
    }
    for (int i = p_start; i < p_start + p_count; i++) {
        m_vertices[i].m_color = p_color;
    }
    if (!locked) {
        Unlock();
    }
}

// FUNCTION: GRACHTEN 0x00497900
void MEDefVertexBuffer::Lock(undefined4 p_flags)
{
    m_lockFlags = p_flags;
}

// FUNCTION: GRACHTEN 0x00497910
void MEDefVertexBuffer::Unlock()
{
    m_lockFlags = 0;
}

// FUNCTION: GRACHTEN 0x00497940
MEDefVertexBuffer::~MEDefVertexBuffer()
{
    delete[] m_vertices;
}

// FUNCTION: GRACHTEN 0x00497960
void MEDefVertexBuffer::SetCount(int p_count)
{
    if (!p_count) {
        delete[] m_vertices;
        m_vertices = NULL;
    }
    else {
        MEVertex* vertices = new MEVertex[p_count];
        if (m_vertices) {
            memcpy(vertices, m_vertices, (m_count < p_count ? m_count : p_count) * sizeof(MEVertex));
            delete[] m_vertices;
        }
        m_vertices = vertices;
    }
    m_count = p_count;
}
