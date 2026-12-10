#include "editcontrol.h"
#include "game.h"
#include "gameinfo.h"

#include <windows.h>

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

// While the text is not accepted or cancelled: Backspace deletes the last
// character, Enter accepts and Escape cancels, and any other key is appended
// while the text is shorter than the maximum. CMainWindow::OnKeyDown hands
// the key to it. name guessed
// FUNCTION: GRACHTEN 0x0043fa80
void CEditControl::OnKeyDown(UINT p_key, int p_unk1, int p_unk2)
{
    if (m_unk0x114 || m_unk0x115) {
        return;
    }
    if (p_key == VK_BACK) {
        int length = m_unk0x10c.GetLength();
        if (length != 0) {
            m_unk0x10c = m_unk0x10c.Left(length - 1);
        }
    }
    else if (p_key == VK_RETURN) {
        m_unk0x114 = true;
    }
    else if (p_key == VK_ESCAPE) {
        m_unk0x115 = true;
    }
    else if (m_unk0x10c.GetLength() < (int)m_unk0x110) {
        BYTE keys[256]; // name guessed: the state of every key
        WORD ch;        // name guessed: the character the key stands for
        GetKeyboardState(keys);
        if (ToAscii(p_key, 0, keys, &ch, 0) > 0) {
            m_unk0x10c += (LPCSTR)&ch;
        }
    }
}
