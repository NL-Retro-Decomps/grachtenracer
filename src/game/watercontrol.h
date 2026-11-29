#ifndef WATERCONTROL_H
#define WATERCONTROL_H

#include "engine/mecontrol.h"

// VTABLE: GRACHTEN 0x004eda04
class CWaterControl : public MEControl {
public:
    float VTable0x1c();  // vtable+0x1c
    CString GetName(); // vtable+0x24
};

#endif // WATERCONTROL_H
