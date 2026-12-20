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
CAppRecord::CAppRecord()
    : m_unk0x10(0)
{
}

// The high-score records free their entries from the back. The slot is
// cleared before the list shrinks, as 0x0040c440 does for its own lists.
// name guessed
// FUNCTION: GRACHTEN 0x0040b980
CAppRecord::~CAppRecord()
{
    while (m_items.size() != 0)
    {
        CTrackHighScores* p = (CTrackHighScores*) m_items.back(); // name guessed
        if (p != NULL)
            delete p;
        m_items.back() = NULL;
        m_items.pop_back();
    }
}

// The callers' key keeps the track's name at 0x38; its class is not known.
// name guessed
static inline const CString& KeyName(void* p_key)
{
    return *(const CString*) ((const char*) p_key + 0x38);
}

// The list of one track: the one named as the key, else a new one with that
// name, appended. names guessed
// FUNCTION: GRACHTEN 0x0040ba30
CTrackHighScores* CHighScoreTable::FUN_0040ba30(void* p_key) // name guessed
{
    for (std::vector<CTrackHighScores*>::iterator it = m_items.begin(); it != m_items.end(); it++) {
        if (_mbscmp((const unsigned char*) (const char*) KeyName(p_key), (const unsigned char*) (const char*) (*it)->m_name) == 0) {
            return *it;
        }
    }
    CTrackHighScores* scores = new CTrackHighScores; // name guessed
    if (scores != NULL) {
        scores->m_name = KeyName(p_key);
        scores->m_unk0x24 = true;
        m_items.push_back(scores);
    }
    return scores;
}

// Sorts both lists of every track by time. name guessed
// FUNCTION: GRACHTEN 0x0040bc30
void CAppRecord::FUN_0040bc30()
{
    std::vector<void*>::iterator it = m_items.begin(); // name guessed
    while (it != m_items.end()) {
        SortByTime(((CTrackHighScores*) *it)->m_unk0x14.begin(), ((CTrackHighScores*) *it)->m_unk0x14.end());
        SortByTime(((CTrackHighScores*) *it)->m_unk0x04.begin(), ((CTrackHighScores*) *it)->m_unk0x04.end());
        it++;
    }
}

// The high-score check of the race module: the key's list must hold at
// least ten entries and its last entry's time, rounded down, must not be
// below p_time. The size is read twice, as the source asked for it twice.
// name guessed
// FUNCTION: GRACHTEN 0x0040bd70
bool CHighScoreTable::FUN_0040bd70(void* p_key, float p_time) // name guessed
{
    CTrackHighScores* p = FUN_0040ba30(p_key); // name guessed
    if (p == NULL)
        return true;
    if (p->m_unk0x14.size() > 0) // name guessed
    {
        if (p->m_unk0x14.size() < 10)
            return true;
        CHighScoreEntry* p_entry = p->m_unk0x14.back(); // name guessed
        if ((int) p_entry->m_time < p_time)
            return false;
    }
    return true;
}

// The same sort on the pointers themselves: FUN_0040bdd0 orders its list by
// the addresses of the entries, not by their times. names guessed
inline void SortByAddress(CHighScoreEntry** p_first, CHighScoreEntry** p_end) // name guessed
{
    if (p_end - p_first > 1) {
        CHighScoreEntry** last = p_end - 1; // name guessed
        CHighScoreEntry** bottom = p_first; // name guessed
        CHighScoreEntry** top = p_end - 1; // name guessed
        while (bottom < top) {
            CHighScoreEntry** swapped = NULL; // name guessed
            CHighScoreEntry** p;
            for (p = bottom; p < top; p++) {
                CHighScoreEntry* next = p[1]; // name guessed
                CHighScoreEntry* entry = p[0]; // name guessed
                if (next < entry) {
                    p[0] = next;
                    p[1] = entry;
                    swapped = p;
                }
            }
            top = swapped;
            swapped = last;
            for (p = top; p > bottom; p--) {
                CHighScoreEntry* entry = p[0]; // name guessed
                CHighScoreEntry* previous = p[-1]; // name guessed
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

// Adds a lap time, the same way as FUN_0040bfe0 below does a race time; only
// the sort differs. name guessed
// FUNCTION: GRACHTEN 0x0040bdd0
void CHighScoreTable::FUN_0040bdd0(void* p_key, float p_time, const CString& p_name)
{
    CTrackHighScores* p = FUN_0040ba30(p_key); // name guessed
    if (p != NULL && p->m_unk0x14.size() > 0 && p->m_unk0x14.size() >= 10
        && (int) p->m_unk0x14.back()->m_time < p_time)
        return;
    CTrackHighScores* p_track = FUN_0040ba30(p_key); // name guessed
    if (p_track != NULL)
    {
        CHighScoreEntry* p_entry = new CHighScoreEntry(p_name, p_time); // name guessed
        if (p_entry != NULL)
        {
            p_track->m_unk0x14.push_back(p_entry);
            SortByAddress(p_track->m_unk0x14.begin(), p_track->m_unk0x14.end());
            if (p_track->m_unk0x14.size() > 10)
                p_track->m_unk0x14.pop_back();
        }
    }
}

// One high score read from a high-score file: the player's name and the
// time. FUN_0040bdd0 and FUN_0040bfe0 make them.
// name guessed
// FUNCTION: GRACHTEN 0x0040bf80
CHighScoreEntry::CHighScoreEntry(CString p_name, float p_time) // name guessed
    : m_name(p_name), m_time(p_time)
{
}

// Adds a race time to the key's list when it has fewer than ten entries or
// the time is not slower than the last one's, sorts the list and keeps ten.
// name guessed
// FUNCTION: GRACHTEN 0x0040bfe0
void CHighScoreTable::FUN_0040bfe0(void* p_key, float p_time, const CString& p_name)
{
    CTrackHighScores* p = FUN_0040ba30(p_key); // name guessed
    if (p != NULL && p->m_unk0x04.size() > 0 && p->m_unk0x04.size() >= 10
        && (int) p->m_unk0x04.back()->m_time < p_time)
        return;
    CTrackHighScores* p_track = FUN_0040ba30(p_key); // name guessed
    if (p_track != NULL)
    {
        CHighScoreEntry* p_entry = new CHighScoreEntry(p_name, p_time); // name guessed
        if (p_entry != NULL)
        {
            p_track->m_unk0x04.push_back(p_entry);
            SortByTime(p_track->m_unk0x04.begin(), p_track->m_unk0x04.end());
            if (p_track->m_unk0x04.size() > 10)
                p_track->m_unk0x04.pop_back();
        }
    }
}

// The destructor of one track's high scores; 0x0040b980 calls it for every
// entry it removes. It walks the two lists at +0x04 and +0x14 from the back,
// deleting every entry and clearing its slot before the list shrinks, as
// 0x0040b980 does; the compiler then frees the two lists and the name.
// names guessed
// FUNCTION: GRACHTEN 0x0040c440
CTrackHighScores::~CTrackHighScores()
{
    while (m_unk0x14.size() != 0)
    {
        CHighScoreEntry* p = m_unk0x14.back(); // name guessed
        if (p != NULL)
            delete p;
        m_unk0x14.back() = NULL;
        m_unk0x14.pop_back();
    }
    while (m_unk0x04.size() != 0)
    {
        CHighScoreEntry* p = m_unk0x04.back(); // name guessed
        if (p != NULL)
            delete p;
        m_unk0x04.back() = NULL;
        m_unk0x04.pop_back();
    }
}
