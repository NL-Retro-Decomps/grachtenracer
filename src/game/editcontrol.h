#ifndef EDITCONTROL_H
#define EDITCONTROL_H

#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// VTABLE: GRACHTEN 0x004ed45c
class CEditControl : public METextControl {
public:
    // The first eleven go to METextControl; the text is kept here as well.
    // names guessed
    CEditControl(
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
    );
    // FUNCTION: GRACHTEN 0x0043f960
    // CEditControl::`scalar deleting destructor'
    virtual ~CEditControl();
    void Update();                                      // vtable+0x08, blinks a cursor behind the text
    void Draw();                                        // vtable+0x0c, draws like METextControl does
    CString GetName();                                  // vtable+0x24
    void OnKeyDown(UINT p_key, int p_unk1, int p_unk2); // 0x0043fa80, name guessed: CMainWindow::OnKeyDown hands the key to it

    bool IsClosed() const { return m_unk0x114 || m_unk0x115; } // name guessed: accepted or cancelled

    CString m_unk0x10c;         // 0x10c, name guessed: the text being edited
    undefined4 m_unk0x110;      // 0x110, the constructor's last argument
    bool m_unk0x114;            // 0x114, name guessed
    bool m_unk0x115;            // 0x115, name guessed
};

// The last CEditControl that was made; its destructor clears it. CMainWindow::OnKeyDown
// hands the key to it. name guessed
extern CEditControl* g_unk0x521178;

#endif // EDITCONTROL_H
