/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef SECTOR_H
#define SECTOR_H

#include "engine/mecontrol.h"
#include "mesize2vector.h"

// The class chain comes from the RTTI. Only the matched slots are declared.

// One entry of the list at 0xfc of CSector: a wall the inside is in front of.
// name guessed
struct CSectorWall { // SIZE 0x18
    MEPlane m_plane; // 0x00, name guessed
    bool m_open;     // 0x10, the copy (0x0044e950) moves one byte here
    int m_neighbour; // 0x14
};

// The insert of CSector's wall list and the element copy it calls, from the
// function that fills the list, ReadSector. name guessed
// TEMPLATE: GRACHTEN 0x0044e680
// ?insert@?$vector@UCSectorWall@@V?$allocator@UCSectorWall@@@std@@@std@@QAEXPAUCSectorWall@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0044e950
// ?_Construct@std@@YAXPAUCSectorWall@@ABU2@@Z

// VTABLE: GRACHTEN 0x004ed8c0
// SIZE 0x10c
class CSector : public MEContainerControl {
public:
    CSector();
    // The destructor is the compiler's.
    // FUNCTION: GRACHTEN 0x0044e260
    // CSector::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x0044e280
    // CSector::~CSector

    CString GetName(); // vtable+0x24
    void SetName(CString p_name); // 0x0044a220, name guessed

    bool Contains(const MEVector3& p_point); // name guessed: inside the box and in front of every wall

    CString m_name;                    // 0xb0, name guessed
    MEBoundingBox m_box;               // 0xb4
    std::vector<undefined4> m_unk0xdc; // 0xdc, element type not known yet
    std::vector<MESize2> m_points;     // 0xec, name guessed: the outline, wall i from point i to i + 1
    std::vector<CSectorWall> m_walls;  // 0xfc, name guessed
};

class MEIFFReader;
class MEIFFReadChunk;
void ReadSector(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CSector* p_sector); // 0x0044e3c0, name guessed

#endif // SECTOR_H
