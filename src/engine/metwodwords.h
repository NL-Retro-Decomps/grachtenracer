/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef METWODWORDS_H
#define METWODWORDS_H

// Two floats copied through 0x0043ad50. Likely MEVector2 with its copy
// constructor left out of line in some vertex constructors. Names guessed.
class CTwoDwords { // SIZE 0x08, name guessed
public:
    CTwoDwords(const CTwoDwords& p_other);

    float m_x; // 0x00
    float m_y; // 0x04
};

#endif // METWODWORDS_H
