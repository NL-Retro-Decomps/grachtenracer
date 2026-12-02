#include "racemodule.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520a34
static MEColor g_unk0x520a34 = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x00520a30
static MEColor g_unk0x520a30 = MEColor(0x7d, 0xad, 0xff);

// STUB: GRACHTEN 0x0041faf0
void CGameModule::VTable0x10()
{
    // TODO
}

// STUB: GRACHTEN 0x0041fbf0
void CGameModule::VTable0x0c()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004216e0
CRaceModule::CRaceModule() : m_unk0x70(NULL), m_unk0x74(NULL), m_unk0x78(NULL), m_unk0x7c(NULL), m_unk0x80(NULL)
{
}

// FUNCTION: GRACHTEN 0x00421710
CString CRaceModule::VTable0x18()
{
    return "QuickGame";
}

// FUNCTION: GRACHTEN 0x00421740
undefined4 CRaceModule::VTable0x1c()
{
    return 0x2733;
}

// FUNCTION: GRACHTEN 0x00421770
CRaceModule::~CRaceModule()
{
    if (m_unk0x80) {
        m_unk0x80->Release();
        m_unk0x80 = NULL;
    }
}

// The module drops its four controls and lets go of the counted object at
// 0x80 after calling its slot 0x04. name guessed
// FUNCTION: GRACHTEN 0x004217f0
void CRaceModule::VTable0x10()
{
    delete m_unk0x74;
    m_unk0x74 = NULL;
    delete m_unk0x70;
    m_unk0x70 = NULL;
    delete m_unk0x78;
    m_unk0x78 = NULL;
    delete m_unk0x7c;
    m_unk0x7c = NULL;
    if (m_unk0x80) {
        m_unk0x80->VTable0x04();
        if (m_unk0x80) {
            m_unk0x80->Release();
            m_unk0x80 = NULL;
        }
    }
    CGameModule::VTable0x10();
}
