#include "awardmodule.h"
#include "hudstyle.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520cb8
static MESize2 g_unk0x520cb8 = MESize2(0.03f, 0.05f);

// GLOBAL: GRACHTEN 0x00520cb0
static MESize2 g_unk0x520cb0 = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x00520cac
static MEColor g_unk0x520cac = MEColor(0x7d, 0xad, 0xff);

// GLOBAL: GRACHTEN 0x00520ca8
static MEColor g_unk0x520ca8 = MEColor(0xb1, 0xcd, 0xff);

// FUNCTION: GRACHTEN 0x0042dbf0
CAwardModule::CAwardModule()
    : m_unk0x20(150.0f), m_unk0x24(1.5707964f), m_unk0x28(0), m_unk0x5c(0), m_unk0x64(NULL), m_unk0x70(false)
{
}

// FUNCTION: GRACHTEN 0x0042dc70
CString CAwardModule::VTable0x18()
{
    return "Award";
}

// FUNCTION: GRACHTEN 0x0042dca0
undefined4 CAwardModule::VTable0x1c()
{
    return 0x2737;
}

// FUNCTION: GRACHTEN 0x0042e840
void CAwardModule::VTable0x10()
{
    if (m_unk0x74) {
        m_unk0x74->VTable0x04();
        m_unk0x74.Clear();
    }
    if (m_unk0x78) {
        m_unk0x78->VTable0x04();
        m_unk0x78.Clear();
    }
    delete g_objectList.m_unk0x00;
    g_objectList.m_unk0x00 = NULL;
    g_objectList.m_unk0x00 = m_unk0x64;
}
