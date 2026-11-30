#ifndef MISSILECONTROL_H
#define MISSILECONTROL_H

#include "engine/mecontrol.h"

// The class chain comes from the RTTI. Only the destructors are declared so
// far.
class CMissileControl : public MEModelControl {
public:
    CMissileControl(undefined4 p_a, undefined4 p_b, undefined4 p_c, undefined4 p_d, undefined4 p_e); // not decompiled yet
    // FUNCTION: GRACHTEN 0x00463050
    // CMissileControl::`scalar deleting destructor'
    virtual ~CMissileControl();
};

#endif // MISSILECONTROL_H
