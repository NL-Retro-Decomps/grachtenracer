#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#include "decomp.h"

// The class chain comes from the RTTI.
class CController {
public:
    virtual ~CController() {} // vtable+0x00
};

class CAIController : public CController {
};

// VTABLE: GRACHTEN 0x004edc34
class CRacerAIController : public CAIController {
public:
    void VTable0x0c(undefined4 p_unk); // vtable+0x0c

    undefined m_unk0x04[0x08]; // 0x04
    undefined4 m_unk0x0c;      // 0x0c
};

#endif // AICONTROLLER_H
