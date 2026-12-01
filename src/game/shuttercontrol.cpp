#include "shuttercontrol.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00521bf4
static MEColor g_unk0x521bf4 = MEColor(0x7d, 0xff, 0xad);

// GLOBAL: GRACHTEN 0x00521bf0
static MEColor g_unk0x521bf0 = MEColor(0xb1, 0xff, 0xcd);

// FUNCTION: GRACHTEN 0x0044f0f0
CString CShutterControl::GetName()
{
    return "Shutter";
}

// FUNCTION: GRACHTEN 0x0044f140
CShutterControl::~CShutterControl()
{
    if (m_unk0xcc) {
        m_unk0xcc->Release(false);
        m_unk0xcc = NULL;
    }
    if (m_unk0xd0) {
        m_unk0xd0->Release(false);
        m_unk0xd0 = NULL;
    }
}

// FUNCTION: GRACHTEN 0x0044f290
void CShutterControl::FUN_0044f290() // name guessed
{
    m_mode = 0;
    if (m_unk0xcc != NULL) {
        m_unk0xcc->VTable0x1c(false);
    }
}

// FUNCTION: GRACHTEN 0x0044f2b0
void CShutterControl::FUN_0044f2b0() // name guessed
{
    m_mode = 2;
    if (m_unk0xd0 != NULL) {
        m_unk0xd0->VTable0x1c(false);
    }
}

// FUNCTION: GRACHTEN 0x0044f330
void CShutterControl::FUN_0044f330(bool p_unk) // name guessed
{
    for (unsigned int i = 0; i < m_unk0xb4.size(); i++) {
        m_unk0xb4[i]->m_unk0x19 = p_unk;
    }
}

// FUNCTION: GRACHTEN 0x0044f5c0
float CShutterControl::VTable0x1c()
{
    return -11000.0f;
}
