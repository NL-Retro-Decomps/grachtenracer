#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x004a4b60
void ME3DSWAPI::VTable0x0c(float p_near, float p_far, undefined4 p_c)
{
    ME3DAPI::VTable0x0c(p_near, p_far, p_c);
    FUN_004b1bc0();
}

// FUNCTION: GRACHTEN 0x004a4b90
void ME3DSWAPI::VTable0x10(float p_near, float p_far, undefined4 p_c)
{
    ME3DAPI::VTable0x10(p_near, p_far, p_c);
    FUN_004b1bc0();
}

// The original has no exception frame here; ours protects the base class
// while operator delete runs.

// FUNCTION: GRACHTEN 0x004a4bc0
void ME3DSWAPI::VTable0x14(const METransform& p_view)
{
    SetView(p_view);
    m_unk0x42c = m_unk0x2d0 * m_unk0x330;
}

// FUNCTION: GRACHTEN 0x004a4c50
void ME3DSWAPI::VTable0x18(const METransform& p_transform)
{
    ME3DAPI::VTable0x18(p_transform);
    m_unk0x42c = m_unk0x2d0 * m_unk0x330;
}

// FUNCTION: GRACHTEN 0x004a4cb0
MEVertexBuffer* ME3DSWAPI::CreateVertexBuffer(int p_count)
{
    return new MEDefVertexBuffer(p_count);
}

// FUNCTION: GRACHTEN 0x004b1af0
ME3DSWAPI::ME3DSWAPI(HWND p_hwnd, int p_width, int p_height, undefined4 p_unk0x14, bool p_unk0x18)
    : ME3DAPI(p_hwnd, p_width, p_height, p_unk0x14, p_unk0x18), m_unk0x474(0), m_unk0x478(NULL)
{
}

// FUNCTION: GRACHTEN 0x004b1b90
ME3DSWAPI::~ME3DSWAPI()
{
    delete m_unk0x478;
}

// STUB: GRACHTEN 0x004b1bc0
void ME3DSWAPI::FUN_004b1bc0()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004b1cf0
void ME3DSWAPI::DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
}
