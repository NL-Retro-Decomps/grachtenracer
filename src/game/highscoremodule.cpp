#include "demomodule.h"
#include "directorcamera.h"
#include "shuttercontrol.h"
#include "game.h"
#include "gameinfo.h"
#include "grachtenapp.h"
#include "sound.h"
#include "textboxcontrol.h"
#include "engine/meinput.h"

// FUNCTION: GRACHTEN 0x0042cf50
CHighScoreModule::CHighScoreModule() : m_unk0x6c(0), m_unk0x70(0), m_unk0x74(0), m_unk0x78(1000)
{
}

// FUNCTION: GRACHTEN 0x0042cfa0
CHighScoreModule::~CHighScoreModule()
{
}

// FUNCTION: GRACHTEN 0x0042cfb0
void CHighScoreModule::Open()
{
    CDemoModule::Open();
}


// FUNCTION: GRACHTEN 0x0042cfc0
void CHighScoreModule::UpdateState()
{
    m_unk0x78 -= g_game->m_frameTime;
    if (m_unk0x78 <= 0) {
        m_unk0x78 = 5000;
        FUN_0042cff0();
    }
    CDemoModule::UpdateState();
}

static inline std::vector<CChampionshipInfo*>& GetEntries(CGameInfo* p_info)
{
    return p_info->GetChampionships();
}

// FUNCTION: GRACHTEN 0x0042cff0
void CHighScoreModule::FUN_0042cff0()
{
    if (GetGameInfo()) {
        int entryIndex = m_unk0x6c;                                  // name guessed
        CChampionshipInfo* entry = GetEntries(GetGameInfo())[entryIndex]; // name guessed
        CTrackInfo* track = entry->GetTracks()[m_unk0x70]; // name guessed
        if (m_unk0x74 == 0) {
            m_unk0x74 = 1;
        }
        else {
            m_unk0x74 = 0;
            m_unk0x70++;
            if (m_unk0x70 >= entry->GetTracks().size()) {
                m_unk0x70 = 0;
                m_unk0x6c++;
                if (m_unk0x6c >= GetEntries(GetGameInfo()).size()) {
                    m_unk0x6c = 0;
                }
            }
        }
        FUN_0042d090(track, m_unk0x74);
    }
}

// Splits a time in seconds into minutes, seconds and hundredths. names guessed
void SplitTime(float p_time, int& p_minutes, int& p_seconds, int& p_hundredths); // 0x00464e20

// The row colour, defined in demomodule.cpp. name guessed
extern MEColor g_unk0x520ca0;

// theApp.m_highScores as the table it is.
static inline CHighScoreTable& GetHighScoreTable()
{
    return (CHighScoreTable&) theApp.m_highScores;
}

// The module's text box. name guessed
static inline CTextBoxControl* TextBoxOf(CGameModule* p_module)
{
    return p_module->m_unk0x28;
}

// Read the time in SplitTime's argument list. Taking a float parameter
// here would copy the time to the stack before the call. Names guessed.
static inline void FormatTime(
    const std::vector<CHighScoreEntry*>& p_list, int p_index,
    CString& p_minutes, CString& p_seconds, CString& p_hundredths
)
{
    int minutes, seconds, hundredths; // name guessed
    SplitTime(p_list[p_index]->m_time, minutes, seconds, hundredths);
    p_minutes.Format("%d:", minutes);
    p_seconds.Format("%02d:", seconds);
    p_hundredths.Format("%02d", hundredths);
}

// Compute both halves before copying the position to the box. Names guessed.
static inline void CenterResults(CTextBoxControl* p_box, float p_top, float p_left)
{
    float top = p_top * 0.5f; // name guessed
    float left = p_left * 0.5f; // name guessed
    MEVector2 position(left, top);
    p_box->m_unk0xb0 = true;
    p_box->m_position = position;
}

// Shows the ten best times of a track in the text box: p_page 0 shows the
// list at 0x14, 1 the list at 0x04, each under its own title. Rows without
// an entry show dashes. names guessed
#pragma auto_inline(off) // the original's body is too big to inline
// FUNCTION: GRACHTEN 0x0042d090
void CHighScoreModule::FUN_0042d090(CTrackInfo* p_track, int p_page)
{
    FUN_00420b90(false);
    if (m_unk0x2c) {
        m_unk0x2c->SetUnk0x19(false);
    }
    CTrackHighScores* scores = GetHighScoreTable().GetTrack(p_track); // name guessed
    if (scores) {
        CString title; // name guessed
        title.Format(" %s / %s ", (const char*) p_track->m_name, p_page == 0 ? g_stringTable.GetString(0x2774) : g_stringTable.GetString(0x2775));
        TextBoxOf(this)->SetTitle(std::string(title), true);
        TextBoxOf(this)->AddColumn(0.05f, 0, false);
        TextBoxOf(this)->AddColumn(0.05f, 1, false);
        TextBoxOf(this)->AddColumn(0.05f, 0, false);
        TextBoxOf(this)->AddColumn(0.25f, 0, false);
        TextBoxOf(this)->AddColumn(0.05f, 0, false);
        TextBoxOf(this)->AddColumn(0.04f, 1, false);
        TextBoxOf(this)->AddColumn(0.04f, 1, false);
        TextBoxOf(this)->AddColumn(0.035f, 1, false);
        TextBoxOf(this)->AddColumn(0.05f, 0, false);

        int count; // name guessed
        if (p_page == 0) {
            count = scores->m_lapTimes.size();
        }
        else {
            count = scores->m_raceTimes.size();
        }
        for (int i = 0; i < 10; i++) {
            CString name;           // name guessed
            CString minutesText;    // name guessed
            CString secondsText;    // name guessed
            CString hundredthsText; // name guessed
            CString place;          // name guessed
            place.Format("%d.", i + 1);
            if (i < count) {
                if (p_page == 0) {
                    name.Format("%s", (const char*) scores->m_lapTimes[i]->m_name);
                    FormatTime(scores->m_lapTimes, i, minutesText, secondsText, hundredthsText);
                }
                else {
                    name.Format("%s", (const char*) scores->m_raceTimes[i]->m_name);
                    FormatTime(scores->m_raceTimes, i, minutesText, secondsText, hundredthsText);
                }
            }
            else {
                name = "---";
                minutesText = "--:";
                secondsText = "--:";
                hundredthsText = "--";
            }
            TextBoxOf(this)->AddRow(g_unk0x520ca0, g_unk0x520ca0, true);
            TextBoxOf(this)->SetCell(1, i, std::string(place));
            TextBoxOf(this)->SetCell(3, i, std::string(name));
            m_unk0x28->SetCell(5, i, std::string(minutesText));
            m_unk0x28->SetCell(6, i, std::string(secondsText));
            m_unk0x28->SetCell(7, i, std::string(hundredthsText));
        }
        // Both axes use the width, as in CRaceModule::ShowResults.
        CTextBoxControl* box = TextBoxOf(this); // name guessed
        CenterResults(m_unk0x28.m_ptr, 1.0f - box->GetSize().m_x, 1.0f - box->GetSize().m_x);
    }
}
#pragma auto_inline(on)
