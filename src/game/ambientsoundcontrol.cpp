#include "ambientsoundcontrol.h"

#include "engine/memath.h"
#include "game/game.h"

// STUB: GRACHTEN 0x0040ebb0
CAmbientSoundControl::CAmbientSoundControl(undefined4 p_unk) : MEModelControl(METransform(), NULL)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0040ee30
void CAmbientSoundControl::EnableWithWaits() // name guessed
{
    m_unk0xb8 = true;
    m_minWait = 1000;
    m_randomWait = 5000;
    m_wait = 0;
}

// FUNCTION: GRACHTEN 0x0040ee60
MEBoundingBox CAmbientSoundControl::VTable0x14()
{
    MEVector3 position = m_matrix.GetPosition();
    return MEBoundingBox(-1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f).Moved(position);
}

// FUNCTION: GRACHTEN 0x0040eec0
void CAmbientSoundControl::VTable0x08()
{
    if (!m_unk0xb8) {
        return;
    }
    if (m_sound && !m_sound->IsPlaying()) {
        m_wait -= g_game->m_frameTime;
        if (m_wait < 0) {
            m_sound->VTable0x1c(false);
            m_wait = MERandom(m_randomWait) + m_minWait;
        }
    }
    MEModelControl::VTable0x08();
}

// The inlined ~MEModelControl releases the vector's elements through an
// out-of-line MEReferencable::Release. The original linker folded that copy
// into the identical 0x00404530; ours (/DEBUG, no /OPT:ICF) keeps it apart, so
// that one call differs.
// FUNCTION: GRACHTEN 0x0040ef50
CAmbientSoundControl::~CAmbientSoundControl()
{
    delete m_sound;
    m_sound = NULL;
}
