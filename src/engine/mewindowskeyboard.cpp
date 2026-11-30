#include "engine/meinput.h"

// FUNCTION: GRACHTEN 0x00486b90
MEWindowsKeyboard::MEWindowsKeyboard()
{
    // Reading every key once clears the "pressed since the last call" bits.
    for (int i = 0; i < 0x100; i++) {
        GetAsyncKeyState(i);
    }
}

// FUNCTION: GRACHTEN 0x00486bc0
CString MEWindowsKeyboard::GetName()
{
    return "Windows Keyboard";
}

// FUNCTION: GRACHTEN 0x00486c10
MEWindowsKeyboard::~MEWindowsKeyboard()
{
}

// FUNCTION: GRACHTEN 0x00486c20
bool MEWindowsKeyboard::VTable0x0c(bool)
{
    VTable0x10();
    return true;
}

// FUNCTION: GRACHTEN 0x00486c30
void MEWindowsKeyboard::VTable0x10()
{
    for (int i = 0; i < 0x100; i++) {
        GetAsyncKeyState(i);
    }
}

// FUNCTION: GRACHTEN 0x00486c50
bool MEWindowsKeyboard::VTable0x08()
{
    for (int i = 0; i < 0x100; i++) {
        unsigned int state = GetAsyncKeyState(i);
        m_unk0x30[i] = (state >> 15) & 1;
        m_unk0x130[i] = (state & 0x8001) != 0;
    }
    return MEKeyboard::VTable0x08();
}
