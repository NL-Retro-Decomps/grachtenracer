#include "helptextcontrol.h"
#include "hudstyle.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005215d0
static MESize2 g_unk0x5215d0 = MESize2(0.009f, 0.009f);

// GLOBAL: GRACHTEN 0x005215c8
static MESize2 g_unk0x5215c8 = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x005215c4
static MEColor g_unk0x5215c4 = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x005215c0
static MEColor g_unk0x5215c0 = MEColor(0x7d, 0xad, 0xff);

// STUB: GRACHTEN 0x00442d70
CHelpTextControl::CHelpTextControl(undefined4 p_text)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x004433b0
CHelpTextControl::~CHelpTextControl()
{
}

// FUNCTION: GRACHTEN 0x00443450
void CHelpTextControl::VTable0x08()
{
    m_unk0xa0->VTable0x08();
    m_unk0xa4->VTable0x08();
}

// FUNCTION: GRACHTEN 0x00443470
void CHelpTextControl::VTable0x0c()
{
    m_unk0xa0->VTable0x0c();
    m_unk0xa4->VTable0x0c();
}
