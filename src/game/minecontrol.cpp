#include "minecontrol.h"

#include "engine/audio/meaudio.h"
#include "game.h"
#include "objectlist.h"
#include "watercontrol.h"

// FUNCTION: GRACHTEN 0x00462990
CMineControl::CMineControl(const METransform& p_matrix, MEControl* p_owner)
    : CFakeFloatingControl(p_matrix, "Media\\Powerups\\w_mine.meo"), m_dropTime(g_game->m_time), m_owner(p_owner)
{
    m_sound = g_audioManager->Get3DSource("Media\\Powerups\\MineExplo.wav", (MEObject*) this);
}

// FUNCTION: GRACHTEN 0x00462a40
CMineControl::~CMineControl()
{
    delete m_sound;
    m_sound = NULL;
}

// FUNCTION: GRACHTEN 0x00462b20
MEParticleSystem* CMineControl::CreateExplosion(const METransform& p_matrix)
{
    return MECreateEffect(p_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\MineExplosion.iff");
}

// GLOBAL: GRACHTEN 0x004ee1f4
static const float g_mineRange = 3.0f; // name guessed

// GLOBAL: GRACHTEN 0x004ee244
static const float g_mineArmTime = 2000.0f; // name guessed: milliseconds before the owner's boat sets it off

// FUNCTION: GRACHTEN 0x00462b50
void CMineControl::VTable0x08()
{
    float rangeSquared = g_mineRange * g_mineRange; // name guessed
    CFakeFloatingControl::VTable0x08();
    unsigned int age = g_game->m_time - m_dropTime; // name guessed
    if (age > 60000) {
        Explode();
        return;
    }
    for (CObjectEntry* entry = g_objectList.m_block.m_first; entry != g_objectList.m_block.m_last; entry++) {
        if ((float) age > g_mineArmTime || (MEControl*) entry->m_unk0x08 != m_owner) {
            MEVector3 position = m_matrix.GetPosition();                               // name guessed
            MEVector3 boat = ((MEControl*) entry->m_unk0x08)->m_matrix.GetPosition(); // name guessed
            if ((position - boat).LengthSquared() < rangeSquared) {
                Explode();
                return;
            }
        }
    }
}

// GLOBAL: GRACHTEN 0x004ee1f8
static const float g_mineBlast = 15.0f; // name guessed

// FUNCTION: GRACHTEN 0x00462c60
void CMineControl::Explode() // name guessed
{
    FUN_00459d60(m_matrix.GetPosition() + MEVector3(0.0f, g_mineBlast * -0.5f, 0.0f), g_mineBlast, 3000.0f, 500.0f);
    MEVector3 position = m_matrix.GetPosition(); // name guessed
    g_objectList.m_unk0x00->m_unk0x20->FUN_00457aa0(MEVector3(position.m_x, position.m_y - 1000.0f, position.m_z), 10.0f);
    g_world->AddChild(MECreateEffect(m_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\MineExplosion.iff"));
    m_sound->VTable0x1c(false);
    m_sound->Release(false);
    m_sound = NULL;
    VTable0x04();
}
