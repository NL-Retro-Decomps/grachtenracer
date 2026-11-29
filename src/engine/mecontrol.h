#ifndef MECONTROL_H
#define MECONTROL_H

#include <afx.h>

#include "decomp.h"

// The class chain comes from the RTTI. Only the slots matched so far are
// declared; the ones before them are not known yet.

class MEReferencable {
};

class MEControl : public MEReferencable {
public:
    virtual CString GetName() = 0; // vtable+0x24, name guessed
};

class MECameraControl : public MEControl {
};

class MELightControl : public MEControl {
};

// VTABLE: GRACHTEN 0x004ec9ec
class MEAmbientLightControl : public MELightControl {
public:
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ecf14
class MEStrafingCamera : public MECameraControl {
public:
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ecd14
class MEPivotFocusCam : public MECameraControl {
public:
    CString GetName(); // vtable+0x24
};

#endif // MECONTROL_H
