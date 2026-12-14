#include "pickup.h"

#include <math.h> // floor, fmod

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

// Splits a time in seconds into minutes, seconds and hundredths.
// The original uses frame pointer and frndint/fistp for float->int.
// Force the floor+cast through memory to match frndint/fistp pattern.
// Use explicit memory store/reload via pointer to force fstp/fld/frndint/fistp.
// names guessed
// FUNCTION: GRACHTEN 0x00464e20
void SplitTime(float p_time, int& p_minutes, int& p_seconds, int& p_hundredths)
{
    float t;
    int i;
    float mem;
    t = p_time * 0.016666666666666666f;
    t = floor(t);
    mem = t; // explicit memory store
    i = (int) mem; // reload from memory -> frndint/fistp
    p_minutes = i;
    t = fmod(p_time, 60.0f);
    t = floor(t);
    mem = t;
    i = (int) mem;
    p_seconds = i;
    t = fmod(p_time, 0.99f) * 100.0f;
    t = floor(t);
    mem = t;
    i = (int) mem;
    p_hundredths = i;
}

