#include "game/gameinfo.h"
#include "game/aicontroller.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// Another copy of one chunk-ID global, at 0x00520680. Its initializer (0x00413480) sits
// before the code of our unknowns.cpp.
// The names are guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x00520680
static MEIffID g_idLINK = mmioFOURCC('L', 'I', 'N', 'K'); // name guessed

void ReadPathNodeContents(CGameInfoParams& p_params, CGameInfoFile& p_file, CPathNode* p_node); // 0x0045e520, name guessed

// Reads a LINK chunk to a waypoint: the waypoint's ID (LKID), then, the
// first time the file names it, the waypoint itself, registered under that
// ID. Later links only name the ID. names guessed
// FUNCTION: GRACHTEN 0x00413370
void ReadPathNodeLink(CGameInfoParams& p_params, CGameInfoFile& p_file, CPathNode** p_out) // name guessed
{
    if (p_file.m_unk0x04.m_id == g_idLINK.m_id) {
        long id; // name guessed
        CGameInfoFile lkid(p_params); // name guessed
        ReadParamLong(p_params, &id);
        lkid.Close();
        if (p_file.NextChunk()) {
            *p_out = new CPathNode;
            p_params.AddLink(id, *p_out);
            CGameInfoFile contents(p_params); // name guessed
            ReadPathNodeContents(p_params, contents, *p_out);
            contents.Close();
        }
        else {
            *p_out = (CPathNode*) p_params.FindLink(id);
        }
    }
    p_file.Close();
}
