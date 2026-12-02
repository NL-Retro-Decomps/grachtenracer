#include "missilecontrol.h"

// STUB: GRACHTEN 0x00462ea0
CMissileControl::CMissileControl(const METransform& p_matrix, const MEVector3& p_position, CBoat* p_owner, CBoat* p_target, bool p_right)
    : MEModelControl(METransform(), NULL)
{
    // TODO
}

// FUNCTION: GRACHTEN 0x00463070
CMissileControl::~CMissileControl()
{
    delete m_unk0xd4;
    m_unk0xd4 = NULL;
    delete m_unk0xd0;
    m_unk0xd0 = NULL;
    if (m_unk0xd8) {
        m_unk0xd8->VTable0x04();
        m_unk0xd8.Clear();
    }
}

// FUNCTION: GRACHTEN 0x004631e0
void CMissileControl::CreateExplosion(const METransform& p_matrix)
{
    MECreateEffect(p_matrix, CThreeDwords(0.0f, 0.0f, 0.0f), "Media\\Powerups\\MissileExplosion.iff");
}

// Effective match: the original clears m_unk0x60 before it loads m_unk0xbc.
// FUNCTION: GRACHTEN 0x00463210
void CMissileControl::VTable0x04()
{
    m_unk0x60 = false;
    m_unk0xbc.Clear();
    m_unk0xd8.Clear();
}

// STUB: GRACHTEN 0x00463270
CBoat* CMissileControl::FindTarget(CBoat* p_boat) // name guessed
{
    // TODO
    return NULL;
}
