/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MECONTROL_H
#define MECONTROL_H

#pragma warning(disable : 4786) // STL names longer than 255 characters in debug info

#include <afx.h>
#include <list>
#include <map>
#include "library/newxstring.h"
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
    MEHit() : m_point(0.0f, 0.0f, 0.0f), m_normal(0.0f, 0.0f, 0.0f), m_depth(0.0f), m_control(NULL) {}

    MEVector3 m_point;    // 0x00
    MEVector3 m_normal;   // 0x0c
    float m_depth;        // 0x18, CBridgeBounds keeps the hit where it is largest
    MEControl* m_control; // 0x1c
};

// What Pick finds; MEContainerControl keeps the nearest one. names guessed
struct MEPick { // SIZE 0x24
    MEPick() : m_position(0.0f, 0.0f, 0.0f), m_localPosition(0.0f, 0.0f, 0.0f), m_control(0) {}

    CString m_modelName;       // 0x00
    CString m_partName;        // 0x04
    MEVector3 m_position;      // 0x08, where it was hit
    MEVector3 m_localPosition; // 0x14
    undefined4 m_control;      // 0x20
};

// A sphere with smaller spheres inside it, a tree. CBridgeBounds goes down
// it while the spheres touch a span. The class name is a guess.
// It has the same layout as MESphereTree below, and MEControl's
// m_sphereTree is one too: they may be one class.
class MECollisionTree { // SIZE 0x20
public:
    // Whether the tree touches p_other's, p_other's moved by p_matrix. With
    // p_hit it fills in the deepest touch of two leaves. name guessed
    bool Collide(const MECollisionTree* p_other, const METransform* p_matrix, MEHit* p_hit); // 0x0048eed0

    MESphere m_sphere;                       // 0x00, name guessed: CBridgeBounds tests a box this much around the centre
    std::vector<MECollisionTree> m_children; // 0x10, name guessed
};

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
    void UpdateSphere();

    // Six floats rather than an array: a copy moves them one by one (0x00433390).
    float m_minX; // 0x00, name guessed
    float m_maxX; // 0x04, name guessed
    float m_minY; // 0x08, name guessed
    float m_maxY; // 0x0c, name guessed
    float m_minZ; // 0x10, name guessed
    float m_maxZ; // 0x14, name guessed
    MEVector3 m_center; // 0x18, name guessed
    float m_radius;     // 0x24, name guessed
};

// The compiler's copy constructor, called out of line by ReadModel. name guessed
// SYNTHETIC: GRACHTEN 0x0044e9d0
// ??0MEBoundingBox@@QAE@ABV0@@Z

inline MESphere::MESphere(const MEBoundingBox& p_box) : m_center(p_box.m_center), m_radius(p_box.m_radius) {}

// A tree of bounding spheres, each node with its own children: MEControl's
// m_sphereTree. The destructor is the compiler's (0x00429000). name guessed
// ReadSphereTree (0x0048f270) reads all four floats from the SPHR chunk.
// Base class guessed from the four-word copy in operator= (0x0047fd30).
struct MESphereTree : public MESphere { // SIZE 0x20
    void Grow(); // 0x0048eba0, name guessed: makes the sphere hold every child's
    void TransformTree(const METransform& p_transform); // 0x0048edb0, name guessed: transforms this node's and its children's centers
    void Clear(); // 0x0048ee10, name guessed: zeroes the sphere and drops the children

    std::vector<MESphereTree> m_children; // 0x10, name guessed
};

// FUNCTION: GRACHTEN 0x00429000
// MESphereTree::~MESphereTree

// The out-of-line copy of its destructor that vector's _Destroy calls.
// FUNCTION: GRACHTEN 0x00464b20
// MESphereTree::`scalar deleting destructor'

// The compiler's assignment, out of line: it copies the children with the
// vector's assignment, which calls it again for each child.
// FUNCTION: GRACHTEN 0x0047fd30
// MESphereTree::operator=

// The objects MEControl keeps in m_observers; ApplyForces calls their Apply.
// The game only adds MEActuators, which have the same slots: the two may be one
// class. The list holds one reference to each. Class name guessed.
class MEControlObserver : public MEReferencable {
public:
    virtual void Apply(undefined4 p_navigator) = 0;   // vtable+0x04, p_navigator: the MEPhysicsNavigator
    virtual void OnAdded(MEControl* p_control) = 0;   // vtable+0x08, AddObserver calls it once the observer is in the list
    virtual void OnRemoved(MEControl* p_control) = 0; // vtable+0x0c, RemoveObserver calls it before it drops the observer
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

inline void MERefPtr<MEControlObserver>::AddRefHolder()
{
    if (m_ptr) {
        m_ptr->AddRef();
    }
}


// The callback ForEachMaterial passes on to the children. name guessed
struct MEFaceMaterial;
typedef void (*MEControlCallback)(MEFaceMaterial* p_material);

// GLOBAL: GRACHTEN 0x0050a700
// ??_R0?AVMEControl@@@8

// VTABLE: GRACHTEN 0x004ee5c8
// SIZE 0xa0
class MEControl : public MEReferencable {
public:
    // The empty inline slots are shared one-instruction functions.
    MEControl();
    MEControl(const METransform& p_matrix, const MEVector3& p_velocity);
    // FUNCTION: GRACHTEN 0x0047dd50
    // MEControl::`scalar deleting destructor'
    virtual ~MEControl();                                                  // vtable+0x00
    // FUNCTION: GRACHTEN 0x00410600
    virtual void Kill() { m_alive = false; }                        // vtable+0x04
    virtual void Update(); // vtable+0x08, shared empty virtual
    virtual void Draw();   // vtable+0x0c
    virtual void OnHit(const MEHit& p_hit, const MEVector3& p_velocity) {} // vtable+0x10, CBoatControl plays its bump sounds here
    virtual MEBoundingBox GetBounds(); // vtable+0x14, the box around the control; empty here
    // Many classes share this one "return 0", so the linker keeps one copy.
    // FUNCTION: GRACHTEN 0x00408f30
    virtual int GetTriangleCount() { return 0; }                                 // vtable+0x18
    virtual float GetDrawDepth();                         // vtable+0x1c. 0 here, large round numbers in the derived classes
    virtual MEControl* FindByName(const CString& p_name); // vtable+0x20, name guessed
    virtual CString GetName();                            // vtable+0x24, name guessed
    virtual bool Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick); // vtable+0x28, tests the line from p_from to p_to
    virtual bool IntersectsLine(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip); // vtable+0x2c, tests the line from p_from to p_to
    virtual bool Collide(MECollisionTree* p_ray, MEHit* p_hit, MEControl* p_skip); // vtable+0x30, tests the tree against its own
    virtual void ForEachMaterial(MEControlCallback) {}                          // vtable+0x34
    virtual void SetNavigator(MENavigator* p_navigator); // vtable+0x38, replaces the navigator
    virtual void Relight(undefined4) {}                                 // vtable+0x3c
    virtual void ApplyForces(undefined4 p_navigator); // vtable+0x40

    void AddObserver(MEControlObserver* p_observer);    // name guessed
    bool RemoveObserver(MEControlObserver* p_observer); // name guessed: false when it was not there
    void SetVisible(bool p_visible) { m_visible = p_visible; }

    std::vector<MERefPtr<MEControlObserver> > m_observers; // 0x08
    bool m_loaded;                                         // 0x18, MEModelControl::Update only works when it is set
    bool m_visible;                                        // 0x19, MEContainerControl::GetTriangleCount only counts children where it is set
    undefined m_unk0x1a[0x02];                             // 0x1a
    void AddOwnLight(MELight* p_light);
    std::vector<MELight*> GetOwnLights() const; // name guessed: a copy of m_ownLights

    MENavigator* m_navigator;    // 0x1c, name guessed: deleted when another one replaces it
    // The destructor deletes the elements of the next two vectors.
    // MEContainerControl::AddChild attaches each light of a new child.
    std::vector<MELight*> m_ownLights;      // 0x20, name guessed
    // The element types of the next two vectors are not known yet.
    std::vector<MEReferencable*> m_unk0x30; // 0x30
    // The bounding sphere and its child nodes are one tree node. name guessed
    MESphereTree m_sphereTree; // 0x40, the centre, radius and children
    bool m_alive;              // 0x60, cleared by Kill; the container then drops it
    undefined m_unk0x61[0x03]; // 0x61
    // The level editor's frame function inlines these until it runs out of
    // inline budget and calls them after that. names guessed
    // FUNCTION: GRACHTEN 0x0042c900
    void SetMatrix(const METransform& p_matrix) { m_matrix = p_matrix; }
    // FUNCTION: GRACHTEN 0x0042c920
    METransform* GetMatrixPtr() { return &m_matrix; }
    // FUNCTION: GRACHTEN 0x0042c930
    MEVector3* GetVelocityPtr() { return &m_velocity; }

    METransform m_matrix; // 0x64, name guessed: 3 rows of 4; 0x70, 0x80 and 0x90 are the position
    MEVector3 m_velocity; // 0x94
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
    void Update(); // vtable+0x08
    void Draw();   // vtable+0x0c, a camera draws nothing
    // The subclasses' overrides inline this one.
    // FUNCTION: GRACHTEN 0x0041f0a0
    virtual void SetTarget(MEControl* p_target) // vtable+0x44, holds a reference to it
    {
        if (m_target == p_target) {
            return;
        }
        if (m_target) {
            m_target->Release();
            m_target = NULL;
        }
        m_target = p_target;
        if (p_target) {
            p_target->AddRef();
        }
    }
    virtual float GetFieldOfView(); // vtable+0x48
    virtual bool VTable0x4c();      // vtable+0x4c, true; name guessed

    void SetView(); // name guessed: hands the inverted matrix to the 3D API

    // FUNCTION: GRACHTEN 0x0042c940
    MEControl* GetTarget() { return m_target; }
    void SetTakesInput(bool p_takesInput) { m_takesInput = p_takesInput; }

    MEControl* m_target; // 0xa0, the target, released by Update when it is dead
    bool m_takesInput;   // 0xa4
    float m_fieldOfView; // 0xa8, pi / 2 at first
};

// VTABLE: GRACHTEN 0x004ee708
class MELightControl : public MEControl {
public:
    // FUNCTION: GRACHTEN 0x004832d0
    // MELightControl::`scalar deleting destructor'
    MELightControl(MEColor p_color, float p_intensity, const char* p_texture); // p_texture name guessed
    virtual ~MELightControl(); // inline in engine/melightcontrol.cpp only
    void Draw();                          // vtable+0x0c, draws the light's sprite
    virtual MEVector3 GetLightPosition(); // vtable+0x44, the position from the matrix

    MELight* m_light;          // 0xa0, name guessed
    MERefPtr<MEReferencable> m_texture; // 0xa4, name guessed: the sprite the light draws
};

// VTABLE: GRACHTEN 0x004ec9ec
class MEAmbientLightControl : public MELightControl {
public:
    // Inline: CMenuModule::Open builds one with this body.
    MEAmbientLightControl(MEColor p_color, float p_intensity, const char* p_texture);
    CString GetName(); // vtable+0x24
};

// VTABLE: GRACHTEN 0x004ecf14
// The free camera: the mouse turns it, the arrow keys move it (Ctrl: up and
// down instead of forward and back, Shift: slower).
class MEStrafingCamera : public MECameraControl {
public:
    MEStrafingCamera(); // inline in game/leveleditor.cpp
    void Update();     // vtable+0x08, moves it with the keyboard and mouse
    CString GetName(); // vtable+0x24

    float m_yaw;   // 0xac, name guessed
    float m_pitch; // 0xb0, name guessed: kept between -pi / 2 and pi / 2
    float m_roll;  // 0xb4, set to 0 each frame
};

class MEAudioSource;

// VTABLE: GRACHTEN 0x004ecd14
class MEPivotFocusCam : public MECameraControl {
public:
    // FUNCTION: GRACHTEN 0x0041e910
    // MEPivotFocusCam::`scalar deleting destructor'
    MEPivotFocusCam(CThreeDwords p_focus, CThreeDwords p_pivot, float p_distance);
    virtual ~MEPivotFocusCam();
    CString GetName();                                             // vtable+0x24
    void Update();                                                 // vtable+0x08, turns towards the target angles
    virtual void SetFocus(CThreeDwords p_focus, undefined4 p_now); // vtable+0x50, sets the point it looks at
    virtual void SetDistance(float p_distance, bool p_now);        // vtable+0x54
    virtual void SetPivot(CThreeDwords p_pivot, bool p_now);       // vtable+0x58, p_now
    virtual void SetSpeed(float p_speed);                          // vtable+0x5c

    // Works out m_targetAngles from the pivot, the focus and m_targetDistance.
    void UpdateTargetAngles(); // 0x0041eae0

    // True when either angle is more than half a degree away from its target.
    bool IsTurning(); // 0x0041ec80

    // True when the distance is more than 0.01 away from its target.
    bool IsZooming(); // 0x0041ecc0

    CThreeDwords m_focus;        // 0xac, name guessed
    CThreeDwords m_pivot;        // 0xb8, what the camera looks from
    float m_distance;            // 0xc4
    float m_targetDistance;      // 0xc8
    CThreeDwords m_angles;       // 0xcc, SetPivot moves them to m_targetAngles at once or plays the sound
    CThreeDwords m_targetAngles; // 0xd8, set by UpdateTargetAngles
    float m_turnSpeed;           // 0xe4, an angle in radians (the menu reads 10 to 35 degrees)
    float m_speed;               // 0xe8, 0.001 at first
    MEAudioSource* m_turnSound;  // 0xec, deleted by the destructor; the sound of turning
    bool m_arrived;              // 0xf0
};

// VTABLE: GRACHTEN 0x004ee57c
class MEContainerControl : public MEControl {
public:
    MEContainerControl();
    MEContainerControl(const METransform& p_matrix, const MEVector3& p_velocity);
    // FUNCTION: GRACHTEN 0x0047d2a0
    // MEContainerControl::`scalar deleting destructor'
    virtual ~MEContainerControl();
    void Update();                                      // vtable+0x08, updates the children and drops the dead ones
    void Draw();                                        // vtable+0x0c
    int GetTriangleCount();                             // vtable+0x18
    MEControl* FindByName(const CString& p_name);       // vtable+0x20
    CString GetName();                                  // vtable+0x24
    bool Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick); // vtable+0x28, the children's pick nearest to p_from
    bool IntersectsLine(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip); // vtable+0x2c, asks the children in turn
    bool Collide(MECollisionTree* p_ray, MEHit* p_hit, MEControl* p_skip); // vtable+0x30, asks the children in turn
    void ForEachMaterial(MEControlCallback p_callback); // vtable+0x34
    void Relight(undefined4 p_unused);                  // vtable+0x3c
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
    void Update();                    // vtable+0x08, updates the navigators, the children and the lights
    void Draw();                      // vtable+0x0c
    CString GetName();                // vtable+0x24
    virtual void SetFog(MEFog p_fog); // vtable+0x48, MEWorld's own slot: the game module calls it through the vtable

    MEFog GetFog() { return m_fog; }

    void AddLight(MELight* p_light);                // name guessed
    bool RemoveLight(MELight* p_light);             // name guessed: false when it was not there
    void AddNavigator(MENavigator* p_navigator);    // name guessed
    bool RemoveNavigator(MENavigator* p_navigator); // name guessed: false when it was not there

    MEFog m_fog;   // 0xb0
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

    float GetDrawDepth(); // vtable+0x1c, the distance from the camera
    CString GetName();    // vtable+0x24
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

    float GetDrawDepth(); // vtable+0x1c
    CString GetName();    // vtable+0x24

    MEVector3 GetLightPosition(); // vtable+0x44, a point far away against the direction, seen from the camera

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

    void Draw();          // vtable+0x0c, draws the box around the camera
    float GetDrawDepth(); // vtable+0x1c
    CString GetName();    // vtable+0x24

    int m_faceCount;    // 0xa0, name guessed
    MEFace m_faces[6];  // 0xa4, name guessed; the count of 6 is a guess
};

// One particle. Struct name guessed.
struct MEParticle { // SIZE 0x54
    // The emitter (MEParticleSystem::Update) zeroes the first seven values
    // and builds the three colours with their out-of-line constructor.
    MEParticle() : m_life(0.0f), m_position(0.0f, 0.0f, 0.0f), m_velocity(0.0f, 0.0f, 0.0f) {}
    bool Update(float p_time, const MEVector3& p_gravity); // 0x00488df0, name guessed: false once it has died

    float m_life;         // 0x00, name guessed: seconds left
    MEVector3 m_position; // 0x04
    MEVector3 m_velocity; // 0x10
    float m_angle;        // 0x1c
    float m_spinSpeed;    // 0x20, how fast the angle changes
    float m_frame;        // 0x24
    float m_frameSpeed;   // 0x28, how fast the frame changes
    float m_sizePhase;    // 0x2c
    float m_sizeSpeed;    // 0x30, how fast the size phase changes
    float m_sizes[3];     // 0x34, name guessed: at the start, halfway and at the end; _Construct copies it as an array
    float m_colorPhase;   // 0x40
    float m_colorSpeed;   // 0x44, how fast the colour phase changes
    MEColor m_colors[3];  // 0x48, name guessed: at the start, halfway and at the end
};

// VTABLE: GRACHTEN 0x004ee920
class MEParticleSystem : public MEControl {
public:
    MEParticleSystem(const METransform& p_matrix, const MEVector3& p_velocity);
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x00489190
    // MEParticleSystem::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x004891b0
    // MEParticleSystem::~MEParticleSystem

    void Update();        // vtable+0x08, moves the particles and lets new ones out
    void Draw();          // vtable+0x0c, draws the particles
    CString GetName();    // vtable+0x24
    float GetDrawDepth(); // vtable+0x1c, a large negative number

    void SetDefaults(); // the defaults; the constructor ends with it

    MEFace m_face;                     // 0xa0, name guessed
    std::list<MEParticle> m_particles; // 0xd0, name guessed
    long m_columns;                    // 0xdc, 1 at first; the TEXF chunk
    long m_rows;                       // 0xe0, 1 at first; the TEXF chunk
    bool m_dies;                       // 0xe4
    float m_timeLeft;                  // 0xe8, -1 at first
    float m_remainder;                 // 0xec, the part of a particle still to let out
    float m_rate;                      // 0xf0, 100 by default
    float m_minSpread;                 // 0xf4, pi / 16 by default
    float m_maxSpread;                 // 0xf8, pi / 16 by default
    float m_planeWidth;                // 0xfc
    float m_planeDepth;                // 0x100
    float m_minLife;                   // 0x104
    float m_maxLife;                   // 0x108
    float m_minSpeed;                  // 0x10c
    float m_maxSpeed;                  // 0x110
    MEVector3 m_startVelocity;         // 0x114, zero at first
    MEVector3 m_gravity;               // 0x120, name guessed: (0, -9.81, 0) by default
    bool m_streaks;                    // 0x12c
    undefined m_unk0x12d[0x03];        // 0x12d
    float m_streakTime;                // 0x130
    bool m_rotates;                    // 0x134
    undefined m_unk0x135[0x03];        // 0x135
    float m_minSpin;                   // 0x138, the RSPD chunk
    float m_maxSpin;                   // 0x13c, the RSPD chunk
    bool m_animated;                   // 0x140
    bool m_hasFrameSpeed;              // 0x141, the ANIT chunk
    undefined m_unk0x142[0x02];        // 0x142
    float m_minFrameSpeed;             // 0x144, the ANIT chunk
    float m_maxFrameSpeed;             // 0x148, the ANIT chunk
    float m_minStartSize;              // 0x14c, the SSZE chunk
    float m_maxStartSize;              // 0x150, the SSZE chunk
    float m_minMidSize;                // 0x154
    float m_maxMidSize;                // 0x158
    float m_minEndSize;                // 0x15c
    float m_maxEndSize;                // 0x160
    bool m_hasMidSize;                 // 0x164
    undefined m_unk0x165[0x03];        // 0x165
    float m_minMidSizeTime;            // 0x168
    float m_maxMidSizeTime;            // 0x16c
    MEColor m_startColor;              // 0x170, white by default
    MEColor m_startColor2;             // 0x174, white by default
    MEColor m_midColor;                // 0x178, red by default
    MEColor m_midColor2;               // 0x17c, green by default
    MEColor m_endColor;                // 0x180, black by default
    MEColor m_endColor2;               // 0x184, black by default
    bool m_hasMidColor;                // 0x188
    undefined m_unk0x189[0x03];        // 0x189
    float m_minMidColorTime;           // 0x18c
    float m_maxMidColorTime;           // 0x190
};

// Makes a particle system at p_matrix and reads its settings from p_file, a PTCL
// chunk; the explosions and splashes come from here. name guessed
MEParticleSystem* MECreateEffect(const METransform& p_matrix, CThreeDwords p_offset, const char* p_file); // 0x0048a500

class MEIFFReader;
class MEIFFOStream;
class MEIFFReadChunk;
class MEIffID;

// The reader of its MCOL chunks, in engine/meparticlesystem.cpp; the one of
// its ECOL chunks (0x0048aa10) is only used in that file.
void ReadMcolChunk(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, const MEIffID* p_id, // name guessed
    bool* p_flag, MEColor* p_color, MEColor* p_color2, float* p_value, float* p_value2);
// A colour as four bytes, in engine/iffids/ids_004751f0.cpp. name guessed
void ReadIffColor(MEIFFReader& p_reader, MEColor* p_color); // 0x00477e90


// VTABLE: GRACHTEN 0x004ee968
class MEBackground : public MEControl {
public:
    MEBackground(MEColor p_color, const char* p_texture); // names guessed
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0048b020
    // MEBackground::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x0048b040
    // MEBackground::~MEBackground

    void Draw();          // vtable+0x0c, draws the background over the whole screen
    float GetDrawDepth(); // vtable+0x1c
    CString GetName();    // vtable+0x24

    MEColor m_color;                     // 0xa0, name guessed
    MERefPtr<MEReferencable> m_texture;  // 0xa4, name guessed: the constructor loads it; its address goes to 0x00498250
};

// The size of one texel of a font's bitmap, 1 / its width and height (MEFont::Load).
// The exe copies it with its own copy constructor: MEFont's copy constructor
// has a second inline site after the string, which leaves the pair's copy too
// little budget to inline the string's assign (0x0042c020). An out of line
// 8-byte copy constructor of this shape is at 0x0043ad50. Name and type guessed.
struct MEFontTexel { // SIZE 0x08
    MEFontTexel() : m_x(0.0f), m_y(0.0f) {}
    MEFontTexel(const MEFontTexel& p_other) : m_x(p_other.m_x), m_y(p_other.m_y) {}
    float m_x;
    float m_y;
};

struct MEFont; // engine/mefont.h, which only metextcontrol.cpp needs

// VTABLE: GRACHTEN 0x004eea10
// SIZE 0x10c
class METextControl : public MEControl {
public:
    // Loads the font's bitmap, with "_ALPHA.BMP" for its alpha, as the
    // face's texture. names guessed
    METextControl(
        float p_x,
        float p_y,
        float p_charWidth,
        float p_charHeight,
        float p_charSpacing,
        CString p_text,
        MEColor p_color,
        const char* p_font, // name guessed: the font's bitmap
        bool p_proportional,
        bool p_kerning,
        undefined4 p_alignment
    );
    // FUNCTION: GRACHTEN 0x0048c420
    // METextControl::`scalar deleting destructor'
    virtual ~METextControl();
    void Draw();          // vtable+0x0c, draws the text
    float GetDrawDepth(); // vtable+0x1c, a large negative number
    CString GetName();    // vtable+0x24

    void Layout(); // lays the text out into the face's buffers
    // Inlined into CTextBoxControl::PlaceTexts. name guessed
    void SetColors(MEColor p_a, MEColor p_b)
    {
        m_topColor = p_a;
        m_bottomColor = p_b;
        m_changed = true;
    }
    // Inlined into CTextBoxControl::PlaceTexts. name guessed
    void SetPosition(float p_x, float p_y)
    {
        m_x = p_x;
        m_y = p_y;
        m_changed = true;
    }
    void SetText(CString p_text); // name guessed

    bool m_proportional;        // 0xa0
    bool m_kerning;             // 0xa1
    undefined m_unk0xa2[0x02];  // 0xa2
    MEFont* m_font;             // 0xa4, name guessed: what the text is measured with
    CString m_text;             // 0xa8, name guessed
    float m_x;                  // 0xac, where the text is, across
    float m_y;                  // 0xb0, and down
    float m_charWidth;          // 0xb4, the height of a character?
    float m_charHeight;         // 0xb8, its width; 0 means as the screen's shape gives
    MEColor m_topColor;         // 0xbc, the text's colours
    MEColor m_bottomColor;      // 0xc0
    float m_charSpacing;        // 0xc4
    float m_lineSpacing;        // 0xc8, a fifth of the constructor's fourth argument
    undefined4 m_alignment;     // 0xcc
    MEFace m_face;              // 0xd0, name guessed: handed to ME3DAPI::DrawFaceNow
    bool m_hasLayout;           // 0x100, the text is drawn only when set
    bool m_changed;             // 0x101, slot 0x0c calls 0x0048c510 first when set
    undefined m_unk0x102[0x02]; // 0x102
    float m_width;              // 0x104, the width of the text; CTextBoxControl reads it
    float m_height;             // 0x108, the height of the text; the constructor clears it
};

// One ring or spot of a lens flare, placed along the line from the light
// through the centre of the screen. Struct and member names guessed.
struct MELensFlarePart { // SIZE 0x10
    // Inline: ReadLensFlare sets a part up in place, while 0x00485580
    // calls this out-of-line copy once.
    // FUNCTION: GRACHTEN 0x00485a30
    MELensFlarePart(float p_position, float p_size, const MEColor& p_color, undefined4 p_textureIndex)
        : m_position(p_position), m_size(p_size), m_color(p_color), m_textureIndex(p_textureIndex)
    {
    }

    float m_position;    // 0x00, the game passes -0.95
    float m_size;        // 0x04, name guessed
    MEColor m_color;     // 0x08, name guessed
    long m_textureIndex; // 0x0c, saved through WriteIffInt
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

    void Draw();          // vtable+0x0c, draws the flare when the light is on the screen
    float GetDrawDepth(); // vtable+0x1c

    void SetDefaults(); // 0x00485580, the default textures and parts; the constructor ends with it

    std::vector<MERefPtr<MEReferencable> > m_textures; // 0xa0, name guessed: materials, saved through WriteMaterial
    std::vector<MELensFlarePart> m_parts;              // 0xb0, name guessed
    MEVector3 m_direction;                             // 0xc0, name guessed
    float m_brightness;                                // 0xcc, 1.0 at first
    bool m_canBeHidden;                                // 0xd0
};

// The item list reads and writes this control through the lens flare IFF
// functions in ids_00484a90.cpp. names guessed
void ReadLensFlare(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MELensFlareControl* p_flare); // 0x00485100
void WriteLensFlare(MEIFFOStream& p_writer, MELensFlareControl* p_flare); // 0x004854a0

// One part of an MEModel. name guessed
// Reference counted: MEFace holds it through an MERefPtr (see 0x0047a320).
// A face's material: the first part of MEMaterial, as a type of its own that
// needs no mematerial.h.
struct MEFaceMaterial : public MEReferencable {
    undefined m_unk0x08[0x14]; // 0x08
    bool m_lighten;            // 0x1c
    bool m_lightOnce;          // 0x1d
};

// Its destructor is written out in memodelcontrol.cpp; the compiler's would
// be the same, but nothing in our source uses it yet.
// Where a model part is from one frame on. Struct name guessed.
struct MEModelPartFrame { // SIZE 0x34
    // MEModel::LoadFILE builds its entries with it, without a call to
    // METransform's constructor. name guessed
    MEModelPartFrame(float p_time, const METransform& p_transform) : m_frame(p_time), m_transform(p_transform) {}

    float m_frame;           // 0x00, the frame this transform holds from
    METransform m_transform; // 0x04, name guessed
};

class MEModel;
struct MEPickRay;

struct MEModelPart {
    MEModelPart(MEModel* p_model); // name guessed
    ~MEModelPart();

    undefined m_visible;                    // 0x00, Draw draws the part only when it is set
    MEModel* m_model;                       // 0x04, name guessed: the model it is part of
    CString m_name;                         // 0x08, the part's name?
    MEFace m_face;                          // 0x0c, name guessed
    std::vector<MEModelPartFrame> m_frames; // 0x3c
    MEBoundingBox m_box;                    // 0x4c, the part's box over every transform of m_frames
    MEBoundingBox m_vertexBox;              // 0x74, the box of the vertices as they are
    bool m_lit;                             // 0x9c, MEModel::Relight clears it

    // Returns a CString, so VC6 keeps it out of line; the linker folded it into
    // MEAudioSource::GetName (0x004822a0), which has the same body. name guessed
    CString GetName() { return m_name; }

    void UpdateBounds(); // 0x00498f30, name guessed: fills m_box and m_vertexBox
    void Draw(); // draws the part if enabled and its bounding sphere is in view
    bool FUN_00499450(); // 0x00499450, name guessed
    METransform GetTransform() const; // name guessed: the transform of m_frames for the model's frame
    bool Pick(const MEPickRay& p_ray, MEPick& p_pick); // 0x00499460, name guessed: the nearest triangle the ray hits
    void Transform(METransform p_matrix); // name guessed: moves the vertices, or else the matrices of m_frames
};

// The size of the transform list above. The exe keeps it out of line
// (0x00419250, called by the menu's scene builder and by MEModel::Load).
// names guessed
// TEMPLATE: GRACHTEN 0x00419250
// std::vector<MEModelPartFrame,std::allocator<MEModelPartFrame> >::size

// Its two inserts, its erase and the helpers they call. names guessed
// TEMPLATE: GRACHTEN 0x00419040
// ?insert@?$vector@UMEModelPartFrame@@V?$allocator@UMEModelPartFrame@@@std@@@std@@QAEPAUMEModelPartFrame@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x00419280
// ?erase@?$vector@UMEModelPartFrame@@V?$allocator@UMEModelPartFrame@@@std@@@std@@QAEPAUMEModelPartFrame@@PAU3@0@Z

// TEMPLATE: GRACHTEN 0x00419570
// ?insert@?$vector@UMEModelPartFrame@@V?$allocator@UMEModelPartFrame@@@std@@@std@@QAEXPAUMEModelPartFrame@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x004198a0
// ?_Ucopy@?$vector@UMEModelPartFrame@@V?$allocator@UMEModelPartFrame@@@std@@@std@@IAEPAUMEModelPartFrame@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x004198e0
// ?_Ufill@?$vector@UMEModelPartFrame@@V?$allocator@UMEModelPartFrame@@@std@@@std@@IAEXPAUMEModelPartFrame@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x00419910
// ?_Construct@std@@YAXPAUMEModelPartFrame@@ABU2@@Z

// One entry of MEModel's m_choiceLists (MEModelControl::UpdateLights
// picks one per part). name guessed
struct MEModelChoice { // SIZE 0x18
    // MEModel::LoadME00 shows the position starting at zero. name guessed
    MEModelChoice() : m_position(0.0f, 0.0f, 0.0f) {}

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

// The choice lists' operator[], out of line where 0x0047f230 picks the first
// entry of each list. name guessed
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
    int GetTriangleCount(); // 0x00482630, adds up the parts' triangles
    void Relight(undefined4 p_unused); // marks every part; the argument is not used
    bool Load(const CString& p_file);    // 0x004826b0, name guessed
    // The two other formats Load knows, by the first four bytes of the file
    // (ME00, FILE). names guessed
    bool LoadME00(const CString& p_file); // 0x004ad040
    bool LoadFILE(const CString& p_file); // 0x004ab070
    void Transform(METransform p_matrix); // name guessed: moves every part
    bool UpdateBounds(); // LoadFILE calls it last, it updates the parts' bounds and the box
    void Draw();                 // draws the parts when the bounds are in view
    bool Pick(const MEPickRay& p_ray, MEPick& p_pick); // name guessed: the parts' pick nearest to the ray's start
    MEModelPart* AddPart(); // 0x00482030, name guessed: a new empty part at the end of the list
    MEModelPart* FindPart(const char* p_name); // 0x00482220, name guessed: NULL when no part has that name

    int GetPartCount() { return m_parts.size(); }          // name guessed
    MEModelPart* GetPart(int p_index) { return m_parts[p_index]; } // name guessed

    CString GetName(); // name guessed

    // Returns a CString, so VC6 does not inline it: the floating control's
    // save function has its own copy. name guessed
    CString GetFile();

    bool m_loaded;                                // 0x08, Draw draws only when set
    undefined m_unk0x09[0x03];                    // 0x09
    CString m_name;                               // 0x0c
    CString m_file;                               // 0x10, "Empty" at first like the name
    std::vector<MEModelPart*> m_parts;            // 0x14, name guessed
    MEBoundingBox m_box;                          // 0x24
    int m_frameCount;                             // 0x4c, name guessed
    int m_frame;                                  // 0x50
    std::vector<MEModelChoiceList> m_choiceLists; // 0x54, name guessed
    MESphereTree m_sphereTree;                    // 0x64, Load reads it from the model's _ST.IFF file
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

inline void MERefPtr<MEModel>::AddRefHolder()
{
    if (m_ptr) {
        m_ptr->AddRef();
    }
}

class CModelList; // name guessed: the model list, defined in memodellist.h
MEModel* MEFindModel(const CString& p_file); // name guessed

// The members of the choice lists MEModel::LoadME00 calls out of line.
// LoadME00 shares size() at 0x004aea20 with the video lists (medialog.h).

// TEMPLATE: GRACHTEN 0x004aea50
// ?_Ucopy@?$vector@UMEModelChoice@@V?$allocator@UMEModelChoice@@@std@@@std@@IAEPAUMEModelChoice@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x004aea90
// ?_Ufill@?$vector@UMEModelChoice@@V?$allocator@UMEModelChoice@@@std@@@std@@IAEXPAUMEModelChoice@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x004aeac0
// ?_Destroy@?$vector@VMEModelChoiceList@@V?$allocator@VMEModelChoiceList@@@std@@@std@@IAEXPAVMEModelChoiceList@@0@Z

// TEMPLATE: GRACHTEN 0x004aeaf0
// ?_Ucopy@?$vector@VMEModelChoiceList@@V?$allocator@VMEModelChoiceList@@@std@@@std@@IAEPAVMEModelChoiceList@@PBV3@0PAV3@@Z

// TEMPLATE: GRACHTEN 0x004aeb30
// ?_Ufill@?$vector@VMEModelChoiceList@@V?$allocator@VMEModelChoiceList@@@std@@@std@@IAEXPAVMEModelChoiceList@@IABV3@@Z

// TEMPLATE: GRACHTEN 0x004aeb60
// ?fill@std@@YAXPAVMEModelChoiceList@@0ABV2@@Z

// TEMPLATE: GRACHTEN 0x004aed90
// ?copy_backward@std@@YAPAVMEModelChoiceList@@PAV2@00@Z

// TEMPLATE: GRACHTEN 0x004aefc0
// ?_Construct@std@@YAXPAUMEModelChoice@@ABU2@@Z

// TEMPLATE: GRACHTEN 0x004aeff0
// ?_Construct@std@@YAXPAVMEModelChoiceList@@ABV2@@Z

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

    void Update();                                      // vtable+0x08
    void Draw();                                        // vtable+0x0c, draws the model
    MEBoundingBox GetBounds();                          // vtable+0x14, the model's box where the control stands
    int GetTriangleCount();                             // vtable+0x18
    float GetDrawDepth();                               // vtable+0x1c, the distance from the camera
    CString GetName();                                  // vtable+0x24
    bool Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick); // vtable+0x28, picks the model
    void ForEachMaterial(MEControlCallback p_callback); // vtable+0x34
    void Relight(undefined4 p_unused);                  // vtable+0x3c

    void UpdateLights(); // updates the point lights
    void SetModel(const char* p_model); // 0x0047f760, name guessed
    void SetModel(MERefPtr<MEModel> p_model); // 0x0047f630, name guessed
    void MakeLights(); // makes the point lights of the model's choice lists

    // Returns an MERefPtr, so VC6 does not inline it: the floating control's
    // save function has its own copy. name guessed
    // FUNCTION: GRACHTEN 0x004423e0
    MERefPtr<MEModel> GetModel() { return m_model; }

    MERefPtr<MEModel> m_model;                            // 0xa0, name guessed
    std::vector<MERefPtr<MEReferencable> > m_pointLights; // 0xa4
    int m_frame;                                          // 0xb4, the frame slot 0x0c draws
};

extern MEWorld* g_world; // name guessed: the world new lights and navigators join

// Releases the current world on exit (currentworld.cpp).
// TEMPLATE: GRACHTEN 0x0047e4b0
// $E42

// Their inline destructors call MEWorld.
#include "engine/melight.h"
#include "engine/menavigator.h"

// The insert that push_back expands to, in ReadSphereTree.
// TEMPLATE: GRACHTEN 0x0048f3f0
// std::vector<MESphereTree,std::allocator<MESphereTree> >::insert

// The node's operator= assigns its children with it.
// TEMPLATE: GRACHTEN 0x0047fb40
// std::vector<MESphereTree,std::allocator<MESphereTree> >::operator=

// Copies one node into the vector, children and all; the insert above calls
// it. The decorated name, because other element types have one too.
// TEMPLATE: GRACHTEN 0x0042c5d0
// ?_Construct@std@@YAXPAUMESphereTree@@ABU2@@Z

// Helpers already emitted by the control's containers.
// TEMPLATE: GRACHTEN 0x0044d830
// ?_Construct@std@@YAXPAV?$MERefPtr@VMEControl@@@@ABV2@@Z

// The insert and push_back of lists of control references and the helpers
// they call;
// names guessed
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
// ?_Ucopy@?$vector@UMESphereTree@@V?$allocator@UMESphereTree@@@std@@@std@@IAEPAUMESphereTree@@PBU3@0PAU3@@Z

// The destroy loop of the same node list, kept out of line by the exe; see
// CNodeListDestroyHolder in mecontrol.cpp.
// TEMPLATE: GRACHTEN 0x0042c2c0
// ?_Destroy@?$vector@UMESphereTree@@V?$allocator@UMESphereTree@@@std@@@std@@IAEXPAUMESphereTree@@0@Z

// The copy constructor of the same node list: the level editor's object code
// (0x004284b0) and the physics step (0x004936b0) copy MEControl's
// m_sphereTree.m_children
// through it. names guessed
// TEMPLATE: GRACHTEN 0x0042bba0
// ??0?$vector@UMESphereTree@@V?$allocator@UMESphereTree@@@std@@@std@@QAE@ABV01@@Z

// TEMPLATE: GRACHTEN 0x0048a9c0
// ??1?$list@UMEParticle@@V?$allocator@UMEParticle@@@std@@@std@@QAE@XZ

// MEParticleSystem::Update's push_back calls it out of line.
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

// The part list's insert, which SetDefaults's push_back calls thirteen times.
// TEMPLATE: GRACHTEN 0x00486020
// ?insert@?$vector@UMELensFlarePart@@V?$allocator@UMELensFlarePart@@@std@@@std@@QAEPAUMELensFlarePart@@PAU3@ABU3@@Z

// The element copy of the part list's insert (0x00486020).
// TEMPLATE: GRACHTEN 0x00486320
// ?_Construct@std@@YAXPAUMELensFlarePart@@ABU2@@Z

// The lens flare reader (0x00485100) clears the texture list and
// MEModelControl::SetModel (0x0047f630) the model control's list through this
// two-iterator erase. The one-iterator erase (0x0042be80) has its own
// decorated name. name guessed
// TEMPLATE: GRACHTEN 0x00485f80
// ?erase@?$vector@V?$MERefPtr@VMEReferencable@@@@V?$allocator@V?$MERefPtr@VMEReferencable@@@@@std@@@std@@QAEPAV?$MERefPtr@VMEReferencable@@@@PAV3@0@Z

#endif // MECONTROL_H
