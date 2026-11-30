#include "torpedocontrol.h"

// STUB: GRACHTEN 0x00464580
CTorpedoControl::~CTorpedoControl()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004646a0
void CTorpedoControl::VTable0x04()
{
    m_unk0x60 = false;
    MERelease(m_unk0xd4);
}
