#include "objectlist.h"

#include "engine/mereferencable.h" // MEReferencable::ReleaseCount (0x00404530)
#include "aicontroller.h" // CUserController, CRacerAIController
#include "ambientsoundcontrol.h"
#include "boatcontrol.h" // CBoatControl's constructor (0x00430be0)
#include "gameinfo.h" // KeyDefaults: the byte at 0x08 is read from one of these
#include "level.h"
#include "waterarea.h" // the waypoints
#include "unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

#include <math.h>
#include <mbstring.h> // _mbscmp (0x004b6e4a)

// 69.14%: the original keeps -y on the FPU stack for both corners and passes
// x through a float temporary.
// FUNCTION: GRACHTEN 0x00411080
METransform CItemListPoint::GetTransform() const
{
    METransform result;
    result.m_unk0x00[0] = -m_unk0x08.m_y;
    result.m_unk0x00[1] = 0.0f;
    result.m_unk0x00[2] = -m_unk0x08.m_x;
    result.m_unk0x00[4] = 0.0f;
    result.m_unk0x00[5] = 1.0f;
    result.m_unk0x00[6] = 0.0f;
    result.m_unk0x00[8] = m_unk0x08.m_x;
    result.m_unk0x00[9] = 0.0f;
    result.m_unk0x00[10] = -m_unk0x08.m_y;
    result.SetPosition(MEVector3(m_unk0x00.m_x, 0.0f, m_unk0x00.m_y));
    return result;
}

// The constructor of the object at 0x04; its body is not decompiled yet, only
// the CString at 0x00 it starts with and the call SetListSource (0x00403e10)
// and 0x00429cd0 make. name guessed
// STUB: GRACHTEN 0x00411340
CItemListSource::CItemListSource(const char* p_name) : m_unk0x00(p_name)
{
    // TODO
}

// The destructor of the object at 0x04; its body is not decompiled yet.
// STUB: GRACHTEN 0x00411620
CItemListSource::~CItemListSource()
{
    // TODO
}

// True when p_control is one of the controls of the vector at 0x64. name guessed
// FUNCTION: GRACHTEN 0x00411d00
bool CItemListSource::FUN_00411d00(MEControl* p_control)
{
    for (std::vector<MEControl*>::iterator p = m_unk0x64.begin(); p != m_unk0x64.end(); p++) {
        if (*p == p_control) {
            return true;
        }
    }
    return false;
}

// Nothing decompiled calls back() of the vector<CString> at 0x2c of
// CItemListSource yet; its only call sits in the stubbed
// CLevelEditor::VTable0x14. Taking the member's address instantiates the
// out-of-line copy the original obj kept (docs/COMPILER.md). Delete this
// holder once that method is decompiled.
static CString& (std::vector<CString>::*const g_listSourceBack)() =
    &std::vector<CString>::back;

// operator[] of the same vector (0x0042bcc0); the level editor and
// 0x0044f360 call it out of line. Taking its address keeps the
// instantiation in the build. name guessed
static CString& (std::vector<CString>::*const g_listSourceIndex)(size_t) =
    &std::vector<CString>::operator[];
