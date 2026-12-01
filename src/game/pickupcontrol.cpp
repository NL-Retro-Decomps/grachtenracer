#include "pickupcontrol.h"

// STUB: GRACHTEN 0x00463d50
CPickUpControl::CPickUpControl(undefined4 p_a, undefined4 p_b) : MEModelControl(METransform(), false)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00463e70
CPickUpControl::~CPickUpControl()
{
    delete m_unk0xc0;
    m_unk0xc0 = NULL;
}
