#ifndef MECONTROL_H
#define MECONTROL_H

#pragma warning(disable : 4786) // STL names longer than 255 characters in debug info

#include <afx.h>
#include <list>
#include <map>
#include <string>
#include <vector>

#include "decomp.h"
#include "engine/mevector3.h"
#include "engine/metransform.h"
#include "engine/mereferencable.h"
#include "engine/methreedwords.h"
#include "engine/me3dapi.h"

class MELight;
class MENavigator;
class MEControl;

// What a ray test found. name guessed
struct MEHit { // SIZE 0x20
    MEHit() : m_unk0x00(0.0f, 0.0f, 0.0f), m_unk0x0c(0.0f, 0.0f, 0.0f), m_unk0x18(0.0f), m_control(NULL) {}

    MEVector3 m_unk0x00;  // 0x00
    MEVector3 m_unk0x0c;  // 0x0c
    float m_unk0x18;      // 0x18, CBridgeBounds keeps the hit where it is largest
    MEControl* m_control; // 0x1c
};

// What slot 0x28 finds; MEContainerControl keeps the nearest one. names guessed
struct MEPick { // SIZE 0x24
    MEPick() : m_position(0.0f, 0.0f, 0.0f), m_unk0x14(0.0f, 0.0f, 0.0f), m_unk0x20(0) {}

    CString m_unk0x00;    // 0x00
    CString m_unk0x04;    // 0x04
    MEVector3 m_position; // 0x08, name guessed: where it was hit
    MEVector3 m_unk0x14;  // 0x14
    undefined4 m_unk0x20; // 0x20
};

// name guessed: tests itself against the controls in slot 0x30
// A sphere with smaller spheres inside it, a tree. CBridgeBounds goes down
// it while the spheres touch a span. The class name is a guess.
// It has the same layout as MEControlUnk0x50 below, and MEControl's 0x40 to
// 0x5f is one of them too: the three may be one class.
class MERay { // SIZE 0x20
public:
    // Whether the tree touches p_other's, p_other's moved by p_matrix. With
    // p_hit it fills in the deepest touch of two leaves. name guessed
    bool Collide(const MERay* p_other, const METransform* p_matrix, MEHit* p_hit); // 0x0048eed0

    MESphere m_sphere;             // 0x00, name guessed: CBridgeBounds tests a box this much around the centre
    std::vector<MERay> m_children; // 0x10, name guessed
};

// The class chain comes from the RTTI. Only the slots matched so far are
// declared; the ones before them are not known yet.

// An axis-aligned box: the minimum and maximum of each axis, then the sphere
// around it. A new box is empty: +FLT_MAX minimums and -FLT_MAX maximums.
// name guessed
class MEBoundingBox { // SIZE 0x28
public:
    MEBoundingBox();
    MEBoundingBox(float p_minX, float p_maxX, float p_minY, float p_maxY, float p_minZ, float p_maxZ);
    MEBoundingBox(const MEVector3& p_point);              // a box around one point
    MEBoundingBox Moved(const MEVector3& p_offset) const; // name guessed: the box moved by p_offset
    void Update();                                        // name guessed: works out the sphere again
    bool Contains(const MEVector3& p_point) const; // name guessed: the edges count as inside
    bool Intersects(const MESegment& p_segment, MEVector3* p_point) const; // name guessed: where the segment enters a side
    void AddPoint(const MEVector3& p_point);       // name guessed: grows the box to hold the point
    void Add(const MEBoundingBox& p_other);        // name guessed: grows the box to hold the other one

    // name guessed: false while a minimum is above its maximum
    bool IsValid() const { return m_minX <= m_maxX && m_minY <= m_maxY && m_minZ <= m_maxZ; }

    // The sphere around the box, or an empty one at 0 when the box is empty.
    // name guessed
    void UpdateSphere()
    {
        if (IsValid()) {
            m_sphere.m_center =
                MEVector3((m_maxX + m_minX) * 0.5f, (m_minY + m_maxY) * 0.5f, (m_maxZ + m_minZ) * 0.5f);
            m_sphere.m_radius = (MEVector3(m_minX, m_minY, m_minZ) - m_sphere.m_center).Length();
        }
        else {
            m_sphere.m_center = MEVector3(0.0f, 0.0f, 0.0f);
            m_sphere.m_radius = 0.0f;
        }
    }

    // Six floats rather than an array: a copy moves them one by one (0x00433390).
    float m_minX; // 0x00, name guessed
    float m_maxX; // 0x04, name guessed
    float m_minY; // 0x08, name guessed
    float m_maxY; // 0x0c, name guessed
    float m_minZ; // 0x10, name guessed
    float m_maxZ; // 0x14, name guessed
    MESphere m_sphere; // 0x18, name guessed: MEModel draws only when it is in view
};

// The objects MEControl keeps at 0x08; slot 0x40 calls their slot 0x04. They
// are reference counted: the list holds one reference to each. name guessed
// The elements of MEControl's vector at 0x50: a tree, each node with its
// own children. The destructor is the compiler's (0x00429000). name guessed
// The first 0x10 bytes are a bounding sphere: the loader (0x0048f270) reads
// four floats into them, and 0x0048eba0 grows it around each child. Not an
// MESphere, whose constructor leaves the radius alone: the loader's local
// node starts with all four at 0.
struct MEControlUnk0x50 { // SIZE 0x20
    MEControlUnk0x50() : m_center(0.0f, 0.0f, 0.0f), m_radius(0.0f) {}

    void Grow(); // 0x0048eba0, name guessed: makes the sphere hold every child's
    void TransformTree(const METransform& p_transform); // 0x0048edb0, name guessed: transforms this node's and its children's centers
    void Clear(); // 0x0048ee10, name guessed: zeroes the sphere and drops the children

    MEVector3 m_center;                       // 0x00, name guessed
    float m_radius;                           // 0x0c, name guessed
    std::vector<MEControlUnk0x50> m_children; // 0x10, name guessed
};

// FUNCTION: GRACHTEN 0x00429000
// MEControlUnk0x50::~MEControlUnk0x50

// The out-of-line copy of its destructor that vector's _Destroy calls.
// FUNCTION: GRACHTEN 0x00464b20
// MEControlUnk0x50::`scalar deleting destructor'

// The compiler's assignment, out of line: it copies the children with the
// vector's assignment, which calls it again for each child.
// FUNCTION: GRACHTEN 0x0047fd30
// MEControlUnk0x50::operator=

class MEControlObserver : public MEReferencable {
public:
    virtual void VTable0x04(undefined4 p_unk) = 0;      // vtable+0x04
    virtual void VTable0x08(MEControl* p_control) = 0; // vtable+0x08, AddObserver calls it once the observer is in the list
    virtual void VTable0x0c(MEControl* p_control) = 0; // vtable+0x0c, RemoveObserver calls it before it drops the observer
};

template <>
class MERefPtr<MEControlObserver> { // SIZE 0x04
public:
    MERefPtr() : m_ptr(NULL) {}

    MERefPtr(MEControlObserver* p_ptr) : m_ptr(p_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    MERefPtr(const MERefPtr<MEControlObserver>& p_other) : m_ptr(p_other.m_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    ~MERefPtr() { Clear(); }

    MERefPtr<MEControlObserver>& operator=(const MERefPtr<MEControlObserver>& p_other)
    {
        if (m_ptr != p_other.m_ptr) {
            Clear();
            m_ptr = p_other.m_ptr;
            AddRefHolder(); // name guessed
        }
        return *this;
    }

    MERefPtr<MEControlObserver>& operator=(MEControlObserver* p_ptr)
    {
        if (m_ptr != p_ptr) {
            Clear();
            m_ptr = p_ptr;
            if (m_ptr) {
                m_ptr->AddRef();
            }
        }
        return *this;
    }

    void AddRefHolder(); // name guessed

    MEControlObserver* operator->() const { return m_ptr; }
    operator MEControlObserver*() const { return m_ptr; }

    bool operator==(MEControlObserver* p_ptr) const { return m_ptr == p_ptr; }

    void Clear()
    {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = NULL;
        }
    }

    MEControlObserver* m_ptr; // 0x00, name guessed
};

template <>
inline void MERefPtr<MEControlObserver>::AddRefHolder()
{
    if (m_ptr) {
        m_ptr->AddRef();
    }
}


// The callback slot 0x34 passes on to the children. name guessed
struct MEModelPartUnk0x10;
typedef void (*MEControlCallback)(MEModelPartUnk0x10* p_unk);

// GLOBAL: GRACHTEN 0x0050a700
// ??_R0?AVMEControl@@@8

// VTABLE: GRACHTEN 0x004ee5c8
// SIZE 0xa0
class MEControl : public MEReferencable {
public:
    // The slots declared pure are not decompiled yet; in the original they
    // have bodies. The empty inline ones are shared one-instruction functions.
    MEControl();
    MEControl(const METransform& p_matrix, const MEVector3& p_unk);
    // FUNCTION: GRACHTEN 0x0047dd50
    // MEControl::`scalar deleting destructor'
    virtual ~MEControl();                                                  // vtable+0x00
    virtual void VTable0x04();                                             // vtable+0x04
    // FUNCTION: GRACHTEN 0x00403030
    virtual void VTable0x08() {}                                           // vtable+0x08, shared empty virtual: the linker folds all identical empty virtuals into this one `ret`
    virtual void VTable0x0c();                                             // vtable+0x0c
    virtual void VTable0x10(const MEHit& p_hit, const MEVector3& p_velocity) {} // vtable+0x10, names guessed: CBoatControl plays its bump sounds here
    virtual MEBoundingBox VTable0x14();                                   // vtable+0x14, the box around the control; empty here
    // Many classes share this one "return 0", so the linker keeps one copy.
    // FUNCTION: GRACHTEN 0x00408f30
    virtual int VTable0x18() { return 0; }                                 // vtable+0x18
    virtual float VTable0x1c();                                            // vtable+0x1c. 0 here, large round numbers in the derived classes
    virtual MEControl* FindByName(const CString& p_name);                  // vtable+0x20, name guessed
    virtual CString GetName();                                             // vtable+0x24, name guessed
    virtual bool VTable0x28(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick); // vtable+0x28, tests the line from p_from to p_to
    virtual bool VTable0x2c(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip); // vtable+0x2c, tests the line from p_from to p_to, names guessed
    virtual bool VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl* p_skip); // vtable+0x30, tests the ray against the bounding sphere
    virtual void VTable0x34(MEControlCallback) {}                          // vtable+0x34
    virtual void VTable0x38(MENavigator* p_navigator);                     // vtable+0x38, replaces the navigator
    virtual void VTable0x3c(undefined4) {}                                 // vtable+0x3c
    virtual void VTable0x40(undefined4 p_unk);                             // vtable+0x40

    void AddObserver(MEControlObserver* p_observer);    // name guessed
    bool RemoveObserver(MEControlObserver* p_observer); // name guessed: false when it was not there
    void SetUnk0x19(bool p_unk) { m_unk0x19 = p_unk; } // name guessed

    std::vector<MERefPtr<MEControlObserver> > m_unk0x08; // 0x08
    bool m_unk0x18;              // 0x18, MEModelControl::VTable0x08 only works when it is set
    bool m_unk0x19;              // 0x19, MEContainerControl::VTable0x18 only counts children where it is set
    undefined m_unk0x1a[0x02];   // 0x1a
    void FUN_0047e000(MELight* p_light); // not decompiled yet
    std::vector<MELight*> GetOwnLights() const; // name guessed: a copy of m_ownLights

    MENavigator* m_navigator;    // 0x1c, name guessed: deleted when another one replaces it
    // The destructor deletes the elements of the next two vectors.
    // MEContainerControl::AddChild attaches each light of a new child.
    std::vector<MELight*> m_ownLights;      // 0x20, name guessed
    // The element types of the next two vectors are not known yet.
    std::vector<MEReferencable*> m_unk0x30; // 0x30
    MEVector3 m_unk0x40;         // 0x40, the centre of the bounding sphere; slot 0x0c passes its address on
    float m_unk0x4c;             // 0x4c, the radius of the bounding sphere
    std::vector<MEControlUnk0x50> m_unk0x50; // 0x50
    bool m_unk0x60;              // 0x60, cleared by slot 0x04
    undefined m_unk0x61[0x03];   // 0x61
    void SetMatrix(const METransform& p_matrix); // 0x0042c900, name guessed

    METransform m_matrix;        // 0x64, name guessed: 3 rows of 4; 0x70, 0x80 and 0x90 are the position
    MEVector3 m_unk0x94;         // 0x94
};

// The lists the engine keeps of these pointers assign their elements through
// CRefHolder::AddRefHolder (0x00403f20): vector<MERefPtr<MEControl> >::insert
// (0x0044d570) and MEControl::AddObserver (0x0047e1c0) keep it a call, while
// the game's own MERefPtr assignments inline the AddRef. name guessed
template <>
class MERefPtr<MEControl> { // SIZE 0x04
public:
    MERefPtr() : m_ptr(NULL) {}

    MERefPtr(MEControl* p_ptr) : m_ptr(p_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    MERefPtr(const MERefPtr<MEControl>& p_other) : m_ptr(p_other.m_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    ~MERefPtr() { Clear(); }

    MERefPtr<MEControl>& operator=(const MERefPtr<MEControl>& p_other)
    {
        if (m_ptr != p_other.m_ptr) {
            Clear();
            m_ptr = p_other.m_ptr;
            AddRefHolder(); // name guessed
        }
        return *this;
    }

    MERefPtr<MEControl>& operator=(MEControl* p_ptr)
    {
        if (m_ptr != p_ptr) {
            Clear();
            m_ptr = p_ptr;
            if (m_ptr) {
                m_ptr->AddRef();
            }
        }
        return *this;
    }

    void AddRefHolder(); // name guessed

    MEControl* operator->() const { return m_ptr; }
    operator MEControl*() const { return m_ptr; }

    bool operator==(MEControl* p_ptr) const { return m_ptr == p_ptr; }

    void Clear()
    {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = NULL;
        }
    }

    MEControl* m_ptr; // 0x00, name guessed
};

template <>
inline void MERefPtr<MEControl>::AddRefHolder()
{
    if (m_ptr) {
        m_ptr->AddRef();
    }
}

// VTABLE: GRACHTEN 0x004ee9b4
class MECameraControl : public MEControl {
public:
    MECameraControl(MEControl* p_target);
    // FUNCTION: GRACHTEN 0x0048b140
    // MECameraControl::`scalar deleting destructor'
    virtual ~MECameraControl();
    void VTable0x08();                    // vtable+0x08
    // The subclasses' overrides inline this one.
    // FUNCTION: GRACHTEN 0x0041f0a0
    virtual void VTable0x44(MEControl* p_target) // vtable+0x44, holds a reference to it
    {
        if (m_unk0xa0 == p_target) {
            return;
        }
        if (m_unk0xa0) {
            m_unk0xa0->Release();
            m_unk0xa0 = NULL;
        }
        m_unk0xa0 = p_target;
        if (p_target) {
            p_target->AddRef();
        }
    }
    virtual float VTable0x48();           // vtable+0x48


    void SetView(); // name guessed: hands the inverted matrix to the 3D API

    METransform* GetMatrixPtr();   // 0x0042c920, name guessed
    MEVector3* GetUnk0x94Ptr();    // 0x0042c930, name guessed
    MEControl* GetUnk0xa0();       // 0x0042c940, name guessed
    void SetUnk0xa4(bool p_unk) { m_unk0xa4 = p_unk; } // name guessed

    MEControl* m_unk0xa0;      // 0xa0, released by slot 0x08
    bool m_unk0xa4;            // 0xa4
    float m_unk0xa8;           // 0xa8, pi / 2 at first: the field of view?
};

// VTABLE: GRACHTEN 0x004ee708
class MELightControl : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x004832d0
    // MELightControl::`scalar deleting destructor'
    MELightControl(MEColor p_color, float p_intensity, const char* p_texture); // p_texture name guessed
    virtual ~MELightControl(); // inline in engine/melightcontrol.cpp only
    void VTable0x0c();              // vtable+0x0c, draws the light's sprite
    virtual MEVector3 VTable0x44(); // vtable+0x44, the position from the matrix

    MELight* m_light;          // 0xa0, name guessed
    MERefPtr<MEReferencable> m_texture; // 0xa4, name guessed: the sprite the light draws
};

// VTABLE: GRACHTEN 0x004ec9ec
class MEAmbientLightControl : public MELightControl {
public:
    // Inline: CMenuModule::VTable0x0c builds one with this body.
    MEAmbientLightControl(MEColor p_color, float p_intensity, const char* p_texture);
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ecf14
// The free camera: the mouse turns it, the arrow keys move it (Ctrl: up and
// down instead of forward and back, Shift: slower).
class MEStrafingCamera : public MECameraControl {
public:
    MEStrafingCamera(); // inline in game/leveleditor.cpp
    void VTable0x08(); // vtable+0x08, moves it with the keyboard and mouse
    CString GetName(); // vtable+0x24

    float m_yaw;      // 0xac, name guessed
    float m_pitch;    // 0xb0, name guessed: kept between -pi / 2 and pi / 2
    float m_unk0xb4;  // 0xb4, set to 0 each frame
};

class MEAudioSource;

// VTABLE: GRACHTEN 0x004ecd14
class MEPivotFocusCam : public MECameraControl {
public:
    // FUNCTION: GRACHTEN 0x0041e910
    // MEPivotFocusCam::`scalar deleting destructor'
    MEPivotFocusCam(CThreeDwords p_focus, CThreeDwords p_unk, float p_unk2);
    virtual ~MEPivotFocusCam();
    CString GetName();                  // vtable+0x24
    void VTable0x08();                  // vtable+0x08, name guessed: turns towards the target angles
    virtual bool VTable0x4c(); // vtable+0x4c, name guessed
    virtual void VTable0x50(CThreeDwords p_focus, undefined4 p_unk); // vtable+0x50, name guessed: sets the point it looks at
    virtual void VTable0x54(float p_unk, bool p_both); // vtable+0x54
    virtual void VTable0x58(CThreeDwords p_unk, bool p_now); // vtable+0x58, p_now name guessed
    virtual void VTable0x5c(float p_unk);  // vtable+0x5c

    // Sets the angles at 0xd8 to turn to, from the point at 0xb8, the focus
    // and the distance at 0xc8.
    void FUN_0041eae0(); // 0x0041eae0

    // True when either angle of 0xcc is more than half a degree away from the
    // one of 0xd8 it turns to. name guessed
    bool FUN_0041ec80(); // 0x0041ec80, name guessed

    // True when the two numbers at 0xc4 and 0xc8 are more than 0.01 apart.
    // name guessed
    bool FUN_0041ecc0(); // 0x0041ecc0, name guessed

    CThreeDwords m_focus;    // 0xac, name guessed
    CThreeDwords m_unk0xb8;  // 0xb8, set by slot 0x58
    float m_unk0xc4;           // 0xc4
    float m_unk0xc8;           // 0xc8
    CThreeDwords m_unk0xcc;  // 0xcc, slot 0x58 moves it to 0xd8 at once or plays the sound
    CThreeDwords m_unk0xd8;  // 0xd8, set by FUN_0041eae0?
    float m_unk0xe4;           // 0xe4, an angle in radians (the menu reads 10 to 35 degrees)
    float m_unk0xe8;           // 0xe8, 0.001 at first
    MEAudioSource* m_unk0xec;  // 0xec, deleted by the destructor; name guessed: the sound of turning
    bool m_unk0xf0;            // 0xf0
};

// VTABLE: GRACHTEN 0x004ee57c
class MEContainerControl : public MEControl {
public:
    MEContainerControl();
    MEContainerControl(const METransform& p_matrix, const MEVector3& p_unk);
    // FUNCTION: GRACHTEN 0x0047d2a0
    // MEContainerControl::`scalar deleting destructor'
    virtual ~MEContainerControl();
    void VTable0x08();                         // vtable+0x08, updates the children and drops the dead ones
    void VTable0x0c();                         // vtable+0x0c
    int VTable0x18();                          // vtable+0x18
    MEControl* FindByName(const CString& p_name); // vtable+0x20
    CString GetName();                         // vtable+0x24
    bool VTable0x28(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick); // vtable+0x28, the children's pick nearest to p_from
    bool VTable0x2c(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip); // vtable+0x2c, asks the children in turn
    bool VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl* p_skip); // vtable+0x30, asks the children in turn
    void VTable0x34(MEControlCallback p_callback); // vtable+0x34
    void VTable0x3c(undefined4 p_unk);         // vtable+0x3c
    virtual void VTable0x44() {}               // vtable+0x44, MEContainerControl's own slot; empty, folded into 0x00403030

    void AddChild(MEControl* p_child); // name guessed
    void RemoveChild(MEControl* p_child); // 0x0047d7a0, name guessed

    std::vector<MERefPtr<MEControl> > m_children; // 0xa0, name guessed
};

// The sort in engine/mecontainercontrol.cpp swaps two children through it.
// TEMPLATE: GRACHTEN 0x0047dba0
// std::swap

// MEContainerControl::AddChild's push_back calls it.
// TEMPLATE: GRACHTEN 0x0044d570
// std::vector<MERefPtr<MEControl>,std::allocator<MERefPtr<MEControl> > >::insert

// VTABLE: GRACHTEN 0x004ee610
class MEWorld : public MEContainerControl {
public:
    MEWorld();
    // FUNCTION: GRACHTEN 0x0047e630
    // MEWorld::`scalar deleting destructor'
    virtual ~MEWorld();
    void VTable0x08();                       // vtable+0x08, updates the navigators, the children and the lights
    void VTable0x0c();                       // vtable+0x0c
    CString GetName();                      // vtable+0x24
    virtual void VTable0x48(MEWorldUnk0xb0 p_value); // vtable+0x48, MEWorld's own slot: the game module calls it through the vtable

    MEWorldUnk0xb0 GetUnk0xb0() { return m_unk0xb0; } // name guessed

    void AddLight(MELight* p_light);                // name guessed
    bool RemoveLight(MELight* p_light);             // name guessed: false when it was not there
    void AddNavigator(MENavigator* p_navigator);    // name guessed
    bool RemoveNavigator(MENavigator* p_navigator); // name guessed: false when it was not there

    MEWorldUnk0xb0 m_unk0xb0;   // 0xb0
    int GetLightCount() { return m_lights.size(); } // name guessed
    MELight* GetLight(int p_index) { return m_lights[p_index]; } // name guessed

    std::vector<MELight*> m_lights;          // 0xc4, name guessed
    std::vector<MENavigator*> m_navigators;  // 0xd4, name guessed
};

// VTABLE: GRACHTEN 0x004ee6a8
// It has no destructor of its own. Its deleting destructor is the same code as
// MEAmbientLightControl's, and the linker kept one copy.
class MEPointLightControl : public MELightControl {
public:
    MEPointLightControl(MEColor p_color, float p_intensity, MEVector3 p_position, const char* p_texture);
    // FUNCTION: GRACHTEN 0x0047f510
    // MEPointLightControl::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00413520
    // MEPointLightControl::~MEPointLightControl

    float VTable0x1c(); // vtable+0x1c, the distance from the camera
    CString GetName();  // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ee754
class MEDirectionalLightControl : public MELightControl {
public:
    MEDirectionalLightControl(MEColor p_color, float p_intensity, MEVector3 p_direction, const char* p_texture);
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x004835b0
    // MEDirectionalLightControl::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x004835d0
    // MEDirectionalLightControl::~MEDirectionalLightControl

    float VTable0x1c();  // vtable+0x1c
    CString GetName(); // vtable+0x24

    MEVector3 VTable0x44();                   // vtable+0x44, a point far away against the direction, seen from the camera

    void SetDirection(MEVector3 p_direction); // name guessed
    MEVector3 GetDirection();                 // name guessed
};

// VTABLE: GRACHTEN 0x004ee824
class MESkyBoxControl : public MEControl {
public:
    MESkyBoxControl(const char* p_texture, bool p_withBottom); // names guessed
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x00486a40
    // MESkyBoxControl::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00486a60
    // MESkyBoxControl::~MESkyBoxControl

    void VTable0x0c();   // vtable+0x0c, draws the box around the camera
    float VTable0x1c();  // vtable+0x1c
    CString GetName(); // vtable+0x24

    int m_faceCount;    // 0xa0, name guessed
    MEFace m_faces[6];  // 0xa4, name guessed; the count of 6 is a guess
};

// One particle. Only the size is known, from the list nodes of 0x5c bytes.
// name guessed
struct MEParticle { // SIZE 0x54
    // The emitter (MEParticleSystem::VTable0x08) zeroes the first seven values
    // and builds the three colours with their out-of-line constructor.
    MEParticle() : m_life(0.0f), m_position(0.0f, 0.0f, 0.0f), m_velocity(0.0f, 0.0f, 0.0f) {}
    bool Update(float p_time, const MEVector3& p_gravity); // 0x00488df0, name guessed: false once it has died

    float m_life;              // 0x00, name guessed: seconds left
    MEVector3 m_position;      // 0x04, name guessed
    MEVector3 m_velocity;      // 0x10, name guessed
    float m_unk0x1c;           // 0x1c
    float m_unk0x20;           // 0x20, how fast 0x1c changes
    float m_unk0x24;           // 0x24
    float m_unk0x28;           // 0x28, how fast 0x24 changes
    float m_unk0x2c;           // 0x2c
    float m_unk0x30;           // 0x30, how fast 0x2c changes
    float m_sizes[3];          // 0x34, name guessed: at the start, halfway and at the end; _Construct copies it as an array
    float m_unk0x40;           // 0x40
    float m_unk0x44;           // 0x44, how fast 0x40 changes
    MEColor m_colors[3];       // 0x48, name guessed: at the start, halfway and at the end
};

// VTABLE: GRACHTEN 0x004ee920
class MEParticleSystem : public MEControl {
public:
    MEParticleSystem(const METransform& p_matrix, const MEVector3& p_unk);
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x00489190
    // MEParticleSystem::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x004891b0
    // MEParticleSystem::~MEParticleSystem

    void VTable0x08();   // vtable+0x08, moves the particles and lets new ones out
    CString GetName(); // vtable+0x24
    float VTable0x1c();  // vtable+0x1c, a large negative number

    void FUN_00489260(); // the defaults; the constructor ends with it

    MEFace m_face;                     // 0xa0, name guessed
    std::list<MEParticle> m_particles; // 0xd0, name guessed
    long m_unk0xdc;                    // 0xdc, 1 at first; the TEXF chunk
    long m_unk0xe0;                    // 0xe0, 1 at first; the TEXF chunk
    bool m_unk0xe4;                    // 0xe4
    float m_unk0xe8;                   // 0xe8, -1 at first
    float m_unk0xec;                   // 0xec, name guessed: the part of a particle still to let out
    float m_unk0xf0;                   // 0xf0, 100 by default
    float m_unk0xf4;                   // 0xf4, pi / 16 by default
    float m_unk0xf8;                   // 0xf8, pi / 16 by default
    float m_unk0xfc;                   // 0xfc
    float m_unk0x100;                  // 0x100
    float m_unk0x104;                  // 0x104
    float m_unk0x108;                  // 0x108
    float m_unk0x10c;                  // 0x10c
    float m_unk0x110;                  // 0x110
    MEVector3 m_unk0x114;              // 0x114, zero at first
    MEVector3 m_gravity;               // 0x120, name guessed: (0, -9.81, 0) by default
    bool m_unk0x12c;                   // 0x12c
    undefined m_unk0x12d[0x03];        // 0x12d
    float m_unk0x130;                  // 0x130
    bool m_unk0x134;                   // 0x134
    undefined m_unk0x135[0x03];        // 0x135
    float m_unk0x138;                  // 0x138, the RSPD chunk
    float m_unk0x13c;                  // 0x13c, the RSPD chunk
    bool m_unk0x140;                   // 0x140
    bool m_unk0x141;                   // 0x141, the ANIT chunk
    undefined m_unk0x142[0x02];        // 0x142
    float m_unk0x144;                  // 0x144, the ANIT chunk
    float m_unk0x148;                  // 0x148, the ANIT chunk
    float m_unk0x14c;                  // 0x14c, the SSZE chunk
    float m_unk0x150;                  // 0x150, the SSZE chunk
    float m_unk0x154;                  // 0x154
    float m_unk0x158;                  // 0x158
    float m_unk0x15c;                  // 0x15c
    float m_unk0x160;                  // 0x160
    bool m_unk0x164;                   // 0x164
    undefined m_unk0x165[0x03];        // 0x165
    float m_unk0x168;                  // 0x168
    float m_unk0x16c;                  // 0x16c
    MEColor m_unk0x170;                // 0x170, white by default
    MEColor m_unk0x174;                // 0x174, white by default
    MEColor m_unk0x178;                // 0x178, red by default
    MEColor m_unk0x17c;                // 0x17c, green by default
    MEColor m_unk0x180;                // 0x180, black by default
    MEColor m_unk0x184;                // 0x184, black by default
    bool m_unk0x188;                   // 0x188
    undefined m_unk0x189[0x03];        // 0x189
    float m_unk0x18c;                  // 0x18c
    float m_unk0x190;                  // 0x190
};

// Makes a particle system at p_matrix and reads its settings from p_file, a PTCL
// chunk; the explosions and splashes come from here. name guessed
MEParticleSystem* MECreateEffect(const METransform& p_matrix, CThreeDwords p_offset, const char* p_file); // 0x0048a500

class CGameInfoParams;
class CGameInfoFile;
class MEIffID;

// Reads the settings of a particle system from the chunks of p_file, a PTCL
// chunk; in engine/iffids/ids_00488990.cpp. name guessed
void ReadParticleSystem(CGameInfoParams& p_params, CGameInfoFile& p_file, MEParticleSystem* p_system); // 0x0048a5d0
// The reader of its MCOL chunks, in engine/meparticlesystem.cpp; the one of
// its ECOL chunks (0x0048aa10) is only used in that file.
void FUN_0048aa80(CGameInfoParams& p_params, CGameInfoFile& p_file, const MEIffID* p_id, // name guessed
    bool* p_flag, MEColor* p_color, MEColor* p_color2, float* p_value, float* p_value2);
// A colour as four bytes, in engine/iffids/ids_004751f0.cpp. name guessed
void ReadParamColor(CGameInfoParams& p_params, MEColor* p_color); // 0x00477e90


// VTABLE: GRACHTEN 0x004ee968
class MEBackground : public MEControl {
public:
    MEBackground(MEColor p_color, const char* p_texture); // names guessed
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0048b020
    // MEBackground::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x0048b040
    // MEBackground::~MEBackground

    void VTable0x0c();   // vtable+0x0c, draws the background over the whole screen
    float VTable0x1c();  // vtable+0x1c
    CString GetName(); // vtable+0x24

    MEColor m_color;                     // 0xa0, name guessed
    MERefPtr<MEReferencable> m_texture;  // 0xa4, name guessed: the constructor loads it; its address goes to 0x00498250
};

// What METextControl keeps at 0xa4 and measures its text with: one byte per
// character with the width it takes. The class has no RTTI and nothing names
// it; everything here is a guess.
// MEGetFont keeps them in a map by name and builds a temporary one with the
// string empty and the three dwords after it 0.
struct MEFont { // SIZE 0x1011c, name guessed
    MEFont() : m_image(NULL), m_unk0x14(0.0f), m_unk0x18(0.0f) {}
    MEFont(const char* p_name) : m_unk0x00(p_name), m_image(NULL), m_unk0x14(0.0f), m_unk0x18(0.0f) {}
    ~MEFont(); // 0x0048bba0
    void Load(); // 0x0048bfe0, not decompiled yet, name guessed: loads the bitmap and measures the characters
    // The width of p_char. A space takes the width of an 'x' and a newline
    // none. name guessed
    int GetCharWidth(unsigned char p_char); // 0x0048bc20, name guessed

    std::string m_unk0x00;        // 0x00
    MEImage* m_image;             // 0x10, name guessed: deleted with the font
    float m_unk0x14;              // 0x14, Load sets it from the bitmap's width
    float m_unk0x18;              // 0x18, and this one from its height
    unsigned char m_widths[0x100];     // 0x1c, name guessed
    unsigned char m_unk0x11c[0x10000]; // 0x11c
};

// The members of MEGetFont's std::map<CString, MEFont> that the exe has out
// of line. The pair's constructor (0x0048d230) and _Construct (0x0048db50)
// stay low: the exe calls the string's assign (0x0042c020) where ours
// inlines it.
// TEMPLATE: GRACHTEN 0x00470880
// ?find@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@QAE?AViterator@12@ABVCString@@@Z

// TEMPLATE: GRACHTEN 0x0048bad0
// ??1?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0048d030
// ??1?$pair@$$CBVCString@@UMEFont@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x0048d0d0
// ?insert@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@std@@QAE?AU?$pair@Viterator@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@fbc1d4e0

// TEMPLATE: GRACHTEN 0x0048d230
// ??0?$pair@$$CBVCString@@UMEFont@@@std@@QAE@ABVCString@@ABUMEFont@@@Z

// TEMPLATE: GRACHTEN 0x0048d2d0
// ?erase@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GRACHTEN 0x0048d720
// ?_Erase@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@IAEXPAU_Node@12@@Z

// TEMPLATE: GRACHTEN 0x0048d760
// ?_Init@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@IAEXXZ

// TEMPLATE: GRACHTEN 0x0048d7d0
// ?_Insert@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@IAE?AViterator@12@PAU_Node@12@0ABU?$pair@$$CBVCS127dd510

// TEMPLATE: GRACHTEN 0x0048daa0
// ?_Dec@const_iterator@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@QAEXXZ

// TEMPLATE: GRACHTEN 0x0048db00
// ?_Inc@const_iterator@?$_Tree@VCString@@U?$pair@$$CBVCString@@UMEFont@@@std@@U_Kfn@?$map@VCString@@UMEFont@@U?$less@VCString@@@std@@V?$allocator@UMEFont@@@4@@3@U?$less@VCString@@@3@V?$allocator@UMEFont@@@3@@std@@QAEXXZ

// TEMPLATE: GRACHTEN 0x0048db50
// ?_Construct@std@@YAXPAU?$pair@$$CBVCString@@UMEFont@@@1@ABU21@@Z

// TEMPLATE: GRACHTEN 0x0048dc00
// ??_G?$pair@$$CBVCString@@UMEFont@@@std@@QAEPAXI@Z

// VTABLE: GRACHTEN 0x004eea10
// SIZE 0x10c
class METextControl : public MEControl {
public:
    // Loads the font's bitmap, with "_ALPHA.BMP" for its alpha, as the
    // face's texture. names guessed
    METextControl(
        float p_unk0,
        float p_unk1,
        float p_unk2,
        float p_unk3,
        float p_unk4,
        CString p_text,
        MEColor p_unk6,
        const char* p_font, // name guessed: the font's bitmap
        bool p_unk8,
        bool p_unk9,
        undefined4 p_unk10
    );
    // FUNCTION: GRACHTEN 0x0048c420
    // METextControl::`scalar deleting destructor'
    virtual ~METextControl();
    void VTable0x0c();   // vtable+0x0c, draws the text
    float VTable0x1c();  // vtable+0x1c, a large negative number
    CString GetName(); // vtable+0x24

    void FUN_0048c510(); // not decompiled yet; rebuilds the text?
    // Inlined into CTextBoxControl::FUN_00451880. name guessed
    void SetColors(MEColor p_a, MEColor p_b)
    {
        m_unk0xbc = p_a;
        m_unk0xc0 = p_b;
        m_unk0x101 = true;
    }
    // Inlined into CTextBoxControl::FUN_00451880. name guessed
    void SetPosition(float p_x, float p_y)
    {
        m_unk0xac = p_x;
        m_unk0xb0 = p_y;
        m_unk0x101 = true;
    }
    void SetText(CString p_text); // name guessed

    bool m_unk0xa0;             // 0xa0
    bool m_unk0xa1;             // 0xa1
    undefined m_unk0xa2[0x02];  // 0xa2
    MEFont* m_font;             // 0xa4, name guessed: what the text is measured with
    CString m_text;             // 0xa8, name guessed
    float m_unk0xac;            // 0xac, name guessed: where the text is, across
    float m_unk0xb0;            // 0xb0, name guessed: and down
    float m_unk0xb4;            // 0xb4, name guessed: the height of a character?
    float m_unk0xb8;            // 0xb8, name guessed: its width; 0 means as the screen's shape gives
    MEColor m_unk0xbc;          // 0xbc, name guessed: the text's colours
    MEColor m_unk0xc0;          // 0xc0
    float m_unk0xc4;            // 0xc4
    float m_unk0xc8;            // 0xc8, a fifth of the constructor's fourth argument
    undefined4 m_unk0xcc;       // 0xcc
    MEFace m_face;              // 0xd0, name guessed: handed to ME3DAPI::FUN_0047a410
    bool m_unk0x100;            // 0x100, the text is drawn only when set
    bool m_unk0x101;            // 0x101, slot 0x0c calls 0x0048c510 first when set
    undefined m_unk0x102[0x02]; // 0x102
    float m_unk0x104;           // 0x104, name guessed: the width of the text; CTextBoxControl reads it
    undefined4 m_unk0x108;      // 0x108, the constructor clears it
};

// One ring or spot of a lens flare, placed along the line from the light
// through the centre of the screen. Struct and member names guessed.
struct MELensFlarePart { // SIZE 0x10
    // Inline: ReadLensFlare sets a part up in place, while 0x00485580
    // calls this out-of-line copy once.
    // FUNCTION: GRACHTEN 0x00485a30
    MELensFlarePart(float p_position, float p_size, const MEColor& p_color, undefined4 p_unk0x0c)
        : m_position(p_position), m_size(p_size), m_color(p_color), m_unk0x0c(p_unk0x0c)
    {
    }

    float m_position;     // 0x00, name guessed: the game passes -0.95
    float m_size;         // 0x04, name guessed
    MEColor m_color;      // 0x08, name guessed
    long m_unk0x0c;       // 0x0c, saved through WriteParamLong
};

// VTABLE: GRACHTEN 0x004ee7d4
class MELensFlareControl : public MEControl { // SIZE 0xd4
public:
    MELensFlareControl(const MEVector3& p_direction); // p_direction name guessed
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x00485010
    // MELensFlareControl::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00485030
    // MELensFlareControl::~MELensFlareControl

    void VTable0x0c();  // vtable+0x0c, draws the flare when the light is on the screen
    float VTable0x1c(); // vtable+0x1c

    // Fills p_count parts at p_out with p_part; the exe keeps this out of
    // line for the 16-byte element lists (the item list loader's region,
    // 0x00412af0, not decompiled yet) and passes the list as this, which the
    // body never reads. The owner is the game's vector, which this build
    // cannot express; the member is guessed. name guessed
    void FillParts(MELensFlarePart* p_out, unsigned int p_count, const MELensFlarePart& p_part);

    // Copies the parts from p_src up to p_src_end to p_dest; the exe keeps
    // it out of line at 0x00413180. name guessed
    MELensFlarePart* CopyParts(MELensFlarePart* p_src, MELensFlarePart* p_src_end, MELensFlarePart* p_dest);

    void FUN_00485580(); // 0x00485580, the default textures and parts; the constructor ends with it

    std::vector<MERefPtr<MEReferencable> > m_textures; // 0xa0, name guessed: materials, saved through WriteMaterial
    std::vector<MELensFlarePart> m_parts;              // 0xb0, name guessed
    MEVector3 m_direction;                             // 0xc0, name guessed
    float m_unk0xcc;                                   // 0xcc, 1.0 at first
    bool m_unk0xd0;                                    // 0xd0
};

// One part of an MEModel. name guessed
// What a model part points to at 0x10. Class name not known yet.
// Reference counted: MEFace holds it through an MERefPtr (see 0x0047a320).
struct MEModelPartUnk0x10 : public MEReferencable {
    undefined m_unk0x08[0x14]; // 0x08
    bool m_unk0x1c;            // 0x1c, MEFace::Light lights the face only when set
    bool m_unk0x1d;            // 0x1d, MEModel::FUN_00482680 sets it
};

// Its destructor is written out in memodelcontrol.cpp; the compiler's would
// be the same, but nothing in our source uses it yet.
// One entry of the list at 0x3c of MEModelPart. name guessed
struct MEModelPartUnk0x3c { // SIZE 0x34
    // MEModel::LoadFILE builds its entries with it, without a call to
    // METransform's constructor. name guessed
    MEModelPartUnk0x3c(float p_time, const METransform& p_transform) : m_unk0x00(p_time), m_transform(p_transform) {}

    float m_unk0x00;         // 0x00, name guessed: the frame this transform holds from
    METransform m_transform; // 0x04, name guessed
};

class MEModel;
struct MEPickRay;

struct MEModelPart {
    MEModelPart(MEModel* p_model); // name guessed
    ~MEModelPart();

    undefined m_unk0x00;            // 0x00, name guessed: FUN_004992f0 draws the part only when it is set
    MEModel* m_model;               // 0x04, name guessed: the model it is part of
    CString m_unk0x08;              // 0x08, name guessed: the part's name?
    MEFace m_face;                  // 0x0c, name guessed
    std::vector<MEModelPartUnk0x3c> m_unk0x3c; // 0x3c
    MEBoundingBox m_unk0x4c;        // 0x4c, name guessed: the part's box over every transform of the list at 0x3c
    MEBoundingBox m_unk0x74;        // 0x74, name guessed: the box of the vertices as they are
    bool m_unk0x9c;                 // 0x9c, MEModel::FUN_00482680 clears it

    // Returns a CString, so VC6 keeps it out of line; the linker folded it into
    // MEAudioSource::GetName (0x004822a0), which has the same body. name guessed
    CString GetName() { return m_unk0x08; }

    void UpdateBounds(); // 0x00498f30, name guessed: fills the boxes at 0x4c and 0x74
    void FUN_004992f0(); // not decompiled yet; draws the part?
    bool FUN_00499450(); // 0x00499450, name guessed
    METransform GetTransform() const; // name guessed: the list at 0x3c's transform for the model's frame
    bool Pick(const MEPickRay& p_ray, MEPick& p_pick); // 0x00499460, name guessed: the nearest triangle the ray hits
    void Transform(METransform p_matrix); // name guessed: moves the vertices, or else the matrices of the list at 0x3c
};

// The size of the transform list above. The exe keeps it out of line
// (0x00419250, called by the menu's scene builder and by MEModel::Load);
// the holder in memodelpart.cpp keeps the copy in our build. names guessed
// TEMPLATE: GRACHTEN 0x00419250
// std::vector<MEModelPartUnk0x3c,std::allocator<MEModelPartUnk0x3c> >::size

// Its two inserts, its erase and the helpers they call; see the holders in
// memodelpart.cpp. names guessed
// TEMPLATE: GRACHTEN 0x00419040
// ?insert@?$vector@UMEModelPartUnk0x3c@@V?$allocator@UMEModelPartUnk0x3c@@@std@@@std@@QAEPAUMEModelPartUnk0x3c@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x00419280
// ?erase@?$vector@UMEModelPartUnk0x3c@@V?$allocator@UMEModelPartUnk0x3c@@@std@@@std@@QAEPAUMEModelPartUnk0x3c@@PAU3@0@Z

// TEMPLATE: GRACHTEN 0x00419570
// ?insert@?$vector@UMEModelPartUnk0x3c@@V?$allocator@UMEModelPartUnk0x3c@@@std@@@std@@QAEXPAUMEModelPartUnk0x3c@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x004198a0
// ?_Ucopy@?$vector@UMEModelPartUnk0x3c@@V?$allocator@UMEModelPartUnk0x3c@@@std@@@std@@IAEPAUMEModelPartUnk0x3c@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x004198e0
// ?_Ufill@?$vector@UMEModelPartUnk0x3c@@V?$allocator@UMEModelPartUnk0x3c@@@std@@@std@@IAEXPAUMEModelPartUnk0x3c@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00419910
// ?_Construct@std@@YAXPAUMEModelPartUnk0x3c@@ABU2@@Z

// One entry of the lists MEModel keeps at 0x58 (MEModelControl::FUN_0047f530
// picks one per part). name guessed
struct MEModelChoice { // SIZE 0x18
    int m_weight;         // 0x00, name guessed: the running total of the weights up to this entry
    MEVector3 m_position; // 0x04, name guessed
    MEColor m_color;      // 0x10, name guessed
    float m_intensity;    // 0x14, name guessed
};

// A list of weighted entries. name guessed
class MEModelChoiceList { // SIZE 0x10
public:
    MEModelChoice* Pick(); // name guessed: one entry, chosen by the tick count

    std::vector<MEModelChoice> m_choices; // 0x00, name guessed
};

// The choice lists' operator[], out of line in the exe where 0x0047f230
// picks entries; the holder in memodelcontrol.cpp keeps our copy. name guessed
// TEMPLATE: GRACHTEN 0x0047ff50
// ??A?$vector@UMEModelChoice@@V?$allocator@UMEModelChoice@@@std@@@std@@QAEAAUMEModelChoice@@I@Z

// The model behind MEModelControl. Class name not known yet. name guessed
// The RTTI names MEReferencable as its base.
// VTABLE: GRACHTEN 0x004ee700
class MEModel : public MEReferencable {
public:
    MEModel();
    MEModel(const CString& p_file); // p_file name guessed
    // FUNCTION: GRACHTEN 0x00481d30
    // MEModel::`scalar deleting destructor'
    virtual ~MEModel();
    int FUN_00482630();                 // 0x00482630, adds up the parts' triangles
    void FUN_00482680(undefined4 p_unk); // marks every part; the argument is not used
    bool Load(const CString& p_file);    // 0x004826b0, name guessed
    // The two other formats Load knows, by the first four bytes of the file
    // (ME00, FILE). Not decompiled yet. names guessed
    bool LoadME00(const CString& p_file); // 0x004ad040
    bool LoadFILE(const CString& p_file); // 0x004ab070
    void Transform(METransform p_matrix); // name guessed: moves every part
    void FUN_00482300(); // not decompiled yet; LoadFILE calls it last, it updates the parts' bounds and the box
    void FUN_00482420();                 // draws the parts when the bounds are in view
    bool Pick(const MEPickRay& p_ray, MEPick& p_pick); // name guessed: the parts' pick nearest to the ray's start
    MEModelPart* AddPart(); // 0x00482030, name guessed: a new empty part at the end of the list
    MEModelPart* FindPart(const char* p_name); // 0x00482220, name guessed: NULL when no part has that name

    int GetPartCount() { return m_parts.size(); }          // name guessed
    MEModelPart* GetPart(int p_index) { return m_parts[p_index]; } // name guessed

    CString GetName(); // name guessed

    // Returns a CString, so VC6 does not inline it: the floating control's
    // save function has its own copy. name guessed
    CString GetFile();

    bool m_unk0x08;                    // 0x08, FUN_00482420 draws only when set
    undefined m_unk0x09[0x03];         // 0x09
    CString m_name;                    // 0x0c, name guessed
    CString m_unk0x10;                 // 0x10, "Empty" at first like the name
    std::vector<MEModelPart*> m_parts; // 0x14, name guessed
    MEBoundingBox m_box;               // 0x24, name guessed
    int m_frameCount;                  // 0x4c, name guessed
    int m_frame;                       // 0x50, name guessed
    std::vector<MEModelChoiceList> m_choiceLists; // 0x54, name guessed
    MEControlUnk0x50 m_sphereTree;     // 0x64, name guessed: Load reads it from the model's _ST.IFF file
};

template <>
class MERefPtr<MEModel> { // SIZE 0x04
public:
    MERefPtr() : m_ptr(NULL) {}

    MERefPtr(MEModel* p_ptr) : m_ptr(p_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    MERefPtr(const MERefPtr<MEModel>& p_other) : m_ptr(p_other.m_ptr)
    {
        if (m_ptr) {
            m_ptr->AddRef();
        }
    }

    ~MERefPtr() { Clear(); }

    MERefPtr<MEModel>& operator=(const MERefPtr<MEModel>& p_other)
    {
        if (m_ptr != p_other.m_ptr) {
            Clear();
            m_ptr = p_other.m_ptr;
            AddRefHolder(); // name guessed
        }
        return *this;
    }

    MERefPtr<MEModel>& operator=(MEModel* p_ptr)
    {
        if (m_ptr != p_ptr) {
            Clear();
            m_ptr = p_ptr;
            if (m_ptr) {
                m_ptr->AddRef();
            }
        }
        return *this;
    }

    void AddRefHolder(); // name guessed

    MEModel* operator->() const { return m_ptr; }
    operator MEModel*() const { return m_ptr; }

    bool operator==(MEModel* p_ptr) const { return m_ptr == p_ptr; }

    void Clear()
    {
        if (m_ptr) {
            m_ptr->Release();
            m_ptr = NULL;
        }
    }

    MEModel* m_ptr; // 0x00, name guessed
};

template <>
inline void MERefPtr<MEModel>::AddRefHolder()
{
    if (m_ptr) {
        m_ptr->AddRef();
    }
}

extern std::vector<MERefPtr<MEModel> > g_models; // name guessed: every model made so far
MEModel* MEFindModel(const CString& p_file); // name guessed

// MEModel::Load's loader (0x004ad040, not decompiled yet) keeps lists of
// lists of these 0x18-byte records; the exe has the template members for
// both lists out of line. What the six dwords hold is not known. name guessed
struct MEModelLoadUnk0x18 { // SIZE 0x18
    float m_unk0x00;     // 0x00
    MEVector3 m_unk0x04; // 0x04
    float m_unk0x10;     // 0x10
    float m_unk0x14;     // 0x14
};

// The members of the two record lists the loader calls out of line; see the
// holders in memodelloader.cpp.
// LoadME00 shares size() at 0x004aea20 with the video lists (medialog.h).
// Keep the loader's own specialization for when LoadME00 is decompiled.

// TEMPLATE: GRACHTEN 0x004aea50
// ?_Ucopy@?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@std@@IAEPAUMEModelLoadUnk0x18@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x004aea90
// ?_Ufill@?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@std@@IAEXPAUMEModelLoadUnk0x18@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x004aeac0
// ?_Destroy@?$vector@V?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@std@@V?$allocator@V?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@std@@@2@@std@@IAEXPAV?$vector@UMEModelLoadUnk0x18@@V?$allocator@UM35c63bf1

// TEMPLATE: GRACHTEN 0x004aeaf0
// ?_Ucopy@?$vector@V?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@std@@V?$allocator@V?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@std@@@2@@std@@IAEPAV?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEMo5f9336f4

// TEMPLATE: GRACHTEN 0x004aeb30
// ?_Ufill@?$vector@V?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@std@@V?$allocator@V?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@std@@@2@@std@@IAEXPAV?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEM09d5d8ad

// TEMPLATE: GRACHTEN 0x004aeb60
// ?copy@std@@YAPAV?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@1@PAV21@00@Z

// TEMPLATE: GRACHTEN 0x004aed90
// ?copy_backward@std@@YAPAV?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@1@PAV21@00@Z

// TEMPLATE: GRACHTEN 0x004aefc0
// ?_Construct@std@@YAXPAUMEModelLoadUnk0x18@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x004aeff0
// ?_Construct@std@@YAXPAV?$vector@UMEModelLoadUnk0x18@@V?$allocator@UMEModelLoadUnk0x18@@@std@@@1@ABV21@@Z

// VTABLE: GRACHTEN 0x004ee660
class MEModelControl : public MEControl {
public:
    MEModelControl(METransform p_matrix, const char* p_model); // p_model name guessed: the .meo file
    MEModelControl(METransform p_matrix, const MERefPtr<MEModel>& p_model); // leaves m_frame as it is
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0047f150
    // MEModelControl::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00410740
    // MEModelControl::~MEModelControl

    void VTable0x08();                             // vtable+0x08
    void VTable0x0c();                             // vtable+0x0c, draws the model
    MEBoundingBox VTable0x14(); // vtable+0x14, the model's box where the control stands
    int VTable0x18();                              // vtable+0x18
    float VTable0x1c();                            // vtable+0x1c, the distance from the camera
    CString GetName();                             // vtable+0x24
    void VTable0x34(MEControlCallback p_callback); // vtable+0x34
    void VTable0x3c(undefined4 p_unk);             // vtable+0x3c

    void FUN_0047f530(); // updates the point lights
    void SetModel(const char* p_model); // 0x0047f760, name guessed
    void SetModel(MERefPtr<MEModel> p_model); // 0x0047f630, name guessed
    void FUN_0047f230(); // not decompiled yet: makes the point lights of the model's choice lists

    // Returns an MERefPtr, so VC6 does not inline it: the floating control's
    // save function has its own copy. name guessed
    // FUNCTION: GRACHTEN 0x004423e0
    MERefPtr<MEModel> GetModel() { return m_model; }

    MERefPtr<MEModel> m_model;                       // 0xa0, name guessed
    std::vector<MERefPtr<MEReferencable> > m_unk0xa4; // 0xa4
    int m_frame;                                     // 0xb4, name guessed: the frame slot 0x0c draws
};

extern MEWorld* g_world; // name guessed: the world new lights and navigators join

// Their inline destructors call MEWorld.
#include "engine/melight.h"
#include "engine/menavigator.h"

// The insert that push_back expands to, in ReadSphereTree.
// TEMPLATE: GRACHTEN 0x0048f3f0
// std::vector<MEControlUnk0x50,std::allocator<MEControlUnk0x50> >::insert

// Copies one node into the vector, children and all; the insert above calls
// it. The decorated name, because other element types have one too.
// TEMPLATE: GRACHTEN 0x0042c5d0
// ?_Construct@std@@YAXPAUMEControlUnk0x50@@ABU2@@Z

// Helpers already emitted by the control's containers.
// TEMPLATE: GRACHTEN 0x0044d830
// ?_Construct@std@@YAXPAV?$MERefPtr@VMEControl@@@@ABV2@@Z

// The insert and push_back of lists of control references and the helpers
// they call;
// see the holder at the end of game/itemlistsource.cpp. names guessed
// TEMPLATE: GRACHTEN 0x00412ce0
// ?insert@?$vector@V?$MERefPtr@VMEControl@@@@V?$allocator@V?$MERefPtr@VMEControl@@@@@std@@@std@@QAEPAV?$MERefPtr@VMEControl@@@@PAV3@ABV3@@Z

// TEMPLATE: GRACHTEN 0x0042bce0
// ?push_back@?$vector@V?$MERefPtr@VMEControl@@@@V?$allocator@V?$MERefPtr@VMEControl@@@@@std@@@std@@QAEXABV?$MERefPtr@VMEControl@@@@@Z

// The linker shares this one with the other lists of references.
// TEMPLATE: GRACHTEN 0x004778b0
// ?_Destroy@?$vector@V?$MERefPtr@VMEControl@@@@V?$allocator@V?$MERefPtr@VMEControl@@@@@std@@@std@@IAEXPAV?$MERefPtr@VMEControl@@@@0@Z

// TEMPLATE: GRACHTEN 0x004131f0
// ?_Ucopy@?$vector@V?$MERefPtr@VMEControl@@@@V?$allocator@V?$MERefPtr@VMEControl@@@@@std@@@std@@IAEPAV?$MERefPtr@VMEControl@@@@PBV3@0PAV3@@Z

// TEMPLATE: GRACHTEN 0x00486260
// ?_Ufill@?$vector@V?$MERefPtr@VMEControl@@@@V?$allocator@V?$MERefPtr@VMEControl@@@@@std@@@std@@IAEXPAV?$MERefPtr@VMEControl@@@@IABV3@@Z

// TEMPLATE: GRACHTEN 0x00413230
// ?fill@std@@YAXPAV?$MERefPtr@VMEControl@@@@0ABV2@@Z

// TEMPLATE: GRACHTEN 0x00413280
// ?copy_backward@std@@YAPAV?$MERefPtr@VMEControl@@@@PAV2@00@Z

// TEMPLATE: GRACHTEN 0x0047e430
// ?erase@?$vector@PAVMELight@@V?$allocator@PAVMELight@@@std@@@std@@QAEPAPAVMELight@@PAPAV3@@Z

// TEMPLATE: GRACHTEN 0x0047ffc0
// ?_Ucopy@?$vector@UMEControlUnk0x50@@V?$allocator@UMEControlUnk0x50@@@std@@@std@@IAEPAUMEControlUnk0x50@@PBU3@0PAU3@@Z

// The destroy loop of the same node list, kept out of line by the exe; see
// the holder at the end of mecontrol.cpp.
// TEMPLATE: GRACHTEN 0x0042c2c0
// ?_Destroy@?$vector@UMEControlUnk0x50@@V?$allocator@UMEControlUnk0x50@@@std@@@std@@IAEXPAUMEControlUnk0x50@@0@Z

// The copy constructor of the same node list: the level editor's object code
// (0x004284b0) and the physics step (0x004936b0) copy MEControl's m_unk0x50
// through it; see the holder at the end of mecontrol.cpp. names guessed
// TEMPLATE: GRACHTEN 0x0042bba0
// ??0?$vector@UMEControlUnk0x50@@V?$allocator@UMEControlUnk0x50@@@std@@@std@@QAE@ABV01@@Z

// TEMPLATE: GRACHTEN 0x0048a9c0
// ??1?$list@UMEParticle@@V?$allocator@UMEParticle@@@std@@@std@@QAE@XZ

// MEParticleSystem::VTable0x08's push_back calls it out of line.
// TEMPLATE: GRACHTEN 0x0048ab20
// ?_Construct@std@@YAXPAUMEParticle@@ABU2@@Z

// The lens flare reader (ReadLensFlare, 0x00485100, in
// engine/iffids/ids_00484a90.cpp) calls the erase of the part list out of line.
// TEMPLATE: GRACHTEN 0x00486210
// ?erase@?$vector@UMELensFlarePart@@V?$allocator@UMELensFlarePart@@@std@@@std@@QAEPAUMELensFlarePart@@PAU3@0@Z

// The lens flare reader calls this out of line.
// TEMPLATE: GRACHTEN 0x00486290
// ?_Ucopy@?$vector@UMELensFlarePart@@V?$allocator@UMELensFlarePart@@@std@@@std@@IAEPAUMELensFlarePart@@PBU3@0PAU3@@Z

// The same reader calls the fill of the part list out of line too.
// TEMPLATE: GRACHTEN 0x004862e0
// ?_Ufill@?$vector@UMELensFlarePart@@V?$allocator@UMELensFlarePart@@@std@@@std@@IAEXPAUMELensFlarePart@@IABU3@@Z

// The part list's insert, which FUN_00485580's push_back calls thirteen times.
// TEMPLATE: GRACHTEN 0x00486020
// ?insert@?$vector@UMELensFlarePart@@V?$allocator@UMELensFlarePart@@@std@@@std@@QAEPAUMELensFlarePart@@PAU3@ABU3@@Z

// The element copy of the part list's insert (0x00486020). See the holder at
// the end of melensflarecontrol.cpp.
// TEMPLATE: GRACHTEN 0x00486320
// ?_Construct@std@@YAXPAUMELensFlarePart@@ABU2@@Z

// The lens flare reader (0x00485100) clears the texture list and
// MEModelControl::SetModel (0x0047f630) the model control's list through this
// erase of the reference lists, out of line; see the holder at the end of
// melensflarecontrol.cpp. The decorated name, because the one-iterator erase
// (0x0042be80) has one too. name guessed
// TEMPLATE: GRACHTEN 0x00485f80
// ?erase@?$vector@V?$MERefPtr@VMEReferencable@@@@V?$allocator@V?$MERefPtr@VMEReferencable@@@@@std@@@std@@QAEPAV?$MERefPtr@VMEReferencable@@@@PAV3@0@Z

#endif // MECONTROL_H
