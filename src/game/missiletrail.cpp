#include "missiletrail.h"

#include "game.h"
#include "engine/mematerial.h"

DECOMP_SIZE_ASSERT(CMissileTrail, 0x118)

// 99.00%: the original reads the texture through the pointer
// MELoadTexture returns (mov edi, [eax]) and still clears the copy it
// releases; a temporary gives the first, this named local the second.
// FUNCTION: GRACHTEN 0x0044bd50
CMissileTrail::CMissileTrail() :
    m_unk0xe0(100), m_unk0xe4(1000), m_unk0xe8(0), m_unk0xec(0.2f), m_unk0xf0(2.0f), m_unk0xf4(0), m_unk0xf8(0x7f),
    m_unk0xfc(0), m_unk0x100(false), m_unk0x104(300), m_unk0x10c(0.05f), m_unk0x110(10.0f), m_unk0x114(1.0f)
{
    MEModelPartUnk0x10* texture; // name guessed
    {
        MEMaterial material; // name guessed
        material.m_unk0x20 = "missile_trail.bmp";
        material.m_unk0x28 = 2;
        material.m_unk0x3a = false;
        material.m_unk0x44 = 0;
        material.m_unk0x40 = true;
        MERefPtr<MEReferencable> loaded = MELoadTexture(material); // name guessed
        texture = (MEModelPartUnk0x10*) (MEReferencable*) loaded;
    }
    m_unk0xb0.m_unk0x04 = texture;
}

// The compiler writes this one; it frees the buffer at 0xa4 and destroys
// the face. name guessed
// FUNCTION: GRACHTEN 0x0044bf10
CMissileTrail::~CMissileTrail()
{
}

// The texture of the trail. The reference MELoadTexture returns goes away at
// once, so only the texture cache keeps it. name guessed
// FUNCTION: GRACHTEN 0x0044bf90
MEReferencable* LoadMissileTrailTexture() // name guessed
{
    MEMaterial material; // name guessed
    material.m_unk0x20 = "missile_trail.bmp";
    material.m_unk0x28 = 2;
    material.m_unk0x3a = false;
    material.m_unk0x44 = 0;
    material.m_unk0x40 = true;
    return MELoadTexture(material);
}

// STUB: GRACHTEN 0x0044c040
void CMissileTrail::FUN_0044c040(const MEVector3& p_position)
{
    // TODO
}

// Sets the active flag and notes the time it started; the missile control
// calls it when the trail begins. name guessed
// FUNCTION: GRACHTEN 0x0044c2c0
void CMissileTrail::Start()
{
    m_unk0x100 = true;
    m_unk0x108 = g_game->m_time;
}

// The same number as MEParticleSystem::VTable0x1c; the linker folds the two
// into one copy. Name guessed.
static const float g_missileTrailUnk0x1c = -10996.0f; // name guessed

float CMissileTrail::VTable0x1c()
{
    return g_missileTrailUnk0x1c;
}

// FUN_0044c040 adds the points with an inlined push_back that calls the
// vector's insert out of line; this unused function keeps it and its helpers
// in the build until that function is decompiled. name guessed
#pragma inline_depth(0)
void FUN_trail_points_holder(CMissileTrail* p_trail, const CMissileTrailPoint& p_point) // name guessed
{
    p_trail->m_points.insert(p_trail->m_points.end(), p_point);
}
#pragma inline_depth()
