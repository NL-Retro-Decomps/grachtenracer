#ifndef WATERCONTROL_H
#define WATERCONTROL_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004eda04
class CWaterControl : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x00455530
    // CWaterControl::`scalar deleting destructor'
    virtual ~CWaterControl();
    float VTable0x1c();  // vtable+0x1c
    CString GetName(); // vtable+0x24

    // The mine's explosion calls it with the mine's position and 10.0.
    // That the object is a CWaterControl is a guess from where the function
    // lies in the exe.
    void FUN_00457aa0(const MEVector3& p_position, float p_unk); // not decompiled yet
};

#endif // WATERCONTROL_H
