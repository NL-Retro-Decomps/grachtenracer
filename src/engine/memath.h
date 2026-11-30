#ifndef MEMATH_H
#define MEMATH_H

// Small number helpers. The names are guessed.

int MERandom(int p_max);           // 0 to p_max - 1, or 0
float MERandomFloat(float p_max);  // 0 to p_max in steps of a thousandth
int MECountBits(unsigned int p_value);
int MELowestBit(unsigned int p_value);  // 32 when no bit is set
int MEHighestBit(unsigned int p_value); // -1 when no bit is set

#endif // MEMATH_H
