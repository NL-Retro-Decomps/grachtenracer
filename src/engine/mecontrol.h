#ifndef MECONTROL_H
#define MECONTROL_H

#include <afx.h>

#include "decomp.h"

// The class chain comes from the RTTI. Only the slots matched so far are
// declared; the ones before them are not known yet.

class MEReferencable {
};

// VTABLE: GRACHTEN 0x004ee5c8
class MEControl : public MEReferencable {
public:
    virtual float VTable0x1c(); // vtable+0x1c. 0 here, large round numbers in the derived classes
    virtual CString GetName();  // vtable+0x24, name guessed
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

// VTABLE: GRACHTEN 0x004ee57c
class MEContainerControl : public MEControl {
public:
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ee610
class MEWorld : public MEContainerControl {
public:
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ee6a8
class MEPointLightControl : public MELightControl {
public:
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ee754
class MEDirectionalLightControl : public MELightControl {
public:
    float VTable0x1c();  // vtable+0x1c
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ee824
class MESkyBoxControl : public MEControl {
public:
    float VTable0x1c();  // vtable+0x1c
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ee920
class MEParticleSystem : public MEControl {
public:
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ee968
class MEBackground : public MEControl {
public:
    float VTable0x1c();  // vtable+0x1c
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004eea10
class METextControl : public MEControl {
public:
    CString GetName(); // vtable+0x24
};

#endif // MECONTROL_H
