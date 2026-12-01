// Three dwords passed by value to the camera controls' slots. Several menu
// functions build one as a local temporary through the out-of-line
// constructors at 0x00404520 and 0x00413490. Class and member names guessed.

#ifndef METHREEDWORDS_H
#define METHREEDWORDS_H

#include "decomp.h"

class CThreeDwords { // SIZE 0x0c, name guessed
public:
    CThreeDwords();                                   // 0x00404520, name guessed
    CThreeDwords(float p_x, float p_y, float p_z);    // 0x00413490, name guessed
    CThreeDwords(const CThreeDwords& p_other);        // 0x00419e20

    float m_unk0x00; // 0x00
    float m_unk0x04; // 0x04
    float m_unk0x08; // 0x08
};

#endif // METHREEDWORDS_H
