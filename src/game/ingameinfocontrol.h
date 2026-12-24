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
    void SetUpMap(); // 0x004450b0, name guessed: m_unk0xa8, the level's map
    void SetUpInfo();  // 0x00445310, name guessed: m_unk0xd8, in_game_info.bmp
    void SetUpInfo3(); // 0x004455c0, name guessed: m_unk0x108, in_game_info.bmp
    void SetUpInfo2(); // 0x004457d0, name guessed: m_unk0x138, in_game_info.bmp
    void SetUpTexts(); // 0x00445a70, name guessed: m_unk0x168 to m_unk0x170
    void PlaceTexts(); // name guessed: m_unk0x168 to m_unk0x170 on the screen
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

    MEControl* m_unk0xa0;        // 0xa0
    CBoatControl* m_unk0xa4;     // 0xa4, m_unk0xa0 if it is a boat
    MEFace m_unk0xa8;            // 0xa8
    MEFace m_unk0xd8;            // 0xd8
    MEFace m_unk0x108;           // 0x108
    MEFace m_unk0x138;           // 0x138
    MERefPtr<MEReferencable> m_unk0x168; // 0x168
    MERefPtr<MEReferencable> m_unk0x16c; // 0x16c
    MERefPtr<MEReferencable> m_unk0x170; // 0x170
    MERefPtr<MEReferencable> m_unk0x174; // 0x174
    MESize2 m_waypoint;         // 0x178, name guessed: world X and Z of the next waypoint
    MESize2 m_mapPosition;       // 0x180, name guessed: where the map is drawn
    MESize2 m_mapSize;           // 0x188, name guessed
    // The countdown's number, or "Go" (2.0 at 0x1b8) once it is over.
    // Inlined into CRaceModule::UpdateState. names guessed
    void SetCountdown(int p_count)
    {
        if (p_count < 1) {
            m_unk0x1b8 = 2.0f;
        }
        else {
            m_unk0x1b8 = 0.0f;
            m_unk0x1bc = p_count;
        }
    }

    bool m_unk0x190;             // 0x190, name guessed: set when the race runs (CRaceModule::UpdateState)
    undefined m_unk0x191[0x03];  // 0x191
    float m_unk0x194;            // 0x194, name guessed: HUD slide-in progress (0 to 1)
    bool m_unk0x198;             // 0x198, CGameModule sets it while the game is paused
    bool m_unk0x199;             // 0x199, from the app's entry (0x0d) when the control is made
    undefined m_unk0x19a[0x02];  // 0x19a
    float m_unk0x19c;            // 0x19c, name guessed: pickup texture index
    float m_unk0x1a0;            // 0x1a0, name guessed: angle for the pickup icon's height
    bool m_unk0x1a4;             // 0x1a4, name guessed: the last lap was a record
    undefined m_unk0x1a5[0x03];  // 0x1a5
    float m_unk0x1a8;            // 0x1a8, name guessed: how long the record note stays
    float m_unk0x1ac;            // 0x1ac, name guessed: time left before toggling lap/position text
    int m_unk0x1b0;              // 0x1b0, name guessed: 0 = lap, 1 = position
    int m_unk0x1b4;              // 0x1b4
    float m_unk0x1b8;            // 0x1b8, name guessed: the countdown sets 2 when it reaches 0
    int m_unk0x1bc;              // 0x1bc, name guessed: the countdown's number
    int m_unk0x1c0;              // 0x1c0, -1 at first
    float m_unk0x1c4;            // 0x1c4, 1 at first
    MESize2 m_frameSize;         // 0x1c8, name guessed: size of the map frame tiles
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
