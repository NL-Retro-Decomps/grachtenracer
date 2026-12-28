/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "directorcamera.h"

#include "engine/memath.h"
#include "game.h"
#include "objectlist.h"
#include "unknowns.h"

DECOMP_SIZE_ASSERT(CDirectorCamera, 0xcc)

// The chase camera distances this file picks between. names guessed

// GLOBAL: GRACHTEN 0x004ed3fc
static const float g_minDistance = 0.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed400
static const float g_maxDistance = 15.0f; // name guessed

// FUNCTION: GRACHTEN 0x0043f2d0
CDirectorCamera::CDirectorCamera() :
    MECameraControl(NULL), m_activeCamera(0), m_cameraStart(g_game->GetTime()), m_cameraDuration(9000), m_targetStart(g_game->GetTime()),
    m_targetDuration(15000)
{
    m_chaseCamera = new CChaseCamera();
    m_chaseCamera->m_takesKeys = false;
    m_fixedCamera = new CFixedCamera();
    m_heliCamera = new CHeliCamera();
    ChangeCamera();
    Update();
}

// FUNCTION: GRACHTEN 0x0043f4a0
CString CDirectorCamera::GetName()
{
    return "CDirectorCamera";
}

// FUNCTION: GRACHTEN 0x0043f4f0
CDirectorCamera::~CDirectorCamera()
{
}

// The original was compiled without inlining: Release and the holder's
// AddRef are calls to the shared copies, so this file turns inlining off for
// the function below (VC6 #pragma inline_depth).
#pragma inline_depth(0)

// FUNCTION: GRACHTEN 0x0043f5b0
void CDirectorCamera::SetTarget(MEControl* p_target)
{
    if (m_target != p_target) {
        m_targetStart = g_game->m_time;
        m_targetDuration = MERandom(5000) + 10000;
    }
    if (m_target != p_target) {
        if (m_target) {
            m_target->ReleaseCount();
            m_target = NULL;
        }
        m_target = p_target;
        ((CRefHolder*)&m_target)->AddRefHolder();
    }
    // With inlining off the holders' operator-> would be a call; the
    // original reads the pointers directly.
    m_chaseCamera.m_ptr->SetTarget(m_target);
    m_heliCamera.m_ptr->SetTarget(m_target);
    m_fixedCamera.m_ptr->SetTarget(m_target);
}

#pragma inline_depth()

// FUNCTION: GRACHTEN 0x0043f640
void CDirectorCamera::Update()
{
    if (g_game->m_time - m_cameraStart > m_cameraDuration || (m_activeCamera == 1 && !m_fixedCamera->m_targetInSight)) {
        ChangeCamera();
    }
    switch (m_activeCamera) {
    case 0:
        m_chaseCamera->Update();
        m_matrix = m_chaseCamera->m_matrix;
        break;
    case 1:
        m_fixedCamera->Update();
        m_matrix = m_fixedCamera->m_matrix;
        break;
    case 2:
        m_heliCamera->Update();
        m_matrix = m_heliCamera->m_matrix;
        break;
    }
}

// Picks a new target and camera: keeps the target while it is fresh and picks
// a random one from the object list's entries otherwise, then picks which
// camera is in use and how long it stays. names guessed
// FUNCTION: GRACHTEN 0x0043f700
void CDirectorCamera::ChangeCamera()
{
    if (m_target == NULL || g_game->m_time - m_targetStart > m_targetDuration) {
        CObjectEntry* pFirst = g_objectList.m_block.m_first; // name guessed
        int count;
        if (pFirst == NULL) {
            count = 0;
        }
        else {
            count = g_objectList.m_block.m_last - pFirst;
        }
        MEControl* pControl = (MEControl*) pFirst[MERandom(count)].m_boat; // name guessed
        SetTarget(pControl);
    }
    else {
        SetTarget(m_target);
    }
    int chance = MERandom(100);
    if (chance < 20 && m_activeCamera != 0) {
        m_activeCamera = 0;
        m_chaseCamera->SetDistance(MERandomFloat(g_maxDistance - g_minDistance) + g_minDistance);
        m_cameraStart = g_game->m_time;
    }
    else if (chance < 40 && m_activeCamera != 2) {
        m_activeCamera = 2;
        m_cameraStart = g_game->m_time;
    }
    else {
        m_activeCamera = 1;
        m_cameraStart = g_game->m_time;
    }
    m_cameraDuration = MERandom(6000) + 3000;
}
