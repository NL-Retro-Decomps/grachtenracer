#include "shuttercontrol.h"

// FUNCTION: GRACHTEN 0x0044f0f0
CString CShutterControl::GetName()
{
    return "Shutter";
}

// FUNCTION: GRACHTEN 0x0044f5c0
float CShutterControl::VTable0x1c()
{
    return -11000.0f;
}
