#include "helicamera.h"
#include "canalbounds.h"
#include "engine/memath.h"
#include "engine/metransform.h"
#include "engine/methreedwords.h"
#include "game.h"
#include "objectlist.h"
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
CHeliCamera::CHeliCamera() : MECameraControl(NULL), m_velocity(0.0f, 0.0f, 0.0f), m_unk0xb8(true)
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
    m_velocity = MEVector3(0.0f, 0.0f, 0.0f);
    m_unk0xb8 = true;
    VTable0x08();
}

// The camera's numbers. names guessed

// GLOBAL: GRACHTEN 0x004ed5c0
static const float g_pull = 54.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed5c4
static const float g_turnRate = 3.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed5c8
static const float g_step = 0.1f; // name guessed

// GLOBAL: GRACHTEN 0x004ed5cc
static const float g_longestFrame = 2.0f; // name guessed

// The level's canal bounds. name guessed
static inline CCanalBounds* GetCanalBounds()
{
    return (CCanalBounds*) g_objectList.m_unk0x00->m_unk0x10;
}

// The update below runs out of VC6's inline budget: it inlines these but
// calls the vector constructor (0x00413490, engine/methreedwords.h) and
// MEVector3::LengthSquared inside them. names guessed
static inline CThreeDwords Difference(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

static inline CThreeDwords Sum(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(p_a.m_x + p_b.m_x, p_a.m_y + p_b.m_y, p_a.m_z + p_b.m_z);
}

static inline CThreeDwords ScaledBy(float p_scale, const MEVector3& p_vector)
{
    return CThreeDwords(p_scale * p_vector.m_x, p_scale * p_vector.m_y, p_scale * p_vector.m_z);
}

static inline CThreeDwords Scaled(const MEVector3& p_vector, float p_scale)
{
    return CThreeDwords(p_vector.m_x * p_scale, p_vector.m_y * p_scale, p_vector.m_z * p_scale);
}

static inline CThreeDwords CrossOf(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(
        p_a.m_y * p_b.m_z - p_a.m_z * p_b.m_y,
        p_a.m_z * p_b.m_x - p_a.m_x * p_b.m_z,
        p_a.m_x * p_b.m_y - p_a.m_y * p_b.m_x
    );
}

#pragma inline_depth(0)
static inline bool IsTiny(const MEVector3& p_vector)
{
    float lengthSquared = p_vector.LengthSquared();
    return (int) ((*(const unsigned int*) &lengthSquared >> 23) & 0xff) - 0x7f <= -15;
}

static inline float LengthOf(const MEVector3& p_vector)
{
    return (float) sqrt(p_vector.LengthSquared());
}

static inline MEVector3 Times(const MEVector3& p_vector, float p_scale)
{
    return p_vector * p_scale;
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

// The same test, inlined in full where the update is not yet out of budget.
// name guessed
static inline bool IsTinyInline(const MEVector3& p_vector)
{
    float lengthSquared = p_vector.LengthSquared();
    return (int) ((*(const unsigned int*) &lengthSquared >> 23) & 0xff) - 0x7f <= -15;
}

// Flies after the target: in steps of at most a tenth of a second the
// velocity is pulled level towards it (harder over open water, outside the
// canal bounds) and kept below 1.1 times the target's speed. Then it looks at
// the target, at most 30 degrees down, and turns there at three times the
// frame time. The frame matches the original. Still different: the original
// calls MEVector3::Scale (0x00441470), unclaimed (engine/mevector3.h), and
// the three normalizations load x and z from memory where ours multiplies
// them from the FPU stack (docs/COMPILER.md).
// FUNCTION: GRACHTEN 0x004425b0
void CHeliCamera::VTable0x08()
{
    if (!m_unk0xa0) {
        return;
    }

    // names guessed
    float frameTime = g_game->m_frameTime * 0.001f;
    MEVector3 target = m_unk0xa0->m_matrix.GetTranslation();
    MEVector3 eye = m_matrix.GetTranslation();
    float time = min(g_longestFrame, frameTime);

    // Fly after the target in steps of at most g_step. names guessed
    while (time > 0.0f) {
        float step = time > g_step ? g_step : time;
        CThreeDwords toward = Difference(target, eye);
        MEVector3& level = (MEVector3&) toward;
        level.m_y = 0.0f;
        float distance = LengthOf(level);
        if (IsTiny(level)) {
            level = MEVector3(0.0f, 0.0f, 1.0f);
        }
        else {
            ScaleToOne(level);
        }

        MEVector3 force(0.0f, 0.0f, 0.0f);
        CCanalBounds* bounds = GetCanalBounds(); // name guessed
        if (!bounds->FindNode(MEVector2(eye.m_x, eye.m_z))) {
            force = Times(level, g_pull);
        }
        else {
            force = Times(level, (distance - g_unk0x4ed5bc) * g_pull / g_unk0x4ed5bc);
        }

        eye += (const MEVector3&) Sum((const MEVector3&) ScaledBy(step, m_velocity), Times(force, step * step * 0.5f));
        m_velocity += (const MEVector3&) Scaled(force, step);

        float speed = LengthOf(m_velocity);
        MEControl* control = m_unk0xa0;
        float limit = LengthOf(control->m_unk0x94) * 1.1f;
        if (speed > limit) {
            m_velocity.Scale(limit / speed);
        }
        time -= g_step;
    }

    // Look at the target, at most this file's angle below level. names guessed
    MEVector3 look = target - eye;
    if (IsTiny(look)) {
        look = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        NormalizeVector(look);
    }
    if (DotOf(look, MEVector3(0.0f, -1.0f, 0.0f)) > cos(g_unk0x5215bc)) {
        look.m_y = 0.0f;
        if (IsTinyInline(look)) {
            look = MEVector3(0.0f, 0.0f, 1.0f);
        }
        else {
            NormalizeVector(look);
        }
        look.m_y = -tan(g_unk0x5215bc);
        NormalizeVector(look);
    }

    MEVector3 side = MEVector3(0.0f, 1.0f, 0.0f).Cross(look); // name guessed
    CThreeDwords up = CrossOf(look, side);                    // name guessed
    METransform view;                                         // name guessed
    view.m_unk0x00[0] = side.m_x;
    view.m_unk0x00[4] = side.m_y;
    view.m_unk0x00[8] = side.m_z;
    view.m_unk0x00[1] = up.m_unk0x00;
    view.m_unk0x00[5] = up.m_unk0x04;
    view.m_unk0x00[9] = up.m_unk0x08;
    view.m_unk0x00[2] = look.m_x;
    view.m_unk0x00[6] = look.m_y;
    view.m_unk0x00[10] = look.m_z;

    if (m_unk0xb8) {
        view.SetPosition(eye);
        m_matrix = view;
        m_unk0xb8 = false;
        return;
    }

    float blend = (g_game->m_frameTime * 0.001f) * g_turnRate; // name guessed
    if (blend < 0.0f) {
        blend = 0.0f;
    }
    else if (blend > 1.0f) {
        blend = 1.0f;
    }
    view = m_matrix.Interpolate(view, blend);
    view.SetPosition(eye);
    m_matrix = view;
}
