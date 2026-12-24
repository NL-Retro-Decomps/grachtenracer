#ifndef HELPTEXTCONTROL_H
#define HELPTEXTCONTROL_H

#include "engine/mecontrol.h"

class CTextBoxControl;

// VTABLE: GRACHTEN 0x004ed634
class CHelpTextControl : public MEControl {
public:
    CHelpTextControl(int p_text); // p_text name guessed
    // FUNCTION: GRACHTEN 0x00443390
    // CHelpTextControl::`scalar deleting destructor'
    virtual ~CHelpTextControl();
    void Update();        // vtable+0x08, passed on to both parts
    void Draw();          // vtable+0x0c, passed on to both parts
    float GetDrawDepth(); // vtable+0x1c, METextControl's distance

    MERefPtr<CTextBoxControl> m_unk0xa0; // 0xa0, name guessed: the help text
    MERefPtr<CTextBoxControl> m_unk0xa4; // 0xa4, name guessed: the box under it
};

#endif // HELPTEXTCONTROL_H
