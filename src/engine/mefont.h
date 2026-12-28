/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEFONT_H
#define MEFONT_H

#include "library/newxstring.h"
#include "engine/mecontrol.h" // MEFontTexel

class MEImage;

// What METextControl keeps at 0xa4 and measures its text with: one byte per
// character with the width it takes. The class has no RTTI and nothing names
// it; everything here is a guess.
// MEGetFont keeps them in a map by name and builds a temporary one with the
// string empty and the three dwords after it 0.
struct MEFont { // SIZE 0x1011c, name guessed
    MEFont() : m_image(NULL) {}
    MEFont(const char* p_name) : m_name(p_name), m_image(NULL) {}
    ~MEFont(); // 0x0048bba0
    void Load(); // 0x0048bfe0, name guessed: loads the bitmap and measures the characters
    // The width of p_char. A space takes the width of an 'x' and a newline
    // none. name guessed
    int GetCharWidth(unsigned char p_char);                            // 0x0048bc20, name guessed
    int MeasureKerning(unsigned char p_first, unsigned char p_second); // 0x0048bc50, works out the kerning of a pair

    std::string m_name;               // 0x00
    MEImage* m_image;                 // 0x10, name guessed: deleted with the font
    MEFontTexel m_texel;              // 0x14, Load sets it from the bitmap's size
    unsigned char m_widths[0x100];    // 0x1c, name guessed
    unsigned char m_kerning[0x10000]; // 0x11c
};

// The members of MEGetFont's std::map<CString, MEFont> that the exe has out
// of line.
// TEMPLATE: GRACHTEN 0x00470880
// ?find@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@QAE?AViterator@12@ABVCString@@@Z

// The atexit thunk for s_fonts; it has a name because MEGetFont is inline.
// SYNTHETIC: GRACHTEN 0x0048bac0
// ?s_fonts@?1??MEGetFont@@YAPAUMEFont@@PBD@Z@$AV?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@std@@A

// TEMPLATE: GRACHTEN 0x0048bad0
// ??1?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0048d030
// ??1?$pair@$$CBVCString@@UMEFont@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0048d0d0
// ?insert@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@std@@QAE?AU?$pair@Viterator@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@fbc1d4e0

// TEMPLATE: GRACHTEN 0x0048d230
// ??0?$pair@$$CBVCString@@UMEFont@@@std@@QAE@ABVCString@@ABUMEFont@@@Z

// TEMPLATE: GRACHTEN 0x0048d2d0
// ?erase@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GRACHTEN 0x0048d720
// ?_Erase@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@IAEXPAU_Node@12@@Z

// TEMPLATE: GRACHTEN 0x0048d760
// ?_Init@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@IAEXXZ

// TEMPLATE: GRACHTEN 0x0048d7d0
// ?_Insert@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@IAE?AViterator@12@PAU_Node@12@0ABU?$pair@$$CBVCS127dd510

// TEMPLATE: GRACHTEN 0x0048daa0
// ?_Dec@const_iterator@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@QAEXXZ

// TEMPLATE: GRACHTEN 0x0048db00
// ?_Inc@const_iterator@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@QAEXXZ

// TEMPLATE: GRACHTEN 0x0048db50
// ?_Construct@std@@YAXPAU?$pair@$$CBVCString@@UMEFont@@@1@ABU21@@Z

// TEMPLATE: GRACHTEN 0x0048dc00
// ??_G?$pair@$$CBVCString@@UMEFont@@@std@@QAEPAXI@Z

#endif // MEFONT_H
