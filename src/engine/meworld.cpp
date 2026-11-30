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

// STUB: GRACHTEN 0x0047e650
MEWorld::~MEWorld()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0047e7a0
void MEWorld::VTable0x0c()
{
    g_unk0x522e6c->VTable0x30(GetUnk0xb0());
    MEContainerControl::VTable0x0c();
}
