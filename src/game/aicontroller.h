#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#include <vector>

#include "decomp.h"

class CBehaviour;
class MEControl;

// Held by CRacerAIController at 0x10. Its destructor (0x0045e9a0) sits in
// another file and frees the vector. Class name not known yet. name guessed
struct CRacerAIControllerUnk0x10 {
    ~CRacerAIControllerUnk0x10(); // 0x0045e9a0, not decompiled yet

    undefined4 m_unk0x00;              // 0x00
    std::vector<undefined4> m_unk0x04; // 0x04, element type not known yet
};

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

    CController(); // 0x0045a020

    MEControl* m_control; // 0x04, name guessed: the boat it steers, set by the boat
};

class CAIController : public CController {
};

// The compiler's destructor of both controllers; it only restores the
// CController vtable pointer, so the exe keeps one copy for both.
// SYNTHETIC: GRACHTEN 0x004036d0
// CAIController::~CAIController

// GLOBAL: GRACHTEN 0x00509ef8
// ??_R0?AVCUserController@@@8

// The player's controller. The boat checks for it with dynamic_cast.
// VTABLE: GRACHTEN 0x004ec544
class CUserController : public CController {
public:
    // Only the member at 0x08 is cleared; the one at 0x0c is left as it came.
    // The exe inlines this whole constructor at the `new' in 0x00403520, after
    // a call to the base class constructor at 0x0045a020.
    // names guessed
    CUserController() : m_unk0x08(0) {}

    // The player's controller has nothing to update; the exe folds this with
    // the same "always false" of the ME3DAPI classes.
    bool VTable0x08(int p_unk);                  // vtable+0x08, name guessed

    undefined4 m_unk0x08; // 0x08, name guessed
    undefined4 m_unk0x0c; // 0x0c, name guessed
};

// GLOBAL: GRACHTEN 0x00509f38
// ??_R0?AVCRacerAIController@@@8

// VTABLE: GRACHTEN 0x004edc34
class CRacerAIController : public CAIController {
public:
    CRacerAIController(); // not decompiled yet
    // FUNCTION: GRACHTEN 0x0045ff20
    // CRacerAIController::`scalar deleting destructor'
    virtual ~CRacerAIController();
    bool VTable0x08(int p_unk);        // vtable+0x08
    virtual void VTable0x0c(undefined4 p_unk); // vtable+0x0c, the pass at 0x00403520 calls it through the vtable

    undefined m_unk0x08[0x04];                // 0x08
    undefined4 m_unk0x0c;                     // 0x0c
    CRacerAIControllerUnk0x10 m_unk0x10;      // 0x10
    undefined m_unk0x24[0x14];                // 0x24
    CBehaviour* m_unk0x38;                    // 0x38, type guessed; deleted by the destructor
    CBehaviour* m_unk0x3c;                    // 0x3c, type guessed; deleted by the destructor
    CBehaviour* m_unk0x40;                    // 0x40, type guessed; deleted by the destructor
    undefined m_unk0x44[0x14];                // 0x44, the object is 0x58: `new CRacerAIController' at 0x004035c6 pushes 0x58
};

#endif // AICONTROLLER_H
