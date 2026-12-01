#ifndef INGAMEINFOCONTROL_H
#define INGAMEINFOCONTROL_H

#include "engine/mecontrol.h"

class CBoatControl;

// VTABLE: GRACHTEN 0x004ed74c
class CInGameInfoControl : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x00443f40
    // CInGameInfoControl::`scalar deleting destructor'
    virtual ~CInGameInfoControl();
    CString GetName(); // vtable+0x24

    void SetTarget(MEControl* p_target); // name guessed: the boat the display follows

    MEControl* m_unk0xa0;        // 0xa0
    CBoatControl* m_unk0xa4;     // 0xa4, m_unk0xa0 if it is a boat
    undefined m_unk0xa8[0x10c];  // 0xa8
    int m_unk0x1b4;              // 0x1b4
};

#endif // INGAMEINFOCONTROL_H
