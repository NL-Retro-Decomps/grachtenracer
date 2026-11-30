#ifndef MINECONTROL_H
#define MINECONTROL_H

#include "torpedocontrol.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
class CMineControl : public CFakeFloatingControl {
public:
    CMineControl(undefined4 p_a, undefined4 p_b); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00462a20
    // CMineControl::`scalar deleting destructor'
    virtual ~CMineControl();
};

#endif // MINECONTROL_H
