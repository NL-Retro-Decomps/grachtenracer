#include "gameinfo.h"
#include "engine/meutil.h"
#include <stdio.h>

static inline void RewindFile(CGameInfoParams& p_params) // name guessed
{
    fseek((FILE*) p_params.m_unk0x04, 0, SEEK_SET);
}

namespace std {
// The game's newer <xtree> clears the size after setting both sentinels;
// VC6 SP4's header writes _Size = 0 before them. The constructor below builds
// the link map inline, so its _Init gets the newer order (as the set<int> in
// iffids/ids_00449150.cpp does).
template<>
inline void _Tree<long, pair<const long, void*>, map<long, void*, less<long>, allocator<void*> >::_Kfn,
    less<long>, allocator<void*> >::_Init()
{
    _Nil = _Buynode(0, _Black);
    _Isnil(_Nil) = 1;
    _Left(_Nil) = 0, _Right(_Nil) = 0;
    _Head = _Buynode(_Nil, _Red);
    _Lmost() = _Head, _Rmost() = _Head;
    _Size = 0;
}
}

// FUNCTION: GRACHTEN 0x00464f20
CGameInfoParams::CGameInfoParams(const char* p_name)
    : m_unk0x00(0), m_unk0x0c(1), m_unk0x10(0), m_unk0x14(0)
{
    SetRange(NULL, 0.0f);
    m_progress = -1.0f;

    CString name = MENormalizeName(p_name);
    m_unk0x04 = (unsigned long) fopen(name, "rb");
    if (m_unk0x04 == 0) {
        MEDebugPrint("IFF: %s, unable to open stream.\n", name);
    }
    else {
        fseek((FILE*) m_unk0x04, 0, SEEK_END);
        m_unk0x08 = ftell((FILE*) m_unk0x04);
        RewindFile(*this);
        if ((long) m_unk0x08 < 4) {
            fclose((FILE*) m_unk0x04);
            MEDebugPrint("IFF: %s, file is too small to be IFF.\n", name);
        }
        else {
            CGameInfoFile gameInfoFile(*this); // name guessed
            m_unk0x0c = gameInfoFile.m_unk0x08 + 8 == m_unk0x08;
            RewindFile(*this);
            m_unk0x00 = 1;
        }
    }
}

// Closes the parameter file if one is open; the m_links map is destroyed by
// its own member destructor. names guessed
// FUNCTION: GRACHTEN 0x00465160
CGameInfoParams::~CGameInfoParams()
{
    if (m_unk0x04) {
        fclose((FILE*) m_unk0x04);
    }
}

// FUNCTION: GRACHTEN 0x00465230
void CGameInfoParams::SetRange(CGameInfoProgressFunc p_callback, float p_step)
{
    m_progressFunc = p_callback;
    m_progressStep = p_step;
}
