#include <math.h>

#include "engine/me3dapi.h"
#include "engine/mevertexbuffer.h"

// FUNCTION: GRACHTEN 0x004a4b60
void ME3DSWAPI::VTable0x0c(float p_near, float p_far, undefined4 p_c)
{
    ME3DAPI::VTable0x0c(p_near, p_far, p_c);
    SetProjection();
}

// FUNCTION: GRACHTEN 0x004a4b90
void ME3DSWAPI::VTable0x10(float p_near, float p_far, undefined4 p_c)
{
    ME3DAPI::VTable0x10(p_near, p_far, p_c);
    SetProjection();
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

// FUNCTION: GRACHTEN 0x004b1bc0
void ME3DSWAPI::SetProjection()
{
    float halfWidth = (m_viewport.right - m_viewport.left) * 0.5f;
    float focal = halfWidth / tan(m_fovX * 0.5f);
    if (m_projection == 1) {
        m_scaleX = focal;
        m_centerX = (m_viewport.right + m_viewport.left) / 2;
        m_scaleY = -focal;
        m_centerY = (m_viewport.bottom + m_viewport.top) / 2;
        m_depthScale = g_maxDepth / (m_far - m_near);
        m_depthOffset = -(m_depthScale * m_near);
    }
    else {
        m_scaleX = halfWidth / m_unk0x40;
        m_centerX = (m_viewport.right + m_viewport.left) / 2;
        m_scaleY = -((m_viewport.bottom - m_viewport.top) * 0.5f / m_unk0x44);
        m_centerY = (m_viewport.bottom + m_viewport.top) / 2;
        m_depthScale = g_maxDepth * 0.5f / m_far;
        m_depthOffset = g_maxDepth * 0.5f;
    }
}

// FUNCTION: GRACHTEN 0x004b1cf0
void ME3DSWAPI::DrawLines(MEVertexBuffer* p_buffer, MEIndexList* p_list, int p_firstVertex, int p_vertexCount, int p_firstIndex, int p_indexCount)
{
}
