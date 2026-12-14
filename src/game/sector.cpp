#include "sector.h"
#include "gameinfo.h"
#include "level.h"

#include <float.h>

DECOMP_SIZE_ASSERT(MEBoundingBox, 0x28)
DECOMP_SIZE_ASSERT(CSector, 0x10c)

// Reads a NAME chunk of the level file into one entry of the level loader's
// list (0x00449ec0, not decompiled yet): the name and a point. Other chunks
// are left alone. names guessed
// FUNCTION: GRACHTEN 0x0044e120
void ReadLevelName(CGameInfoParams& p_params, CGameInfoFile& p_chunk, CLevelUnk0x0c& p_entry) // name guessed
{
    float* value = &p_entry.m_unk0x04.m_x; // name guessed
    if (p_chunk.m_unk0x04.m_id == g_idNAME.m_id) {
        ReadParamToken(p_params, p_entry.m_unk0x00);
        ReadParamValue(p_params, value++);
        ReadParamValue(p_params, value);
    }
}

// FUNCTION: GRACHTEN 0x0044e160
CSector::CSector()
{
    // No height limit: the sector reaches from -FLT_MAX to FLT_MAX in y.
    m_unk0xb4.m_minY = -FLT_MAX;
    m_unk0xb4.m_maxY = FLT_MAX;
}

// FUNCTION: GRACHTEN 0x0044e230
CString CSector::GetName()
{
    return m_name;
}


// FUNCTION: GRACHTEN 0x0044e340
bool CSector::Contains(const MEVector3& p_point)
{
    if (!m_unk0xb4.Contains(p_point)) {
        return false;
    }
    for (unsigned int i = 0; i < m_walls.size(); i++) {
        if (!p_point.IsInFrontOf(m_walls[i].m_plane)) {
            return false;
        }
    }
    return true;
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// Reads a SECT chunk into the sector; the level reader (0x0044b0f0) calls it
// for each one. name guessed
// STUB: GRACHTEN 0x0044e3c0
void ReadSector(CGameInfoParams& p_params, CGameInfoFile& p_file, CSector* p_sector)
{
    // TODO
}
#pragma auto_inline(on)

// The exe keeps the insert of the wall list (0x0044e680) and the element copy
// it calls (0x0044e950): the function that fills the list (0x0044e3c0) is not
// decompiled yet. This unused function inserts into the list, so that the
// build emits them; remove it once that function is decompiled. name guessed
#pragma inline_depth(0)
void FUN_sector_wall_holder(CSector* p_sector, const CSectorWall& p_wall) // name guessed
{
    p_sector->m_walls.insert(p_sector->m_walls.end(), 2, p_wall);
}
#pragma inline_depth()
