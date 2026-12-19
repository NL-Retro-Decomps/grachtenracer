#ifndef TEXTBOXCONTROL_H
#define TEXTBOXCONTROL_H

#include <string>
#include <vector>

#include "engine/mecontrol.h"

struct MESize2;

// One 0x20-byte entry of the lists at CTextBoxControl + 0x188: a string, a
// reference and three dwords. Its destructor is the compiler's. name guessed
struct CTextBoxLine {
    CTextBoxLine() : m_unk0x14(0.0f, 0.0f, 0.0f) {}

    std::string m_text;            // 0x00, name guessed
    MERefPtr<MEControl> m_unk0x10; // 0x10, name guessed: the control that shows the text
    MEVector3 m_unk0x14;           // 0x14, name guessed: where, in the box
};

// The element types of the vectors at CTextBoxControl + 0x168 and + 0x178.
// names guessed
struct CTextBoxUnk0x168 { // SIZE 0x10
    int m_unk0x00;             // 0x00, name guessed: 1 puts the text at the right of the column, 2 in its middle
    bool m_unk0x04;            // 0x04, name guessed: the column is as wide as its widest text
    undefined m_unk0x05[0x03]; // 0x05
    float m_unk0x08;           // 0x08, 0x004500f0 adds these up
    float m_unk0x0c;           // 0x0c, name guessed: the least width
};

// MEColor is four bytes, so the row needs no padding.
struct CTextBoxUnk0x178 { // SIZE 0x09, the size from the divide by 9 in its size()
    MEColor m_unk0x00; // 0x00, name guessed: the row's colours, back when the highlight leaves it
    MEColor m_unk0x04; // 0x04
    bool m_unk0x08;    // 0x08, name guessed: the row can be highlighted
};

// FUNCTION: GRACHTEN 0x00450620
// CTextBoxLine::~CTextBoxLine

// SYNTHETIC: GRACHTEN 0x00452ac0
// CTextBoxLine::`scalar deleting destructor'

// SYNTHETIC: GRACHTEN 0x00452cc0
// CTextBoxLine::operator=

// TEMPLATE: GRACHTEN 0x00452ae0
// std::vector<CTextBoxLine,std::allocator<CTextBoxLine> >::operator=

// TEMPLATE: GRACHTEN 0x00451d00
// std::vector<CTextBoxLine,std::allocator<CTextBoxLine> >::~vector<CTextBoxLine,std::allocator<CTextBoxLine> >

// VTABLE: GRACHTEN 0x004ed9bc
class CTextBoxControl : public MEControl {
public:
    // names guessed
    CTextBoxControl(const char* p_texture, const char* p_alpha, const char* p_font, const MESize2& p_textSize, const MESize2& p_titleSize);
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0044fed0
    // CTextBoxControl::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x0044fef0
    // CTextBoxControl::~CTextBoxControl

    void VTable0x08(); // vtable+0x08, opens and closes the box and moves the highlight
    void VTable0x0c(); // vtable+0x0c, draws the box and places the text controls
    CString GetName(); // vtable+0x24
    void FUN_00450070(); // 0x00450070, sets 0xa0 and 0xa4 to 0
    void FUN_00450080(); // 0x00450080, sets 0xa0 to 2 and 0xa4 to 0
    MEVector2 GetSize(); // name guessed: the text with the border on both sides
    MEVector2 GetTextSize(bool p_withTitle); // 0x004500f0, names guessed
    void SetHighlight(int p_index);
    // name guessed: puts the box at p_position and draws it again
    void SetPosition(const MEVector2& p_position)
    {
        m_unk0xb0 = true;
        m_unk0xa8 = p_position.m_x;
        m_unk0xac = p_position.m_y;
    }
    // FUN_00451880 reads the box's x through it: with the member itself the
    // sum loads the border first. name guessed
    float GetX() const { return m_unk0xa8; }
    void AddColumn(float p_width, int p_align, bool p_unk); // 0x00450490, names guessed
    void AddRow(const MEColor& p_a, const MEColor& p_b, bool p_unk); // 0x004506a0, names guessed
    void SetTitle(const std::string& p_title, bool p_show); // name guessed: an empty title has no text control
    void SetCell(int p_column, int p_row, const std::string& p_text); // name guessed
    void SetRealTime(bool p_realTime); // name guessed: times the box with GetTickCount from now on
    void SetRowColors(int p_row, const MEColor& p_a, const MEColor& p_b); // name guessed: keeps them and gives them to the row's texts
    void UpdateFrame(); // name guessed: fills the frame's vertices
    void FUN_00451880(); // name guessed: recolours the highlighted row and places the title and the texts
    MEVector2 FUN_00450200(int p_column, int p_row); // 0x00450200, not decompiled yet

    int m_unk0xa0;                      // 0xa0, name guessed: 0 opening, 1 open, 2 closing
    float m_unk0xa4;                    // 0xa4, name guessed: the time in this mode, in seconds
    float m_unk0xa8;                    // 0xa8, name guessed: where the box is, across
    float m_unk0xac;                    // 0xac, grows while the box closes
    bool m_unk0xb0;                     // 0xb0, name guessed: draw everything once more; slot 0x0c clears it
    bool m_unk0xb1;                     // 0xb1, name guessed: time it with GetTickCount
    undefined m_unk0xb2[0x02];          // 0xb2
    DWORD m_unk0xb4;                    // 0xb4, name guessed: the last GetTickCount
    MEVector2 m_unk0xb8;                // 0xb8, name guessed: the scale across and down
    MEVector3 m_unk0xc0;                // 0xc0, the box turns about z while it closes
    MEVector2 m_unk0xcc;                // 0xcc, name guessed: the border
    MEFace m_unk0xd4;                   // 0xd4
    std::string m_unk0x104;             // 0x104
    float m_unk0x114;                   // 0x114, name guessed: the size of a cell's text?
    float m_unk0x118;                   // 0x118, name guessed: the height of a line?
    float m_unk0x11c;                   // 0x11c, name guessed: the title's height?
    float m_unk0x120;                   // 0x120
    float m_unk0x124;                   // 0x124, name guessed: the space between lines?
    std::string m_unk0x128;             // 0x128, name guessed: the title?
    bool m_unk0x138;                    // 0x138, name guessed: the title is shown
    MEColor m_unk0x139;                 // 0x139, name guessed: the title's colours
    MEColor m_unk0x13d;                 // 0x13d
    undefined m_unk0x141[0x03];         // 0x141
    MERefPtr<METextControl> m_unk0x144; // 0x144, name guessed: the title
    bool m_unk0x148;                    // 0x148, name guessed: a line is highlighted
    int m_unk0x14c;                     // 0x14c, name guessed: the highlighted line
    int m_unk0x150;                     // 0x150, name guessed: the one before
    float m_unk0x154;                   // 0x154, name guessed: where the highlight is
    float m_unk0x158;                   // 0x158, name guessed: where it goes
    float m_unk0x15c;                   // 0x15c
    bool m_unk0x160;                    // 0x160, name guessed: the highlighted row changes colour
    MEColor m_unk0x161;                 // 0x161, name guessed: the highlighted row's colour
    undefined m_unk0x165[0x03];         // 0x165
    std::vector<CTextBoxUnk0x168> m_unk0x168; // 0x168, name guessed: the columns?
    std::vector<CTextBoxUnk0x178> m_unk0x178; // 0x178, name guessed: the rows?
    std::vector<std::vector<CTextBoxLine> > m_unk0x188; // 0x188, name guessed: the lines?
};

// TEMPLATE: GRACHTEN 0x00409a80
// ?_Tidy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEX_N@Z

// TEMPLATE: GRACHTEN 0x004172a0
// ??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ

// SetTitle calls it for the title's copy.
// TEMPLATE: GRACHTEN 0x004172e0
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z

// TEMPLATE: GRACHTEN 0x0042c020
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z

// SetCell calls both out of line.
// TEMPLATE: GRACHTEN 0x0042bc50
// ??A?$vector@V?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@std@@V?$allocator@V?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@std@@@2@@std@@QAEAAV?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@1@I@Z

// The inserts of the box's lists and the element copies they call; AddColumn
// and AddRow call them out of line. names guessed
// TEMPLATE: GRACHTEN 0x00451d50
// ?insert@?$vector@UCTextBoxUnk0x168@@V?$allocator@UCTextBoxUnk0x168@@@std@@@std@@QAEXPAUCTextBoxUnk0x168@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00452060
// ?insert@?$vector@UCTextBoxUnk0x178@@V?$allocator@UCTextBoxUnk0x178@@@std@@@std@@QAEXPAUCTextBoxUnk0x178@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00452390
// ?insert@?$vector@V?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@std@@V?$allocator@V?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@std@@@2@@std@@QAEXPAV?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@2@IABV32@@Z

// TEMPLATE: GRACHTEN 0x00452620
// ?insert@?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@std@@QAEXPAUCTextBoxLine@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00452940
// ?_Construct@std@@YAXPAV?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@1@ABV21@@Z

// TEMPLATE: GRACHTEN 0x00452a40
// ?_Construct@std@@YAXPAUCTextBoxLine@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x00451d40
// ??A?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@std@@QAEAAUCTextBoxLine@@I@Z

// The line lists' destructor; the constructor's unwind code calls it. Kept
// out of line by the holder at the end of textboxcontrol.cpp.
// TEMPLATE: GRACHTEN 0x00451c80
// ??1?$vector@V?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@std@@V?$allocator@V?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@std@@@2@@std@@QAE@XZ

// The original keeps c_str out of line; SetTitle calls it twice.
// TEMPLATE: GRACHTEN 0x00451c70
// ?c_str@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEPBDXZ

#endif // TEXTBOXCONTROL_H
