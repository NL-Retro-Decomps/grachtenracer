#include "engine/mecontrol.h"

// FUNCTION: GRACHTEN 0x00410670
int MEModelControl::VTable0x18()
{
    return m_model->FUN_00482630();
}

// STUB: GRACHTEN 0x00410740
MEModelControl::~MEModelControl()
{
    // TODO
}

// STUB: GRACHTEN 0x0047f0a0
MEModelControl::MEModelControl(METransform p_matrix, bool p_unk)
{
    // TODO
}

// STUB: GRACHTEN 0x0047f530
void MEModelControl::FUN_0047f530()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0047f610
void MEModelControl::VTable0x3c(undefined4 p_unk)
{
    if (m_model) {
        m_model->FUN_00482680(p_unk);
    }
}

// FUNCTION: GRACHTEN 0x0047f8a0
void MEModelControl::VTable0x08()
{
    if (m_unk0x18) {
        FUN_0047f530();
    }
}

// FUNCTION: GRACHTEN 0x0047faf0
void MEModelControl::VTable0x34(MEControlCallback p_callback)
{
    if (m_model) {
        for (int i = 0; i < m_model->GetPartCount(); i++) {
            p_callback(m_model->GetPart(i)->m_unk0x10);
        }
    }
}

// STUB: GRACHTEN 0x00481ef0
MEModel::~MEModel()
{
    // TODO
}

// STUB: GRACHTEN 0x00482630
int MEModel::FUN_00482630()
{
    // TODO
    return 0;
}

// FUNCTION: GRACHTEN 0x00482680
void MEModel::FUN_00482680(undefined4 p_unk)
{
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        (*it)->m_unk0x10->m_unk0x1d = true;
        (*it)->m_unk0x9c = false;
    }
}
