/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "show.h"

#include <math.h>

#include "engine/mecontrol.h"
#include "game/gameinfo.h"
#include "text.h"

// The boats of the characters, one at a time, in the engine's own world with
// the lights of the game's menus. Until the game itself runs, this shows that
// the models, the textures and the renderer work.
class BoatShow : public Show {
public:
    BoatShow(CGameInfo* p_info, int p_boat) : m_info(p_info), m_current(p_boat), m_control(NULL), m_angle(0.6f)
    {
        MEWorld* world = new MEWorld; // becomes g_world
        world->SetFog(MEFog(0));
        m_ambient = new MEAmbientLightControl(g_colorWhite, 0.5f, NULL);
        m_directional = new MEDirectionalLightControl(g_colorWhite, 0.4f, MEVector3(0.0f, 0.0f, 1.0f), NULL);
        world->AddChild(m_ambient);
        world->AddChild(m_directional);
    }

    ~BoatShow() { MERelease(g_world); }

    bool Open() { return Load(m_current); }

    bool HandleKey(SDL_Keycode p_key)
    {
        if (p_key == SDLK_LEFT) {
            Load(m_current - 1);
        }
        else if (p_key == SDLK_RIGHT) {
            Load(m_current + 1);
        }
        return Show::HandleKey(p_key);
    }

    bool Load(int p_index)
    {
        int count = (int) m_info->GetCharacters().size();
        m_current = (p_index % count + count) % count;
        CCharacterInfo* character = m_info->GetCharacters()[m_current];
        if (m_control) {
            g_world->RemoveChild(m_control);
        }
        m_control = new MEModelControl(METransform(), character->m_model);
        g_world->AddChild(m_control);
        m_box = m_control->m_model->m_box;
        printf("%s: %s, %d triangles\n", ToUtf8(character->m_name).c_str(), (const char*) character->m_model,
               m_control->m_model->GetTriangleCount());
        fflush(stdout);
        return m_control->m_model->GetTriangleCount() > 0;
    }

    bool Draw(float p_seconds)
    {
        m_angle += p_seconds * 0.8f;
        // The camera goes around the middle of the boat and looks down a little.
        const float fov = 1.0f;
        MEVector3 low(m_box.m_minX, m_box.m_minY, m_box.m_minZ);
        MEVector3 high(m_box.m_maxX, m_box.m_maxY, m_box.m_maxZ);
        MEVector3 centre = (low + high) * 0.5f;
        float radius = (high - low).Length() * 0.5f;
        float distance = radius * 2.2f;
        const float down = 0.35f;
        MEVector3 forward(sin(m_angle) * cos(down), -sin(down), cos(m_angle) * cos(down));
        MEVector3 right(cos(m_angle), 0.0f, -sin(m_angle));
        MEVector3 up = forward.Cross(right);
        MEVector3 eye = centre - forward * distance;
        METransform view;
        const MEVector3* rows[3] = {&right, &up, &forward};
        for (int i = 0; i < 3; i++) {
            view.m_values[i * 4 + 0] = rows[i]->m_x;
            view.m_values[i * 4 + 1] = rows[i]->m_y;
            view.m_values[i * 4 + 2] = rows[i]->m_z;
            view.m_values[i * 4 + 3] = -rows[i]->Dot(eye);
        }
        // As the menus do it: the light is behind the camera, to the left and
        // below. The direction is the one towards the light.
        MEVector3 light = right * -0.5f + up * -0.25f - forward;
        m_directional->SetDirection(light * (1.0f / light.Length()));

        g_world->Update();
        g_3dAPI->BeginScene();
        g_3dAPI->SetViewport(NULL);
        g_3dAPI->Clear(MEColor(23, 69, 92));
        g_3dAPI->SetPerspective(radius * 0.05f, distance + radius * 4.0f, fov);
        g_3dAPI->SetViewTransform(view);
        g_world->Draw();
        g_3dAPI->EndScene();
        g_3dAPI->Flip();
        return true;
    }

private:
    CGameInfo* m_info;
    int m_current;
    MEAmbientLightControl* m_ambient;
    MEDirectionalLightControl* m_directional;
    MEModelControl* m_control; // the world has the reference
    MEBoundingBox m_box;
    float m_angle;
};

Show* MakeBoatShow(CGameInfo* p_info, int p_boat)
{
    return new BoatShow(p_info, p_boat);
}
