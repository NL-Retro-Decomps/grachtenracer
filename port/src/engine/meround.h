#ifndef MEROUND_H
#define MEROUND_H

#include <math.h>

// The port's version of src/engine/meround.h, which has the one piece of
// assembly in the game: rounding to the nearest whole number, and to the even
// one from halfway. lrintf does the same.
inline int MERound(float p_value)
{
    return (int) lrintf(p_value);
}

#endif // MEROUND_H
