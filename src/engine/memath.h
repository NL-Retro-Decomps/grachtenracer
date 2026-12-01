#ifndef MEMATH_H
#define MEMATH_H

// Small number helpers. The names are guessed.

int MERandom(int p_max);           // 0 to p_max - 1, or 0
float MERandomFloat(float p_max);  // 0 to p_max in steps of a thousandth
int MECountBits(unsigned int p_value);
int MELowestBit(unsigned int p_value);  // 32 when no bit is set
int MEHighestBit(unsigned int p_value); // -1 when no bit is set
float MEAngle(float p_x, float p_y);    // 0x0046b670, not decompiled yet: the angle of (p_y, p_x), from 0 to 2 pi

// name guessed: the exponent of a float, read from its bits
inline int MEExponent(const float& p_value)
{
    return ((*(const unsigned int*) &p_value >> 23) & 0xff) - 0x7f;
}

#endif // MEMATH_H
