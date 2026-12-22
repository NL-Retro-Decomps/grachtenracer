#include "engine/mecontrol.h"

// Retains the target while enabling the camera. name guessed
inline bool RetainCameraTarget(MEControl* p_target)
{
    if (p_target) {
        p_target->AddRef();
    }
    return true;
}

// FUNCTION: GRACHTEN 0x0048b100
MECameraControl::MECameraControl(MEControl* p_target)
    : m_unk0xa0(p_target), m_unk0xa4(RetainCameraTarget(p_target)), m_unk0xa8(1.5707964f)
{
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
