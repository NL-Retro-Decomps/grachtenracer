#ifndef SHUTTERCONTROL_H
#define SHUTTERCONTROL_H

#include "engine/mecontrol.h"

// The type of the two objects CShutterControl keeps at 0xcc and 0xd0; only
// their vtable slot 0x1c is used, with 0 pushed as argument. The class name
// and the other slots are not known. name guessed
class CShutterDoor { // name guessed
public:
    virtual void VTable0x00() = 0;
    virtual void VTable0x04() = 0;
    virtual void VTable0x08() = 0;
    virtual void VTable0x0c() = 0;
    virtual void VTable0x10() = 0;
    virtual void VTable0x14() = 0;
    virtual void VTable0x18() = 0;
    virtual void VTable0x1c(bool p_unk) = 0;
};

// VTABLE: GRACHTEN 0x004ed954
class CShutterControl : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x0044f120
    // CShutterControl::`scalar deleting destructor'
    virtual ~CShutterControl();
    float VTable0x1c();  // vtable+0x1c
    CString GetName(); // vtable+0x24
    void FUN_0044f290(); // 0x0044f290, name guessed: stops and closes
    void FUN_0044f2b0(); // 0x0044f2b0, name guessed: sets mode 2
    void FUN_0044f330(bool p_unk); // 0x0044f330, name guessed

    int m_mode;                     // 0xa0, name guessed
    undefined m_unk0xa4[0x0c];      // 0xa4, gap (the vector object below starts
                                    // four bytes before its first pointer)
    std::vector<MEControl*> m_unk0xb4; // 0xb4, name guessed
    CString m_unk0xc0;              // 0xc0, name guessed
    undefined m_unk0xc4[0x08];      // 0xc4, gap
    CShutterDoor* m_unk0xcc;        // 0xcc, name guessed
    CShutterDoor* m_unk0xd0;        // 0xd0, name guessed
};

#endif // SHUTTERCONTROL_H
