#include "grachtenapp.h"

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

// FUNCTION: GRACHTEN 0x0040d540
CAppEntry::CAppEntry() : m_unk0x08(1), m_unk0x0d(1), m_unk0x0e(1), m_unk0x0c(0)
{
}

// What a fresh profile entry holds: an empty first string, the name in the
// second, 1 at +8 and the bytes +0xd and +0xe, and an empty string list.
// The name is cut to 15 characters by the caller. name guessed
// FUNCTION: GRACHTEN 0x0040d580
CAppEntry::CAppEntry(const char* p_name) // name guessed
    : m_unk0x04(p_name), m_unk0x08(1), m_unk0x0d(1), m_unk0x0e(1), m_unk0x0c(0)
{
}

// True when p_name is in the entry's list, or when the current profile has
// its byte at 0x0e clear. names guessed
// FUNCTION: GRACHTEN 0x0040d5f0
bool CAppEntry::FUN_0040d5f0(const CString& p_name)
{
    if (!theApp.FUN_00405cc0()->m_unk0x0e) {
        return true;
    }
    return std::find(m_list.begin(), m_list.end(), p_name) != m_list.end();
}
