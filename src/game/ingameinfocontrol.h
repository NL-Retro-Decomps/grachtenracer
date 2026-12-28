/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef INGAMEINFOCONTROL_H
#define INGAMEINFOCONTROL_H

#include "engine/mecontrol.h"
#include "game/mesize2vector.h"

class CBoatControl;

// VTABLE: GRACHTEN 0x004ed74c
// SIZE 0x1fc
class CInGameInfoControl : public MEControl {
public:
    CInGameInfoControl();
    // FUNCTION: GRACHTEN 0x00443f40
    // CInGameInfoControl::`scalar deleting destructor'
    virtual ~CInGameInfoControl();
    void Update();        // vtable+0x08
    void Draw();          // vtable+0x0c
    float GetDrawDepth(); // vtable+0x1c, METextControl's distance
    CString GetName();    // vtable+0x24

    static float ScreenAspect() // name guessed
    {
        const RECT& viewport = g_3dAPI->m_viewport;
        return (float) (viewport.bottom - viewport.top) / (viewport.right - viewport.left);
    }

    void SetTarget(MEControl* p_target); // name guessed: the boat the display follows
    MESize2 ToMap(const MEVector3& p_position); // name guessed: where a point of the level lies on the map, 0 to 1

    // The constructor (0x00443c40) sets up the four faces with these.
    void SetUpMap();       // 0x004450b0, name guessed: m_mapFace, the level's map
    void SetUpMarkers();   // 0x00445310, m_markersFace, in_game_info.bmp
    void SetUpGauges();    // 0x004455c0, m_gaugesFace, in_game_info.bmp
    void SetUpCountdown(); // 0x004457d0, m_countdownFace, in_game_info.bmp
    void SetUpTexts();     // 0x00445a70, name guessed: m_timeText to m_sectorText
    void PlaceTexts(); // m_timeText to m_sectorText on the screen
    // Moves points of the map texture to where the map is drawn. name guessed
    void ToScreen(std::vector<MESize2>& p_points);
    // One point of the map texture on the screen; without p_place only scaled
    // to the map's size. names guessed
    MEVector3 ToScreen(const MESize2& p_point, bool p_place);
    CString FormatTime(float p_seconds); // name guessed: minutes, seconds and hundredths
    MESize2 MapHeading(const METransform& p_matrix); // name guessed: does not use the control
    // Colours the model at 0x174: p_color where the vertex lies in front,
    // half as bright behind. name guessed
    void SetModelColor(const MEColor& p_color);
    void ToView(MESize2& p_point); // name guessed: in place
    // Shows the part of the map around the view's centre on the map quad.
    // name guessed
    void UpdateMapQuad(); // 0x00445c70
    void UpdateMapMarkers(); // 0x004460a0, name guessed
    void UpdateGauges(); // 0x00447100, name guessed
    void UpdateCountdown(); // 0x00447cf0, name guessed

    MEControl* m_target;                     // 0xa0
    CBoatControl* m_boat;                    // 0xa4, m_target if it is a boat
    MEFace m_mapFace;                        // 0xa8
    MEFace m_markersFace;                    // 0xd8
    MEFace m_gaugesFace;                     // 0x108
    MEFace m_countdownFace;                  // 0x138
    MERefPtr<MEReferencable> m_timeText;     // 0x168
    MERefPtr<MEReferencable> m_lapText;      // 0x16c
    MERefPtr<MEReferencable> m_sectorText;   // 0x170
    MERefPtr<MEReferencable> m_pointerModel; // 0x174
    MESize2 m_waypoint;                      // 0x178, name guessed: world X and Z of the next waypoint
    MESize2 m_mapPosition;                   // 0x180, name guessed: where the map is drawn
    MESize2 m_mapSize;                       // 0x188, name guessed
    // The countdown's number, or "Go" (2.0 at 0x1b8) once it is over.
    // Inlined into CRaceModule::UpdateState. names guessed
    void SetCountdown(int p_count)
    {
        if (p_count < 1) {
            m_countdownTime = 2.0f;
        }
        else {
            m_countdownTime = 0.0f;
            m_countdown = p_count;
        }
    }

    bool m_shown;               // 0x190, slides the display in; set while the race runs
    undefined m_unk0x191[0x03]; // 0x191
    float m_slide;              // 0x194, HUD slide-in progress (0 to 1)
    bool m_fullMap;             // 0x198, the whole map over the screen; set while the game is paused
    bool m_rotatesMap;          // 0x199, from the app's entry (0x0d) when the control is made
    undefined m_unk0x19a[0x02]; // 0x19a
    float m_pickUpIcon;         // 0x19c, pickup texture index
    float m_pickUpAngle;        // 0x1a0, angle for the pickup icon's height
    bool m_isRecord;            // 0x1a4, the last lap was a record
    undefined m_unk0x1a5[0x03]; // 0x1a5
    float m_lapNoteTime;        // 0x1a8, how long the record note stays
    float m_toggleTime;         // 0x1ac, time left before toggling lap/position text
    int m_shownLine;            // 0x1b0, 0 = lap, 1 = position
    int m_place;                // 0x1b4, in the race
    float m_countdownTime;      // 0x1b8, the countdown sets 2 when it reaches 0
    int m_countdown;            // 0x1bc, the countdown's number
    int m_lastWaypoint;         // 0x1c0, the one the pointer showed last, or -1
    float m_pointerScale;       // 0x1c4, it grows at a new waypoint
    MESize2 m_frameSize;        // 0x1c8, name guessed: size of the map frame tiles
    // The view that ToView maps into. names guessed
    MESize2 m_viewPosition;      // 0x1d0, name guessed
    MESize2 m_viewSize;          // 0x1d8, name guessed
    float m_viewRange;           // 0x1e0, name guessed: ToView divides by it
    MESize2 m_viewCenter;        // 0x1e4, name guessed
    // A 2x2 rotation, row by row. names guessed
    MESize2 m_viewTurn0;         // 0x1ec
    MESize2 m_viewTurn1;         // 0x1f4
};

#endif // INGAMEINFOCONTROL_H
