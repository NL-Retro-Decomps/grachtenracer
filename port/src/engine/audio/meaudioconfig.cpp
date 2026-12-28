/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meconfig.h"

// The port's version of src/engine/audio/meaudioconfig.cpp: the sound settings.
// The original also starts the sound driver they ask for.
MEAudioConfig::MEAudioConfig() : m_driver(1), m_voices(12), m_musicVolume(1.0f), m_effectsVolume(1.0f)
{
}
