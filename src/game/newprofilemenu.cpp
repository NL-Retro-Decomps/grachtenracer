#include "module.h"
#include "engine/mecontrol.h"
#include "hudstyle.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005209f8
static MESize2 g_unk0x5209f8 = MESize2(0.03125f, 0.041666668f);

// GLOBAL: GRACHTEN 0x005209f0
static MESize2 g_unk0x5209f0 = MESize2(0.03125f, 0.041666668f);

// GLOBAL: GRACHTEN 0x005209ec
static MEColor g_unk0x5209ec = MEColor(0xff, 0xff, 0xff);

// GLOBAL: GRACHTEN 0x005209e8
static MEColor g_unk0x5209e8 = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x005209e0
static MESize2 g_unk0x5209e0 = MESize2(0.03125f, 0.0625f);

// FUNCTION: GRACHTEN 0x0041c550
CNewProfileMenu::CNewProfileMenu()
{
    m_unk0x18 = NULL;
    m_unk0x1c = NULL;
    m_unk0x20 = NULL;
    m_unk0x24 = false;
}

// STUB: GRACHTEN 0x0041c590
CNewProfileMenu::~CNewProfileMenu()
{
    // TODO
}

// The same code as CStaticCreditsModule::VTable0x10 (0x0042fb00); the linker kept that copy.
void CNewProfileMenu::VTable0x10()
{
    if (g_world) {
        g_world->Release();
        g_world = NULL;
    }
}
