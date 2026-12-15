#include "engine/mecontrol.h"

#include <algorithm>
#include <mbstring.h> // _mbscmp

#include "engine/memath.h"
#include "engine/me3dapi.h"
#include "engine/meutil.h"

// GLOBAL: GRACHTEN 0x00522e6c
ME3DAPI* g_unk0x522e6c; // name guessed: the 3D API in use

// GLOBAL: GRACHTEN 0x00522fa0
bool g_unk0x522fa0;

// GLOBAL: GRACHTEN 0x00522fa1
bool g_unk0x522fa1;

// GLOBAL: GRACHTEN 0x00522fa4
MEWorld* g_world;

// FUNCTION: GRACHTEN 0x00410600
void MEControl::VTable0x04()
{
    m_unk0x60 = false;
}

// The compare is _mbscmp, case sensitive. 89%: the original reads the name
// through the pointer GetName hands back, ours from the local.
// FUNCTION: GRACHTEN 0x00410610
MEControl* MEControl::FindByName(const CString& p_name)
{
    CString name = GetName();
    return _mbscmp((const unsigned char*) (LPCTSTR) name, (const unsigned char*) (LPCTSTR) p_name) == 0 ? this : NULL;
}

// Copies the parts from p_src up to p_src_end to p_dest and returns p_dest;
// the exe keeps the loop out of line next to FillParts below. name guessed
// FUNCTION: GRACHTEN 0x00413180
#pragma inline_depth(0)
MELensFlarePart* MELensFlareControl::CopyParts(MELensFlarePart* p_src, MELensFlarePart* p_src_end, MELensFlarePart* p_dest) // name guessed
{
    if (p_src != p_src_end) {
        do {
            std::_Construct(p_dest, *p_src);
            p_src++;
            p_dest++;
        } while (p_src != p_src_end);
    }
    return p_dest;
}
#pragma inline_depth()

// The part list's insert fills its new entries through this, one
// std::_Construct at a time; the caller (0x00412af0, not decompiled yet)
// passes the 16-byte element list as this, which the body never reads. The
// pragma keeps the call a call. name guessed
// FUNCTION: GRACHTEN 0x004131c0
void MELensFlareControl::FillParts(MELensFlarePart* p_out, unsigned int p_count, const MELensFlarePart& p_part)
{
#pragma inline_depth(0)
    while (p_count > 0) {
        std::_Construct(p_out, p_part);
        p_out++;
        p_count--;
    }
#pragma inline_depth()
}

// FUNCTION: GRACHTEN 0x004134b0
MEBoundingBox MEControl::VTable0x14()
{
    return MEBoundingBox();
}

// FUNCTION: GRACHTEN 0x004134d0
float MEControl::VTable0x1c()
{
    return 0.0f;
}

// FUNCTION: GRACHTEN 0x004134e0
bool MEControl::VTable0x28(const MEVector3&, const MEVector3&, MEPick&)
{
    return false;
}

// FUNCTION: GRACHTEN 0x004434b0
CString MEControl::GetName()
{
    return "MEControl";
}

// FUNCTION: GRACHTEN 0x0047dc80
MEControl::MEControl()
    : m_unk0x18(true), m_unk0x19(true), m_navigator(NULL), m_unk0x40(0.0f, 0.0f, 0.0f), m_unk0x4c(0.0f),
      m_unk0x60(true), m_unk0x94(0.0f, 0.0f, 0.0f)
{
}

// 96%: the original pushes esi a few stores earlier.
// FUNCTION: GRACHTEN 0x0047dd70
MEControl::MEControl(const METransform& p_matrix, const MEVector3& p_unk)
    : m_unk0x18(true), m_unk0x19(true), m_navigator(NULL), m_unk0x40(0.0f, 0.0f, 0.0f), m_unk0x4c(0.0f),
      m_unk0x60(true), m_matrix(p_matrix), m_unk0x94(p_unk)
{
}

// 84.21%: the original destroys the observers' MERefPtrs by calling Clear
// (0x0041b700), ours through their scalar deleting destructor; and in the
// second loop it inlines erase but calls std::copy, which ours inlines too.
// pop_back and erase(end() - 1) the other way round score lower.
// FUNCTION: GRACHTEN 0x0047de20
MEControl::~MEControl()
{
    delete m_navigator;
    while (m_ownLights.size()) {
        delete m_ownLights.back();
        m_ownLights.back() = NULL;
        m_ownLights.pop_back();
    }
    while (m_unk0x30.size()) {
        delete m_unk0x30.back();
        m_unk0x30.back() = NULL;
        m_unk0x30.erase(m_unk0x30.end() - 1);
    }
    for (std::vector<MERefPtr<MEControlObserver> >::iterator it = m_unk0x08.begin(); it != m_unk0x08.end(); it++) {
        (*it)->VTable0x0c(this);
    }
}

// FUNCTION: GRACHTEN 0x0047dfc0
void MEControl::VTable0x38(MENavigator* p_navigator)
{
    if (m_navigator && p_navigator != m_navigator) {
        delete m_navigator;
        m_navigator = NULL;
    }
    m_navigator = p_navigator;
}

// 95.88% at most: only the calls differ. The original's linker kept one
// copy of the vector<T*> helpers for every pointer type (annotated as the
// MEAudioSource ones in engine/audio/meaudio.h); ours keeps a copy per type.
// FUNCTION: GRACHTEN 0x0047e000
void MEControl::FUN_0047e000(MELight* p_light)
{
    if (p_light) {
        m_ownLights.push_back(p_light);
    }
}

// 98%: only the call differs. The original's linker kept one copy of
// vector<MERefPtr<...> >::insert for every element type (annotated as the
// MEControl one, 0x0044d570); ours keeps a copy per type.
// FUNCTION: GRACHTEN 0x0047e1c0
void MEControl::AddObserver(MEControlObserver* p_observer)
{
    if (p_observer) {
        m_unk0x08.push_back(p_observer);
        p_observer->VTable0x08(this);
    }
}

// FUNCTION: GRACHTEN 0x0047e260
bool MEControl::RemoveObserver(MEControlObserver* p_observer)
{
    std::vector<MERefPtr<MEControlObserver> >::iterator it =
        std::find(m_unk0x08.begin(), m_unk0x08.end(), p_observer);
    if (it != m_unk0x08.end()) {
        (*it)->VTable0x0c(this);
        m_unk0x08.erase(it);
        return true;
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047e330
void MEControl::VTable0x40(undefined4 p_unk)
{
    for (std::vector<MERefPtr<MEControlObserver> >::iterator it = m_unk0x08.begin(); it != m_unk0x08.end(); it++) {
        (*it)->VTable0x04(p_unk);
    }
}

// FUNCTION: GRACHTEN 0x0047e360
void MEControl::VTable0x0c()
{
    if (g_unk0x522fa0) {
        g_unk0x522e6c->FUN_00479850();
        g_unk0x522e6c->VTable0x18(m_matrix);
        FUN_0048e640((MEControlUnk0x50*) &m_unk0x40, &g_colorWhite, g_unk0x522fa1);
        g_unk0x522e6c->FUN_00479870();
    }
}

// FUNCTION: GRACHTEN 0x0047e3b0
bool MEControl::VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    if (this != p_skip) {
        float radius = m_unk0x4c;
        // The bounding sphere at 0x40 and the vector at 0x50 make one tree node.
        if (MEExponent(radius) > -15 && p_ray->Collide((const MERay*) &m_unk0x40, &m_matrix, p_hit)) {
            if (p_hit) {
                p_hit->m_control = this;
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047e410
bool MEControl::VTable0x2c(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip)
{
    // The base class has no shape to test against; the checks are left over.
    if (this == p_skip) {
        return false;
    }
    float radius = m_unk0x4c;
    if (MEExponent(radius) <= -15) {
        return false;
    }
    return false;
}

// The level editor's object code (0x004284b0) and the physics step
// (0x004936b0) copy vector<MEControlUnk0x50> out of line through its copy
// constructor (0x0042bba0); this unused copy keeps the build emitting that
// constructor until they are decompiled. names guessed
#pragma inline_depth(0)
void FUN_nodeList_copy_holder(const std::vector<MEControlUnk0x50>& p_src) // name guessed
{
    std::vector<MEControlUnk0x50> local = p_src; // name guessed
}
#pragma inline_depth()

// The exe keeps the destroy loop of the children list out of line
// (0x0042c2c0): the level editor's object code (0x004284b0) and
// CTorpedoControl::VTable0x08 (0x00464790) call it and free the buffer
// themselves; those callers are not decompiled yet. The derived class is only
// there so the protected _Destroy can be named. Delete all of it once the
// callers are decompiled. names guessed
struct CNodeListDestroyHolder : std::vector<MEControlUnk0x50> // name guessed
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

// The exe keeps the search of a string for a substring out of line
// (0x0042c230), but nothing in the exe calls it: the linker kept it from the
// STL object the children list's destroy loop (0x0042c2c0) comes from. This
// unused copy keeps the build emitting it so the address can be claimed.
// names guessed
#pragma inline_depth(0)
unsigned int FUN_stringFindHolder(const std::string& p_str, const char* p_sub, // name guessed
    unsigned int p_pos, unsigned int p_n)
{
    return p_str.find(p_sub, p_pos, p_n);
}
#pragma inline_depth()
