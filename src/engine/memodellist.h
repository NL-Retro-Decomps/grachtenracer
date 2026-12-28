/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEMODELLIST_H
#define MEMODELLIST_H

#include "engine/mecontrol.h"

// The model list. Same layout as the vector, with the hand-written destructor
// the original registers at exit. name guessed
class CModelList { // SIZE 0x10, name guessed
public:
    std::allocator<MERefPtr<MEModel> > m_allocator; // 0x00, name guessed
    MERefPtr<MEModel>* m_first; // 0x04, name guessed
    MERefPtr<MEModel>* m_last;  // 0x08, name guessed
    MERefPtr<MEModel>* m_end;   // 0x0c, name guessed
    CModelList(const std::allocator<MERefPtr<MEModel> >& p_allocator = std::allocator<MERefPtr<MEModel> >())
        : m_allocator(p_allocator), m_first(NULL), m_last(NULL), m_end(NULL) {}
    ~CModelList(); // name guessed
    std::vector<MERefPtr<MEModel> >& Vec() { return *(std::vector<MERefPtr<MEModel> >*) this; } // name guessed
};

extern CModelList g_models; // name guessed: every model made so far

#endif
