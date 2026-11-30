#include "engine/meinput.h"

// FUNCTION: GRACHTEN 0x00486bc0
CString MEWindowsKeyboard::GetName()
{
    return "Windows Keyboard";
}

// FUNCTION: GRACHTEN 0x00486c20
bool MEWindowsKeyboard::VTable0x0c(undefined4)
{
    VTable0x10();
    return true;
}
