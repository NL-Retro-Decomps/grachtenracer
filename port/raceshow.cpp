#include "show.h"

#include "game/boatcontrol.h"
#include "game/gameinfo.h"
#include "game/grachtenapp.h"
#include "game/objectlist.h"
#include "game/racemodule.h"
#include "game/screens.h"
#include "text.h"

// The quick race of the game, all of it the original code: the countdown, the
// boats, the laps and the results. The menus that choose the track and the
// character aren't here yet, so this does it.
class RaceShow : public Show {
public:
    RaceShow(CGameInfo* p_info, int p_track, int p_character, bool p_autopilot)
        : m_info(p_info), m_track(p_track), m_character(p_character), m_autopilot(p_autopilot), m_state(-1), m_laps(0),
          m_resultTime(0.0f)
    {
    }

    ~RaceShow() { theApp.OpenScreen(SCREEN_NONE); }

    bool Open()
    {
        theApp.m_config.SetDefaults();
        if (!theApp.GetProfile()) {
            theApp.SelectProfile("Speler");
        }
        int left = m_track;
        theApp.m_track = NULL;
        for (int i = 0; i < (int) m_info->GetChampionships().size() && !theApp.m_track; i++) {
            CChampionshipInfo* championship = m_info->GetChampionships()[i];
            int count = (int) championship->GetTracks().size();
            if (left >= 0 && left < count) {
                theApp.m_championship = championship;
                theApp.m_track = championship->GetTracks()[left];
            }
            left -= count;
        }
        if (!theApp.m_track || m_character < 0 || m_character >= (int) m_info->GetCharacters().size()) {
            fprintf(stderr, "There is no such track or character.\n");
            return false;
        }
        theApp.m_character = m_info->GetCharacters()[m_character];
        printf("Race: %s, %s\n", ToUtf8(theApp.m_track->m_name).c_str(), ToUtf8(theApp.m_character->m_name).c_str());
        fflush(stdout);
        theApp.ChooseRacers(true);
        theApp.OpenScreen(SCREEN_QUICK_RACE);
        return true;
    }

    // Escape is the game's: it asks whether to stop.
    bool HandleKey(SDL_Keycode) { return true; }

    bool Draw(float p_seconds)
    {
        CRaceModule* race = static_cast<CRaceModule*>(theApp.m_module);
        int choice = race->Update();
        CObjectEntry* player = g_objectList.FindPlayer();
        if (m_autopilot && race->m_state == 2 && m_state != 2) {
            race->FUN_00422da0(player->m_boat);
        }
        if (race->m_state != m_state || player->m_race.m_laps != m_laps) {
            m_state = race->m_state;
            m_laps = player->m_race.m_laps;
            printf("Race state %d, %ld laps, %.2f seconds\n", m_state, (long) m_laps, player->m_race.m_raceTime);
            fflush(stdout);
        }
        // Nobody is there to press a key at the results.
        if (m_autopilot && m_state == 7) {
            m_resultTime += p_seconds;
        }
        return choice == 0 && m_resultTime < 5.0f;
    }

private:
    CGameInfo* m_info;
    int m_track;
    int m_character;
    bool m_autopilot;
    int m_state;
    long m_laps;
    float m_resultTime; // seconds since the finish
};

Show* MakeRaceShow(CGameInfo* p_info, int p_track, int p_character, bool p_autopilot)
{
    return new RaceShow(p_info, p_track, p_character, p_autopilot);
}
