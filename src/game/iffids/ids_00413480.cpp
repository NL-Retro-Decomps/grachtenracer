/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "game/gameinfo.h"
#include "game/aicontroller.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// Another copy of one chunk-ID global, at 0x00520680. Its initializer (0x00413480) sits
// before the code of our unknowns.cpp.
// The name is a guess; CStage's constructor (0x00411340) reads it too.

// GLOBAL: GRACHTEN 0x00520680
MEIffID g_pathIdLINK = mmioFOURCC('L', 'I', 'N', 'K'); // name guessed: the stage's constructor checks it

void ReadPathNodeContents(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CPathNode* p_node); // 0x0045e520, name guessed

// Reads a LINK chunk to a waypoint: the waypoint's ID (LKID), then, the
// first time the file names it, the waypoint itself, registered under that
// ID. Later links only name the ID. names guessed
// FUNCTION: GRACHTEN 0x00413370
void ReadPathNodeLink(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CPathNode** p_out) // name guessed
{
    if (p_chunk.m_id.m_id == g_pathIdLINK.m_id) {
        long id; // name guessed
        MEIFFReadChunk lkid(p_reader);
        ReadIffInt(p_reader, &id);
        lkid.Close();
        if (p_chunk.NextChunk()) {
            *p_out = new CPathNode;
            p_reader.AddLink(id, *p_out);
            MEIFFReadChunk contents(p_reader);
            ReadPathNodeContents(p_reader, contents, *p_out);
            contents.Close();
        }
        else {
            *p_out = (CPathNode*) p_reader.FindLink(id);
        }
    }
    p_chunk.Close();
}
