/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef READROOTCHUNK_H
#define READROOTCHUNK_H

#include "game/gameinfo.h"
#include "engine/meutil.h"

// Each caller supplies its own copy of the expected IFF ID. Inlining keeps
// the model, sphere tree and floating control readers as direct calls.
// Names guessed.
template <class T>
static inline bool ReadRootChunk(const char* p_path, MEIffID& p_id, T* p_target,
                                void (*p_read)(MEIFFReader&, MEIFFReadChunk&, T*))
{
    MEIFFReader reader(p_path);
    if (!reader.m_ok) {
        return false;
    }
    reader.SetProgress(NULL, 0.1f);
    MEIFFReadChunk root(reader);
    if (root.m_id.m_id != p_id.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                     root.m_id.GetText(), p_id.GetText());
        return false;
    }
    p_read(reader, root, p_target);
    root.Close();
    return true;
}

#endif // READROOTCHUNK_H
