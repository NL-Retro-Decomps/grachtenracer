#include "directorcamera.h"

#include "engine/memath.h"
#include "game.h"
#include "unknowns.h"

// FUNCTION: GRACHTEN 0x0043f4a0
CString CDirectorCamera::GetName()
{
    return "CDirectorCamera";
}

// STUB: GRACHTEN 0x0043f4f0
CDirectorCamera::~CDirectorCamera()
{
    // TODO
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
    m_unk0xac->VTable0x44(m_unk0xa0);
    m_unk0xb4->VTable0x44(m_unk0xa0);
    m_unk0xb0->VTable0x44(m_unk0xa0);
}

#pragma inline_depth()
