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

// Out of line near the end of the level editor's code; the level editor and
// 0x00440a05 call it. name guessed
// FUNCTION: GRACHTEN 0x0042c790
void METransform::SetAxisX(const MEVector3& p_axis)
{
    m_unk0x00[0] = p_axis.m_x;
    m_unk0x00[4] = p_axis.m_y;
    m_unk0x00[8] = p_axis.m_z;
}

// FUNCTION: GRACHTEN 0x0042c7b0
void METransform::SetAxisY(const MEVector3& p_axis)
{
    m_unk0x00[1] = p_axis.m_x;
    m_unk0x00[5] = p_axis.m_y;
    m_unk0x00[9] = p_axis.m_z;
}

// FUNCTION: GRACHTEN 0x0042c7d0
void METransform::SetAxisZ(const MEVector3& p_axis)
{
    m_unk0x00[2] = p_axis.m_x;
    m_unk0x00[6] = p_axis.m_y;
    m_unk0x00[10] = p_axis.m_z;
}

// Only the level editor calls it. name guessed
// FUNCTION: GRACHTEN 0x0042c7f0
void METransform::MoveForward(float p_distance)
{
    Translate(GetAxisZ() * p_distance);
}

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
METransform::METransform(const void* p_rotation, const MEVector3& p_position)
{
    FUN_0046a4d0(p_rotation);
    m_unk0x00[3] = p_position.m_x;
    m_unk0x00[7] = p_position.m_y;
    m_unk0x00[11] = p_position.m_z;
}

// FUNCTION: GRACHTEN 0x0046a170
METransform& METransform::FUN_0046a170(const MEVector3& p_offset, const void* p_rotation)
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

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0046a4d0
void METransform::FUN_0046a4d0(const void* p_rotation)
{
    // TODO
}
#pragma auto_inline(on)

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

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0046a9b0
void METransform::FUN_0046a9b0()
{
    // TODO
}
#pragma auto_inline(on)

// FUNCTION: GRACHTEN 0x0046abd0
float METransform::Determinant() const
{
    return m_unk0x00[8] * m_unk0x00[1] * m_unk0x00[6] + m_unk0x00[2] * m_unk0x00[4] * m_unk0x00[9]
         + m_unk0x00[10] * m_unk0x00[0] * m_unk0x00[5] - m_unk0x00[8] * m_unk0x00[2] * m_unk0x00[5]
         - m_unk0x00[10] * m_unk0x00[1] * m_unk0x00[4] - m_unk0x00[0] * m_unk0x00[9] * m_unk0x00[6];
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
