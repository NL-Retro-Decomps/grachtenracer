#include "fixedcamera.h"
#include "engine/memath.h"
#include "engine/metransform.h"
#include "engine/methreedwords.h"
#include "game.h"
#include "objectlist.h"
#include "bridgebounds.h"
#include "canalbounds.h"
#include "unknowns.h"

DECOMP_SIZE_ASSERT(CFixedCamera, 0xb0)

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

// The camera below runs out of VC6's inline budget: it inlines these but
// calls the vector constructor (0x00413490, engine/methreedwords.h) and
// MEVector3::LengthSquared inside them. names guessed
static inline CThreeDwords AxisZOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_unk0x00[2], p_matrix.m_unk0x00[6], p_matrix.m_unk0x00[10]);
}

static inline CThreeDwords PositionOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_unk0x00[3], p_matrix.m_unk0x00[7], p_matrix.m_unk0x00[11]);
}

static inline CThreeDwords CrossOf(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(
        p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y,
        p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x
    );
}

static inline CThreeDwords Negated(const CThreeDwords& p_vector)
{
    return CThreeDwords(-p_vector.m_unk0x00, -p_vector.m_unk0x04, -p_vector.m_unk0x08);
}

static inline CThreeDwords Difference(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

static inline CThreeDwords Sum(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(p_a.m_x + p_b.m_x, p_a.m_y + p_b.m_y, p_a.m_z + p_b.m_z);
}

#pragma inline_depth(0)
static inline bool IsTiny(const MEVector3& p_vector)
{
    float lengthSquared = p_vector.LengthSquared();
    return (int) ((*(const unsigned int*) &lengthSquared >> 23) & 0xff) - 0x7f <= -15;
}

static inline float DotOf(const MEVector3& p_a, const MEVector3& p_b)
{
    return p_a.Dot(p_b);
}

static inline void ScaleToOne(MEVector3& p_vector)
{
    float length = (float) sqrt(p_vector.LengthSquared()); // name guessed
    p_vector.Scale(1.0f / length);
}

static inline void NormalizeVector(MEVector3& p_vector)
{
    float scale = 1.0f / (float) sqrt(p_vector.LengthSquared()); // name guessed
    p_vector.m_x *= scale;
    p_vector.m_y *= scale;
    p_vector.m_z *= scale;
}
#pragma inline_depth()

// 93.2%. The original inlines MECameraControl::VTable0x44 but, out of inline
// budget, calls the pointer assignment inside it (0x00441410, the shape of
// MERefPtr<T>::operator=(T*)): m_unk0xa0 is most likely a MERefPtr<MEControl>.
// Making it one gives that call by itself, but also changes where
// CChaseCamera::VTable0x08 runs out of budget, which costs it 0.4% until
// MEHit's zeroing constructor (0x00404520, engine/methreedwords.h) is
// settled; the cast below stands in until then. Still different: MEHit's
// second vector (the same question) and the y of the normalization
// (docs/COMPILER.md).
// FUNCTION: GRACHTEN 0x00440b90
void CFixedCamera::VTable0x44(MEControl* p_target)
{
    ((CRefHolder*) &m_unk0xa0)->SetRef(p_target);
    if (!m_unk0xa0) {
        return;
    }

    // Away from the target's heading, level. names guessed
    CThreeDwords away = Negated(AxisZOf(m_unk0xa0->m_matrix));
    MEVector3& back = (MEVector3&) away;
    back.m_y = 0.0f;
    if (IsTiny(back)) {
        back = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        NormalizeVector(back);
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

    MEHit hit; // name guessed
    if (GetCanalBounds()->VTable0x2c(target, eye, &hit, NULL)) {
        eye = hit.m_unk0x00;
    }
    if (GetBridgeBounds()->VTable0x2c(target, eye, &hit, NULL)) {
        eye = hit.m_unk0x00;
    }

    // At least g_nearest from the target, then g_nearest closer. names guessed
    distance = ((const MEVector3&) Difference(target, eye)).Length();
    if (distance < g_nearest) {
        distance = g_nearest;
    }
    eye = (const MEVector3&) Sum((distance - g_nearest) / distance * (const MEVector3&) Difference(eye, target), target);

    METransform matrix = m_matrix; // name guessed
    matrix.SetPosition(eye);
    m_matrix = matrix;
    m_unk0xac = true;
    VTable0x08();
}

// 90.94%. Still different: MEHit's second vector (as in VTable0x44; the
// original builds the unused hit late but keeps its own stack slot, and only
// the declaration at the top gives that slot here), the call to the
// unclaimed MEVector3::Scale (0x00441470), the y of the normalization and the
// operand order of the second cross product.
// FUNCTION: GRACHTEN 0x00440f80
void CFixedCamera::VTable0x08()
{
    if (!m_unk0xa0) {
        return;
    }

    // names guessed
    MEHit hit; // name guessed: built but not used
    CThreeDwords eye = PositionOf(m_matrix);
    CThreeDwords target = PositionOf(m_unk0xa0->m_matrix);
    CThreeDwords toTarget = Difference((const MEVector3&) target, (const MEVector3&) eye);
    MEVector3& forward = (MEVector3&) toTarget;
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
            NormalizeVector(forward);
        }
        forward.m_y = -tan(g_unk0x521398);
        NormalizeVector(forward);
    }

    CThreeDwords side = CrossOf(MEVector3(0.0f, 1.0f, 0.0f), forward); // name guessed
    CThreeDwords up = CrossOf(forward, (const MEVector3&) side);     // name guessed
    METransform view;                                                 // name guessed
    view.m_unk0x00[0] = side.m_unk0x00;
    view.m_unk0x00[4] = side.m_unk0x04;
    view.m_unk0x00[8] = side.m_unk0x08;
    view.m_unk0x00[1] = up.m_unk0x00;
    view.m_unk0x00[5] = up.m_unk0x04;
    view.m_unk0x00[9] = up.m_unk0x08;
    view.m_unk0x00[2] = forward.m_x;
    view.m_unk0x00[6] = forward.m_y;
    view.m_unk0x00[10] = forward.m_z;

    if (m_unk0xac) {
        view.SetPosition((const MEVector3&) eye);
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
        view.SetPosition((const MEVector3&) eye);
        m_matrix = view;
    }

    m_unk0xad = !GetCanalBounds()->VTable0x2c((const MEVector3&) target, (const MEVector3&) eye, NULL, NULL);
    if (m_unk0xad) {
        m_unk0xad = !GetBridgeBounds()->VTable0x2c((const MEVector3&) target, (const MEVector3&) eye, NULL, NULL);
    }
    if (m_unk0xad) {
        m_unk0xad = ((const MEVector3&) target - (const MEVector3&) eye).Length() < g_sightDistance;
    }
}
