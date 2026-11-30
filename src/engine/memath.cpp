// The file name is a guess.
#include <stdlib.h>

#include "engine/memath.h"

// FUNCTION: GRACHTEN 0x0046b720
int MERandom(int p_max)
{
    if (p_max <= 0) {
        return 0;
    }
    return rand() % p_max;
}

// FUNCTION: GRACHTEN 0x0046b740
float MERandomFloat(float p_max)
{
    if (p_max <= 0.0f) {
        return 0.0f;
    }
    return (rand() % 1000) * p_max * 0.001;
}

// FUNCTION: GRACHTEN 0x0046b780
int MECountBits(unsigned int p_value)
{
    int count = 0;
    while (p_value) {
        if (p_value & 1) {
            count++;
        }
        p_value >>= 1;
    }
    return count;
}

// FUNCTION: GRACHTEN 0x0046b7a0
int MELowestBit(unsigned int p_value)
{
    for (int i = 0; i < 32; i++) {
        if ((p_value >> i) & 1) {
            return i;
        }
    }
    return 32;
}

// FUNCTION: GRACHTEN 0x0046b7c0
int MEHighestBit(unsigned int p_value)
{
    int bit = -1;
    while (p_value) {
        bit++;
        p_value >>= 1;
    }
    return bit;
}
