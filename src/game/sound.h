/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef SOUND_H
#define SOUND_H

#include "decomp.h"

#include <map>
#include "library/newxstring.h"

// The game's table of texts, looked up by number: the buttons (0 to 3), the
// video dialog (100 to 119) and the audio dialog (200 to 208). The constructor
// fills it in English; other texts (10000 to 10004 are the pick-up names, the
// set-up dialogs use numbers from 10145 on) replace them later. It was first
// taken for a sound player. The class name is not known yet.
class CStringTable { // SIZE 0x14, name guessed
public:
    CStringTable(); // 0x0046c6d0

    bool Load(const char* p_name);   // 0x0046ce80, name guessed
    const char* GetString(int p_id); // 0x0046d3a0, name guessed

    // Replaces the text of p_id. Its body is in game/sound.cpp, so only the
    // constructor inlines it (its first nine calls); the game's own texts
    // (0x00413530) call it every time. name guessed
    void SetString(int p_id, const char* p_text); // 0x0046d190

private:
    std::map<int, std::string> m_strings; // 0x00, name guessed
};

// The members of the table's std::map the exe has out of line. names guessed

// its constructor
// TEMPLATE: GRACHTEN 0x0049e3e0
// ??0?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@71c5c236

// map::insert
// TEMPLATE: GRACHTEN 0x0046d400
// ?insert@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE?AU?$pair@Viterator@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_trai8f8c19b6

// the pair SetString builds
// TEMPLATE: GRACHTEN 0x0046d4f0
// ??0?$pair@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@QAE@ABHABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z

// its conversion to the map's value_type
// TEMPLATE: GRACHTEN 0x0046e200
// ??0?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@QAE@ABU?$pair@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@1@@Z

// _Tree::insert
// TEMPLATE: GRACHTEN 0x0046d630
// ?insert@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocataed7e239

// erase(key)
// TEMPLATE: GRACHTEN 0x0046d910
// ?erase@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocato7ed7456a

// equal_range
// TEMPLATE: GRACHTEN 0x0046de70
// ?equal_range@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$al34bf6709

// _Distance
// TEMPLATE: GRACHTEN 0x0046e4e0
// ?_Distance@std@@YAXViterator@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_tra3a51e19a

// erase(first, last)
// TEMPLATE: GRACHTEN 0x0046d860
// ?erase@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocatoe1ee8fa4

// _Lbound; the linker shares it with MEIFFReader's link map
// TEMPLATE: GRACHTEN 0x0046e180
// ?_Lbound@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$alloca89735c53

// its destructor, which g_stringTable's atexit entry calls
// TEMPLATE: GRACHTEN 0x0046cdb0
// ??1?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE@XZ

// erase(iterator)
// TEMPLATE: GRACHTEN 0x0046da90
// ?erase@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocato324a3c9d

// _Erase
// TEMPLATE: GRACHTEN 0x0046ded0
// ?_Erase@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocat92ffddb0

// _Insert
// TEMPLATE: GRACHTEN 0x0046df10
// ?_Insert@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$alloca2750ae26

// _Min
// TEMPLATE: GRACHTEN 0x0046e160
// ?_Min@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocatord6e78991

// _Buynode
// TEMPLATE: GRACHTEN 0x0046e1b0
// ?_Buynode@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$alloc223931e0

// _Ubound
// TEMPLATE: GRACHTEN 0x0046e1d0
// ?_Ubound@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocabd88c94f

// const_iterator::_Inc
// TEMPLATE: GRACHTEN 0x0046da40
// ?_Inc@const_iterator@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@stb3857427

// const_iterator::_Dec
// TEMPLATE: GRACHTEN 0x0049ecd0
// ?_Dec@const_iterator@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@st4bc0aeda

// _Lrotate, shared with other maps
// TEMPLATE: GRACHTEN 0x0041c2a0
// ?_Lrotate@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocd912b64c

// _Rrotate, shared with other maps
// TEMPLATE: GRACHTEN 0x0041c2f0
// ?_Rrotate@?$_Tree@HU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@U_Kfn@?$map@HV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@U?$less@H@2@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocf16cea08

// _Construct of a value
// TEMPLATE: GRACHTEN 0x0046e340
// ?_Construct@std@@YAXPAU?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@1@ABU21@@Z

// the value's destructor
// TEMPLATE: GRACHTEN 0x0046d360
// ??1?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@QAE@XZ

// its scalar deleting destructor
// TEMPLATE: GRACHTEN 0x0046e4c0
// ??_G?$pair@$$CBHV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@QAEPAXI@Z

extern CStringTable g_stringTable; // name guessed

#endif // SOUND_H
