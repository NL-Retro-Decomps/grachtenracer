/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "chooser.h"

#include <SDL3/SDL.h>

#include <vector>

#include "files.h"
#include "licence.h"

// The text is SDL's own small font, 8 by 8 pixels in a picture of this size. That is a third of
// a Steam Deck's screen, so there every pixel becomes 3 by 3.
static const int WIDTH = 426;
static const int HEIGHT = 266;
static const int MARGIN = 13;
static const int COLUMNS = (WIDTH - 2 * MARGIN) / SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;
static const float NOTICE_Y = 248.0f;
static const float LINK_ORG_X = (float) MARGIN;
static const float LINK_ORG_W = 16.0f * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE; // "NL Retro Decomps"
static const float LINK_MID_X = LINK_ORG_X + LINK_ORG_W;
static const float LINK_LIC_X = LINK_MID_X + 26.0f * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE; // " | GPL-3.0, no warranty | "
static const float LINK_LIC_W = 7.0f * SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE; // "Licence"

class Chooser {
public:
    Chooser(const std::string& p_to)
        : m_to(p_to), m_window(NULL), m_renderer(NULL), m_answer(0), m_waiting(false), m_copying(false), m_stopped(false), m_done(false),
          m_drawn(0)
    {
    }

    ~Chooser()
    {
        for (SDL_Gamepad* gamepad : m_gamepads) {
            SDL_CloseGamepad(gamepad);
        }
        SDL_DestroyRenderer(m_renderer);
        SDL_DestroyWindow(m_window);
        SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
    }

    ChooserResult Run()
    {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            return CHOOSER_FAILED;
        }
        SDL_InitSubSystem(SDL_INIT_GAMEPAD); // the keyboard and the mouse work without it
        m_answer = SDL_RegisterEvents(1);
        m_window = SDL_CreateWindow("Grachten Racer", WIDTH * 2, HEIGHT * 2, SDL_WINDOW_RESIZABLE);
        m_renderer = m_window ? SDL_CreateRenderer(m_window, SDL_SOFTWARE_RENDERER) : NULL;
        if (!m_renderer || !m_answer) {
            return CHOOSER_FAILED;
        }
        SDL_SetRenderLogicalPresentation(m_renderer, WIDTH, HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);
        while (!m_stopped && !m_done) {
            Draw(-1.0f);
            SDL_Event event;
            if (SDL_WaitEventTimeout(&event, 100)) {
                do {
                    HandleEvent(event);
                } while (!m_stopped && !m_done && SDL_PollEvent(&event));
            }
        }
        return m_done ? CHOOSER_DONE : CHOOSER_STOPPED;
    }

private:
    // SDL may call this from another thread, so it only passes the answer on.
    static void SDLCALL HandleAnswer(void* p_chooser, const char* const* p_files, int)
    {
        SDL_Event event;
        SDL_zero(event);
        event.type = ((Chooser*) p_chooser)->m_answer;
        event.user.code = p_files != NULL;
        event.user.data1 = !p_files ? SDL_strdup(SDL_GetError()) : *p_files ? SDL_strdup(*p_files) : NULL;
        SDL_PushEvent(&event);
    }

    void HandleEvent(const SDL_Event& p_event)
    {
        if (p_event.type == m_answer) {
            char* text = (char*) p_event.user.data1;
            m_waiting = false;
            if (!p_event.user.code) {
                SDL_Log("No window to choose a folder: %s", text ? text : "");
                m_message = "Can't open a window to choose a folder. On a Steam Deck, start this once in Desktop Mode.";
            }
            else if (text) {
                Copy(text);
            }
            SDL_free(text);
            return;
        }
        switch (p_event.type) {
        case SDL_EVENT_QUIT:
            m_stopped = true;
            break;
        case SDL_EVENT_KEY_DOWN:
            if (p_event.key.key == SDLK_ESCAPE) {
                m_stopped = true;
            }
            else if (!p_event.key.repeat && p_event.key.key == SDLK_L) {
                PortShowLicenceDialog(m_window);
            }
            else if (!p_event.key.repeat && (p_event.key.key == SDLK_RETURN || p_event.key.key == SDLK_KP_ENTER)) {
                Ask();
            }
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            float lx = 0.0f, ly = 0.0f;
            SDL_RenderCoordinatesFromWindow(m_renderer, p_event.button.x, p_event.button.y, &lx, &ly);
            if (ly >= NOTICE_Y - 4.0f && lx >= LINK_ORG_X && lx < LINK_ORG_X + LINK_ORG_W) {
                PortOpenRepoUrl();
            }
            else if (ly >= NOTICE_Y - 4.0f && lx >= LINK_LIC_X && lx < LINK_LIC_X + LINK_LIC_W) {
                PortShowLicenceDialog(m_window);
            }
            else {
                Ask();
            }
            break;
        }
        case SDL_EVENT_GAMEPAD_ADDED:
            if (SDL_Gamepad* gamepad = SDL_OpenGamepad(p_event.gdevice.which)) {
                m_gamepads.push_back(gamepad);
            }
            break;
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
            if (p_event.gbutton.button == SDL_GAMEPAD_BUTTON_EAST) {
                m_stopped = true;
            }
            else if (p_event.gbutton.button == SDL_GAMEPAD_BUTTON_SOUTH) {
                Ask();
            }
            break;
        }
    }

    void Ask()
    {
        // While it copies this can't be asked, only stopped.
        if (!m_waiting && !m_copying) {
            m_waiting = true;
            m_message.clear();
            SDL_ShowOpenFolderDialog(HandleAnswer, this, m_window, NULL, false);
        }
    }

    void Copy(const std::string& p_from)
    {
        std::string error;
        m_copying = true;
        m_done = PortCopyGame(p_from, m_to, HandleProgress, this, error);
        m_copying = false;
        m_message = error;
    }

    static bool HandleProgress(unsigned long long p_done, unsigned long long p_total, void* p_chooser)
    {
        Chooser* chooser = (Chooser*) p_chooser;
        Uint64 now = SDL_GetTicks();
        if (now - chooser->m_drawn >= 33) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                chooser->HandleEvent(event);
            }
            chooser->Draw(p_total ? (float) ((double) p_done / p_total) : 1.0f);
            chooser->m_drawn = now;
        }
        return !chooser->m_stopped;
    }

    // Writes text from p_y down, and gives where the next line goes.
    float Write(float p_y, const std::string& p_text)
    {
        size_t start = 0;
        while (start < p_text.size()) {
            size_t end = p_text.size();
            if (end - start > (size_t) COLUMNS) {
                end = p_text.rfind(' ', start + COLUMNS);
                if (end == std::string::npos || end <= start) {
                    end = start + COLUMNS; // a long path
                }
            }
            SDL_RenderDebugText(m_renderer, MARGIN, p_y, p_text.substr(start, end - start).c_str());
            p_y += 12;
            start = end + (end < p_text.size() && p_text[end] == ' ');
        }
        return p_y + 8;
    }

    // p_progress: how much is copied, from 0 to 1; below 0 when it isn't copying.
    void Draw(float p_progress)
    {
        SDL_SetRenderDrawColor(m_renderer, 16, 36, 58, 255);
        SDL_RenderClear(m_renderer);
        SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255);
        SDL_SetRenderScale(m_renderer, 2.0f, 2.0f);
        SDL_RenderDebugText(m_renderer, MARGIN / 2.0f, MARGIN / 2.0f, "Grachten Racer");
        SDL_SetRenderScale(m_renderer, 1.0f, 1.0f);
        float y = 44;
        if (p_progress >= 0.0f) {
            y = Write(y, "Copying your game. This is needed only once.");
            SDL_FRect bar = {(float) MARGIN, y, WIDTH - 2.0f * MARGIN, 14};
            SDL_RenderRect(m_renderer, &bar);
            bar.w *= p_progress;
            SDL_RenderFillRect(m_renderer, &bar);
            Write(y + 26, "B or Escape: stop");
        }
        else {
            y = Write(y, "You need your own copy of the game, installed. No game files come with this program.");
            y = Write(y, "Choose the folder where it is installed: the one with the folder Media in it. "
                         "The game is copied from there, about 150 MB. Your own folder stays as it is.");
            if (m_waiting) {
                y = Write(y, "Choose the folder in the other window. No other window? On a Steam Deck, "
                             "start this once in Desktop Mode.");
            }
            else {
                y = Write(y, "A, Enter or a click: choose the folder");
            }
            y = Write(y, "B or Escape: stop");
            SDL_SetRenderDrawColor(m_renderer, 255, 208, 96, 255);
            Write(y, m_message);
        }
        // Unobtrusive one-line legal notice at the bottom of the start window.
        SDL_SetRenderDrawColor(m_renderer, 159, 211, 230, 255);
        SDL_RenderDebugText(m_renderer, LINK_ORG_X, NOTICE_Y, "NL Retro Decomps");
        SDL_RenderLine(m_renderer, LINK_ORG_X, NOTICE_Y + 9.0f, LINK_ORG_X + LINK_ORG_W, NOTICE_Y + 9.0f);
        SDL_SetRenderDrawColor(m_renderer, 210, 222, 235, 255);
        SDL_RenderDebugText(m_renderer, LINK_MID_X, NOTICE_Y, " | GPL-3.0, no warranty | ");
        SDL_SetRenderDrawColor(m_renderer, 159, 211, 230, 255);
        SDL_RenderDebugText(m_renderer, LINK_LIC_X, NOTICE_Y, "Licence");
        SDL_RenderLine(m_renderer, LINK_LIC_X, NOTICE_Y + 9.0f, LINK_LIC_X + LINK_LIC_W, NOTICE_Y + 9.0f);
        SDL_RenderPresent(m_renderer);
    }

    std::string m_to;
    std::string m_message; // what went wrong the last time
    SDL_Window* m_window;
    SDL_Renderer* m_renderer;
    std::vector<SDL_Gamepad*> m_gamepads;
    Uint32 m_answer; // the event with the chosen folder
    bool m_waiting;  // for that
    bool m_copying;
    bool m_stopped;
    bool m_done;
    Uint64 m_drawn;
};

ChooserResult ChooseGame(const std::string& p_to)
{
    return Chooser(p_to).Run();
}
