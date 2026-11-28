#include "module.h"

// GLOBAL: GRACHTEN 0x00520028
CString g_unk0x520028;

// FUNCTION: GRACHTEN 0x0041a150
CModule::~CModule()
{
}

// FUNCTION: GRACHTEN 0x0041a160
CString CModule::VTable0x18()
{
    return g_unk0x520028;
}
