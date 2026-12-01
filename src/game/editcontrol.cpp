#include "editcontrol.h"
#include "game.h"
#include "gameinfo.h"

// The last CEditControl that was made; its destructor clears it. name guessed
// GLOBAL: GRACHTEN 0x00521178
CEditControl* g_unk0x521178;


// FUNCTION: GRACHTEN 0x0043f930
CString CEditControl::GetName()
{
    return "CEditControl";
}

// FUNCTION: GRACHTEN 0x0043f980
CEditControl::~CEditControl()
{
    if (g_unk0x521178 == this) {
        g_unk0x521178 = NULL;
    }
}

// The text gets a cursor when less than half of every 500 ms has passed.
// FUNCTION: GRACHTEN 0x0043f9f0
void CEditControl::VTable0x08()
{
    if (!m_unk0x114 && !m_unk0x115 && g_game->m_time % 500 > 250) {
        SetText(JoinModuleFile(m_unk0x10c, "_"));
    }
    else {
        SetText(m_unk0x10c);
    }
}

// The original slot jumps to METextControl::VTable0x0c (0x0048c4b0); the
// linker folded the CEditControl copy into the base function, leaving a jump.
// Calling the base the same way makes VC6 jump there too.
// FUNCTION: GRACHTEN 0x0043fa70
void CEditControl::VTable0x0c()
{
    METextControl::VTable0x0c();
}
