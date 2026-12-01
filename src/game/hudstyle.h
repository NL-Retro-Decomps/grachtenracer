#ifndef HUDSTYLE_H
#define HUDSTYLE_H

#include "engine/me3dapi.h"

// Two floats the menus and game modules pass to the text controls as a text
// size. Each file that draws text has its own static copies of the size and
// colour constants, so they come from a header like this one. name guessed
struct MESize2 { // SIZE 0x08, name guessed
    MESize2(float p_x, float p_y)
    {
        m_x = p_x;
        m_y = p_y;
    }

    float m_x; // 0x00
    float m_y; // 0x04
};

#endif // HUDSTYLE_H
