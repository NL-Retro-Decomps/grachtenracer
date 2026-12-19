#include "pickup.h"
#include "sound.h"
#include "boat.h"
#include "missilecontrol.h"
#include "engine/audio/meaudio.h"

// FUNCTION: GRACHTEN 0x00463af0
void CMissilePickUp::VTable0x04()
{
    g_stringTable.GetString(10003);
}

// Fires two missiles, one from each side of the boat, at the same target.
// 94.24%: the original copies the y and z of the position through the FPU
// (fld/fstp) and the x with mov. GetPosition() copies all three with mov
// (93.53%), the constructor written out all three through the FPU; a named
// local did not help.
// FUNCTION: GRACHTEN 0x00463b00
void CMissilePickUp::Use(CBoat* p_boat)
{
    if (!IsUsedUp()) {
        ME3DAudioSource* source = g_audioManager->Get3DSource("Media\\Powerups\\GoHMissileBoat.wav", (MEObject*) p_boat);
        source->VTable0x1c(false);
        source->Release(true);
        MEVector3 side(p_boat->m_matrix.m_unk0x00[0], p_boat->m_matrix.m_unk0x00[4], p_boat->m_matrix.m_unk0x00[8]); // name guessed
        METransform matrix = p_boat->m_matrix;
        matrix.SetPosition(MEVector3(matrix.m_unk0x00[3], matrix.m_unk0x00[7], matrix.m_unk0x00[11]));
        CBoat* target = CMissileControl::FindTarget(p_boat); // name guessed
        g_world->AddChild(new CMissileControl(matrix, MEVector3(side.m_x * -2.0f, 4.0f, side.m_z * -2.0f) + p_boat->m_unk0x94, p_boat, target, false));
        g_world->AddChild(new CMissileControl(matrix, MEVector3(side.m_x * 2.0f, 4.0f, side.m_z * 2.0f) + p_boat->m_unk0x94, p_boat, target, true));
    }
    m_count--;
}
