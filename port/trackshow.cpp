/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "show.h"

#include "engine/mecontrol.h"
#include "engine/meinput.h"
#include "game/game.h"
#include "game/gameinfo.h"
#include "game/objectlist.h"
#include "text.h"

// The original only makes this camera in its level editor, and has its
// constructor there (src/game/leveleditor.cpp).
MEStrafingCamera::MEStrafingCamera() : MECameraControl(NULL), m_yaw(0.0f), m_pitch(0.0f), m_roll(0.0f)
{
}

// A track of the game, loaded and drawn by the game's own code as in
// CGameModule, with the camera of the level editor: the arrow keys move it, the
// mouse turns it, Shift is slower, and Ctrl makes up and down go up and down.
class TrackShow : public Show {
public:
    TrackShow(CGameInfo* p_info, int p_track) : m_current(p_track), m_camera(NULL)
    {
        for (int i = 0; i < (int) p_info->GetChampionships().size(); i++) {
            std::vector<CTrackInfo*>& tracks = p_info->GetChampionships()[i]->GetTracks();
            m_tracks.insert(m_tracks.end(), tracks.begin(), tracks.end());
        }
    }

    ~TrackShow() { Close(); }

    bool Open() { return Load(m_current); }

    bool WantsMouse() { return true; }

    bool HandleKey(SDL_Keycode p_key)
    {
        if (p_key == SDLK_PAGEUP) {
            Load(m_current - 1);
        }
        else if (p_key == SDLK_PAGEDOWN) {
            Load(m_current + 1);
        }
        return Show::HandleKey(p_key);
    }

    bool Draw(float)
    {
        g_game->Update();
        MEReadInput();
        g_world->Update();
        g_3dAPI->BeginScene();
        g_3dAPI->Clear(g_world->m_fog.m_color);
        g_3dAPI->SetPerspective(0.1f, 200.0f, m_camera->GetFieldOfView()); // the farthest view distance there is
        m_camera->SetView();
        g_world->Draw();
        g_3dAPI->EndScene();
        g_3dAPI->Flip();
        return true;
    }

private:
    bool Load(int p_index)
    {
        int count = (int) m_tracks.size();
        if (count == 0) {
            return false;
        }
        Close();
        m_current = (p_index % count + count) % count;
        CTrackInfo* track = m_tracks[m_current];
        printf("Loading %s\n", ToUtf8(track->m_name).c_str());
        fflush(stdout);

        g_objectList.SetSources(track);
        new MEWorld; // becomes g_world
        g_objectList.m_scenery->AddToWorld();
        g_objectList.m_stage->AddToWorld();
        g_world->SetFog(g_objectList.m_stage->m_fog);

        // Behind the first starting place, a little above the water.
        METransform place;
        if (!g_objectList.m_stage->m_startPoints.empty()) {
            place = g_objectList.m_stage->m_startPoints[0].GetTransform();
        }
        MEVector3 forward = place.GetAxisZ();
        m_camera = new MEStrafingCamera;
        m_camera->m_yaw = atan2(forward.m_x, forward.m_z);
        m_camera->m_matrix.SetPosition(place.GetPosition() - forward * 10.0f + MEVector3(0.0f, 4.0f, 0.0f));
        g_world->AddChild(m_camera);
        g_game->Update();
        g_game->Update();
        return g_objectList.m_scenery->m_level;
    }

    // As CGameModule::Close.
    void Close()
    {
        if (g_objectList.m_scenery) {
            g_objectList.m_scenery->EnableAmbientSounds(false);
        }
        MERelease(g_world);
        m_camera = NULL;
    }

    std::vector<CTrackInfo*> m_tracks; // of all championships
    int m_current;
    MEStrafingCamera* m_camera; // the world has the reference
};

Show* MakeTrackShow(CGameInfo* p_info, int p_track)
{
    return new TrackShow(p_info, p_track);
}
