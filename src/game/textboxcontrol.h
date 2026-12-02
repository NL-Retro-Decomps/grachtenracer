#ifndef TEXTBOXCONTROL_H
#define TEXTBOXCONTROL_H

#include <string>
#include <vector>

#include "engine/mecontrol.h"

// One 0x20-byte entry of the lists at CTextBoxControl + 0x188: a string, a
// reference and three dwords. Its destructor is the compiler's. name guessed
struct CTextBoxLine {
    std::string m_text;                 // 0x00, name guessed
    MERefPtr<MEReferencable> m_unk0x10; // 0x10
    undefined m_unk0x14[0x0c];          // 0x14
};

// FUNCTION: GRACHTEN 0x00450620
// CTextBoxLine::~CTextBoxLine

// TEMPLATE: GRACHTEN 0x00451d00
// std::vector<CTextBoxLine,std::allocator<CTextBoxLine> >::~vector<CTextBoxLine,std::allocator<CTextBoxLine> >

// VTABLE: GRACHTEN 0x004ed9bc
class CTextBoxControl : public MEControl {
public:
    CTextBoxControl(undefined4 p_a, undefined4 p_b, undefined4 p_c, undefined4 p_d, undefined4 p_e); // not decompiled yet
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0044fed0
    // CTextBoxControl::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x0044fef0
    // CTextBoxControl::~CTextBoxControl

    CString GetName(); // vtable+0x24
    void FUN_00450070(); // 0x00450070, sets 0xa0 and 0xa4 to 0
    void FUN_00450080(); // 0x00450080, sets 0xa0 to 2 and 0xa4 to 0
    void SetHighlight(int p_index); // 0x00450290, name guessed: the menu passes its current item, or -1

    int m_unk0xa0;                      // 0xa0, a mode: 0 or 2 so far
    float m_unk0xa4;                    // 0xa4, name guessed: the time in this mode, in seconds
    undefined m_unk0xa8[0x2c];          // 0xa8
    MEFace m_unk0xd4;                   // 0xd4
    std::string m_unk0x104;             // 0x104
    undefined m_unk0x114[0x04];         // 0x114
    float m_unk0x118;                   // 0x118, name guessed: the height of a line?
    undefined m_unk0x11c[0x04];         // 0x11c
    float m_unk0x120;                   // 0x120
    float m_unk0x124;                   // 0x124, name guessed: the space between lines?
    std::string m_unk0x128;             // 0x128, name guessed: the title?
    undefined m_unk0x138[0x0c];         // 0x138
    MERefPtr<MEReferencable> m_unk0x144; // 0x144
    bool m_unk0x148;                    // 0x148, name guessed: a line is highlighted
    int m_unk0x14c;                     // 0x14c, name guessed: the highlighted line
    int m_unk0x150;                     // 0x150, name guessed: the one before
    float m_unk0x154;                   // 0x154, name guessed: where the highlight is
    float m_unk0x158;                   // 0x158, name guessed: where it goes
    int m_unk0x15c;                     // 0x15c
    undefined m_unk0x160[0x08];         // 0x160
    std::vector<undefined4> m_unk0x168; // 0x168, element type guessed
    std::vector<undefined4> m_unk0x178; // 0x178, element type guessed
    std::vector<std::vector<CTextBoxLine> > m_unk0x188; // 0x188, name guessed: the lines?
};

#endif // TEXTBOXCONTROL_H
