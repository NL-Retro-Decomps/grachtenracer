#include "menu.h"

// Our build emits the vtable and the scalar deleting destructor only for a
// class with a constructor in the source.
// STUB: GRACHTEN 0x0041a0a0
CMenuModule::CMenuModule()
{
    // TODO
}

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
    if (m_unk0x30.m_unk0x00) {
        m_unk0x30.m_unk0x00->Release();
        m_unk0x30.m_unk0x00 = NULL;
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
