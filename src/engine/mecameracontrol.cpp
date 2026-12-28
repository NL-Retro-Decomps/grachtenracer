/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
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
    : m_target(p_target), m_takesInput(RetainCameraTarget(p_target)), m_fieldOfView(1.5707964f)
{
}

// FUNCTION: GRACHTEN 0x0048b160
MECameraControl::~MECameraControl()
{
    if (m_target) {
        m_target->Release();
        m_target = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0048b1e0
void MECameraControl::Update()
{
    if (m_target && !m_target->m_alive) {
        MERelease(m_target);
    }
}

// FUNCTION: GRACHTEN 0x0048b220
void MECameraControl::SetView()
{
    METransform view = m_matrix;
    view.Invert();
    g_3dAPI->SetViewTransform(view);
}
