#include "racemodule.h"
#include "hudstyle.h"

// This file's copies of the text sizes and colours. names guessed

// GLOBAL: GRACHTEN 0x00520a20
static MESize2 g_textSizeSmall = MESize2(0.03f, 0.05f);

// GLOBAL: GRACHTEN 0x00520a18
static MESize2 g_textSizeLarge = MESize2(0.04f, 0.06f);

// GLOBAL: GRACHTEN 0x00520a14
static MEColor g_textColor = MEColor(0x7d, 0xad, 0xff);

// GLOBAL: GRACHTEN 0x00520a10
static MEColor g_textColorLight = MEColor(0xb1, 0xcd, 0xff);

// STUB: GRACHTEN 0x0041f860
CGameModule::CGameModule()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0041f940
CString CGameModule::VTable0x18()
{
    return "SightGame";
}

// FUNCTION: GRACHTEN 0x0041f970
undefined4 CGameModule::VTable0x1c()
{
    return 0x2731;
}

// STUB: GRACHTEN 0x0041f9a0
CGameModule::~CGameModule()
{
    // TODO
}
