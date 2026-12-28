/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "grachtenapp.h"
#include "highscoresort.h"

#include <algorithm>
#include "advanceddlg.h"
#include "engine/me3dapi.h"
#include "engine/meinput.h"
#include "engine/memixer.h"
#include "engine/audio/meaudio.h"
#include "gameinfo.h"
#include "module.h"
#include "objectlist.h"
#include "unknowns.h"

// FUNCTION: GRACHTEN 0x0040b960
CHighScores::CHighScores()
    : m_unk0x10(0)
{
}

// The high-score records free their entries from the back. The slot is
// cleared before the list shrinks, as 0x0040c440 does for its own lists.
// FUNCTION: GRACHTEN 0x0040b980
CHighScores::~CHighScores()
{
    while (m_items.size() != 0)
    {
        CTrackHighScores* p = (CTrackHighScores*) m_items.back();
        if (p != NULL)
            delete p;
        m_items.back() = NULL;
        m_items.pop_back();
    }
}

// The list of one track: the one named as the key, else a new one with that
// name, appended.
// FUNCTION: GRACHTEN 0x0040ba30
CTrackHighScores* CHighScoreTable::GetTrack(CTrackInfo* p_info)
{
    for (std::vector<CTrackHighScores*>::iterator it = m_items.begin(); it != m_items.end(); it++) {
        if (_mbscmp((const unsigned char*) (const char*) p_info->m_name, (const unsigned char*) (const char*) (*it)->m_name) == 0) {
            return *it;
        }
    }
    CTrackHighScores* scores = new CTrackHighScores;
    if (scores != NULL) {
        scores->m_name = p_info->m_name;
        scores->m_ok = true;
        m_items.push_back(scores);
    }
    return scores;
}

// Sorts both lists of every track by time.
// FUNCTION: GRACHTEN 0x0040bc30
void CHighScores::Sort()
{
    std::vector<void*>::iterator it = m_items.begin();
    while (it != m_items.end()) {
        SortByTime(((CTrackHighScores*) *it)->m_lapTimes.begin(), ((CTrackHighScores*) *it)->m_lapTimes.end());
        SortByTime(((CTrackHighScores*) *it)->m_raceTimes.begin(), ((CTrackHighScores*) *it)->m_raceTimes.end());
        it++;
    }
}

// The high-score check of the race module: the key's list must hold at
// least ten entries and its last entry's time, rounded down, must not be
// below p_time. The size is read twice, as the source asked for it twice.
// FUNCTION: GRACHTEN 0x0040bd70
bool CHighScoreTable::IsLapRecord(CTrackInfo* p_info, float p_time)
{
    CTrackHighScores* p = GetTrack(p_info);
    if (p == NULL)
        return true;
    if (p->m_lapTimes.size() > 0)
    {
        if (p->m_lapTimes.size() < 10)
            return true;
        CHighScoreEntry* p_entry = p->m_lapTimes.back();
        if ((int) p_entry->m_time < p_time)
            return false;
    }
    return true;
}

// The same sort on the pointers themselves: AddLapTime orders its list by
// the addresses of the entries, not by their times.
inline void SortByAddress(CHighScoreEntry** p_first, CHighScoreEntry** p_end)
{
    if (p_end - p_first > 1) {
        CHighScoreEntry** last = p_end - 1;
        CHighScoreEntry** bottom = p_first;
        CHighScoreEntry** top = p_end - 1;
        while (bottom < top) {
            CHighScoreEntry** swapped = NULL;
            CHighScoreEntry** p;
            for (p = bottom; p < top; p++) {
                CHighScoreEntry* next = p[1];
                CHighScoreEntry* entry = p[0];
                if (next < entry) {
                    p[0] = next;
                    p[1] = entry;
                    swapped = p;
                }
            }
            top = swapped;
            swapped = last;
            for (p = top; p > bottom; p--) {
                CHighScoreEntry* entry = p[0];
                CHighScoreEntry* previous = p[-1];
                if (entry < previous) {
                    p[-1] = entry;
                    p[0] = previous;
                    swapped = p;
                }
            }
            bottom = swapped;
        }
    }
}

// Adds a lap time, the same way as AddRaceTime below does a race time; only
// the sort differs.
// FUNCTION: GRACHTEN 0x0040bdd0
void CHighScoreTable::AddLapTime(CTrackInfo* p_info, float p_time, const CString& p_name)
{
    CTrackHighScores* p = GetTrack(p_info);
    if (p != NULL && p->m_lapTimes.size() > 0 && p->m_lapTimes.size() >= 10
        && (int) p->m_lapTimes.back()->m_time < p_time)
        return;
    CTrackHighScores* p_track = GetTrack(p_info);
    if (p_track != NULL)
    {
        CHighScoreEntry* p_entry = new CHighScoreEntry(p_name, p_time);
        if (p_entry != NULL)
        {
            p_track->m_lapTimes.push_back(p_entry);
            SortByAddress(p_track->m_lapTimes.begin(), p_track->m_lapTimes.end());
            if (p_track->m_lapTimes.size() > 10)
                p_track->m_lapTimes.pop_back();
        }
    }
}

// One high score read from a high-score file: the player's name and the
// time. AddLapTime and AddRaceTime make them.
// FUNCTION: GRACHTEN 0x0040bf80
CHighScoreEntry::CHighScoreEntry(CString p_name, float p_time)
    : m_name(p_name), m_time(p_time)
{
}

// Adds a race time to the key's list when it has fewer than ten entries or
// the time is not slower than the last one's, sorts the list and keeps ten.
// FUNCTION: GRACHTEN 0x0040bfe0
void CHighScoreTable::AddRaceTime(CTrackInfo* p_info, float p_time, const CString& p_name)
{
    CTrackHighScores* p = GetTrack(p_info);
    if (p != NULL && p->m_raceTimes.size() > 0 && p->m_raceTimes.size() >= 10
        && (int) p->m_raceTimes.back()->m_time < p_time)
        return;
    CTrackHighScores* p_track = GetTrack(p_info);
    if (p_track != NULL)
    {
        CHighScoreEntry* p_entry = new CHighScoreEntry(p_name, p_time);
        if (p_entry != NULL)
        {
            p_track->m_raceTimes.push_back(p_entry);
            SortByTime(p_track->m_raceTimes.begin(), p_track->m_raceTimes.end());
            if (p_track->m_raceTimes.size() > 10)
                p_track->m_raceTimes.pop_back();
        }
    }
}

// The destructor of one track's high scores; 0x0040b980 calls it for every
// entry it removes. It walks the two lists at +0x04 and +0x14 from the back,
// deleting every entry and clearing its slot before the list shrinks, as
// 0x0040b980 does; the compiler then frees the two lists and the name.
// FUNCTION: GRACHTEN 0x0040c440
CTrackHighScores::~CTrackHighScores()
{
    while (m_lapTimes.size() != 0)
    {
        CHighScoreEntry* p = m_lapTimes.back();
        if (p != NULL)
            delete p;
        m_lapTimes.back() = NULL;
        m_lapTimes.pop_back();
    }
    while (m_raceTimes.size() != 0)
    {
        CHighScoreEntry* p = m_raceTimes.back();
        if (p != NULL)
            delete p;
        m_raceTimes.back() = NULL;
        m_raceTimes.pop_back();
    }
}
