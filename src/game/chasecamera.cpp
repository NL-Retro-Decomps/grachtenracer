#include "chasecamera.h"
#include "boatcontrol.h"
#include "engine/meinput.h"
#include "engine/memath.h"
#include "engine/metransform.h"
#include "engine/meutil.h"
#include "game.h"
#include "objectlist.h"
#include "bridgebounds.h"
#include "canalbounds.h"

DECOMP_SIZE_ASSERT(CChaseCamera, 0xcc)

// This file's distance and angle constants. The four distances are the ones
// number keys 1 to 4 choose. names guessed

// GLOBAL: GRACHTEN 0x004ed35c
static const float g_minDistance = 0.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed360
static const float g_unk0x4ed360 = 5.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed364
static const float g_farDistance = 10.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ed368
static const float g_maxDistance = 15.0f; // name guessed

// Copied from the constant above at start-up (0x0043e4b0).
// GLOBAL: GRACHTEN 0x00521174
static float g_unk0x521174 = g_unk0x4ed360;

// GLOBAL: GRACHTEN 0x00521170
static float g_unk0x521170 = MEDegToRad(90.0f);

// GLOBAL: GRACHTEN 0x0052116c
static float g_unk0x52116c = MEDegToRad(120.0f);

// FUNCTION: GRACHTEN 0x0043e4e0
CChaseCamera::CChaseCamera() :
    MECameraControl(NULL), m_unk0xac(g_unk0x521174), m_unk0xb0(0.0f, 0.0f, 0.0f, 1.0f), m_unk0xc0(g_unk0x521174),
    m_unk0xc4(g_unk0x521170), m_unk0xc8(true)
{
}

// FUNCTION: GRACHTEN 0x0043e550
CString CChaseCamera::GetName()
{
    return "CChaseCamera";
}

// FUNCTION: GRACHTEN 0x0043e5a0
CChaseCamera::~CChaseCamera()
{
}

// FUNCTION: GRACHTEN 0x0043e5b0
void CChaseCamera::VTable0x44(MEControl* p_target)
{
    MECameraControl::VTable0x44(p_target);
    m_unk0xb0 = FUN_0043e680();
}

// FUNCTION: GRACHTEN 0x0043e630
void CChaseCamera::FUN_0043e630(float p_unk) // name guessed
{
    m_unk0xac = p_unk;
    if (m_unk0xac < g_minDistance) {
        m_unk0xac = g_minDistance;
    }
    else if (m_unk0xac > g_maxDistance) {
        m_unk0xac = g_maxDistance;
    }
}

// The direction behind the target on the ground (its z axis turned round,
// without height), as a rotation: the matrix has that direction as its z axis,
// straight up as its y axis and the side between them as its x axis. Without a
// target, no rotation. names guessed
// 96.26%: in Normalize the original multiplies x by the scale without keeping
// a copy of the scale (fxch st(2); fmul st(2)); `back * scale`, `/ Length()`
// and a new vector from the products are all further off.
// FUNCTION: GRACHTEN 0x0043e680
MEQuaternion CChaseCamera::FUN_0043e680()
{
    if (m_unk0xa0 == NULL) {
        return MEQuaternion(0.0f, 0.0f, 0.0f, 1.0f);
    }

    MEVector3 axis = m_unk0xa0->m_matrix.GetAxisZ(); // name guessed
    MEVector3 back(-axis.m_x, 0.0f, -axis.m_z);     // name guessed
    if (MEExponent(back.LengthSquared()) <= -15) {
        back = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        back.Normalize();
    }
    MEVector3 up(0.0f, 1.0f, 0.0f);   // name guessed
    MEVector3 side = up.Cross(back); // name guessed

    METransform matrix; // name guessed
    matrix.m_unk0x00[0] = side.m_x;
    matrix.m_unk0x00[4] = side.m_y;
    matrix.m_unk0x00[8] = side.m_z;
    matrix.m_unk0x00[1] = up.m_x;
    matrix.m_unk0x00[5] = up.m_y;
    matrix.m_unk0x00[9] = up.m_z;
    matrix.m_unk0x00[2] = back.m_x;
    matrix.m_unk0x00[6] = back.m_y;
    matrix.m_unk0x00[10] = back.m_z;
    return MEQuaternion(matrix);
}

// The chase camera's own constants. names guessed
// GLOBAL: GRACHTEN 0x004ed36c
static const float g_baseHeight = 2.0f;
// GLOBAL: GRACHTEN 0x004ed370
static const float g_heightPerDistance = 0.3f;
// GLOBAL: GRACHTEN 0x004ed374
static const float g_lookAhead = 20.0f;
// GLOBAL: GRACHTEN 0x004ed378
static const float g_turnRate = 3.0f;
// GLOBAL: GRACHTEN 0x004ed37c
static const float g_closeInRate = 7.0f;
// GLOBAL: GRACHTEN 0x004ed380
static const float g_backOffRate = 2.0f;
// GLOBAL: GRACHTEN 0x004ed384
static const float g_wallMargin = 1.0f;
// GLOBAL: GRACHTEN 0x004ed388
static const float g_zoomRate = 1.0f;
// GLOBAL: GRACHTEN 0x004ed38c
static const float g_targetHeight = 2.0f;
// GLOBAL: GRACHTEN 0x004ed3e4
static const float g_shakeRateY = 45.0f;
// GLOBAL: GRACHTEN 0x004ed3e8
static const float g_shakeRateX = 40.0f;
// GLOBAL: GRACHTEN 0x004ed3f0
static const double g_shakeSize = 0.02;

float MEClamp(float& p_value, float p_min, float p_max); // below

// The level's two collision controls, read through inline functions: the
// original keeps the object in a register across the arguments. names guessed
static inline MEControl* GetCanalBounds()
{
    return g_objectList.m_unk0x00->m_unk0x10;
}

static inline MEControl* GetBridgeBounds()
{
    return g_objectList.m_unk0x00->m_unk0x18;
}

// name guessed: returns its argument through a local copy. VC6 then loads
// this operand first in the commutative x87 operations below, as in the exe.
static inline float CopyValue(float p_value)
{
    float value = p_value;
    return value;
}

// The two normalizations are inlined, but the original calls the functions
// inside them (VC6's inline budget, docs/COMPILER.md); written under
// inline_depth(0) they do the same here. names guessed
#pragma inline_depth(0)
static inline MEQuaternion Normalized(MEQuaternion p_quaternion)
{
    float length = sqrt(p_quaternion.LengthSquared()); // name guessed
    p_quaternion.Scale(1.0f / length);
    return p_quaternion;
}
#pragma inline_depth()

static inline void NormalizeVector(MEVector3& p_vector)
{
    float length;
#pragma inline_depth(0)
    length = (float) sqrt(p_vector.LengthSquared()); // name guessed
#pragma inline_depth()
    float scale = 1.0f / length;
    p_vector.m_x *= scale;
    p_vector.m_y = CopyValue(p_vector.m_y) * scale;
    p_vector.m_z *= scale;
}

// name guessed: p_value kept between p_min and p_max, by value
static inline float ClampValue(float p_value, float p_min, float p_max)
{
    if (p_value < p_min) {
        return p_min;
    }
    if (p_value > p_max) {
        return p_max;
    }
    return p_value;
}

// name guessed: MEClamp without the result
static inline void ClampInPlace(float& p_value, float p_min, float p_max)
{
    if (p_value < p_min) {
        p_value = p_min;
    }
    else if (p_value > p_max) {
        p_value = p_max;
    }
}

// name guessed
static inline MEVector3 PositionOf(MEControl* p_control)
{
    return p_control->m_matrix.GetTranslation();
}

// name guessed: the smaller of the two, by value
static inline float Min(float p_a, float p_b)
{
    return p_a < p_b ? p_a : p_b;
}

// The bits of a float, by value. names guessed
static inline unsigned long FloatBits(float p_value)
{
    return *(unsigned long*) &p_value;
}

static inline bool IsInfinite(float p_value)
{
    return (FloatBits(p_value) & 0x7fffffff) == 0x7f800000;
}

static inline bool IsNaN(float p_value)
{
    return (FloatBits(p_value) & 0x7f800000) == 0x7f800000 && (FloatBits(p_value) & 0x7fffff) != 0;
}

// name guessed: false when a part is infinite or not a number
static inline bool IsRational(const MEVector3& p_vector)
{
    return !IsInfinite(p_vector.m_x) && !IsNaN(p_vector.m_x) && !IsInfinite(p_vector.m_y) && !IsNaN(p_vector.m_y)
           && !IsInfinite(p_vector.m_z) && !IsNaN(p_vector.m_z);
}

// Same layout as MEHit; its second vector is built through CThreeDwords()
// so the constructor call lands where the original has it. name guessed
struct CChaseHit {
    MEVector3 m_unk0x00;
    CThreeDwords m_unk0x0c;
    float m_unk0x18;
    MEControl* m_control;
    CChaseHit() : m_unk0x00(0.0f, 0.0f, 0.0f), m_unk0x0c(), m_unk0x18(0.0f), m_control(NULL) {}
};

// Follows the target from behind: turns towards its heading, keeps the camera
// out of the canal's walls, the bridges and the roofs (three line tests), and
// looks at a point 20 ahead. The keys 1 to 4 choose the distance, 5 or shift
// look back; with turbo the camera shakes and the view widens. names guessed
// FUNCTION: GRACHTEN 0x0043e7d0
void CChaseCamera::VTable0x08()
{
    CChaseHit hit; // name guessed

    if (m_unk0xa0 == NULL) {
        return;
    }

    bool lookBack = false; // name guessed
    if (m_unk0xc8) {
        if (g_keyboard->IsKeyDown('1')) {
            m_unk0xac = g_minDistance;
        }
        if (g_keyboard->IsKeyDown('2')) {
            m_unk0xac = g_unk0x4ed360;
        }
        if (g_keyboard->IsKeyDown('3')) {
            m_unk0xac = g_farDistance;
        }
        if (g_keyboard->IsKeyDown('4')) {
            m_unk0xac = g_maxDistance;
        }
        lookBack = g_keyboard->IsKeyDown('5') || g_keyboard->IsKeyDown(VK_SHIFT);
    }

    CBoatControl* boat = dynamic_cast<CBoatControl*>(m_unk0xa0); // name guessed
    bool turbo = boat && boat->m_turboTime > 0.0f;                // name guessed

    float time = g_game->m_frameTime * 0.001f; // name guessed

    float distance = g_turnRate * time; // name guessed
    if (distance < 0.0f) {
        distance = 0.0f;
    }
    else if (distance > 1.0f) {
        distance = 1.0f;
    }
    float closer = g_closeInRate * time; // name guessed
    if (closer < 0.0f) {
        closer = 0.0f;
    }
    else if (closer > 1.0f) {
        closer = 1.0f;
    }
    float further = g_backOffRate * time; // name guessed
    if (further < 0.0f) {
        further = 0.0f;
    }
    else if (further > 1.0f) {
        further = 1.0f;
    }

    MEQuaternion heading = FUN_0043e680();                   // name guessed
    MEQuaternion rotation = m_unk0xb0.Slerp(heading, distance); // name guessed
    m_unk0xb0 = Normalized(rotation);

    MEVector3 target = m_unk0xa0->m_matrix.GetTranslation(); // name guessed
    target.m_y = 0.0f;
    METransform matrix = m_unk0xb0.ToMatrix(); // name guessed
    matrix.SetPosition(target);

    distance = m_unk0xac;                                  // name guessed
    float wanted; // name guessed
    {
        float height = // name guessed
            (PositionOf(m_unk0xa0).m_y + g_targetHeight - g_baseHeight) / g_heightPerDistance;
        MEClamp(height, g_minDistance, g_maxDistance);
        wanted = max(distance, height);
    }
    distance = wanted;

    if (GetCanalBounds()->VTable0x2c(
            target,
            matrix.TransformPoint(MEVector3(
                0.0f,
                (g_wallMargin + CopyValue(wanted)) * g_heightPerDistance + g_baseHeight,
                -(g_wallMargin + CopyValue(wanted))
            )),
            (MEHit*) &hit,
            NULL
        )) {
        float dx = hit.m_unk0x00.m_x - target.m_x;
        float dz = hit.m_unk0x00.m_z - target.m_z;
        distance = min(wanted, sqrt(dz * dz + dx * dx) - g_wallMargin);
    }

    if (GetBridgeBounds()->VTable0x2c(
            target,
            matrix.TransformPoint(MEVector3(
                0.0f,
                (g_wallMargin + distance) * g_heightPerDistance + g_baseHeight,
                -(g_wallMargin + distance)
            )),
            (MEHit*) &hit,
            NULL
        )) {
        float dx = hit.m_unk0x00.m_x - target.m_x;
        float dz = hit.m_unk0x00.m_z - target.m_z;
        distance = min(distance, sqrt(dz * dz + dx * dx) - g_wallMargin);
    }

    float clamped = ClampValue( // name guessed
        GetBridgeBounds()->VTable0x2c(target, MEVector3(target.m_x, target.m_y + 100.0f, target.m_z), (MEHit*) &hit, NULL)
            ? Min(distance, ClampValue((hit.m_unk0x00.m_y - g_baseHeight) / g_heightPerDistance, g_minDistance, g_maxDistance) - g_wallMargin)
            : distance,
        g_minDistance,
        g_maxDistance
    );

    if (clamped < m_unk0xc0) {
        m_unk0xc0 = (1.0f - closer) * m_unk0xc0 + clamped * closer;
    }
    else {
        m_unk0xc0 = (1.0f - further) * m_unk0xc0 + clamped * further;
    }

    MEVector3 eye = matrix.TransformPoint(MEVector3(0.0f, g_heightPerDistance * m_unk0xc0 + g_baseHeight, -m_unk0xc0)); // name guessed
    if (!IsRational(eye)) {
        MEDebugPrint("ERROR: Camera position is irrational\n");
        return;
    }

    MEVector3 lookAt = matrix.TransformPoint(MEVector3(0.0f, 0.0f, g_lookAhead)); // name guessed
    if (!IsRational(lookAt)) {
        MEDebugPrint("ERROR: Camera target is irrational\n");
        return;
    }

    MEVector3 forward(lookAt.m_x - eye.m_x, lookAt.m_y - eye.m_y, lookAt.m_z - eye.m_z); // name guessed
    if (MEExponent(forward.m_y * forward.m_y + forward.m_x * forward.m_x + forward.m_z * forward.m_z) <= -15) {
        forward = MEVector3(0.0f, 0.0f, 1.0f);
    }
    else {
        NormalizeVector(forward);
    }
    if (lookBack) {
        forward.m_x = -forward.m_x;
        forward.m_z = -forward.m_z;
    }

    MEVector3 side = MEVector3(0.0f, 1.0f, 0.0f).Cross(forward); // name guessed
    MEVector3 up;                                               // name guessed
    up.m_x = forward.m_y * side.m_z - forward.m_z * side.m_y;
    up.m_y = forward.m_z * side.m_x - forward.m_x * side.m_z;
    up.m_z = forward.m_x * side.m_y - CopyValue(forward.m_y) * side.m_x;

    if (turbo) {
        float seconds = g_game->m_time * 0.001f;                 // name guessed
        float shake = fabs(sin(seconds) * g_shakeSize) + g_shakeSize;          // name guessed
        eye += MEVector3(sin(seconds * g_shakeRateX) * shake, cos(seconds * g_shakeRateY) * shake, 0.0f);
    }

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
    view.SetPosition(eye);
    m_matrix = view;

    m_unk0xc4 += ((turbo ? g_unk0x52116c : g_unk0x521170) - m_unk0xc4) * g_zoomRate * time;
    ClampInPlace(m_unk0xc4, g_unk0x521170, g_unk0x52116c);

    m_unk0xa8 = lookBack ? g_unk0x521170 : m_unk0xc4;
}

#pragma auto_inline(off)
// name guessed: keeps p_value between p_min and p_max and returns it
// FUNCTION: GRACHTEN 0x0043f220
float MEClamp(float& p_value, float p_min, float p_max)
{
    if (p_value < p_min) {
        p_value = p_min;
    }
    else if (p_value > p_max) {
        p_value = p_max;
    }
    return p_value;
}
#pragma auto_inline(on)

// name guessed: adds up the squares of the four values; the caller in
// 0x0043e7d0 takes the square root of the result
// FUNCTION: GRACHTEN 0x0043f270
inline float MEQuaternion::LengthSquared() const
{
    return m_x * m_x + m_y * m_y + m_z * m_z + m_w * m_w;
}

// name guessed: scales all four components in place and returns the quaternion.
// FUNCTION: GRACHTEN 0x0043f2a0
inline MEQuaternion& MEQuaternion::Scale(float p_scale)
{
    m_x *= p_scale;
    m_y *= p_scale;
    m_z *= p_scale;
    m_w *= p_scale;
    return *this;
}
