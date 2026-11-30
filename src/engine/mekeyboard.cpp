#include "engine/meinput.h"

// STUB: GRACHTEN 0x004731d0
MEKeyboard::MEKeyboard()
{
    // TODO
}

// STUB: GRACHTEN 0x00473270
MEKeyboard::~MEKeyboard()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00473290
void MEKeyboard::VTable0x10()
{
    for (int i = 0; i < 0x100; i++) {
        m_unk0x30[i] = 0;
        m_unk0x130[i] = 0;
    }
}
