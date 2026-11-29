#ifndef MECONTROL_H
#define MECONTROL_H

#include <afx.h>

#include "decomp.h"

// The class chain comes from the RTTI. Only the slots matched so far are
// declared; the ones before them are not known yet.

class MEReferencable {
};

class MEControl : public MEReferencable {
};

class MECameraControl : public MEControl {
public:
    virtual CString GetName() = 0; // vtable+0x24, name guessed; may be declared in a base
};

// VTABLE: GRACHTEN 0x004ecd14
class MEPivotFocusCam : public MECameraControl {
public:
    CString GetName(); // vtable+0x24
};

#endif // MECONTROL_H
