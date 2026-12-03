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

// STUB: GRACHTEN 0x0047de20
MEControl::~MEControl()
{
    // TODO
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

// STUB: GRACHTEN 0x0047e000
void MEControl::FUN_0047e000(MELight* p_light)
{
    // TODO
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
        FUN_0048e640(&m_unk0x40, &g_colorWhite, g_unk0x522fa1);
        g_unk0x522e6c->FUN_00479870();
    }
}

// FUNCTION: GRACHTEN 0x0047e3b0
bool MEControl::VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    if (this != p_skip) {
        float radius = m_unk0x4c;
        if (MEExponent(radius) > -15 && p_ray->FUN_0048eed0(&m_unk0x40, &m_matrix, p_hit)) {
            if (p_hit) {
                p_hit->m_control = this;
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047e410
bool MEControl::VTable0x2c(undefined4 p_a, undefined4 p_b, undefined4 p_c, MEControl* p_skip)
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
