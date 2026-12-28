/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "behaviour.h"

// FUNCTION: GRACHTEN 0x0045ac40
CBehaviourSet::CBehaviourSet(CController* p_controller) : CBehaviour(p_controller)
{
}

// FUNCTION: GRACHTEN 0x0045ac90
CBehaviourSet::~CBehaviourSet()
{
    while (m_behaviours.size() != 0) {
        delete m_behaviours.back();
        m_behaviours.back() = NULL;
        m_behaviours.pop_back();
    }
}

// Asks every behaviour, the last one first, and adds up what they say.
// FUNCTION: GRACHTEN 0x0045ad50
void CBehaviourSet::Decide(CBehaviourResult& p_result)
{
    if (m_behaviours.size() == 0) {
        return;
    }

    CBehaviourResult total;
    m_behaviours.back()->Decide(total);

    for (std::vector<CBehaviour*>::iterator it = m_behaviours.end() - 1; it != m_behaviours.begin(); it--) {
        CBehaviourResult result;
        it[-1]->Decide(result);
        total.Add(result);
    }

    p_result = total;
}
