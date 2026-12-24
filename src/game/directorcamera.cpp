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
    MECameraControl(NULL), m_unk0xb8(0), m_unk0xbc(g_game->GetTime()), m_unk0xc0(9000), m_unk0xc4(g_game->GetTime()),
    m_unk0xc8(15000)
{
    m_unk0xac = new CChaseCamera();
    m_unk0xac->m_unk0xc8 = false;
    m_unk0xb0 = new CFixedCamera();
    m_unk0xb4 = new CHeliCamera();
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
        m_unk0xc4 = g_game->m_time;
        m_unk0xc8 = MERandom(5000) + 10000;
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
    m_unk0xac.m_ptr->SetTarget(m_target);
    m_unk0xb4.m_ptr->SetTarget(m_target);
    m_unk0xb0.m_ptr->SetTarget(m_target);
}

#pragma inline_depth()

// FUNCTION: GRACHTEN 0x0043f640
void CDirectorCamera::Update()
{
    if (g_game->m_time - m_unk0xbc > m_unk0xc0 || (m_unk0xb8 == 1 && !m_unk0xb0->m_unk0xad)) {
        ChangeCamera();
    }
    switch (m_unk0xb8) {
    case 0:
        m_unk0xac->Update();
        m_matrix = m_unk0xac->m_matrix;
        break;
    case 1:
        m_unk0xb0->Update();
        m_matrix = m_unk0xb0->m_matrix;
        break;
    case 2:
        m_unk0xb4->Update();
        m_matrix = m_unk0xb4->m_matrix;
        break;
    }
}

// Picks a new target and camera: keeps the target while it is fresh and picks
// a random one from the object list's entries otherwise, then picks which
// camera is in use and how long it stays. names guessed
// FUNCTION: GRACHTEN 0x0043f700
void CDirectorCamera::ChangeCamera()
{
    if (m_target == NULL || g_game->m_time - m_unk0xc4 > m_unk0xc8) {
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
    if (chance < 20 && m_unk0xb8 != 0) {
        m_unk0xb8 = 0;
        m_unk0xac->FUN_0043e630(MERandomFloat(g_maxDistance - g_minDistance) + g_minDistance);
        m_unk0xbc = g_game->m_time;
    }
    else if (chance < 40 && m_unk0xb8 != 2) {
        m_unk0xb8 = 2;
        m_unk0xbc = g_game->m_time;
    }
    else {
        m_unk0xb8 = 1;
        m_unk0xbc = g_game->m_time;
    }
    m_unk0xc0 = MERandom(6000) + 3000;
}
