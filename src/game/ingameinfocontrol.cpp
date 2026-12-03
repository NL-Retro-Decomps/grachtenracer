#include "ingameinfocontrol.h"
#include "boatcontrol.h"
#include "hudstyle.h"
#include "engine/memath.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005217b0
static MESize2 g_unk0x5217b0 = MESize2(-1500.0f, -1500.0f);

// GLOBAL: GRACHTEN 0x005217a8
static MESize2 g_unk0x5217a8 = MESize2(1500.0f, 1500.0f);

// GLOBAL: GRACHTEN 0x00521788
static MESize2 g_unk0x521788[4] = {
    MESize2(0.0078125f, 0.4453125f),
    MESize2(0.99609375f, 0.4453125f),
    MESize2(0.99609375f, 0.9921875f),
    MESize2(0.0078125f, 0.9921875f),
};

// GLOBAL: GRACHTEN 0x00521780
static MESize2 g_unk0x521780 = MESize2(g_unk0x521788[2].m_x - g_unk0x521788[0].m_x, g_unk0x521788[2].m_y - g_unk0x521788[0].m_y);

// GLOBAL: GRACHTEN 0x00521768
static MESize2 g_unk0x521768[3] = {
    MESize2(0.6386719f, 0.19726562f),
    MESize2(0.5800781f, 0.41210938f),
    MESize2(0.5214844f, 0.19726562f),
};

// GLOBAL: GRACHTEN 0x00521748
static MESize2 g_unk0x521748[4] = {
    MESize2(0.6582031f, 0.20117188f),
    MESize2(0.7636719f, 0.20117188f),
    MESize2(0.7636719f, 0.30664062f),
    MESize2(0.6582031f, 0.30664062f),
};

// GLOBAL: GRACHTEN 0x00521728
static MESize2 g_unk0x521728[4] = {
    MESize2(0.77734375f, 0.25f),
    MESize2(0.8046875f, 0.25f),
    MESize2(0.8046875f, 0.40625f),
    MESize2(0.77734375f, 0.40625f),
};

// GLOBAL: GRACHTEN 0x00521708
static MESize2 g_unk0x521708[4] = {
    MESize2(0.00390625f, 0.00390625f),
    MESize2(0.171875f, 0.00390625f),
    MESize2(0.171875f, 0.171875f),
    MESize2(0.00390625f, 0.171875f),
};

// GLOBAL: GRACHTEN 0x005216e8
static MESize2 g_unk0x5216e8[4] = {
    MESize2(0.0f, 0.19921875f),
    MESize2(0.08203125f, 0.19921875f),
    MESize2(0.08203125f, 0.29296875f),
    MESize2(0.0f, 0.29296875f),
};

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

// GLOBAL: GRACHTEN 0x00521618
static MESize2 g_unk0x521618 = g_unk0x521630 + g_unk0x521638 * 0.2f;

// GLOBAL: GRACHTEN 0x00521610
static MESize2 g_unk0x521610 = MESize2(g_unk0x521638.m_x * 0.2f, g_unk0x521638.m_y * 0.2f);

// GLOBAL: GRACHTEN 0x00521608
static MESize2 g_unk0x521608 = MESize2(0.075f, 0.075f);

// GLOBAL: GRACHTEN 0x00521604
static float g_unk0x521604 = MEDegToRad(-135.0f);

// GLOBAL: GRACHTEN 0x00521600
static float g_unk0x521600 = MEDegToRad(135.0f);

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

// FUNCTION: GRACHTEN 0x00443f60
CInGameInfoControl::~CInGameInfoControl()
{
}

// FUNCTION: GRACHTEN 0x00444090
void CInGameInfoControl::SetTarget(MEControl* p_target) // name guessed
{
    m_unk0xa0 = p_target;
    m_unk0xa4 = dynamic_cast<CBoatControl*>(p_target);
    m_unk0x1b4 = -1;
}

// FUNCTION: GRACHTEN 0x00448a60
MESize2 CInGameInfoControl::ToMap(const MEVector3& p_position)
{
    return MESize2(
        (p_position.m_x - g_unk0x5217b0.m_x) / (g_unk0x5217a8.m_x - g_unk0x5217b0.m_x),
        (g_unk0x5217a8.m_y - p_position.m_z) / (g_unk0x5217a8.m_y - g_unk0x5217b0.m_y)
    );
}
