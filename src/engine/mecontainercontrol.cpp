#include "engine/mecontrol.h"

// Draw order for the children: the larger slot 0x1c value first. name guessed
bool MEDrawsBefore(MEControl* const& p_a, MEControl* const& p_b);

// A bubble sort; the original swaps through 0x0047dba0. name guessed
void MESortControls(MEControl** p_first, MEControl** p_last, bool (*p_less)(MEControl* const&, MEControl* const&));

// FUNCTION: GRACHTEN 0x0047d230
MEContainerControl::MEContainerControl()
{
}

// FUNCTION: GRACHTEN 0x0047d270
CString MEContainerControl::GetName()
{
    return "MEContainerControl";
}

// FUNCTION: GRACHTEN 0x0047d2c0
MEContainerControl::MEContainerControl(const METransform& p_matrix, const MEVector3& p_unk) : MEControl(p_matrix, p_unk)
{
}

// STUB: GRACHTEN 0x0047d300
MEContainerControl::~MEContainerControl()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0047d3b0
void MEContainerControl::VTable0x0c()
{
    MEControl::VTable0x0c();
    MESortControls(m_children.begin(), m_children.end(), MEDrawsBefore);
    for (std::vector<MEControl*>::iterator it = m_children.begin(); it != m_children.end(); it++) {
        if ((*it)->m_unk0x19) {
            (*it)->VTable0x0c();
        }
    }
}

// FUNCTION: GRACHTEN 0x0047d410
int MEContainerControl::VTable0x18()
{
    int count = 0;
    for (std::vector<MEControl*>::iterator it = m_children.begin(); it != m_children.end(); it++) {
        if ((*it)->m_unk0x19) {
            count += (*it)->VTable0x18();
        }
    }
    return count;
}

// STUB: GRACHTEN 0x0047d450
void MEContainerControl::VTable0x08()
{
    // TODO
}

// FUNCTION: GRACHTEN 0x0047d540
bool MEContainerControl::VTable0x30(MERay* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        if (m_children[i]->VTable0x30(p_ray, p_hit, p_skip)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047d5a0
bool MEContainerControl::VTable0x2c(undefined4 p_a, undefined4 p_b, undefined4 p_c, MEControl* p_skip)
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        if (m_children[i]->VTable0x2c(p_a, p_b, p_c, p_skip)) {
            return true;
        }
    }
    return false;
}

// STUB: GRACHTEN 0x0047d600
void MEContainerControl::AddChild(MEControl* p_child)
{
    // TODO
}

// The only users are in this file, so the original may have it as an inline
// in the header that was not inlined.
// FUNCTION: GRACHTEN 0x0047d730
std::vector<MEReferencable*> MEControl::GetUnk0x20() const
{
    return m_unk0x20;
}

// FUNCTION: GRACHTEN 0x0047d870
MEControl* MEContainerControl::FindByName(const CString& p_name)
{
    for (std::vector<MEControl*>::iterator it = m_children.begin(); it != m_children.end(); it++) {
        MEControl* found = (*it)->FindByName(p_name);
        if (found) {
            return found;
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x0047da40
bool MEDrawsBefore(MEControl* const& p_a, MEControl* const& p_b)
{
    MEControl* b = p_b;
    return p_a->VTable0x1c() > b->VTable0x1c();
}

// FUNCTION: GRACHTEN 0x0047da80
void MEContainerControl::VTable0x3c(undefined4 p_unk)
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        m_children[i]->VTable0x3c(p_unk);
    }
}

// FUNCTION: GRACHTEN 0x0047dac0
void MEContainerControl::VTable0x34(MEControlCallback p_callback)
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        m_children[i]->VTable0x34(p_callback);
    }
}

// STUB: GRACHTEN 0x0047db00
void MESortControls(MEControl** p_first, MEControl** p_last, bool (*p_less)(MEControl* const&, MEControl* const&))
{
    // TODO
}
