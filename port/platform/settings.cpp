#include "settings.h"

#include <stdio.h>
#include <string.h>

#include "files.h"

static const char* g_settingsFile = "\\port.cfg";

PortSettings g_portSettings = {false, false, PORT_VIEW_4X, PORT_FOG_LIGHT};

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
    fprintf(file, "fullscreen %d\nenhanced %d\nview %d\nfog %d\n", g_portSettings.m_fullScreen ? 1 : 0,
            g_portSettings.m_enhanced ? 1 : 0, g_portSettings.m_view, g_portSettings.m_fog);
    fclose(file);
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
