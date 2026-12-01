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

// Our build emits the vtable and the scalar deleting destructor only for a
// class with a constructor in the source.
// STUB: GRACHTEN 0x0042dbf0
CAwardModule::CAwardModule()
{
    // TODO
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

// STUB: GRACHTEN 0x0042dcd0
CAwardModule::~CAwardModule()
{
    // TODO
}
