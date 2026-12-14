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

// Not decompiled yet: walks m_items comparing the names with _mbscmp, and
// when the key is not there makes a CTrackHighScores with the empty name,
// appends it and returns it.
#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0040ba30
CTrackHighScores* CHighScoreTable::FUN_0040ba30(void* p_key) // name guessed
{
    return NULL;
}
#pragma auto_inline(on)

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

// STUB: GRACHTEN 0x0040bdd0
void CHighScoreTable::FUN_0040bdd0(void* p_key, float p_time, const CString& p_name)
{
    // TODO
}

// One high score read from a high-score file: the player's name and the
// time. The callers (0x0040bdd0 and 0x0040bfe0, not decompiled yet) allocate
// eight bytes and build the entry with a copy of the name and the time.
// name guessed
// FUNCTION: GRACHTEN 0x0040bf80
CHighScoreEntry::CHighScoreEntry(CString p_name, float p_time) // name guessed
    : m_name(p_name), m_time(p_time)
{
}

// A blank entry: both strings empty, 1 at +8, +0x0d and +0x0e set, +0x0c
// cleared and an empty string list. The order of the four numbers follows
// the order the original's initializer list wrote them in. name guessed
#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x0040bfe0
void CHighScoreTable::FUN_0040bfe0(void* p_key, float p_time, const CString& p_name)
{
    // TODO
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
#pragma auto_inline(on)
