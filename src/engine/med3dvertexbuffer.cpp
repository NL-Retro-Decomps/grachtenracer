#include "engine/mevertexbuffer.h"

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
