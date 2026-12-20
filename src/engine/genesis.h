#ifndef GENESIS_H
#define GENESIS_H

// Two helpers of the Genesis3D library the game links in, for its types in
// engine/me3dapi.h. The library passes the first argument in ecx
// (__fastcall). The names follow the Genesis3D SDK and are guessed: nothing
// in the exe names them.

#include "engine/me3dapi.h"

void __fastcall geVec3d_Set(geVec3d* p_v, float p_x, float p_y, float p_z);
void __fastcall geXForm3d_SetIdentity(geXForm3d* p_m);

#endif // GENESIS_H
