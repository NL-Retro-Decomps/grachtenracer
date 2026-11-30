#ifndef MECONTROL_H
#define MECONTROL_H

#pragma warning(disable : 4786) // STL names longer than 255 characters in debug info

#include <afx.h>
#include <vector>

#include "decomp.h"
#include "engine/mevector3.h"

// The class chain comes from the RTTI. Only the slots matched so far are
// declared; the ones before them are not known yet.

// Reference counted: the count sits at 0x04, and the last release deletes the
// object through its virtual destructor.
class MEReferencable {
public:
    virtual ~MEReferencable() {} // vtable+0x00

    void Release() // name guessed
    {
        if (--m_refCount == 0) {
            delete this;
        }
    }

    int m_refCount; // 0x04, name guessed
};

// Drops one reference and clears the pointer; the last reference deletes the
// object. Name guessed; the shape comes from the copies inlined in 0x4646a0
// and 0x48b1e0.
template <class T>
inline void MERelease(T*& p_object)
{
    T* object = p_object;
    if (object) {
        object->Release();
        p_object = NULL;
    }
}

// VTABLE: GRACHTEN 0x004ee5c8
// SIZE 0xa0
class MEControl : public MEReferencable {
public:
    // The slots declared pure are not decompiled yet; in the original they
    // have bodies. The empty inline ones are shared one-instruction functions.
    virtual ~MEControl() {}                                                // vtable+0x00
    virtual void VTable0x04();                                             // vtable+0x04
    virtual void VTable0x08() {}                                           // vtable+0x08
    virtual void VTable0x0c() = 0;                                         // vtable+0x0c, 0x47e360
    virtual void VTable0x10(undefined4, undefined4) {}                     // vtable+0x10
    virtual undefined4* VTable0x14(undefined4* p_unk) = 0;                 // vtable+0x14, 0x4134b0
    virtual int VTable0x18() { return 0; }                                 // vtable+0x18
    virtual float VTable0x1c();                                            // vtable+0x1c. 0 here, large round numbers in the derived classes
    virtual MEControl* FindByName(const CString& p_name);                  // vtable+0x20, name guessed
    virtual CString GetName();                                             // vtable+0x24, name guessed
    virtual bool VTable0x28(undefined4, undefined4, undefined4);           // vtable+0x28
    virtual bool VTable0x2c(undefined4, undefined4, undefined4, undefined4) = 0; // vtable+0x2c, 0x47e410
    virtual void VTable0x30() = 0;                                         // vtable+0x30, 0x47e3b0; arguments not known yet
    virtual void VTable0x34(undefined4) {}                                 // vtable+0x34
    virtual void VTable0x38(MEControl* p_unk);                             // vtable+0x38. The type of the member it replaces is a guess
    virtual void VTable0x3c(undefined4) {}                                 // vtable+0x3c
    virtual void VTable0x40(undefined4) = 0;                               // vtable+0x40, 0x47e330

    undefined m_unk0x08[0x11];   // 0x08
    bool m_unk0x19;              // 0x19, MEContainerControl::VTable0x18 only counts children where it is set
    undefined m_unk0x1a[0x02];   // 0x1a
    MEControl* m_unk0x1c;        // 0x1c
    undefined m_unk0x20[0x40];   // 0x20
    bool m_unk0x60;              // 0x60, cleared by slot 0x04
    undefined m_unk0x61[0x03];   // 0x61
    float m_matrix[12];          // 0x64, name guessed: 3 rows of 4; 0x70, 0x80 and 0x90 are the position
    undefined m_unk0x94[0x0c];   // 0x94
};

// VTABLE: GRACHTEN 0x004ee9b4
class MECameraControl : public MEControl {
public:
    void VTable0x08();  // vtable+0x08
    float VTable0x48(); // vtable+0x48

    MEControl* m_unk0xa0;      // 0xa0, released by slot 0x08
    undefined m_unk0xa4[0x04]; // 0xa4
    float m_unk0xa8;           // 0xa8
};

class MELightControl : public MEControl {
public:
    MEVector3 VTable0x44(); // vtable+0x44, the position from the matrix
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
    int VTable0x18();                          // vtable+0x18
    MEControl* FindByName(const CString& p_name); // vtable+0x20
    CString GetName();                         // vtable+0x24
    void VTable0x34(undefined4 p_unk);         // vtable+0x34
    void VTable0x3c(undefined4 p_unk);         // vtable+0x3c

    std::vector<MEControl*> m_children; // 0xa0, name guessed
};

// Five values the world keeps at 0xb0. Name and meaning not known yet.
struct MEWorldUnk0xb0 { // name guessed
    undefined4 m_unk0x00[5];
};

// VTABLE: GRACHTEN 0x004ee610
class MEWorld : public MEContainerControl {
public:
    CString GetName();                      // vtable+0x24
    void VTable0x48(MEWorldUnk0xb0 p_value); // vtable+0x48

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

class MEModelControl : public MEControl {
};

#endif // MECONTROL_H
