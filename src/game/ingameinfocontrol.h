#ifndef INGAMEINFOCONTROL_H
#define INGAMEINFOCONTROL_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed74c
class CInGameInfoControl : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x00443f40
    // CInGameInfoControl::`scalar deleting destructor'
    virtual ~CInGameInfoControl();
    CString GetName(); // vtable+0x24
};

#endif // INGAMEINFOCONTROL_H
