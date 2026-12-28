/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef LIBRARY_QUEUE_H
#define LIBRARY_QUEUE_H

// std::queue over the game's std::deque (library/deque.h). Through the
// adapter, VC6's inline budget cuts the deque's push_back one level deeper,
// so it stays a call while the queue's own push inlines, as in the main
// menu's page walk (0x004189b0). Do not include VC6's <queue> next to it.

#include "library/deque.h"

namespace std {

template <class _Ty, class _C = deque<_Ty> >
class queue {
public:
    typedef _Ty value_type;
    typedef typename _C::size_type size_type;

    bool empty() const { return c.empty(); }
    size_type size() const { return c.size(); }
    value_type& front() { return c.front(); }
    void push(const value_type& _X) { c.push_back(_X); }
    void pop() { c.pop_front(); }

protected:
    _C c; // 0x00
};

} // namespace std

#endif // LIBRARY_QUEUE_H
