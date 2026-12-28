/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef LEVEL_H
#define LEVEL_H

#include <afx.h>
#include <set>

#include "engine/mecontrol.h"
#include "hudstyle.h"

// A sector name and its position in NAMES.IFF. Names guessed.
struct CSectorName { // SIZE 0x0c
    // The level loader (0x00449ec0) calls an out-of-line copy.
    // FUNCTION: GRACHTEN 0x0044a200
    // ??0CSectorName@@QAE@XZ
    CSectorName() : m_point(0.0f, 0.0f) {}

    CString m_name;    // 0x00, a name
    MEVector2 m_point; // 0x04, copied as one member, a point
};

// The insert into that list, its erase and the helpers they call. Its _Destroy
// is 0x0049db80, which the linker shares with MEVideoListItem's. names guessed
// TEMPLATE: GRACHTEN 0x0044b940
// ?insert@?$vector@UCSectorName@@V?$allocator@UCSectorName@@@std@@@std@@QAEPAUCSectorName@@PAU3@ABU3@@Z

// TEMPLATE: GRACHTEN 0x0044bb40
// ?erase@?$vector@UCSectorName@@V?$allocator@UCSectorName@@@std@@@std@@QAEPAUCSectorName@@PAU3@0@Z

// TEMPLATE: GRACHTEN 0x0044bbd0
// ?_Ucopy@?$vector@UCSectorName@@V?$allocator@UCSectorName@@@std@@@std@@IAEPAUCSectorName@@PBU3@0PAU3@@Z

// TEMPLATE: GRACHTEN 0x0044bc10
// ?_Ufill@?$vector@UCSectorName@@V?$allocator@UCSectorName@@@std@@@std@@IAEXPAUCSectorName@@IABU3@@Z

// TEMPLATE: GRACHTEN 0x0044bc40
// ?fill@std@@YAXPAUCSectorName@@0ABU2@@Z

// TEMPLATE: GRACHTEN 0x0044bc80
// ?copy_backward@std@@YAPAUCSectorName@@PAU2@00@Z

// TEMPLATE: GRACHTEN 0x0044bcd0
// ?_Construct@std@@YAXPAUCSectorName@@ABU2@@Z

// The loader reads the names back out of line with operator[]. name guessed
// TEMPLATE: GRACHTEN 0x0044b260
// ??A?$vector@UCSectorName@@V?$allocator@UCSectorName@@@std@@@std@@QAEAAUCSectorName@@I@Z

// The two directions are copied through the eight-byte constructor at
// 0x0043ad50 when narrowing the camera view. Name guessed.
struct CLevelDirection : public MESize2 { // SIZE 0x08
    CLevelDirection() {}
    CLevelDirection(const CLevelDirection& p_other);
    CLevelDirection& operator=(const MESize2& p_direction)
    {
        MESize2::operator=(p_direction);
        return *this;
    }
};

// The camera's wedge in the XZ plane, from m_origin between the directions
// m_left and m_right. Names guessed.
struct CLevelView { // SIZE 0x1c
    MESize2 m_origin;        // 0x00
    CLevelDirection m_left;  // 0x08
    CLevelDirection m_right; // 0x10
    float m_range;           // 0x18, squared far distance
};

// VTABLE: GRACHTEN 0x004ed7b0
// SIZE 0xdc
class CLevel : public MEControl {
public:
    // The level loader (0x00449c70) inlines it; the vtable store comes after
    // the members.
    CLevel() : m_cameraSector(0) {}

    // The destructor is the compiler's: it stores no vtable pointer.
    // FUNCTION: GRACHTEN 0x004499f0
    // CLevel::`scalar deleting destructor'

    // FUNCTION: GRACHTEN 0x00449ad0
    // CLevel::~CLevel

    void Update();                                      // vtable+0x08, passes slot 0x08 on to the children in m_visibleSectors
    void Draw();                                        // vtable+0x0c, the same for slot 0x0c, after UpdateView
    CString GetName();                                  // vtable+0x24
    bool Pick(const MEVector3& p_from, const MEVector3& p_to, MEPick& p_pick); // vtable+0x28, the sectors' pick nearest to p_from
    bool Collide(MECollisionTree* p_ray, MEHit* p_hit, MEControl* p_skip); // vtable+0x30, starts at the sector the ray is in
    bool CollideSector(int p_sector, MECollisionTree* p_ray, MEHit* p_hit, MEControl* p_skip); // 0x0044a600, one sector, then its neighbours
    void ForEachMaterial(MEControlCallback p_callback); // vtable+0x34
    void Relight(undefined4 p_unused);                  // vtable+0x3c
    void ReadNames(const char* p_path);                 // 0x00449ec0, the scenery loader hands it the level's NAMES.IFF
    int FindSector(const MEVector2& p_point); // name guessed: index of the child sector holding (x, 0, y), or -1
    int FindSectorAt(const MESize2& p_point); // name guessed: the same, inline, for the camera
    bool IsVisible(const MEVector2& p_point);           // 0x0044aed0, true when a slot in m_visibleSectors holds it
    CString GetSectorName(const MEVector3& p_position); // 0x00444680, defined in game/ingameinfocontrol.cpp, name guessed
    void RemoveControl(undefined4 p_control);           // 0x0044b070
    void AddControl(MEControl* p_control);              // 0x0044af70, puts the control in the sector it is in
    void UpdateView();                                  // 0x0044a750, builds the view in sector.cpp
    void FindVisibleSectors(const CLevelView& p_view);  // 0x0044a970, finds the camera's sector, then the ones it sees
    void MarkVisible(int p_sector, const CLevelView& p_view, int p_depth); // 0x0044aac0, marks the sector, then the ones seen through its walls

    int m_cameraSector; // 0xa0, set to 0 by the constructor
    // MERefPtr: the destructor releases each child, and ReadLevel adds them
    // with the MERefPtr<MEControl> insert (0x0044d570).
    std::vector<MERefPtr<MEControl> > m_sectors; // 0xa4, the sectors
    std::set<int> m_visibleSectors;              // 0xb4, indexes into m_sectors: the
                                       // children slots 0x08 and 0x0c reach.
                                       // name guessed
    std::set<int> m_askedSectors; // 0xc8
};

class MEIFFReader;
class MEIFFReadChunk;
typedef void (*MEIFFProgressFunc)(float p_progress);
void ReadLevel(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CLevel* p_level); // 0x0044b0f0, name guessed
CLevel* LoadLevel(const char* p_path, MEIFFProgressFunc p_callback, float p_step); // 0x00449c70, name guessed

// TEMPLATE: GRACHTEN 0x00449a10
// std::set<int,std::less<int>,std::allocator<int> >::~set<int,std::less<int>,std::allocator<int> >

// The std::set<int> members that CLevel's destructor calls.
// TEMPLATE: GRACHTEN 0x0045f430
// ?erase@?$_Tree@HHU_Kfn@?$set@HU?$less@H@std@@V?$allocator@H@2@@std@@U?$less@H@3@V?$allocator@H@3@@std@@QAE?AViterator@12@V312@@Z

// TEMPLATE: GRACHTEN 0x0044b4a0
// ?erase@?$_Tree@HHU_Kfn@?$set@HU?$less@H@std@@V?$allocator@H@2@@std@@U?$less@H@3@V?$allocator@H@3@@std@@QAE?AViterator@12@V312@0@Z

// TEMPLATE: GRACHTEN 0x0044b550
// ?_Erase@?$_Tree@HHU_Kfn@?$set@HU?$less@H@std@@V?$allocator@H@2@@std@@U?$less@H@3@V?$allocator@H@3@@std@@IAEXPAU_Node@12@@Z

// TEMPLATE: GRACHTEN 0x0044b860
// ??Eiterator@?$_Tree@HHU_Kfn@?$set@HU?$less@H@std@@V?$allocator@H@2@@std@@U?$less@H@3@V?$allocator@H@3@@std@@QAE?AV012@H@Z

// The out-of-line _Min the iterator increment of m_visibleSectors calls; the exe keeps
// it a call at 0x0044b840 and our build does the same in 0x0044aed0.
// TEMPLATE: GRACHTEN 0x0044b840
// ?_Min@?$_Tree@HHU_Kfn@?$set@HU?$less@H@std@@V?$allocator@H@2@@std@@U?$less@H@3@V?$allocator@H@3@@std@@KAPAU_Node@12@PAU312@@Z

// TEMPLATE: GRACHTEN 0x0045f860
// ?_Inc@const_iterator@?$_Tree@HHU_Kfn@?$set@HU?$less@H@std@@V?$allocator@H@2@@std@@U?$less@H@3@V?$allocator@H@3@@std@@QAEXXZ

// The set wrapper inlines into both sector walks. The tree's insert is a call.
// TEMPLATE: GRACHTEN 0x0044b270
// ?insert@?$_Tree@HHU_Kfn@?$set@HU?$less@H@std@@V?$allocator@H@2@@std@@U?$less@H@3@V?$allocator@H@3@@std@@QAE?AU?$pair@Viterator@?$_Tree@HHU_Kfn@?$set@HU?$less@H@std@@V?$allocator@H@2@@std@@U?$less@H@3@V?$allocator@H@3@@std@@_N@2@ABH@Z

// Two members the tree's insert (0x0044b270) calls.
// TEMPLATE: GRACHTEN 0x0044b5f0
// ?_Insert@?$_Tree@HHU_Kfn@?$set@HU?$less@H@std@@V?$allocator@H@2@@std@@U?$less@H@3@V?$allocator@H@3@@std@@IAE?AViterator@12@PAU_Node@12@0ABH@Z

// TEMPLATE: GRACHTEN 0x0044b8c0
// ?_Dec@const_iterator@?$_Tree@HHU_Kfn@?$set@HU?$less@H@std@@V?$allocator@H@2@@std@@U?$less@H@3@V?$allocator@H@3@@std@@QAEXXZ

#endif // LEVEL_H
