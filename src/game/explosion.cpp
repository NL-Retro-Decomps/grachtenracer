#include "torpedocontrol.h"
#include "engine/mecontrol.h"
#include "engine/memath.h"
#include "engine/menavigator.h"
#include "engine/meutil.h"
#include "engine/methreedwords.h"
#include "game.h"
#include "objectlist.h"

// The blast the mine and the torpedo make. The exe has it as a file of its
// own, between the boats' computer control and the controllers. names guessed

// The exe's out-of-line copy of MEVector3's unary minus (0x00459d40) is this
// file's: it comes right before the blast. The torpedo's constructor calls it.
// This holder, not in the exe, keeps that copy here. name guessed
#pragma inline_depth(0)
MEVector3 FUN_blast_negate_holder(const MEVector3& p_vector) // name guessed
{
    return -p_vector;
}
#pragma inline_depth()

// MERay's and MEHit's layouts, with the sphere's centre and the hit's second
// vector built through the out-of-line CThreeDwords constructor (0x00404520),
// as the blast's inline budget leaves them; the casts rely on both vector
// types being three floats, as the cameras' CCameraHit (camerautil.h) does.
// names guessed
struct CBlastRay { // SIZE 0x20
    CThreeDwords m_center;             // 0x00
    float m_radius;                    // 0x0c
    std::vector<CBlastRay> m_children; // 0x10
};

struct CBlastHit { // SIZE 0x20
    CBlastHit() : m_unk0x00(0.0f, 0.0f, 0.0f), m_unk0x18(0.0f), m_control(NULL) {}

    MEVector3 m_unk0x00;    // 0x00
    CThreeDwords m_unk0x0c; // 0x0c
    float m_unk0x18;        // 0x18
    MEControl* m_control;   // 0x1c
};

DECOMP_SIZE_ASSERT(CBlastRay, 0x20)
DECOMP_SIZE_ASSERT(CBlastHit, 0x20)

// The mine's and the torpedo's explosion: every physics object the blast
// sphere of radius p_unk1 touches is pushed away from p_position, with
// p_unk3 at the centre up to p_unk2 at the edge, at a point a little off
// where it was hit. names guessed
// FUNCTION: GRACHTEN 0x00459d60
void FUN_00459d60(const MEVector3& p_position, float p_unk1, float p_unk2, float p_unk3)
{
    CBlastRay blast; // name guessed
    (MEVector3&) blast.m_center = p_position;
    blast.m_radius = p_unk1;
    CBlastHit blastHit;             // name guessed
    MEHit& hit = (MEHit&) blastHit; // name guessed
    for (int i = 0; i < (int) g_world->m_navigators.size(); i++) {
        MEPhysicsNavigator* navigator = dynamic_cast<MEPhysicsNavigator*>(g_world->m_navigators[i]); // name guessed
        if (navigator && navigator->m_control->VTable0x30((MERay*) &blast, &hit, NULL)) {
            MEVector3 direction = hit.m_unk0x00 - p_position; // name guessed
            float distance = direction.Length();              // name guessed
            direction.Scale(1.0f / distance);
            if (distance >= 0.0001 && distance <= p_unk1) {
                float edge = p_unk2; // name guessed
                MEVector3 impulse = direction * ((edge - p_unk3) * (distance / p_unk1) + p_unk3); // name guessed
                MEVector3 point = hit.m_unk0x00 + MEVector3(MERandomFloat(2.0f) - 1.0f, MERandomFloat(2.0f) - 1.0f, MERandomFloat(2.0f) - 1.0f); // name guessed
                navigator->ApplyImpulseAt(impulse, point);
            }
        }
    }
}
