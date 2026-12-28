/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// Three files of the game give a member of a template a version of its own after
// a header has used it. Today's compilers want to hear of it before that: the
// build puts this in front of those files (see CMakeLists.txt).

#include "vc6.h" // the compilers disagree on which of the two comes first

#include "engine/mereferencable.h"

class METextControl;
struct CBridgeQuad;
struct CCanalBoundsPoint;

template <>
MERefPtr<METextControl>::~MERefPtr();

namespace std {
template <>
vector<CBridgeQuad>::vector(const allocator_type& p_alloc);
template <>
vector<CCanalBoundsPoint>::~vector();
} // namespace std
