/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/meconfig.h"

// The port's version of src/engine/medisplayconfig.cpp: the display settings.
// The original also makes the renderer they ask for. The port has one renderer,
// and platform/mesdlgpu.cpp doesn't look at these.

MEDisplayConfig::MEDisplayConfig()
    : m_api(0), m_width(640), m_height(480), m_bitDepth(32), m_windowed(false), m_device(),
      m_glLibrary(""), m_no8BitTextures(false)
{
    m_noMipMapping = false;
}

bool MEDisplayConfig::IsSoftwareMode() const
{
    return false;
}
