#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0041f0a0
void MECameraControl::VTable0x44(MEControl* p_target)
{
    if (m_unk0xa0 == p_target) {
        return;
    }
    if (m_unk0xa0) {
        m_unk0xa0->Release();
        m_unk0xa0 = NULL;
    }
    m_unk0xa0 = p_target;
    if (p_target) {
        p_target->AddRef();
    }
}

// FUNCTION: GRACHTEN 0x0041f0f0
float MECameraControl::VTable0x48()
{
    return m_unk0xa8;
}

// FUNCTION: GRACHTEN 0x0048b100
MECameraControl::MECameraControl(MEControl* p_target)
{
    m_unk0xa0 = p_target;
    if (p_target) {
        p_target->AddRef();
    }
    m_unk0xa4 = true;
    m_unk0xa8 = 1.5707964f;
}

// FUNCTION: GRACHTEN 0x0048b160
MECameraControl::~MECameraControl()
{
    if (m_unk0xa0) {
        m_unk0xa0->Release();
        m_unk0xa0 = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0048b1e0
void MECameraControl::VTable0x08()
{
    if (m_unk0xa0 && !m_unk0xa0->m_unk0x60) {
        MERelease(m_unk0xa0);
    }
}

// FUNCTION: GRACHTEN 0x0048b220
void MECameraControl::SetView()
{
    METransform view = m_matrix;
    view.FUN_0046a9b0();
    g_unk0x522e6c->VTable0x14(view);
}
