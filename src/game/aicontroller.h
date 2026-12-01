#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#include "decomp.h"

class MEControl;

// GLOBAL: GRACHTEN 0x00509f18
// ??_R0?AVCController@@@8

// The class chain comes from the RTTI.
// VTABLE: GRACHTEN 0x004ec554
class CController {
public:
    // FUNCTION: GRACHTEN 0x004036e0
    // CController::`scalar deleting destructor'
    virtual ~CController() {}                    // vtable+0x00
    virtual void VTable0x04();                   // vtable+0x04
    virtual bool VTable0x08(int p_unk);          // vtable+0x08

    MEControl* m_control; // 0x04, name guessed: the boat it steers, set by the boat
};

class CAIController : public CController {
};

// GLOBAL: GRACHTEN 0x00509ef8
// ??_R0?AVCUserController@@@8

// The player's controller. The boat checks for it with dynamic_cast.
// VTABLE: GRACHTEN 0x004ec544
class CUserController : public CController {
};

// VTABLE: GRACHTEN 0x004edc34
class CRacerAIController : public CAIController {
public:
    CRacerAIController(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x0045ff20
    // CRacerAIController::`scalar deleting destructor'
    virtual ~CRacerAIController();
    bool VTable0x08(int p_unk);        // vtable+0x08
    void VTable0x0c(undefined4 p_unk); // vtable+0x0c

    undefined m_unk0x08[0x04]; // 0x08
    undefined4 m_unk0x0c;      // 0x0c
};

#endif // AICONTROLLER_H
