#include "editcontrol.h"
#include "game.h"
#include "gameinfo.h"

// The last CEditControl that was made; its destructor clears it. name guessed
// GLOBAL: GRACHTEN 0x00521178
CEditControl* g_unk0x521178;

// It makes itself the current edit control. name guessed
// FUNCTION: GRACHTEN 0x0043f860
CEditControl::CEditControl(
    float p_unk0,
    float p_unk1,
    float p_unk2,
    float p_unk3,
    float p_unk4,
    CString p_text,
    MEColor p_unk6,
    const char* p_font, // name guessed: the font's bitmap
    bool p_unk8,
    bool p_unk9,
    undefined4 p_unk10,
    undefined4 p_unk11
) :
    METextControl(p_unk0, p_unk1, p_unk2, p_unk3, p_unk4, p_text, p_unk6, p_font, p_unk8, p_unk9, p_unk10),
    m_unk0x10c(p_text), m_unk0x110(p_unk11), m_unk0x114(false), m_unk0x115(false)
{
    g_unk0x521178 = this;
}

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
        SetText(m_unk0x10c + "_");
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
