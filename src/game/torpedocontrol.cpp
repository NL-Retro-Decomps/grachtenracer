#include "torpedocontrol.h"

// STUB: GRACHTEN 0x00464340
CTorpedoControl::CTorpedoControl(const METransform& p_matrix, MEControl* p_owner) : CFakeFloatingControl(METransform(), false)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00464580
CTorpedoControl::~CTorpedoControl()
{
    delete m_unk0xd0;
    m_unk0xd0 = NULL;
    delete m_unk0xcc;
    m_unk0xcc = NULL;
}

// FUNCTION: GRACHTEN 0x004646a0
void CTorpedoControl::VTable0x04()
{
    m_unk0x60 = false;
    m_unk0xd4.Clear();
}
