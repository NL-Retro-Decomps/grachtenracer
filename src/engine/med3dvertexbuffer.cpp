#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x004b0070
MED3DVertexBuffer::MED3DVertexBuffer(MED3D* p_api, int p_count) : MEVertexBuffer(p_count)
{
    m_api = p_api;
    m_buffer = NULL;
    VTable0x04(p_count);
}

// FUNCTION: GRACHTEN 0x004b00f0
MED3DVertexBuffer::~MED3DVertexBuffer()
{
    if (m_buffer) {
        m_buffer->Release();
    }
}

// STUB: GRACHTEN 0x004b0140
void MED3DVertexBuffer::VTable0x04(int p_count)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004b0250
void MED3DVertexBuffer::VTable0x0c(undefined4 p_flags)
{
    DWORD flags = DDLOCK_WAIT;
    m_unk0x10 = p_flags;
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
void MED3DVertexBuffer::VTable0x10()
{
    m_unk0x10 = 0;
    m_buffer->VTable0x10();
}

// FUNCTION: GRACHTEN 0x004b02b0
void MED3DVertexBuffer::VTable0x08()
{
    m_buffer->VTable0x1c(m_api->m_device, 0);
}
