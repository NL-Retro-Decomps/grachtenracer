/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MODULE_H
#define MODULE_H

#include <afx.h>

#include "decomp.h"
#include "engine/mereferencable.h"
#include "editcontrol.h"
#include "music.h"
#include "shuttercontrol.h"

class CTextBoxControl;

// GLOBAL: GRACHTEN 0x0050a298
// ??_R0?AVCModule@@@8
// VTABLE: GRACHTEN 0x004ecc04
class CModule {
public:
    CModule();
    // The derived destructors inline it; the scalar deleting destructor and
    // the unwind code call this copy.
    // FUNCTION: GRACHTEN 0x0041a150
    // CModule::~CModule
    virtual ~CModule() {}               // vtable+0x00
    virtual void OnActivate(bool) {}    // vtable+0x04, the window became active or inactive
    virtual bool CanClose();            // vtable+0x08, whether the window may close
    virtual void Open() = 0;            // vtable+0x0c, builds the world and shows it
    virtual void Close() = 0;           // vtable+0x10, takes it down again
    virtual int Update();               // vtable+0x14, one frame; a ChoiceType (screens.h) when it is done, else 0
    virtual CString GetName();          // vtable+0x18, what the profile and the menus remember it by
    virtual undefined4 GetHelpTextId(); // vtable+0x1c, the string with its help text

    void PlayRandomTrack();
    void GetDebugText(CString& p_text); // the frame rate and texture memory line

    CMusic m_music;          // 0x04
    int m_track;             // 0x10
    unsigned int m_lastTime; // 0x14
};

// VTABLE: GRACHTEN 0x004ecc74
class CNewProfileMenu : public CModule {
public:
    CNewProfileMenu();
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0041c570
    // CNewProfileMenu::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x0041c590
    // CNewProfileMenu::~CNewProfileMenu

    void Open(); // vtable+0x0c, builds the menu's world

    MERefPtr<CTextBoxControl> m_titleBox; // 0x18, the box with the title above the name
    MERefPtr<CEditControl> m_edit;        // 0x1c, where the name is typed
    MERefPtr<CShutterControl> m_shutter;  // 0x20
    bool m_shutterRaised;                 // 0x24
    void Close();                         // vtable+0x10, releases the world
    int Update();                         // vtable+0x14, also runs and draws the world
};

// VTABLE: GRACHTEN 0x004ed104
class CStaticCreditsModule : public CModule {
public:
    CStaticCreditsModule();
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0042f920
    // CStaticCreditsModule::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x0042f940
    // CStaticCreditsModule::~CStaticCreditsModule

    MERefPtr<CShutterControl> m_shutter; // 0x18
    bool m_shutterRaised;                // 0x1c
    void Open();                         // vtable+0x0c, builds the credits world
    void Close();                        // vtable+0x10, releases the world
    int Update();                        // vtable+0x14, also runs and draws the world
};

// SYNTHETIC: GRACHTEN 0x0041a190
// CModule::`scalar deleting destructor'

#endif // MODULE_H
