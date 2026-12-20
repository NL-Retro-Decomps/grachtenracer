#include "fixedcamera.h"
#include "camerautil.h"
#include "engine/memath.h"
#include "engine/metransform.h"
#include "game.h"
#include "objectlist.h"
#include "bridgebounds.h"
#include "canalbounds.h"
#include "unknowns.h"

DECOMP_SIZE_ASSERT(CFixedCamera, 0xb0)
DECOMP_SIZE_ASSERT(CCameraHit, 0x20)
DECOMP_SIZE_ASSERT(MEHit, 0x20)
DECOMP_SIZE_ASSERT(CCameraVector, 0x0c)

// This file's angle constants. What they are for is not known yet.

// GLOBAL: GRACHTEN 0x0052139c
static float g_unk0x52139c = MEDegToRad(60.0f);

// GLOBAL: GRACHTEN 0x00521398
static float g_unk0x521398 = MEDegToRad(30.0f);

// The exe calls the out-of-line copy of MEVector3::operator- (claimed in
// engine/mevector3.h at 0x00440a70) from the camera math around 0x004408e0,
// which is not decompiled yet; this holder keeps the copy in the build until
// then. The copy sits in this file, not in engine/mevector3.cpp: the exe
// keeps it here, between the locale initializer at 0x00440a50 and the cross
// product below, and reccmp pairs that initializer with this file's own.
// Direct call sites in other files inline the operator. Remove it once that
// code is decompiled. name guessed
#pragma inline_depth(0)
MEVector3 FUN_vector_sub_holder(const MEVector3& p_a, const MEVector3& p_b) // name guessed
{
    return p_a - p_b;
}
#pragma inline_depth()

// The cross product, returned by value; CFakeFloatingControl (0x00440540)
// and the function at 0x00494250 call it out of line. It is MEVector3::Cross
// inlined into a free function. name guessed
// FUNCTION: GRACHTEN 0x00440aa0
MEVector3 Cross(const MEVector3& p_a, const MEVector3& p_b) // name guessed
{
    return p_a.Cross(p_b);
}

// FUNCTION: GRACHTEN 0x00440b00
CFixedCamera::CFixedCamera() : MECameraControl(NULL), m_unk0xac(true), m_unk0xad(false)
{
}

// FUNCTION: GRACHTEN 0x00440b30
CString CFixedCamera::GetName()
{
    return "CFixedCamera";
}

// FUNCTION: GRACHTEN 0x00440b80
CFixedCamera::~CFixedCamera()
{
}

// The camera's distances. names guessed

// GLOBAL: GRACHTEN 0x004ed4ec
static const float g_minHeight = 3.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed4f0
static const float g_maxHeight = 10.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed4f4
static const float g_minDistance = 10.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed4f8
static const float g_maxDistance = 50.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed500
static const float g_nearest = 2.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed4fc
static const float g_sightDistance = 60.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed504
static const float g_turnRate = 3.0f; // name guessed

// The level's two collision controls. names guessed
static inline MEControl* GetCanalBounds()
{
    return g_objectList.m_unk0x00->m_unk0x10;
}

static inline MEControl* GetBridgeBounds()
{
    return g_objectList.m_unk0x00->m_unk0x18;
}

// The camera inlines these operations but calls the three-float constructor
// at 0x00413490 for their results. Names guessed.
static inline CCameraVector AxisZOf(const METransform& p_matrix)
{
    return CCameraVector(p_matrix.m_unk0x00[2], p_matrix.m_unk0x00[6], p_matrix.m_unk0x00[10]);
}

static inline CCameraVector PositionOf(const METransform& p_matrix)
{
    return CCameraVector(p_matrix.m_unk0x00[3], p_matrix.m_unk0x00[7], p_matrix.m_unk0x00[11]);
}

static inline CCameraVector CrossOf(const MEVector3& p_a, const MEVector3& p_b)
{
    return CCameraVector(
        p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y,
        p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x
    );
}

static inline CCameraVector Negated(const MEVector3& p_vector)
{
    return CCameraVector(-p_vector.m_x, -p_vector.m_y, -p_vector.m_z);
}

// The original inlines MECameraControl::VTable0x44 but calls its pointer
// assignment (0x00441410). m_unk0xa0 is probably a MERefPtr<MEControl>.
// FUNCTION: GRACHTEN 0x00440b90
void CFixedCamera::VTable0x44(MEControl* p_target)
{
    ((CRefHolder*) &m_unk0xa0)->SetRef(p_target);
    if (!m_unk0xa0) {
        return;
    }

    // Away from the target's heading, level. names guessed
    CCameraVector back = Negated(AxisZOf(m_unk0xa0->m_matrix));
    back.m_y = 0.0f;
    if (IsTiny(back)) {
        back = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        NormalizeView(back);
    }

    MEVector3 target = m_unk0xa0->m_matrix.GetPosition(); // name guessed
    target.m_y = g_minHeight;
    MEVector3 direction = // name guessed
        METransform(MEVector3(MERandomFloat(g_unk0x52139c * 2) - g_unk0x52139c, 0.0f, 0.0f), MEVector3(0.0f, 0.0f, 0.0f))
            .TransformPoint(back);
    float distance = MERandomFloat(g_maxDistance - g_minDistance) + g_minDistance; // name guessed
    float height = MERandomFloat(g_maxHeight - g_minHeight) + g_minHeight;         // name guessed
    MEVector3 eye = distance * direction + target; // name guessed
    eye.m_y = height;

    CCameraHit hit; // name guessed
    if (GetCanalBounds()->VTable0x2c(target, eye, (MEHit*) &hit, NULL)) {
        eye = hit.m_unk0x00;
    }
    if (GetBridgeBounds()->VTable0x2c(target, eye, (MEHit*) &hit, NULL)) {
        eye = hit.m_unk0x00;
    }

    // At least g_nearest from the target, then g_nearest closer. names guessed
    distance = Difference(target, eye).Length();
    if (distance < g_nearest) {
        distance = g_nearest;
    }
    eye = Sum((distance - g_nearest) / distance * Difference(eye, target), target);

    METransform matrix = m_matrix; // name guessed
    matrix.SetPosition(eye);
    m_matrix = matrix;
    m_unk0xac = true;
    VTable0x08();
}

// FUNCTION: GRACHTEN 0x00440f80
void CFixedCamera::VTable0x08()
{
    if (!m_unk0xa0) {
        return;
    }

    // names guessed
    CCameraVector eye = PositionOf(m_matrix);
    CCameraVector target = PositionOf(m_unk0xa0->m_matrix);
    CCameraVector forward = Difference(target, eye);
    if (IsTiny(forward)) {
        forward = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        ScaleToOne(forward);
    }

    // No steeper than g_unk0x521398 downwards.
    if (DotOf(forward, MEVector3(0.0f, -1.0f, 0.0f)) > cos(g_unk0x521398)) {
        forward.m_y = 0.0f;
        if (IsTiny(forward)) {
            forward = MEVector3(0.0f, 0.0f, 1.0f);
        }
        else {
            NormalizeView(forward);
        }
        forward.m_y = -tan(g_unk0x521398);
        NormalizeView(forward);
    }

    CCameraVector side = CrossOf(MEVector3(0.0f, 1.0f, 0.0f), forward); // name guessed
    CCameraVector up = CameraUp(forward, side); // name guessed
    METransform view; // name guessed
    view.m_unk0x00[0] = side.m_x;
    view.m_unk0x00[4] = side.m_y;
    view.m_unk0x00[8] = side.m_z;
    view.m_unk0x00[1] = up.m_x;
    view.m_unk0x00[5] = up.m_y;
    view.m_unk0x00[9] = up.m_z;
    view.m_unk0x00[2] = forward.m_x;
    view.m_unk0x00[6] = forward.m_y;
    view.m_unk0x00[10] = forward.m_z;

    if (m_unk0xac) {
        view.SetPosition(eye);
        m_matrix = view;
        m_unk0xac = false;
    }
    else {
        float time = g_game->m_frameTime * 0.001f; // name guessed
        float t = time * g_turnRate;               // name guessed
        if (t < 0.0f) {
            t = 0.0f;
        }
        else if (t > 1.0f) {
            t = 1.0f;
        }
        view = m_matrix.Interpolate(view, t);
        view.SetPosition(eye);
        m_matrix = view;
    }

    CCameraHit hit; // name guessed: built but not used
    m_unk0xad = !GetCanalBounds()->VTable0x2c(target, eye, NULL, NULL);
    if (m_unk0xad) {
        m_unk0xad = !GetBridgeBounds()->VTable0x2c(target, eye, NULL, NULL);
    }
    if (m_unk0xad) {
        m_unk0xad = (target - eye).Length() < g_sightDistance;
    }
}
