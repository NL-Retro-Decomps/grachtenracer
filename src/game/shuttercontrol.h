#ifndef SHUTTERCONTROL_H
#define SHUTTERCONTROL_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004ed954
class CShutterControl : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x0044f120
    // CShutterControl::`scalar deleting destructor'
    virtual ~CShutterControl();
    float VTable0x1c();  // vtable+0x1c
    CString GetName(); // vtable+0x24
};

#endif // SHUTTERCONTROL_H
