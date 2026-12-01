#include "ingameinfocontrol.h"
#include "hudstyle.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005217b0
static MESize2 g_unk0x5217b0 = MESize2(-1500.0f, -1500.0f);

// GLOBAL: GRACHTEN 0x005217a8
static MESize2 g_unk0x5217a8 = MESize2(1500.0f, 1500.0f);

// GLOBAL: GRACHTEN 0x00521660
static MESize2 g_unk0x521660 = MESize2(0.17578125f, 0.0f);

// GLOBAL: GRACHTEN 0x00521658
static MESize2 g_unk0x521658 = MESize2(0.08203125f, 0.0f);

// GLOBAL: GRACHTEN 0x00521650
static MESize2 g_unk0x521650 = MESize2(0.33984375f, 0.71875f);

// GLOBAL: GRACHTEN 0x00521648
static MESize2 g_unk0x521648 = MESize2(0.03125f, 0.16015625f);

// GLOBAL: GRACHTEN 0x00521640
static MESize2 g_unk0x521640 = MESize2(0.0f, 0.056640625f);

// GLOBAL: GRACHTEN 0x00521638
static MESize2 g_unk0x521638 = MESize2(0.16015625f, 0.1640625f);

// GLOBAL: GRACHTEN 0x00521630
static MESize2 g_unk0x521630 = MESize2(0.7753906f, 0.8046875f);

// GLOBAL: GRACHTEN 0x00521628
static MESize2 g_unk0x521628 = MESize2(0.0390625f, 0.046875f);

// GLOBAL: GRACHTEN 0x00521620
static MESize2 g_unk0x521620 = MESize2(0.046875f, 0.046875f);

// GLOBAL: GRACHTEN 0x00521608
static MESize2 g_unk0x521608 = MESize2(0.075f, 0.075f);

// GLOBAL: GRACHTEN 0x005215f8
static MESize2 g_unk0x5215f8 = MESize2(0.546875f, 0.46289062f);

// GLOBAL: GRACHTEN 0x005215f0
static MESize2 g_unk0x5215f0 = MESize2(0.62109375f, 0.55859375f);

// GLOBAL: GRACHTEN 0x005215e8
static MESize2 g_unk0x5215e8 = MESize2(0.22265625f, 0.05859375f);

// GLOBAL: GRACHTEN 0x005215e0
static MESize2 g_unk0x5215e0 = MESize2(0.0f, 0.1171875f);

// FUNCTION: GRACHTEN 0x00443f10
CString CInGameInfoControl::GetName()
{
    return "InGameInfoControl";
}

// STUB: GRACHTEN 0x00443f60
CInGameInfoControl::~CInGameInfoControl()
{
    // TODO
}
