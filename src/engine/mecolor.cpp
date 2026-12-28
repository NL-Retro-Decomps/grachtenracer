/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/me3dapi.h"

// GLOBAL: GRACHTEN 0x00523318
MEColor g_colorBlack(0, 0, 0);

// GLOBAL: GRACHTEN 0x00523314
MEColor g_colorWhite(0xff, 0xff, 0xff);

// GLOBAL: GRACHTEN 0x00523310
MEColor g_colorRed(0xff, 0, 0);

// GLOBAL: GRACHTEN 0x0052330c
MEColor g_colorGreen(0, 0xff, 0);

// GLOBAL: GRACHTEN 0x00523308
MEColor g_colorBlue(0, 0, 0xff);

// GLOBAL: GRACHTEN 0x00523304
MEColor g_colorYellow(0xff, 0xff, 0);

// GLOBAL: GRACHTEN 0x00523300
MEColor g_colorMagenta(0xff, 0, 0xff);

// GLOBAL: GRACHTEN 0x005232fc
MEColor g_colorCyan(0, 0xff, 0xff);

// FUNCTION: GRACHTEN 0x00484930
void MEColor::Add(const MEColor& p_other)
{
    m_red = p_other.m_red + m_red >= 0xff ? 0xff : p_other.m_red + m_red;
    m_green = p_other.m_green + m_green >= 0xff ? 0xff : p_other.m_green + m_green;
    m_blue = p_other.m_blue + m_blue >= 0xff ? 0xff : p_other.m_blue + m_blue;
    m_alpha = p_other.m_alpha + m_alpha >= 0xff ? 0xff : p_other.m_alpha + m_alpha;
}

// FUNCTION: GRACHTEN 0x004849b0
void MEColor::Lerp(const MEColor& p_to, float p_amount)
{
    if (p_amount >= 1.0f) {
        m_red = p_to.m_red;
        m_green = p_to.m_green;
        m_blue = p_to.m_blue;
    }
    else if (p_amount >= 0.0f) {
        m_red = (p_to.m_red - m_red) * p_amount + m_red;
        m_green = (p_to.m_green - m_green) * p_amount + m_green;
        m_blue = (p_to.m_blue - m_blue) * p_amount + m_blue;
    }
}
