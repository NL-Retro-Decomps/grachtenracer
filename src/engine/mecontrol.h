#ifndef MECONTROL_H
#define MECONTROL_H

#include <afx.h>

#include "decomp.h"
#include "engine/mevector3.h"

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

// VTABLE: GRACHTEN 0x004ee9b4
class MECameraControl : public MEControl {
public:
    float VTable0x48(); // vtable+0x48

    undefined m_unk0x04[0xa4]; // 0x04, the members of MEControl and MEReferencable are not known yet
    float m_unk0xa8;           // 0xa8
};

class MELightControl : public MEControl {
public:
    MEVector3 VTable0x44(); // vtable+0x44

    undefined m_unk0x04[0x6c]; // 0x04
    float m_unk0x70;           // 0x70
    undefined m_unk0x74[0x0c]; // 0x74
    float m_unk0x80;           // 0x80
    undefined m_unk0x84[0x0c]; // 0x84
    float m_unk0x90;           // 0x90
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
    CString GetName();                  // vtable+0x24
    void VTable0x5c(undefined4 p_unk);  // vtable+0x5c

    undefined m_unk0xac[0x3c]; // 0xac
    undefined4 m_unk0xe8;      // 0xe8
};

// VTABLE: GRACHTEN 0x004ee57c
class MEContainerControl : public MEControl {
public:
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ee610
// Five values the world keeps at 0xb0. Name and meaning not known yet.
struct MEWorldUnk0xb0 { // name guessed
    undefined4 m_unk0x00[5];
};

class MEWorld : public MEContainerControl {
public:
    CString GetName();                      // vtable+0x24
    void VTable0x48(MEWorldUnk0xb0 p_value); // vtable+0x48

    undefined m_unk0x04[0xac];  // 0x04
    MEWorldUnk0xb0 m_unk0xb0;   // 0xb0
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

// VTABLE: GRACHTEN 0x004ee7d4
class MELensFlareControl : public MEControl {
public:
    float VTable0x1c(); // vtable+0x1c
};

#endif // MECONTROL_H
