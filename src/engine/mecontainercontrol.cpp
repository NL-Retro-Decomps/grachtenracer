/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include <algorithm>

#include "engine/mecontrol.h"

// Draw order for the children: the larger GetDrawDepth first. name guessed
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
MEContainerControl::MEContainerControl(const METransform& p_matrix, const MEVector3& p_velocity) : MEControl(p_matrix, p_velocity)
{
}

// FUNCTION: GRACHTEN 0x0047d300
MEContainerControl::~MEContainerControl()
{
}

// FUNCTION: GRACHTEN 0x0047d3b0
void MEContainerControl::Draw()
{
    MEControl::Draw();
    MESortControls(m_children.begin(), m_children.end(), MEDrawsBefore);
    for (std::vector<MERefPtr<MEControl> >::iterator it = m_children.begin(); it != m_children.end(); it++) {
        if ((*it)->m_visible) {
            (*it)->Draw();
        }
    }
}

// FUNCTION: GRACHTEN 0x0047d410
int MEContainerControl::GetTriangleCount()
{
    int count = 0;
    for (std::vector<MERefPtr<MEControl> >::iterator it = m_children.begin(); it != m_children.end(); it++) {
        if ((*it)->m_visible) {
            count += (*it)->GetTriangleCount();
        }
    }
    return count;
}

// FUNCTION: GRACHTEN 0x0047d450
void MEContainerControl::Update()
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        if (m_children[i]->m_alive) {
            m_children[i]->Update();
        }
        else {
            m_children.erase(m_children.begin() + i);
            i--;
        }
    }
}

// FUNCTION: GRACHTEN 0x0047d540
bool MEContainerControl::Collide(MECollisionTree* p_ray, MEHit* p_hit, MEControl* p_skip)
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        if (m_children[i]->Collide(p_ray, p_hit, p_skip)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: GRACHTEN 0x0047d5a0
bool MEContainerControl::IntersectsLine(const MEVector3& p_from, const MEVector3& p_to, MEHit* p_hit, MEControl* p_skip)
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        if (m_children[i]->IntersectsLine(p_from, p_to, p_hit, p_skip)) {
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
bool MEContainerControl::Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick)
{
    MEPick pick; // name guessed
    float best;  // name guessed
    bool found = false; // name guessed
    for (unsigned int i = 0; i < m_children.size(); i++) {
        if (m_children[i]->Pick(p_from, p_to, pick)) {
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
    return p_a->GetDrawDepth() > b->GetDrawDepth();
}

// FUNCTION: GRACHTEN 0x0047da80
void MEContainerControl::Relight(undefined4 p_unused)
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        m_children[i]->Relight(p_unused);
    }
}

// FUNCTION: GRACHTEN 0x0047dac0
void MEContainerControl::ForEachMaterial(MEControlCallback p_callback)
{
    for (unsigned int i = 0; i < m_children.size(); i++) {
        m_children[i]->ForEachMaterial(p_callback);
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
