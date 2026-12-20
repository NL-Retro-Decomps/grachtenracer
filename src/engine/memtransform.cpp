// The 0x30-byte transform-like struct used by the game info records.
// Name guessed; it sits between other engine code.

#include <algorithm>
#include <math.h>

#include "engine/metransform.h"
#include "engine/mequaternion.h"
#include "engine/memath.h"

class CGameInfoParams;
void WriteParamValue(CGameInfoParams& p_params, float p_value); // 0x004667d0, name guessed
void ReadParamValue(CGameInfoParams& p_params, float* p_out); // 0x00466120, name guessed

DECOMP_SIZE_ASSERT(METransform, 0x30)

// The other translation units call this one, but the same file inlines it
// where it needs the identity (GetRotation below).
// FUNCTION: GRACHTEN 0x0046a090
METransform::METransform()
{
    m_unk0x00[0] = 1.0f;
    m_unk0x00[1] = 0.0f;
    m_unk0x00[2] = 0.0f;
    m_unk0x00[3] = 0.0f;
    m_unk0x00[4] = 0.0f;
    m_unk0x00[5] = 1.0f;
    m_unk0x00[6] = 0.0f;
    m_unk0x00[7] = 0.0f;
    m_unk0x00[8] = 0.0f;
    m_unk0x00[9] = 0.0f;
    m_unk0x00[10] = 1.0f;
    m_unk0x00[11] = 0.0f;
}

// FUNCTION: GRACHTEN 0x0046a0c0
METransform::METransform(float p_scale)
{
    m_unk0x00[0] = p_scale;
    m_unk0x00[1] = 0.0f;
    m_unk0x00[2] = 0.0f;
    m_unk0x00[3] = 0.0f;
    m_unk0x00[4] = 0.0f;
    m_unk0x00[5] = p_scale;
    m_unk0x00[6] = 0.0f;
    m_unk0x00[7] = 0.0f;
    m_unk0x00[8] = 0.0f;
    m_unk0x00[9] = 0.0f;
    m_unk0x00[10] = p_scale;
    m_unk0x00[11] = 0.0f;
}

// FUNCTION: GRACHTEN 0x0046a100
METransform::METransform(float p_x, float p_y, float p_z)
{
    m_unk0x00[0] = p_x;
    m_unk0x00[1] = 0.0f;
    m_unk0x00[2] = 0.0f;
    m_unk0x00[3] = 0.0f;
    m_unk0x00[4] = 0.0f;
    m_unk0x00[5] = p_y;
    m_unk0x00[6] = 0.0f;
    m_unk0x00[7] = 0.0f;
    m_unk0x00[8] = 0.0f;
    m_unk0x00[9] = 0.0f;
    m_unk0x00[10] = p_z;
    m_unk0x00[11] = 0.0f;
}

// FUNCTION: GRACHTEN 0x0046a140
METransform::METransform(const MEVector3& p_rotation, const MEVector3& p_position)
{
    FUN_0046a4d0(p_rotation);
    m_unk0x00[3] = p_position.m_x;
    m_unk0x00[7] = p_position.m_y;
    m_unk0x00[11] = p_position.m_z;
}

// FUNCTION: GRACHTEN 0x0046a170
METransform& METransform::FUN_0046a170(const MEVector3& p_offset, const MEVector3& p_rotation)
{
    FUN_0046a4d0(p_rotation);
    m_unk0x00[3] = m_unk0x00[0] * p_offset.m_x + m_unk0x00[1] * p_offset.m_y + m_unk0x00[2] * p_offset.m_z;
    m_unk0x00[7] = m_unk0x00[4] * p_offset.m_x + m_unk0x00[5] * p_offset.m_y + m_unk0x00[6] * p_offset.m_z;
    m_unk0x00[11] = m_unk0x00[8] * p_offset.m_x + m_unk0x00[9] * p_offset.m_y + m_unk0x00[10] * p_offset.m_z;
    return *this;
}

// FUNCTION: GRACHTEN 0x0046a1d0
METransform::METransform(const MEVector3& p_position)
{
    m_unk0x00[0] = 1.0f;
    m_unk0x00[1] = 0.0f;
    m_unk0x00[2] = 0.0f;
    m_unk0x00[3] = p_position.m_x;
    m_unk0x00[4] = 0.0f;
    m_unk0x00[5] = 1.0f;
    m_unk0x00[6] = 0.0f;
    m_unk0x00[7] = p_position.m_y;
    m_unk0x00[8] = 0.0f;
    m_unk0x00[9] = 0.0f;
    m_unk0x00[10] = 1.0f;
    m_unk0x00[11] = p_position.m_z;
}

// Like GetRotation, the original has the identity constructor inlined here;
// our build calls it.
// FUNCTION: GRACHTEN 0x0046a220
METransform METransform::operator+(const METransform& p_other) const
{
    METransform result;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            result.m_unk0x00[i * 4 + j] = p_other.m_unk0x00[i * 4 + j] + m_unk0x00[i * 4 + j];
        }
    }
    return result;
}

// FUNCTION: GRACHTEN 0x0046a2d0
void METransform::Translate(const MEVector3& p_offset)
{
    m_unk0x00[3] += p_offset.m_x;
    m_unk0x00[7] += p_offset.m_y;
    m_unk0x00[11] += p_offset.m_z;
}

// FUNCTION: GRACHTEN 0x0046a300
MEVector3 METransform::TransformPoint(const MEVector3& p_point) const
{
    return MEVector3(
        m_unk0x00[0] * p_point.m_x + m_unk0x00[1] * p_point.m_y + m_unk0x00[2] * p_point.m_z + m_unk0x00[3],
        m_unk0x00[4] * p_point.m_x + m_unk0x00[5] * p_point.m_y + m_unk0x00[6] * p_point.m_z + m_unk0x00[7],
        m_unk0x00[8] * p_point.m_x + m_unk0x00[9] * p_point.m_y + m_unk0x00[10] * p_point.m_z + m_unk0x00[11]
    );
}

// FUNCTION: GRACHTEN 0x0046a360
MEVector3 METransform::RotateVector(const MEVector3& p_vector) const
{
    return MEVector3(
        m_unk0x00[0] * p_vector.m_x + m_unk0x00[1] * p_vector.m_y + m_unk0x00[2] * p_vector.m_z,
        m_unk0x00[4] * p_vector.m_x + m_unk0x00[5] * p_vector.m_y + m_unk0x00[6] * p_vector.m_z,
        m_unk0x00[8] * p_vector.m_x + m_unk0x00[9] * p_vector.m_y + m_unk0x00[10] * p_vector.m_z
    );
}

// The three rows of this transform times the whole of p_other; the last
// column of the row is added again at the end.
// FUNCTION: GRACHTEN 0x0046a3c0
METransform METransform::operator*(const METransform& p_other) const
{
    METransform result;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            result.m_unk0x00[i * 4 + j] = p_other.m_unk0x00[j] * m_unk0x00[i * 4]
                                        + p_other.m_unk0x00[4 + j] * m_unk0x00[i * 4 + 1]
                                        + p_other.m_unk0x00[8 + j] * m_unk0x00[i * 4 + 2];
        }
        result.m_unk0x00[i * 4 + 3] += m_unk0x00[i * 4 + 3];
    }
    return result;
}

// FUNCTION: GRACHTEN 0x0046a4a0
void METransform::FUN_0046a4a0(float p_scale)
{
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            m_unk0x00[i * 4 + j] *= p_scale;
        }
    }
}

// Builds the rotation from three angles; a rotation about one axis takes a
// shortcut. The shortcuts are not an else-chain: after the first three the
// z test runs again. The position is left as it is.
// FUNCTION: GRACHTEN 0x0046a4d0
void METransform::FUN_0046a4d0(const MEVector3& p_rotation)
{
    if (p_rotation.m_x == 0.0f && p_rotation.m_y == 0.0f && p_rotation.m_z == 0.0f) {
        m_unk0x00[0] = 1.0f;
        m_unk0x00[1] = 0.0f;
        m_unk0x00[2] = 0.0f;
        m_unk0x00[4] = 0.0f;
        m_unk0x00[5] = 1.0f;
        m_unk0x00[6] = 0.0f;
        m_unk0x00[8] = 0.0f;
        m_unk0x00[9] = 0.0f;
        m_unk0x00[10] = 1.0f;
    }
    else if (p_rotation.m_y == 0.0f && p_rotation.m_z == 0.0f) {
        float sine = sin(p_rotation.m_x);   // name guessed
        float cosine = cos(p_rotation.m_x); // name guessed
        m_unk0x00[0] = cosine;
        m_unk0x00[1] = 0.0f;
        m_unk0x00[2] = -sine;
        m_unk0x00[4] = 0.0f;
        m_unk0x00[5] = 1.0f;
        m_unk0x00[6] = 0.0f;
        m_unk0x00[8] = sine;
        m_unk0x00[9] = 0.0f;
        m_unk0x00[10] = cosine;
    }
    else if (p_rotation.m_x == 0.0f && p_rotation.m_z == 0.0f) {
        float sine = sin(p_rotation.m_y);   // name guessed
        float cosine = cos(p_rotation.m_y); // name guessed
        m_unk0x00[0] = 1.0f;
        m_unk0x00[1] = 0.0f;
        m_unk0x00[2] = 0.0f;
        m_unk0x00[4] = 0.0f;
        m_unk0x00[5] = cosine;
        m_unk0x00[6] = sine;
        m_unk0x00[8] = 0.0f;
        m_unk0x00[9] = -sine;
        m_unk0x00[10] = cosine;
    }
    if (p_rotation.m_x == 0.0f && p_rotation.m_y == 0.0f) {
        float sine = sin(p_rotation.m_z);   // name guessed
        float cosine = cos(p_rotation.m_z); // name guessed
        m_unk0x00[0] = cosine;
        m_unk0x00[1] = sine;
        m_unk0x00[2] = 0.0f;
        m_unk0x00[4] = -sine;
        m_unk0x00[5] = cosine;
        m_unk0x00[6] = 0.0f;
        m_unk0x00[8] = 0.0f;
        m_unk0x00[9] = 0.0f;
        m_unk0x00[10] = 1.0f;
    }
    else {
        float sinX = sin(p_rotation.m_x); // name guessed
        float cosX = cos(p_rotation.m_x); // name guessed
        float sinY = sin(p_rotation.m_y); // name guessed
        float cosY = cos(p_rotation.m_y); // name guessed
        float sinZ = sin(p_rotation.m_z); // name guessed
        float cosZ = cos(p_rotation.m_z); // name guessed
        m_unk0x00[0] = cosZ * cosX + sinZ * sinY * sinX;
        m_unk0x00[1] = sinZ * cosY;
        m_unk0x00[2] = sinZ * sinY * cosX - cosZ * sinX;
        m_unk0x00[4] = cosZ * sinY * sinX - sinZ * cosX;
        m_unk0x00[5] = cosZ * cosY;
        m_unk0x00[6] = sinZ * sinX + cosZ * sinY * cosX;
        m_unk0x00[8] = cosY * sinX;
        m_unk0x00[9] = -sinY;
        m_unk0x00[10] = cosY * cosX;
    }
    Transpose();
}

// FUNCTION: GRACHTEN 0x0046a6f0
void METransform::GetAngles(MEVector3* p_angles) const
{
    float x; // name guessed
    float y; // name guessed
    float z; // name guessed
    if (m_unk0x00[8] == 0.0f && m_unk0x00[10] == 0.0f) {
        x = 0.0f;
        y = 1.5707964f;
        if (m_unk0x00[9] >= 0.0f) {
            y = -1.5707964f;
        }
        z = MEAngle(m_unk0x00[0], m_unk0x00[4]);
    }
    else {
        x = atan2(m_unk0x00[8], m_unk0x00[10]);
        y = asin(-m_unk0x00[9]);
        z = atan2(m_unk0x00[1], m_unk0x00[5]);
        while (x < 0.0f) {
            x += 6.2831855f;
        }
        while (x > 6.2831855f) {
            x -= 6.2831855f;
        }
    }
    while (y < 0.0f) {
        y += 6.2831855f;
    }
    while (y > 6.2831855f) {
        y -= 6.2831855f;
    }
    while (z < 0.0f) {
        z += 6.2831855f;
    }
    while (z > 6.2831855f) {
        z -= 6.2831855f;
    }
    p_angles->m_x = x;
    p_angles->m_y = y;
    p_angles->m_z = z;
}

// FUNCTION: GRACHTEN 0x0046a870
void METransform::SetPosition(const MEVector3& p_position)
{
    m_unk0x00[3] = p_position.m_x;
    m_unk0x00[7] = p_position.m_y;
    m_unk0x00[11] = p_position.m_z;
}

// The 3x3 part of the transform, with the position column left as it is.
// name guessed
// FUNCTION: GRACHTEN 0x0046a890
METransform METransform::GetRotation() const // name guessed
{
    METransform result;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            result.m_unk0x00[i * 4 + j] = m_unk0x00[i * 4 + j];
        }
    }
    return result;
}

// FUNCTION: GRACHTEN 0x0046a940
void METransform::SetRotation(const METransform& p_other)
{
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            m_unk0x00[i * 4 + j] = p_other.m_unk0x00[i * 4 + j];
        }
    }
}

// FUNCTION: GRACHTEN 0x0046a980
bool METransform::Transpose()
{
    std::swap(m_unk0x00[1], m_unk0x00[4]);
    std::swap(m_unk0x00[2], m_unk0x00[8]);
    std::swap(m_unk0x00[6], m_unk0x00[9]);
    return true;
}

// Keep the first factor on the x87 stack. Name guessed.
static inline float CopyValue(float p_value)
{
    float value = p_value;
    return value;
}

// Inverts the 3x3 part using its adjugate, then applies that inverse to
// the negated translation. A singular matrix is left unchanged. Names guessed.
// FUNCTION: GRACHTEN 0x0046a9b0
bool METransform::FUN_0046a9b0()
{
    METransform result; // name guessed
    float m4m9 = m_unk0x00[9] * m_unk0x00[4];   // name guessed
    float m6m8 = m_unk0x00[6] * m_unk0x00[8];   // name guessed
    float m5m10 = m_unk0x00[10] * m_unk0x00[5]; // name guessed
    float m5m8 = CopyValue(m_unk0x00[5]) * m_unk0x00[8]; // name guessed
    float m4m10 = (m_unk0x00[4] * m_unk0x00[10]); // name guessed
    float m9m6 = m_unk0x00[6] * m_unk0x00[9];   // name guessed
    float det = ((m4m9 * m_unk0x00[2]) + m5m10 * m_unk0x00[0]) + m6m8 * m_unk0x00[1] - m5m8 * m_unk0x00[2]
              - m4m10 * m_unk0x00[1] - m9m6 * m_unk0x00[0]; // name guessed
    if (det == 0.0f) {
        return false;
    }
    float inv = 1.0 / det; // name guessed
    result.m_unk0x00[0] = (m5m10 - m9m6) * inv;
    result.m_unk0x00[1] = inv * -(CopyValue(m_unk0x00[10]) * m_unk0x00[1] - m_unk0x00[2] * m_unk0x00[9]);
    result.m_unk0x00[2] = (m_unk0x00[6] * m_unk0x00[1] - m_unk0x00[5] * m_unk0x00[2]) * inv;
    result.m_unk0x00[4] = -inv * (m4m10 - m6m8);
    result.m_unk0x00[5] = (CopyValue(m_unk0x00[10]) * m_unk0x00[0] - m_unk0x00[2] * m_unk0x00[8]) * inv;
    result.m_unk0x00[6] = -inv * (m_unk0x00[6] * m_unk0x00[0] - m_unk0x00[2] * m_unk0x00[4]);
    result.m_unk0x00[8] = (m4m9 - m5m8) * inv;
    result.m_unk0x00[9] = -(m_unk0x00[0] * m_unk0x00[9] - CopyValue(m_unk0x00[8]) * m_unk0x00[1]) * inv;
    result.m_unk0x00[10] = (m_unk0x00[5] * m_unk0x00[0] - m_unk0x00[4] * m_unk0x00[1]) * inv;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            m_unk0x00[i * 4 + j] = result.m_unk0x00[i * 4 + j];
        }
    }

    float x = -m_unk0x00[3];  // name guessed
    float y = -m_unk0x00[7];  // name guessed
    float z = -m_unk0x00[11]; // name guessed
    m_unk0x00[3] = z * result.m_unk0x00[2] + y * result.m_unk0x00[1] + x * result.m_unk0x00[0];
    m_unk0x00[7] = z * result.m_unk0x00[6] + y * result.m_unk0x00[5] + x * result.m_unk0x00[4];
    m_unk0x00[11] = z * result.m_unk0x00[10] + y * result.m_unk0x00[9] + x * result.m_unk0x00[8];
    return true;
}

// FUNCTION: GRACHTEN 0x0046abd0
float METransform::Determinant() const
{
    return m_unk0x00[8] * m_unk0x00[1] * m_unk0x00[6] + m_unk0x00[2] * m_unk0x00[4] * m_unk0x00[9]
         + m_unk0x00[10] * m_unk0x00[0] * m_unk0x00[5] - m_unk0x00[8] * m_unk0x00[2] * m_unk0x00[5]
         - m_unk0x00[10] * m_unk0x00[1] * m_unk0x00[4] - m_unk0x00[0] * m_unk0x00[9] * m_unk0x00[6];
}

// The normalization keeps LengthSquared and operator* as calls. Name guessed.
static inline MEVector3 Unit(const MEVector3& p_vector)
{
#pragma inline_depth(0)
    float scale = 1.0f / (float) sqrt(p_vector.LengthSquared()); // name guessed
    return p_vector * scale;
#pragma inline_depth()
}

// Places the transform at p_position looking along p_axis. Normalize the two
// input directions, falling back to straight ahead and straight up for short
// vectors. The two cross products are left at their computed lengths.
// names guessed
// FUNCTION: GRACHTEN 0x0046ac10
void METransform::FUN_0046ac10(const MEVector3& p_position, const MEVector3& p_axis, const MEVector3& p_up)
{
    m_unk0x00[3] = p_position.m_x;
    m_unk0x00[7] = p_position.m_y;
    m_unk0x00[11] = p_position.m_z;
    // VC6 copies all three components for assignment, but keeps up.x on the FPU.
    MEVector3 axis; // name guessed
    float lengthSquared = (p_axis.m_y * p_axis.m_y + p_axis.m_z * p_axis.m_z) + p_axis.m_x * p_axis.m_x; // name guessed
    axis = MEExponent(lengthSquared) <= -15 ? MEVector3(0.0f, 0.0f, 1.0f) : Unit(p_axis);
    MEVector3 up = MEExponent(p_up.LengthSquared()) <= -15 ? MEVector3(0.0f, 1.0f, 0.0f) : Unit(p_up); // name guessed
    // The cross products up x axis and axis x right, in x87 operand order.
    MEVector3 right(
        up.m_y * axis.m_z - CopyValue(up.m_z) * axis.m_y,
        CopyValue(up.m_z) * axis.m_x - up.m_x * axis.m_z,
        up.m_x * axis.m_y - CopyValue(up.m_y) * axis.m_x
    ); // name guessed
    up = MEVector3(
        right.m_z * axis.m_y - CopyValue(right.m_y) * axis.m_z,
        CopyValue(axis.m_z) * right.m_x - CopyValue(right.m_z) * axis.m_x,
        CopyValue(right.m_y) * axis.m_x - CopyValue(axis.m_y) * right.m_x
    );
    m_unk0x00[0] = right.m_x;
    m_unk0x00[4] = right.m_y;
    m_unk0x00[8] = right.m_z;
    m_unk0x00[1] = up.m_x;
    m_unk0x00[5] = up.m_y;
    m_unk0x00[9] = up.m_z;
    SetAxisZ(axis);
}

// FUNCTION: GRACHTEN 0x0046ae10
void METransform::SetCrossMatrix(const MEVector3& p_vector)
{
    m_unk0x00[0] = 0.0f;
    m_unk0x00[1] = -p_vector.m_z;
    m_unk0x00[2] = p_vector.m_y;
    m_unk0x00[3] = 0.0f;
    m_unk0x00[4] = p_vector.m_z;
    m_unk0x00[5] = 0.0f;
    m_unk0x00[6] = -p_vector.m_x;
    m_unk0x00[7] = 0.0f;
    m_unk0x00[8] = -p_vector.m_y;
    m_unk0x00[9] = p_vector.m_x;
    m_unk0x00[10] = 0.0f;
    m_unk0x00[11] = 0.0f;
}

// Makes the axes of the rotation length 1 and at right angles again: x keeps
// its direction, y is rebuilt from x and z. name guessed
// FUNCTION: GRACHTEN 0x0046ae60
void METransform::Orthonormalize()
{
    MEVector3 x(m_unk0x00[0], m_unk0x00[4], m_unk0x00[8]);
    MEVector3 y(m_unk0x00[1], m_unk0x00[5], m_unk0x00[9]);
    x.Normalize();
    MEVector3 z;
    z = x.Cross(y);
    z.Normalize();
    y = z.Cross(x);
    y.Normalize();
    m_unk0x00[0] = x.m_x;
    m_unk0x00[1] = y.m_x;
    m_unk0x00[2] = z.m_x;
    m_unk0x00[4] = x.m_y;
    m_unk0x00[5] = y.m_y;
    m_unk0x00[6] = z.m_y;
    m_unk0x00[8] = x.m_z;
    m_unk0x00[9] = y.m_z;
    m_unk0x00[10] = z.m_z;
}

// FUNCTION: GRACHTEN 0x0046b030
METransform METransform::FUN_0046b030() const
{
    METransform result = *this;
    result.m_unk0x00[3] = 0.0f;
    result.m_unk0x00[7] = 0.0f;
    result.m_unk0x00[11] = 0.0f;
    result.FUN_0046a9b0();
    std::swap(result.m_unk0x00[1], result.m_unk0x00[4]);
    std::swap(result.m_unk0x00[2], result.m_unk0x00[8]);
    std::swap(result.m_unk0x00[6], result.m_unk0x00[9]);
    return result;
}

// The rotation part p_t of the way from this transform to p_other, turned
// along the shortest arc; the position stays 0. name guessed
// 80.56%: the original copies the turn into MENormalize's parameter after
// pushing the result's address, and loads y, z and w for the length first.
// FUNCTION: GRACHTEN 0x0046b0b0
METransform METransform::Interpolate(const METransform& p_other, float p_t) const
{
    MEQuaternion from(*this);  // name guessed
    MEQuaternion to(p_other);  // name guessed
    return MENormalize(from.Slerp(to, p_t)).ToMatrix();
}

// Reads a transform from its twelve numbers, row by row. name guessed
// FUNCTION: GRACHTEN 0x0046b190
void ReadTransform(CGameInfoParams& p_params, float* p_out) // name guessed
{
    for (int row = 0; row < 3; row++) { // name guessed
        for (int column = 0; column < 4; column++) { // name guessed
            ReadParamValue(p_params, p_out + row * 4 + column);
        }
    }
}

// Saves a transform as its twelve numbers, row by row. name guessed
// FUNCTION: GRACHTEN 0x0046b1c0
void WriteTransform(CGameInfoParams& p_params, const METransform& p_transform) // name guessed
{
    for (int row = 0; row < 3; row++) { // name guessed
        for (int column = 0; column < 4; column++) { // name guessed
            WriteParamValue(p_params, p_transform.m_unk0x00[row * 4 + column]);
        }
    }
}
