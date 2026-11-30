#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#include "decomp.h"

class MEControl;

// The class chain comes from the RTTI.
class CController {
public:
    virtual ~CController() {}                    // vtable+0x00
    virtual void VTable0x04();                   // vtable+0x04
    virtual bool VTable0x08(int p_unk);          // vtable+0x08
};

class CAIController : public CController {
};

// VTABLE: GRACHTEN 0x004edc34
class CRacerAIController : public CAIController {
public:
    bool VTable0x08(int p_unk);        // vtable+0x08
    void VTable0x0c(undefined4 p_unk); // vtable+0x0c

    MEControl* m_control;      // 0x04, name guessed: a CBoatControl for the racers
    undefined m_unk0x08[0x04]; // 0x08
    undefined4 m_unk0x0c;      // 0x0c
};

#endif // AICONTROLLER_H
