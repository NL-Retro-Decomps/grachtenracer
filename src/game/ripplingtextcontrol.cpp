#include "ripplingtextcontrol.h"

#include "game.h"

DECOMP_SIZE_ASSERT(CRipplingTextControl, 0xb8)

// FUNCTION: GRACHTEN 0x0044cea0
CRipplingTextControl::CRipplingTextControl() : m_unk0xa0(g_game->m_time - 7000), m_unk0xb4(0)
{
}

// FUNCTION: GRACHTEN 0x0044cef0
CString CRipplingTextControl::GetName()
{
    return "CRipplingTextControl";
}

// STUB: GRACHTEN 0x0044cf40
CRipplingTextControl::~CRipplingTextControl()
{
    // TODO
}
