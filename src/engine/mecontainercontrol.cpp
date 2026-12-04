#include <algorithm>

#include "engine/mecontrol.h"

// The vector's own back(); the exe keeps one copy of it.
static std::vector<MERefPtr<MEControl> >::reference (std::vector<MERefPtr<MEControl> >::*const g_backChild)(void)
    = &std::vector<MERefPtr<MEControl> >::back;

// Draw order for the children: the larger slot 0x1c value first. name guessed
bool MEDrawsBefore(const MERefPtr<MEControl>& p_a, const MERefPtr<MEControl>& p_b);

// A bubble sort; the original swaps through 0x0047dba0. name guessed
void MESortControls(MERefPtr<MEControl>* p_first, MERefPtr<MEControl>* p_last, bool (*p_less)(const MERefPtr<MEControl>&, const MERefPtr<MEControl>&));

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

// FUNCTION: GRACHTEN 0x0047d300
MEContainerControl::~MEContainerControl()
{
}

// FUNCTION: GRACHTEN 0x0047d3b0
void MEContainerControl::VTable0x0c()
{
    MEControl::VTable0x0c();
    MESortControls(m_children.begin(), m_children.end(), MEDrawsBefore);
    for (std::vector<MERefPtr<MEControl> >::iterator it = m_children.begin(); it != m_children.end(); it++) {
        if ((*it)->m_unk0x19) {
            (*it)->VTable0x0c();
        }
    }
}

// FUNCTION: GRACHTEN 0x0047d410
int MEContainerControl::VTable0x18()
{
    int count = 0;
    for (std::vector<MERefPtr<MEControl> >::iterator it = m_children.begin(); it != m_children.end(); it++) {
        if ((*it)->m_unk0x19) {
            count += (*it)->VTable0x18();
        }
    }
    return count;
}

// FUNCTION: GRACHTEN 0x0047d450
void MEContainerControl::VTable0x08()
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        if (m_children[i]->m_unk0x60) {
            m_children[i]->VTable0x08();
        }
        else {
            m_children.erase(m_children.begin() + i);
            i--;
        }
    }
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
bool MEContainerControl::VTable0x2c(const MEVector3& p_from, const MEVector3& p_to, undefined4 p_c, MEControl* p_skip)
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        if (m_children[i]->VTable0x2c(p_from, p_to, p_c, p_skip)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047d600
void MEContainerControl::AddChild(MEControl* p_child)
{
    if (p_child) {
        if (p_child->m_navigator) {
            p_child->m_navigator->Attach();
        }
        for (unsigned int i = 0; i < p_child->GetOwnLights().size(); i++) {
            p_child->GetOwnLights()[i]->Attach();
        }
        m_children.push_back(MERefPtr<MEControl>(p_child));
    }
}

// The only users are in this file, so the original may have it as an inline
// in the header that was not inlined.
// FUNCTION: GRACHTEN 0x0047d730
std::vector<MELight*> MEControl::GetOwnLights() const
{
    return m_ownLights;
}

// The children after the found one move up one place, each keeping its own
// reference, and the entry at the end is released. name guessed
// FUNCTION: GRACHTEN 0x0047d7a0
void MEContainerControl::RemoveChild(MEControl* p_child) // name guessed
{
    std::vector<MERefPtr<MEControl> >::iterator it = std::find(m_children.begin(), m_children.end(), p_child);
    if (it != m_children.end()) {
        m_children.erase(it);
    }
}

// FUNCTION: GRACHTEN 0x0047d870
MEControl* MEContainerControl::FindByName(const CString& p_name)
{
    for (std::vector<MERefPtr<MEControl> >::iterator it = m_children.begin(); it != m_children.end(); it++) {
        MEControl* found = (*it)->FindByName(p_name);
        if (found) {
            return found;
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x0047d8b0
bool MEContainerControl::VTable0x28(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick)
{
    MEPick pick; // name guessed
    float best;  // name guessed
    bool found = false; // name guessed
    for (unsigned int i = 0; i < m_children.size(); i++) {
        if (m_children[i]->VTable0x28(p_from, p_to, pick)) {
            MEVector3 offset = pick.m_position - p_from; // name guessed
            float distance = (offset.m_y * offset.m_y + offset.m_z * offset.m_z) + offset.m_x * offset.m_x; // name guessed
            if (!found || distance < best) {
                best = distance;
                p_pick = pick;
                found = true;
            }
        }
    }
    return found;
}

// FUNCTION: GRACHTEN 0x0047da40
bool MEDrawsBefore(const MERefPtr<MEControl>& p_a, const MERefPtr<MEControl>& p_b)
{
    MEControl* b = p_b.m_ptr;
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

// FUNCTION: GRACHTEN 0x0047db00
void MESortControls(MERefPtr<MEControl>* p_first, MERefPtr<MEControl>* p_last, bool (*p_less)(const MERefPtr<MEControl>&, const MERefPtr<MEControl>&))
{
    if (p_last - p_first > 1) {
        MERefPtr<MEControl>* low = p_first;
        MERefPtr<MEControl>* high = p_last - 1;
        MERefPtr<MEControl>* end = p_last - 1;
        while (low < high) {
            MERefPtr<MEControl>* lastSwap = NULL;
            MERefPtr<MEControl>* it;
            for (it = low; it < high; it++) {
                if (p_less(it[1], it[0])) {
                    std::swap(it[0], it[1]);
                    lastSwap = it;
                }
            }
            high = lastSwap;
            lastSwap = end;
            for (it = high; it > low; it--) {
                if (p_less(it[0], it[-1])) {
                    std::swap(it[-1], it[0]);
                    lastSwap = it;
                }
            }
            low = lastSwap;
        }
    }
}
