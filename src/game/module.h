#ifndef MODULE_H
#define MODULE_H

#include <afx.h>

#include "decomp.h"
#include "engine/mereferencable.h"
#include "editcontrol.h"
#include "music.h"
#include "shuttercontrol.h"

class CTextBoxControl;

extern char g_unk0x520028[4]; // an empty text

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
    virtual ~CModule() {}                  // vtable+0x00
    virtual void VTable0x04(bool) {}       // vtable+0x04, the window became active or inactive
    virtual bool VTable0x08();             // vtable+0x08
    virtual void VTable0x0c() = 0;         // vtable+0x0c
    virtual void VTable0x10() = 0;         // vtable+0x10
    virtual int UpdateMusic();             // vtable+0x14
    virtual CString VTable0x18();          // vtable+0x18
    virtual undefined4 VTable0x1c();       // vtable+0x1c

    void PlayRandomTrack(); // name guessed
    void GetDebugText(CString& p_text); // name guessed: the frame rate and texture memory line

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

    void VTable0x0c(); // vtable+0x0c, builds the menu's world

    MERefPtr<CTextBoxControl> m_unk0x18; // 0x18, name guessed: the box with the title above the name
    MERefPtr<CEditControl> m_unk0x1c;   // 0x1c, name guessed: where the name is typed
    MERefPtr<CShutterControl> m_unk0x20; // 0x20
    bool m_unk0x24;            // 0x24
    void VTable0x10(); // vtable+0x10, releases the world
    int UpdateMusic(); // vtable+0x14, also runs and draws the world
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

    MERefPtr<CShutterControl> m_unk0x18; // 0x18
    bool m_unk0x1c;                     // 0x1c
    void VTable0x0c(); // vtable+0x0c, builds the credits world
    void VTable0x10(); // vtable+0x10, releases the world
    int UpdateMusic(); // vtable+0x14, also runs and draws the world
};

// SYNTHETIC: GRACHTEN 0x0041a190
// CModule::`scalar deleting destructor'

#endif // MODULE_H
