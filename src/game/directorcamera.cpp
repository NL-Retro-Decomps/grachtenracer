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

// Effective match: the original loads g_game's time through eax twice, ours
// through ecx and edx.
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
    VTable0x08();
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
void CDirectorCamera::VTable0x44(MEControl* p_target) // name guessed
{
    if (m_unk0xa0 != p_target) {
        m_unk0xc4 = g_game->m_time;
        m_unk0xc8 = MERandom(5000) + 10000;
    }
    if (m_unk0xa0 != p_target) {
        if (m_unk0xa0) {
            m_unk0xa0->ReleaseCount();
            m_unk0xa0 = NULL;
        }
        m_unk0xa0 = p_target;
        ((CRefHolder*)&m_unk0xa0)->AddRefHolder();
    }
    // With inlining off the holders' operator-> would be a call; the
    // original reads the pointers directly.
    m_unk0xac.m_ptr->VTable0x44(m_unk0xa0);
    m_unk0xb4.m_ptr->VTable0x44(m_unk0xa0);
    m_unk0xb0.m_ptr->VTable0x44(m_unk0xa0);
}

#pragma inline_depth()

// FUNCTION: GRACHTEN 0x0043f640
void CDirectorCamera::VTable0x08()
{
    if (g_game->m_time - m_unk0xbc > m_unk0xc0 || (m_unk0xb8 == 1 && !m_unk0xb0->m_unk0xad)) {
        ChangeCamera();
    }
    switch (m_unk0xb8) {
    case 0:
        m_unk0xac->VTable0x08();
        m_matrix = m_unk0xac->m_matrix;
        break;
    case 1:
        m_unk0xb0->VTable0x08();
        m_matrix = m_unk0xb0->m_matrix;
        break;
    case 2:
        m_unk0xb4->VTable0x08();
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
    if (m_unk0xa0 == NULL || g_game->m_time - m_unk0xc4 > m_unk0xc8) {
        CObjectEntry* pFirst = g_objectList.m_block.m_first; // name guessed
        int count;
        if (pFirst == NULL) {
            count = 0;
        }
        else {
            count = g_objectList.m_block.m_last - pFirst;
        }
        MEControl* pControl = (MEControl*) pFirst[MERandom(count)].m_unk0x08; // name guessed
        VTable0x44(pControl);
    }
    else {
        VTable0x44(m_unk0xa0);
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
