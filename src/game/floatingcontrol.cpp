#include "boatcontrol.h"

#include "engine/audio/meaudio.h"

DECOMP_SIZE_ASSERT(CFloatingControl, 0xc8)

// FUNCTION: GRACHTEN 0x00441d00
CFloatingControl::CFloatingControl() : MEModelControl(METransform(), NULL), m_unk0xc4(0)
{
    m_splash = g_audioManager->Get3DSource("Media\\Boats\\Splash.wav", (MEObject*) this);
    m_bigSplash = g_audioManager->Get3DSource("Media\\Boats\\SplashBig.wav", (MEObject*) this);
}

// The inlined ~MEModelControl releases the vector's elements through an
// out-of-line MEReferencable::Release. The original linker folded that copy
// into the identical 0x00404530; ours (/DEBUG, no /OPT:ICF) keeps it apart, so
// that one call differs.
// FUNCTION: GRACHTEN 0x00441dc0
CFloatingControl::~CFloatingControl()
{
    delete m_bigSplash;
    m_bigSplash = NULL;
    delete m_splash;
    m_splash = NULL;
}

// FUNCTION: GRACHTEN 0x00441eb0
void CFloatingControl::CreateSplash(const METransform& p_matrix, const CThreeDwords& p_offset)
{
    MECreateEffect(p_matrix, p_offset, "Media\\Boats\\Splash.iff");
}
