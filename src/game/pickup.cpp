#include "pickup.h"

#include "boat.h"
#include "sound.h"

DECOMP_SIZE_ASSERT(CPickUp, 0x0c)
DECOMP_SIZE_ASSERT(CTurboPickUp, 0x0c)

// GLOBAL: GRACHTEN 0x004ee380
static const float g_turboTime = 4.0f;

// FUNCTION: GRACHTEN 0x00427f20
CTurboPickUp::CTurboPickUp() : CPickUp(0)
{
}

// FUNCTION: GRACHTEN 0x00427f70
CJumpPickUp::CJumpPickUp() : CPickUp(4)
{
}

// FUNCTION: GRACHTEN 0x00427f90
CMissilePickUp::CMissilePickUp() : CPickUp(2)
{
}

// FUNCTION: GRACHTEN 0x00463d10
CPickUp::CPickUp(undefined4 p_unk0x08) : m_count(1), m_unk0x08(p_unk0x08)
{
}

// FUNCTION: GRACHTEN 0x00464c70
void CTurboPickUp::VTable0x04()
{
    g_stringTable.GetString(10004);
}

// FUNCTION: GRACHTEN 0x00464c80
void CTurboPickUp::Use(CBoat* p_boat)
{
    if (!IsUsedUp()) {
        p_boat->m_turboTime = g_turboTime;
    }
    m_count--;
}
