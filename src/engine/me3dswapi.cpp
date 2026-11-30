#include "engine/me3dapi.h"

// FUNCTION: GRACHTEN 0x004a4b60
void ME3DSWAPI::VTable0x0c(undefined4 p_a, undefined4 p_b, undefined4 p_c)
{
    ME3DAPI::VTable0x0c(p_a, p_b, p_c);
    FUN_004b1bc0();
}

// FUNCTION: GRACHTEN 0x004a4b90
void ME3DSWAPI::VTable0x10(undefined4 p_a, undefined4 p_b, undefined4 p_c)
{
    ME3DAPI::VTable0x10(p_a, p_b, p_c);
    FUN_004b1bc0();
}

// STUB: GRACHTEN 0x004b1bc0
void ME3DSWAPI::FUN_004b1bc0()
{
    // TODO
}
