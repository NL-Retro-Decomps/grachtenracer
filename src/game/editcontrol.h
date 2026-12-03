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
        undefined4 p_unk0,
        undefined4 p_unk1,
        undefined4 p_unk2,
        float p_unk3,
        undefined4 p_unk4,
        CString p_text,
        undefined4 p_unk6,
        undefined4 p_unk7,
        bool p_unk8,
        bool p_unk9,
        undefined4 p_unk10,
        undefined4 p_unk11
    );
    // FUNCTION: GRACHTEN 0x0043f960
    // CEditControl::`scalar deleting destructor'
    virtual ~CEditControl();
    void VTable0x08(); // vtable+0x08, blinks a cursor behind the text
    void VTable0x0c(); // vtable+0x0c, draws like METextControl does
    CString GetName(); // vtable+0x24

    bool IsClosed() const { return m_unk0x114 || m_unk0x115; } // name guessed: accepted or cancelled

    undefined m_unk0x108[0x04]; // 0x108
    CString m_unk0x10c;         // 0x10c, name guessed: the text being edited
    undefined4 m_unk0x110;      // 0x110, the constructor's last argument
    bool m_unk0x114;            // 0x114, name guessed
    bool m_unk0x115;            // 0x115, name guessed
};

#endif // EDITCONTROL_H
