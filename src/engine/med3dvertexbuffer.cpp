/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x004b0070
MED3DVertexBuffer::MED3DVertexBuffer(MED3D* p_api, int p_count) : MEVertexBuffer(p_count), m_api(p_api), m_buffer(NULL)
{
    SetCount(p_count);
}

// FUNCTION: GRACHTEN 0x004b00f0
MED3DVertexBuffer::~MED3DVertexBuffer()
{
    if (m_buffer) {
        m_buffer->Release();
    }
}

// FUNCTION: GRACHTEN 0x004b0140
void MED3DVertexBuffer::SetCount(int p_count)
{
    if (p_count == 0) {
        if (m_buffer) {
            m_buffer->Release();
            m_buffer = NULL;
        }
    }
    else {
        MED3DVertexBufferDesc desc;
        memset(&desc, 0, sizeof(desc));
        desc.m_size = sizeof(desc);
        desc.m_caps = m_api->m_hardware ? 0 : 0x800; // D3DVBCAPS_SYSTEMMEMORY
        desc.m_count = p_count;
        desc.m_fvf = 0x152; // D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_DIFFUSE | D3DFVF_TEX1: an MEVertex
        IMED3DVertexBuffer* buffer;
        m_api->m_d3d->CreateVertexBuffer(&desc, &buffer, 0);
        if (m_buffer) {
            MEVertex* source;
            MEVertex* target;
            m_buffer->Lock(DDLOCK_WAIT | DDLOCK_READONLY, (LPVOID*) &source, NULL);
            buffer->Lock(DDLOCK_WAIT | DDLOCK_WRITEONLY, (LPVOID*) &target, NULL);
            memcpy(target, source, (m_count < p_count ? m_count : p_count) * sizeof(MEVertex));
            m_buffer->Unlock();
            buffer->Unlock();
            m_buffer->Release();
        }
        m_buffer = buffer;
    }
    m_count = p_count;
}

// FUNCTION: GRACHTEN 0x004b0250
void MED3DVertexBuffer::Lock(undefined4 p_flags)
{
    DWORD flags = DDLOCK_WAIT;
    m_lockFlags = p_flags;
    if (!(p_flags & 2)) {
        flags |= DDLOCK_READONLY;
    }
    if (!(p_flags & 1)) {
        flags |= DDLOCK_WRITEONLY;
    }
    if (p_flags & 4) {
        flags |= 0x2000; // DDLOCK_DISCARDCONTENTS, newer than these headers
    }
    if (p_flags & 8) {
        flags |= 0x1000; // DDLOCK_NOOVERWRITE, newer than these headers
    }
    m_buffer->Lock(flags, (LPVOID*) &m_vertices, NULL);
}

// FUNCTION: GRACHTEN 0x004b0290
void MED3DVertexBuffer::Unlock()
{
    m_lockFlags = 0;
    m_buffer->Unlock();
}

// FUNCTION: GRACHTEN 0x004b02b0
void MED3DVertexBuffer::Optimize()
{
    m_buffer->Optimize(m_api->m_device, 0);
}
