/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mecontrol.h"

#include <algorithm>
#include <mbstring.h> // _mbscmp

#include "engine/memath.h"
#include "engine/me3dapi.h"
#include "engine/meutil.h"

DECOMP_SIZE_ASSERT(MESphereTree, 0x20)

// GLOBAL: GRACHTEN 0x00522e6c
ME3DAPI* g_3dAPI; // name guessed: the 3D API in use

// GLOBAL: GRACHTEN 0x00522fa0
bool g_drawSphereTrees; // the tree draw is enabled

// GLOBAL: GRACHTEN 0x00522fa1
bool g_drawLeavesOnly; // the tree draw mode

// name guessed
static inline int CompareControlName(const CString& p_name, const CString& p_controlName)
{
    return _mbscmp((const unsigned char*) (LPCTSTR) p_controlName, (const unsigned char*) (LPCTSTR) p_name);
}
// FUNCTION: GRACHTEN 0x00410610
MEControl* MEControl::FindByName(const CString& p_name)
{
    return CompareControlName(p_name, GetName()) == 0 ? this : NULL;
}

// FUNCTION: GRACHTEN 0x004134b0
MEBoundingBox MEControl::GetBounds()
{
    return MEBoundingBox();
}

// FUNCTION: GRACHTEN 0x004134d0
float MEControl::GetDrawDepth()
{
    return 0.0f;
}

// FUNCTION: GRACHTEN 0x004134e0
bool MEControl::Pick(const MEVector3&, const MEVector3&, MEPick&)
{
    return false;
}

// FUNCTION: GRACHTEN 0x0047dc80
MEControl::MEControl()
    : m_loaded(true), m_visible(true), m_navigator(NULL), m_alive(true), m_velocity(0.0f, 0.0f, 0.0f)
{
}

// FUNCTION: GRACHTEN 0x0047dd70
MEControl::MEControl(const METransform& p_matrix, const MEVector3& p_velocity)
    : m_loaded(true), m_visible(true), m_navigator(NULL), m_alive(true), m_matrix(p_matrix), m_velocity(p_velocity)
{
}

// The light list calls erase, while the second pop_back inlines it.
// Keep the call boundary at erase after forming the iterator. Names guessed.
static inline void RemoveLastLight(std::vector<MELight*>& p_lights)
{
    std::vector<MELight*>::iterator it = p_lights.end() - 1;
#pragma inline_depth(0)
    p_lights.erase(it);
#pragma inline_depth()
}

// FUNCTION: GRACHTEN 0x0047de20
MEControl::~MEControl()
{
    delete m_navigator;
    while (m_ownLights.size()) {
        delete m_ownLights.back();
        m_ownLights.back() = NULL;
        RemoveLastLight(m_ownLights);
    }
    while (m_unk0x30.size()) {
        delete m_unk0x30.back();
        m_unk0x30.back() = NULL;
        m_unk0x30.pop_back();
    }
    for (std::vector<MERefPtr<MEControlObserver> >::iterator it = m_observers.begin(); it != m_observers.end(); it++) {
        (*it)->OnRemoved(this);
    }
}

// FUNCTION: GRACHTEN 0x0047dfc0
void MEControl::SetNavigator(MENavigator* p_navigator)
{
    if (m_navigator && p_navigator != m_navigator) {
        delete m_navigator;
        m_navigator = NULL;
    }
    m_navigator = p_navigator;
}

// The original's linker kept one copy of the vector<T*> helpers for every
// pointer type (annotated as the MEAudioSource ones in engine/audio/meaudio.h).
// FUNCTION: GRACHTEN 0x0047e000
void MEControl::AddOwnLight(MELight* p_light)
{
    if (p_light) {
        m_ownLights.push_back(p_light);
    }
}

// The original's linker kept one copy of vector<MERefPtr<...> >::insert for
// every element type (annotated as the MEControl one, 0x0044d570).
// FUNCTION: GRACHTEN 0x0047e1c0
void MEControl::AddObserver(MEControlObserver* p_observer)
{
    if (p_observer) {
        m_observers.push_back(p_observer);
        p_observer->OnAdded(this);
    }
}

// FUNCTION: GRACHTEN 0x0047e260
bool MEControl::RemoveObserver(MEControlObserver* p_observer)
{
    std::vector<MERefPtr<MEControlObserver> >::iterator it =
        std::find(m_observers.begin(), m_observers.end(), p_observer);
    if (it != m_observers.end()) {
        (*it)->OnRemoved(this);
        m_observers.erase(it);
        return true;
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047e330
void MEControl::ApplyForces(undefined4 p_navigator)
{
    for (std::vector<MERefPtr<MEControlObserver> >::iterator it = m_observers.begin(); it != m_observers.end(); it++) {
        (*it)->Apply(p_navigator);
    }
}

// FUNCTION: GRACHTEN 0x0047e360
void MEControl::Draw()
{
    if (g_drawSphereTrees) {
        g_3dAPI->PushModelTransform();
        g_3dAPI->SetModelTransform(m_matrix);
        MEDrawSphereTree((MESphereTree*) &m_sphereTree, &g_colorWhite, g_drawLeavesOnly);
        g_3dAPI->PopModelTransform();
    }
}

// FUNCTION: GRACHTEN 0x0047e3b0
bool MEControl::Collide(MECollisionTree* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    if (this != p_skip) {
        float radius = m_sphereTree.m_radius;
        // The node holds the bounding sphere and its child nodes.
        if (MEExponent(radius) > -15 && p_ray->Collide((const MECollisionTree*) &m_sphereTree, &m_matrix, p_hit)) {
            if (p_hit) {
                p_hit->m_control = this;
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047e410
bool MEControl::IntersectsLine(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip)
{
    // The base class has no shape to test against; the checks are left over.
    if (this == p_skip) {
        return false;
    }
    float radius = m_sphereTree.m_radius;
    if (MEExponent(radius) <= -15) {
        return false;
    }
    return false;
}

// The exe keeps the destroy loop of the children list out of line
// (0x0042c2c0) and CTorpedoControl::Update (0x00464790) calls it. Without
// this unused call no copy is emitted here. The derived class is only there so
// the protected _Destroy can be named. names guessed
struct CNodeListDestroyHolder : std::vector<MESphereTree> // name guessed
{
    static void Keep(); // name guessed
};

#pragma inline_depth(0)
void CNodeListDestroyHolder::Keep() // name guessed
{
    CNodeListDestroyHolder v;
    if (v.size() == 0) {
        v._Destroy(v.begin(), v.end());
    }
}
#pragma inline_depth()
