#include "racemodule.h"

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520a04
static MEColor g_unk0x520a04 = MEColor(0xb1, 0xcd, 0xff);

// GLOBAL: GRACHTEN 0x00520a00
static MEColor g_unk0x520a00 = MEColor(0x7d, 0xad, 0xff);

// FUNCTION: GRACHTEN 0x0041f140
CChampionshipRaceModule::CChampionshipRaceModule()
{
}

// FUNCTION: GRACHTEN 0x0041f180
CString CChampionshipRaceModule::VTable0x18()
{
    return "ChampGame";
}

// FUNCTION: GRACHTEN 0x0041f1b0
undefined4 CChampionshipRaceModule::VTable0x1c()
{
    return 0x2735;
}

// FUNCTION: GRACHTEN 0x0041f1e0
CChampionshipRaceModule::~CChampionshipRaceModule()
{
}
