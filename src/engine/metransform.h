#ifndef METRANSFORM_H
#define METRANSFORM_H

#include <istream> // VC6 initializes std::ctype<unsigned short>::id in the geometry modules.

#include "decomp.h"
#include "engine/mevector3.h"

// Three rows of four floats; the default constructor sets the diagonal to 1.
// The class has no RTTI. name guessed
class METransform { // SIZE 0x30
public:
    METransform(); // 0x0046a090, defined in engine/memtransform.cpp
    METransform(float p_scale);
    METransform(float p_x, float p_y, float p_z);
    METransform(const MEVector3& p_rotation, const MEVector3& p_position); // p_rotation: three angles
    METransform(const MEVector3* p_offset, const MEVector3& p_rotation); // 0x0046a170, names and pointer type guessed
    METransform(const MEVector3& p_position);

    MEVector3 TransformPoint(const MEVector3& p_point) const;   // name guessed
    MEVector3 RotateVector(const MEVector3& p_vector) const;   // name guessed
    void SetRotation(const METransform& p_other);               // name guessed: copies the 3x3 part
    METransform GetRotation() const;                            // name guessed: the 3x3 part, no position
    float Determinant() const;                                  // name guessed: of the 3x3 part
    void SetCrossMatrix(const MEVector3& p_vector);             // name guessed: m * v is p_vector x v
    METransform FUN_0046b030() const;                           // the inverted rotation, transposed
    METransform Interpolate(const METransform& p_other, float p_t) const; // name guessed: the rotation only, through quaternions
    void Orthonormalize();                                      // name guessed: axes of length 1 at right angles

    void Translate(const MEVector3& p_offset); // name guessed
    void FUN_0046a4a0(float p_scale);          // scales all twelve values
    void FUN_0046a4d0(const MEVector3& p_rotation); // the rotation from three angles, the position kept
    void GetAngles(MEVector3* p_angles) const; // name guessed: the three rotation angles, each from 0 to 2 pi
    bool Transpose();                          // name guessed: transposes the 3x3 part

    void SetPosition(const MEVector3& p_position); // name guessed: the fourth column
    void SetAxisX(const MEVector3& p_axis);        // 0x0042c790, name guessed: the first column
    void SetAxisY(const MEVector3& p_axis);        // 0x0042c7b0, name guessed: the second column
    void SetAxisZ(const MEVector3& p_axis);        // 0x0042c7d0, name guessed: the third column
    // Builds the rotation from two axes and puts p_position in the fourth
    // column. name guessed
    void FUN_0046ac10(const MEVector3& p_position, const MEVector3& p_axis, const MEVector3& p_up); // 0x0046ac10, name guessed
    void MoveForward(float p_distance);            // 0x0042c7f0, name guessed: along the third column
    MEVector3 GetPosition() const { return MEVector3(m_unk0x00[3], m_unk0x00[7], m_unk0x00[11]); } // name guessed
    MEVector3 GetTranslation() const; // 0x00419e40, name guessed: the same as GetPosition, but called
    MEVector3 GetAxisX() const; // name guessed: the first column, in engine/mevector3.cpp
    MEVector3 GetAxisY() const; // name guessed: the second column, in engine/mevector3.cpp
    MEVector3 GetAxisZ() const { return MEVector3(m_unk0x00[2], m_unk0x00[6], m_unk0x00[10]); }    // name guessed: the third column
    MEVector3 GetForward() const; // name guessed: the same as GetAxisZ, but called
    float Get(int p_row, int p_column) const { return m_unk0x00[p_row * 4 + p_column]; } // name guessed
    bool FUN_0046a9b0(); // inverts the transform; false when it has no inverse
    METransform operator*(const METransform& p_other) const; // not decompiled yet
    METransform operator+(const METransform& p_other) const; // name guessed: value by value

    float m_unk0x00[12]; // 0x00
};

class CGameInfoParams;
void ReadTransform(CGameInfoParams& p_params, float* p_out); // 0x0046b190, name guessed
void WriteTransform(CGameInfoParams& p_params, const METransform& p_transform); // 0x0046b1c0, name guessed

#endif // METRANSFORM_H
