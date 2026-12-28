/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef TEXTBOXCONTROL_H
#define TEXTBOXCONTROL_H

#include "library/newxstring.h"
#include <vector>

#include "engine/mecontrol.h"

struct MESize2;

// One cell in the column lists at CTextBoxControl + 0x188. name guessed
// SIZE 0x20
struct CTextBoxLine {
    CTextBoxLine() : m_position(0.0f, 0.0f, 0.0f) {}

    std::string m_text;                // 0x00, name guessed
    MERefPtr<METextControl> m_control; // 0x10, type guessed from SetCell
    MEVector3 m_position;              // 0x14, where, in the box
};

// The element types of the vectors at CTextBoxControl + 0x168 and + 0x178.
// names guessed
struct CTextBoxColumn { // SIZE 0x10
    int m_align;               // 0x00, 1 puts the text at the right of the column, 2 in its middle
    bool m_autoWidth;          // 0x04, the column is as wide as its widest text
    undefined m_unk0x05[0x03]; // 0x05
    float m_width;             // 0x08, 0x004500f0 adds these up
    float m_minWidth;          // 0x0c, the least width
};

// MEColor is four bytes, so the row needs no padding.
struct CTextBoxRow { // SIZE 0x09, the size from the divide by 9 in its size()
    MEColor m_topColor;    // 0x00, the row's colours, back when the highlight leaves it
    MEColor m_bottomColor; // 0x04
    bool m_canHighlight;   // 0x08, the row can be highlighted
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

// SIZE 0x198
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

    void Update();        // vtable+0x08, opens and closes the box and moves the highlight
    void Draw();          // vtable+0x0c, draws the box and places the text controls
    float GetDrawDepth(); // vtable+0x1c, METextControl's distance
    CString GetName();    // vtable+0x24
    void Open();          // 0x00450070, sets 0xa0 and 0xa4 to 0
    void Close();         // 0x00450080, sets 0xa0 to 2 and 0xa4 to 0
    MEVector2 GetSize(); // name guessed: the text with the border on both sides
    MEVector2 GetTextSize(bool p_withTitle); // 0x004500f0, names guessed
    void SetHighlight(int p_index);
    // name guessed: puts the box at p_position and draws it again
    void SetPosition(const MEVector2& p_position)
    {
        m_changed = true;
        m_position.m_x = p_position.m_x;
        m_position.m_y = p_position.m_y;
    }
    void AddColumn(float p_width, int p_align, bool p_autoWidth); // 0x00450490, names guessed
    void AddRow(const MEColor& p_topColor, const MEColor& p_bottomColor, bool p_canHighlight); // 0x004506a0, names guessed
    void SetTitle(const std::string& p_title, bool p_show); // name guessed: an empty title has no text control
    void SetCell(int p_column, int p_row, const std::string& p_text); // name guessed
    void SetRealTime(bool p_realTime); // name guessed: times the box with GetTickCount from now on
    void SetRowColors(int p_row, const MEColor& p_a, const MEColor& p_b); // name guessed: keeps them and gives them to the row's texts
    void UpdateFrame(); // name guessed: fills the frame's vertices
    void PlaceTexts(); // recolours the highlighted row and places the title and the texts
    MEVector2 GetCellPosition(int p_column, int p_row); // 0x00450200, name guessed

    int m_mode;                                      // 0xa0, 0 opening, 1 open, 2 closing
    float m_modeTime;                                // 0xa4, the time in this mode, in seconds
    MEVector2 m_position;                            // 0xa8, name guessed: y grows while the box closes
    bool m_changed;                                  // 0xb0, draw everything once more; slot 0x0c clears it
    bool m_realTime;                                 // 0xb1, time it with GetTickCount
    undefined m_unk0xb2[0x02];                       // 0xb2
    DWORD m_lastTick;                                // 0xb4, the last GetTickCount
    MEVector2 m_scale;                               // 0xb8, the scale across and down
    MEVector3 m_rotation;                            // 0xc0, the box turns about z while it closes
    MEVector2 m_border;                              // 0xcc, the border
    MEFace m_face;                                   // 0xd4
    std::string m_font;                              // 0x104
    float m_charWidth;                               // 0x114, of the cells' texts
    float m_charHeight;                              // 0x118, also the height of a row
    float m_titleCharWidth;                          // 0x11c, of the title
    float m_titleCharHeight;                         // 0x120
    float m_lineSpace;                               // 0x124, the space between rows
    std::string m_title;                             // 0x128
    bool m_showTitle;                                // 0x138, the title is shown
    MEColor m_titleTopColor;                         // 0x139, the title's colours
    MEColor m_titleBottomColor;                      // 0x13d
    undefined m_unk0x141[0x03];                      // 0x141
    MERefPtr<METextControl> m_titleText;             // 0x144, the title
    bool m_highlighted;                              // 0x148, a line is highlighted
    int m_highlight;                                 // 0x14c, the highlighted line
    int m_lastHighlight;                             // 0x150, the one before
    float m_highlightY;                              // 0x154, where the highlight is
    float m_highlightTargetY;                        // 0x158, where it goes
    float m_highlightHeight;                         // 0x15c
    bool m_recolorsHighlight;                        // 0x160, the highlighted row changes colour
    MEColor m_highlightColor;                        // 0x161, the highlighted row's colour
    undefined m_unk0x165[0x03];                      // 0x165
    std::vector<CTextBoxColumn> m_columns;           // 0x168
    std::vector<CTextBoxRow> m_rows;                 // 0x178
    std::vector<std::vector<CTextBoxLine> > m_cells; // 0x188, by column, then by row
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
// ?insert@?$vector@UCTextBoxColumn@@V?$allocator@UCTextBoxColumn@@@std@@@std@@QAEXPAUCTextBoxColumn@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00452060
// ?insert@?$vector@UCTextBoxRow@@V?$allocator@UCTextBoxRow@@@std@@@std@@QAEXPAUCTextBoxRow@@IABU3@@Z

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

// The line lists' destructor; the constructor's unwind code calls it.
// TEMPLATE: GRACHTEN 0x00451c80
// ??1?$vector@V?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@std@@V?$allocator@V?$vector@UCTextBoxLine@@V?$allocator@UCTextBoxLine@@@std@@@std@@@2@@std@@QAE@XZ

// The original keeps c_str out of line; SetTitle calls it twice.
// TEMPLATE: GRACHTEN 0x00451c70
// ?c_str@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEPBDXZ

#endif // TEXTBOXCONTROL_H
