/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef DEMOMODULE_H
#define DEMOMODULE_H

#include "racemodule.h"
#include "ripplingtextcontrol.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

class CTrackInfo;

// VTABLE: GRACHTEN 0x004ed014
class CDemoModule : public CGameModule {
public:
    // FUNCTION: GRACHTEN 0x0042ccf0
    // CDemoModule::`scalar deleting destructor'
    CDemoModule();
    virtual ~CDemoModule();
    void Open();        // vtable+0x0c, 0x0042cd50
    void Close();       // vtable+0x10, 0x0042cd20
    void UpdateState(); // vtable+0x20, 0x0042ce80
    // CGameModule's title and string ID are undone: the exe's table has
    // CModule's two here again.
    CString GetName();          // vtable+0x18
    undefined4 GetHelpTextId(); // vtable+0x1c

    undefined4 m_savedDifficulty; // 0x60
    int m_duration;               // 0x64, milliseconds before UpdateState closes the shutter
    int m_elapsed;                // 0x68, milliseconds counted so far
};

// VTABLE: GRACHTEN 0x004ed040
class CHighScoreModule : public CDemoModule {
public:
    // FUNCTION: GRACHTEN 0x0042cf80
    // CHighScoreModule::`scalar deleting destructor'
    CHighScoreModule();
    virtual ~CHighScoreModule();
    void Open();        // vtable+0x0c
    void Close();       // vtable+0x10, the same as the base's
    void UpdateState(); // vtable+0x20

    void ShowNext();                                // 0x0042cff0, shows the next entry of the game info
    void ShowPage(CTrackInfo* p_track, int p_page); // 0x0042d090

    int m_championshipIndex; // 0x6c, an index into the game info's list
    int m_trackIndex;        // 0x70, an index into that entry's list
    int m_page;              // 0x74, 0 or 1
    int m_timeLeft;          // 0x78, milliseconds left; counts down from 5000
};

// VTABLE: GRACHTEN 0x004ecfe8
class CCreditsModule : public CDemoModule {
public:
    CCreditsModule();
    // FUNCTION: GRACHTEN 0x0042ca30
    // CCreditsModule::`scalar deleting destructor'
    virtual ~CCreditsModule();

    void Open();        // vtable+0x0c
    void Close();       // vtable+0x10, the same as the base's
    void UpdateState(); // vtable+0x20, shows the next line every 7 seconds

    CRipplingTextControl* m_text; // 0x6c, released by the destructor
    int m_logo;                   // 0x70, 0 or 1: which logo is shown
    int m_line;                   // 0x74, the string ID of the current line
};

#endif // DEMOMODULE_H
