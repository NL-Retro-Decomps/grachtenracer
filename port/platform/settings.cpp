/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "settings.h"

#include <stdio.h>
#include <string.h>

#include "files.h"

static const char* g_settingsFile = "\\port.cfg";

PortSettings g_portSettings = {false, false, PORT_VIEW_4X, PORT_FOG_LIGHT, PORT_EDGES_SMOOTH, PORT_TEXTURES_SHARP, PORT_WATER_FINE};

static int Choice(int p_value, int p_count, int p_default)
{
    return p_value >= 0 && p_value < p_count ? p_value : p_default;
}

void PortLoadSettings()
{
    if (!PortHasSaveFolder()) {
        return;
    }
    FILE* file = PortOpenFile(g_settingsFile, "r");
    if (!file) {
        return;
    }
    char name[32];
    int value;
    while (fscanf(file, "%31s %d", name, &value) == 2) {
        if (!strcmp(name, "fullscreen")) {
            g_portSettings.m_fullScreen = value == 1;
        }
        else if (!strcmp(name, "enhanced")) {
            g_portSettings.m_enhanced = value == 1;
        }
        else if (!strcmp(name, "view")) {
            g_portSettings.m_view = Choice(value, PORT_VIEW_COUNT, PORT_VIEW_4X);
        }
        else if (!strcmp(name, "fog")) {
            g_portSettings.m_fog = Choice(value, PORT_FOG_COUNT, PORT_FOG_LIGHT);
        }
        else if (!strcmp(name, "edges")) {
            g_portSettings.m_edges = Choice(value, PORT_EDGES_COUNT, PORT_EDGES_SMOOTH);
        }
        else if (!strcmp(name, "textures")) {
            g_portSettings.m_textures = Choice(value, PORT_TEXTURES_COUNT, PORT_TEXTURES_SHARP);
        }
        else if (!strcmp(name, "water")) {
            g_portSettings.m_water = Choice(value, PORT_WATER_COUNT, PORT_WATER_FINE);
        }
    }
    fclose(file);
}

void PortSaveSettings()
{
    if (!PortHasSaveFolder()) {
        return;
    }
    FILE* file = PortOpenFile(g_settingsFile, "w");
    if (!file) {
        fprintf(stderr, "The settings will not be remembered.\n");
        return;
    }
    fprintf(file, "fullscreen %d\nenhanced %d\nview %d\nfog %d\nedges %d\ntextures %d\nwater %d\n",
            g_portSettings.m_fullScreen ? 1 : 0, g_portSettings.m_enhanced ? 1 : 0, g_portSettings.m_view,
            g_portSettings.m_fog, g_portSettings.m_edges, g_portSettings.m_textures, g_portSettings.m_water);
    fclose(file);
}

PortEdgesChoice PortGetEdges()
{
    return g_portSettings.m_enhanced ? (PortEdgesChoice) g_portSettings.m_edges : PORT_EDGES_ORIGINAL;
}

PortTexturesChoice PortGetTextures()
{
    return g_portSettings.m_enhanced ? (PortTexturesChoice) g_portSettings.m_textures : PORT_TEXTURES_ORIGINAL;
}

PortWaterChoice PortGetWater()
{
    return g_portSettings.m_enhanced ? (PortWaterChoice) g_portSettings.m_water : PORT_WATER_ORIGINAL;
}

float PortViewDistance(float p_original)
{
    if (g_portSettings.m_enhanced) {
        switch (g_portSettings.m_view) {
        case PORT_VIEW_2X:
            return 400.0f;
        case PORT_VIEW_4X:
            return 800.0f;
        case PORT_VIEW_TRACK:
            return 3000.0f;
        }
    }
    return p_original;
}

int PortSectorDepth(int p_original)
{
    return g_portSettings.m_enhanced && g_portSettings.m_view != PORT_VIEW_ORIGINAL ? 40 : p_original;
}

bool PortFogRange(float* p_start, float* p_end)
{
    if (g_portSettings.m_enhanced) {
        if (g_portSettings.m_fog == PORT_FOG_OFF) {
            return false;
        }
        if (g_portSettings.m_fog == PORT_FOG_LIGHT) {
            // Halfway between where it started and the farthest there is to see.
            *p_start = (*p_start + 1.0f) * 0.5f;
            *p_end = 1.0f;
        }
    }
    return true;
}
