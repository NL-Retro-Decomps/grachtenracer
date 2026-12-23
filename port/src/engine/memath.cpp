#include "engine/memath.h"

#include <math.h>
#include <stdlib.h>

// The port's version of src/engine/memath.cpp. The original needs the
// renderer's headers; the port has no renderer yet, so only what needs none is here.

// 0x0046b670
float MEAngle(float p_x, float p_y)
{
    if (p_y == 0.0f) {
        if (p_x > 0.0f) {
            return 3.1415927f;
        }
        if (p_x < 0.0f) {
            return -3.1415927f;
        }
        return 0.0f;
    }
    float angle = atan(p_x / p_y);
    if (p_y < 0.0) {
        angle += 3.1415927f;
    }
    while (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    while (angle > 3.1415927f) {
        angle -= 6.2831855f;
    }
    return angle;
}

// 0x0046b720
int MERandom(int p_max)
{
    if (p_max <= 0) {
        return 0;
    }
    return rand() % p_max;
}
