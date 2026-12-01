// Two Genesis3D helpers the game links in; see engine/me3dapi.h. The file
// name is a guess.
#include "engine/me3dapi.h"

// FUNCTION: GRACHTEN 0x004b2170
void __fastcall geVec3d_Set(geVec3d* p_v, float p_x, float p_y, float p_z)
{
    p_v->X = p_x;
    p_v->Y = p_y;
    p_v->Z = p_z;
}

// FUNCTION: GRACHTEN 0x004b2190
void __fastcall geXForm3d_SetIdentity(geXForm3d* p_m)
{
    p_m->AX = p_m->BY = p_m->CZ = 1.0f;
    p_m->AY = p_m->AZ = p_m->BX = p_m->BZ = p_m->CX = p_m->CY = 0.0f;
    p_m->Translation.X = p_m->Translation.Y = p_m->Translation.Z = 0.0f;
}
