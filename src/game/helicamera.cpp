#include "helicamera.h"
#include "engine/memath.h"
#include "unknowns.h" // CRefHolder (0x00403f20)

// This file's angle constants. What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005215bc
static float g_unk0x5215bc = MEDegToRad(30.0f);

// The 15.0 the camera flies at and multiplies the target's matrix with; the
// exe keeps two named copies, one for the height and one for the factors.
// name guessed
// GLOBAL: GRACHTEN 0x004ed5b8
static const float g_unk0x4ed5b8 = 15.0f;
// GLOBAL: GRACHTEN 0x004ed5bc
static const float g_unk0x4ed5bc = 15.0f;

DECOMP_SIZE_ASSERT(CHeliCamera, 0xbc)

// FUNCTION: GRACHTEN 0x00442410
CHeliCamera::CHeliCamera() : MECameraControl(NULL), m_unk0xac(0.0f, 0.0f, 0.0f), m_unk0xb8(true)
{
}

// FUNCTION: GRACHTEN 0x00442450
CString CHeliCamera::GetName()
{
    return "CHeliCamera";
}

// FUNCTION: GRACHTEN 0x004424a0
CHeliCamera::~CHeliCamera()
{
}

// The reference swap below goes through the out-of-line MERefPtr::Clear
// (0x0041b700) and CRefHolder::AddRefHolder (0x00403f20), as in objectlist.cpp's
// DropEntries; the pragma keeps Clear a call and lets the rest inline. names guessed
#pragma inline_depth(0)
// FUNCTION: GRACHTEN 0x004424b0
void CHeliCamera::VTable0x44(MEControl* p_target) // name guessed
{
    if (m_unk0xa0 != p_target) {
        ((MERefPtr<MEReferencable>*)&m_unk0xa0)->Clear();
        ((CRefHolder*)&m_unk0xa0)->m_unk0x00 = p_target;
        ((CRefHolder*)&m_unk0xa0)->AddRefHolder();
    }
#pragma inline_depth()
    if (!m_unk0xa0) {
        return;
    }

    // Above the target, at g_unk0x4ed5b8 high. names guessed
    METransform matrix = m_unk0xa0->m_matrix; // name guessed
    MEVector3 eye = MEVector3(matrix.m_unk0x00[3], 0.0f, matrix.m_unk0x00[11])
        + MEVector3(matrix.m_unk0x00[2], 0.0f, matrix.m_unk0x00[10]) * g_unk0x4ed5bc; // name guessed
    eye.m_y = g_unk0x4ed5b8; // name guessed
    matrix.SetPosition(eye);
    m_matrix = matrix;
    m_unk0xac = MEVector3(0.0f, 0.0f, 0.0f);
    m_unk0xb8 = true;
    VTable0x08();
}
