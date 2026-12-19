#include "pickup.h"

#include <new>

#include "boat.h"
#include "sound.h"

DECOMP_SIZE_ASSERT(CPickUp, 0x0c)
DECOMP_SIZE_ASSERT(CTurboPickUp, 0x0c)

// The editor's slot 0x14 (0x004247f0, not decompiled yet) calls the turbo,
// jump and missile constructors out of line. This holder keeps those copies
// in the build until it is decompiled. It sits here and not in
// game/leveleditor.cpp: there the three vtables would come from an .obj that
// links before game/missilecontrol.cpp and shift CMissileControl's vtable by
// one pad word (FindTarget 0x00463270 drops to 99%). name guessed
#pragma inline_depth(0)
void FUN_pickup_ctor_holder(CTurboPickUp* p_turbo, CJumpPickUp* p_jump, CMissilePickUp* p_missile) // name guessed
{
    new (p_turbo) CTurboPickUp();
    new (p_jump) CJumpPickUp();
    new (p_missile) CMissilePickUp();
}
#pragma inline_depth()

// GLOBAL: GRACHTEN 0x004ee380
static const float g_turboTime = 4.0f;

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
