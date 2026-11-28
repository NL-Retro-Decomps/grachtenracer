#ifndef MODULE_H
#define MODULE_H

#include <afx.h>

#include "decomp.h"
#include "music.h"

// VTABLE: GRACHTEN 0x004ecc04
class CModule {
public:
    virtual ~CModule();                    // vtable+0x00
    virtual undefined4 VTable0x04();       // vtable+0x04
    virtual bool VTable0x08();             // vtable+0x08
    virtual void VTable0x0c() = 0;         // vtable+0x0c
    virtual void VTable0x10() = 0;         // vtable+0x10
    virtual int UpdateMusic();             // vtable+0x14
    virtual CString VTable0x18();          // vtable+0x18
    virtual undefined4 VTable0x1c();       // vtable+0x1c

    CMusic m_music;          // 0x04
    int m_track;             // 0x10
    unsigned int m_lastTime; // 0x14
};

// SYNTHETIC: GRACHTEN 0x0041a190
// CModule::`scalar deleting destructor'

#endif // MODULE_H
