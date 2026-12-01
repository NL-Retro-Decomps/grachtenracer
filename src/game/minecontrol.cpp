#include "minecontrol.h"

#include "engine/audio/meaudio.h"
#include "game.h"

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
void CMineControl::CreateExplosion(const METransform& p_matrix)
{
    MECreateEffect(p_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\MineExplosion.iff");
}
