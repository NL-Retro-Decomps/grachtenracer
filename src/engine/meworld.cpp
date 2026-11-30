#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x0047e5e0
CString MEWorld::GetName()
{
    return "MEWorld";
}

// FUNCTION: GRACHTEN 0x0047e610
void MEWorld::VTable0x48(MEWorldUnk0xb0 p_value)
{
    m_unk0xb0 = p_value;
}
