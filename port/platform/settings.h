/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef PORT_SETTINGS_H
#define PORT_SETTINGS_H

// What the port remembers besides the original's own settings, in port.cfg next to the saved
// games. The game is played as it was, or enhanced: then the picture can differ in the ways
// below. How it plays is the same either way, so both share the high scores.

enum PortViewChoice {
    PORT_VIEW_ORIGINAL,
    PORT_VIEW_2X, // of the farthest the original can see, 200 metres
    PORT_VIEW_4X,
    PORT_VIEW_TRACK, // all of it
    PORT_VIEW_COUNT
};

enum PortFogChoice {
    PORT_FOG_ORIGINAL, // from the same part of the view distance on as in the original
    PORT_FOG_LIGHT,    // only in the last part, so that nothing appears out of nowhere
    PORT_FOG_OFF,
    PORT_FOG_COUNT
};

enum PortEdgesChoice {
    PORT_EDGES_ORIGINAL,
    PORT_EDGES_SMOOTH,  // of shapes
    PORT_EDGES_SMOOTHER, // also in textures that are partly see-through, such as railings and trees
    PORT_EDGES_COUNT
};

enum PortTexturesChoice {
    PORT_TEXTURES_ORIGINAL,
    PORT_TEXTURES_SHARP, // where they are seen at an angle
    PORT_TEXTURES_COUNT
};

enum PortWaterChoice {
    PORT_WATER_ORIGINAL,
    PORT_WATER_FINE, // waves as far as it can be seen, and with more detail
    PORT_WATER_COUNT
};

struct PortSettings {
    bool m_fullScreen;
    bool m_enhanced;
    int m_view; // these count only when it is enhanced
    int m_fog;
    int m_edges;
    int m_textures;
    int m_water;
};

extern PortSettings g_portSettings;

void PortLoadSettings();
void PortSaveSettings(); // does nothing without a folder for the saved games

// What to draw: the original's choice when the game isn't enhanced.
PortEdgesChoice PortGetEdges();
PortTexturesChoice PortGetTextures();
PortWaterChoice PortGetWater();

// How far a race can be seen, where the original sees p_original metres.
float PortViewDistance(float p_original);

// How many sectors behind each other the level looks through for what can be seen.
int PortSectorDepth(int p_original);

// Where the fog of a track starts and ends, as parts of the view distance. False for no fog.
bool PortFogRange(float* p_start, float* p_end);

#endif // PORT_SETTINGS_H
