#include "engine/meconfig.h"

DECOMP_SIZE_ASSERT(MEAudioConfig, 0x10)

// FUNCTION: GRACHTEN 0x00475000
MEAudioConfig::MEAudioConfig() : m_unk0x00(1), m_unk0x04(12), m_unk0x08(1.0f), m_unk0x0c(1.0f)
{
}
