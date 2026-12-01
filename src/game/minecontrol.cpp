#include "minecontrol.h"

// STUB: GRACHTEN 0x00462990
CMineControl::CMineControl(const METransform& p_matrix, MEControl* p_owner) : CFakeFloatingControl(METransform(), false)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00462a40
CMineControl::~CMineControl()
{
    delete m_unk0xc0;
    m_unk0xc0 = NULL;
}
