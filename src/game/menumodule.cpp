#include "menu.h"

// STUB: GRACHTEN 0x0041a1d0
CMenuModule::~CMenuModule()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0041a310
void CMenuModule::VTable0x10()
{
    delete m_unk0x18;
    m_unk0x18 = NULL;
    if (m_unk0x30) {
        m_unk0x30->Release();
        m_unk0x30 = NULL;
    }
}

// STUB: GRACHTEN 0x0041a9e0
void CMenuModule::FUN_0041a9e0(int p_unk)
{
    // TODO
}

// STUB: GRACHTEN 0x0041b150
int CMenuModule::VTable0x28()
{
    // TODO
    return 0;
}

// STUB: GRACHTEN 0x0041b200
void CMenuModule::VTable0x2c()
{
    // TODO
}

// STUB: GRACHTEN 0x0041b4c0
void CMenuModule::FUN_0041b4c0()
{
    // TODO
}
