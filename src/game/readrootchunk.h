#ifndef READROOTCHUNK_H
#define READROOTCHUNK_H

#include "game/gameinfo.h"
#include "engine/meutil.h"

// Each caller supplies its own copy of the expected IFF ID. Inlining keeps
// the model, sphere tree and floating control readers as direct calls.
// Names guessed.
template <class T>
static inline bool ReadRootChunk(const char* p_path, MEIffID& p_id, T* p_target,
                                void (*p_read)(CGameInfoParams&, CGameInfoFile&, T*))
{
    CGameInfoParams params(p_path);
    if (!params.m_unk0x00) {
        return false;
    }
    params.SetRange(NULL, 0.1f);
    CGameInfoFile file(params);
    if (file.m_unk0x04.m_id != p_id.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                     file.m_unk0x04.GetIdString(), p_id.GetIdString());
        return false;
    }
    p_read(params, file, p_target);
    file.Close();
    return true;
}

#endif // READROOTCHUNK_H
