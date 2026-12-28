/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef WATERCONTROL_H
#define WATERCONTROL_H

#include "engine/mecontrol.h"

#include <string.h>

class CCanalBounds;
class CWaterControl;

// A block's cells next to a missing neighbour read as calm water; in
// game/watercontrol.cpp. name guessed
extern signed char g_calmCells[64];

// The two generations of one block's 8x8 grid of water heights: the step at
// 0x00453890 writes the current one from the other. names guessed
struct CWaterCells {
    // SetCells (0x00456360) inlines it. names guessed
    CWaterCells() : m_lastFrame(0), m_columns(1), m_rows(1), m_current(0)
    {
        memset(m_cells, 0, sizeof(m_cells));
    }

    // SYNTHETIC: GRACHTEN 0x00456b10
    // CWaterCells::`scalar deleting destructor'
    ~CWaterCells() {}

    typedef signed char Row[8]; // name guessed
    Row* Current() { return m_cells[m_current]; }
    Row* Previous() { return m_cells[1 - m_current]; }
    // One cell: generation 0 is the current one, 1 the previous one.
    // BuildMesh inlines it. names guessed
    signed char Cell(int p_generation, int p_x, int p_y)
    {
        return m_cells[p_generation ? 1 - m_current : m_current][p_y][p_x];
    }

    undefined4 m_lastFrame;       // 0x00
    int m_columns;                // 0x04, the width in vertices? 0x00454000 counts with it
    int m_rows;                   // 0x08, the height in vertices?
    int m_current;                // 0x0c, name guessed
    signed char m_cells[2][8][8]; // 0x10, by generation, row and column, name guessed
};

// Hangs off the nodes ~CWaterControl walks at 0x124 (at node + 0x16) and
// owns one block of memory. Class name not known. name guessed
class CWaterBuffer {
public:
    // The tree builder (0x00456740) inlines it. It also clears the calm
    // cells. names guessed
    CWaterBuffer() : m_data(NULL)
    {
        memset(m_waterBits, 0, sizeof(m_waterBits));
        memset(m_neighbours, 0, sizeof(m_neighbours));
        memset(g_calmCells, 0, sizeof(g_calmCells));
    }
    ~CWaterBuffer();
    CWaterBuffer* FindBuffer(int* p_x, int* p_y); // 0x004537b0, name guessed
    void Update();                                // 0x00453890, name guessed
    void Stir(int p_strength);                    // name guessed: random heights on the water cells

    // The four neighbours: FindBuffer steps to 0x08 for x and to 0x10 for y,
    // and Update reads the left and upper edges from 0x04 and 0x0c.
    CWaterCells* m_data;           // 0x00, name guessed
    CWaterBuffer* m_neighbours[4]; // 0x04, left, right, up and down, name guessed
    unsigned char m_waterBits[8];  // 0x14, one bit per cell that is water
};

// The water grid's blocks: CWaterControl keeps a list of them at 0x124 and
// its destructor (0x00455550) walks it. Each block holds four record links
// at 0x14 (0xffff = none) and the 28-byte records behind the links, so a
// link is the record's number from the block's start. The links double as a
// child pointer when the first one is 0xffff. Class name not known. name guessed
class CWaterNode {
public:
    // The tree builder (0x00456740) builds the records in place with it.
    // names guessed
    CWaterNode() : m_x(0), m_y(0)
    {
        m_center.m_x = 0.0f;
        m_center.m_y = 0.0f;
        m_center.m_z = 0.0f;
        m_radius = 0.0f;
        memset(m_links, 0, sizeof(m_links));
    }
    CWaterNode* FindRecord(int p_index); // 0x004556a0, name guessed: the record a link points to, NULL when there is none
    CWaterNode* FreeNode(int p_flag);     // 0x004556d0, name guessed: FreeTree, deletes the node itself when p_flag has bit 0, returns this
    void FreeTree();                      // 0x00453e60, name guessed: frees the records and the buffer behind them
    // Writes the block's vertices and indices into the face's buffers from
    // *p_vertex and *p_index on. names guessed
    void BuildMesh(CWaterControl* p_control, MEVertexBuffer* p_vertices, int p_firstVertex, int* p_vertex, MEVertexIndexBuffer* p_indices, int* p_index, int p_phase); // 0x004540f0
    void CountVertices(int* p_vertices, int* p_indices); // 0x00454000, name guessed
    // FindRecord's body: Find (0x00453ed0) inlines it. name guessed
    CWaterNode* Record(int p_index)
    {
        if (m_links[0] != 0xffff) {
            unsigned short index = m_links[p_index];
            if (index != 0) {
                return (CWaterNode*) ((unsigned char*) this + index * 28);
            }
        }
        return NULL;
    }
    CWaterNode* Find(int p_size, int p_x, int p_y);
    // Find in record p_index, NULL when there is none. name guessed
    CWaterNode* FindBelow(int p_index, int p_size, int p_x, int p_y)
    {
        CWaterNode* record = Record(p_index); // name guessed
        if (record != NULL) {
            return record->Find(p_size, p_x, p_y);
        }
        return NULL;
    }     // 0x00453ed0, name guessed: the block of the tree at cell p_x, p_y

    short m_x;                 // 0x00, name guessed: the first grid cell
    short m_y;                 // 0x02, name guessed
    MEVector3 m_center;        // 0x04, name guessed: of the bounding sphere
    float m_radius;            // 0x10, name guessed
    unsigned short m_links[4]; // 0x14, the record links
};

// VTABLE: GRACHTEN 0x004eda04
class CWaterControl : public MEControl { // SIZE 0x164
public:
    CWaterControl(); // 0x004553e0, name guessed
    // FUNCTION: GRACHTEN 0x00455530
    // CWaterControl::`scalar deleting destructor'
    virtual ~CWaterControl();
    float GetDrawDepth(); // vtable+0x1c
    CString GetName();    // vtable+0x24

    // The mine's explosion calls it with the mine's position and 10.0.
    // That the object is a CWaterControl is a guess from where the function
    // lies in the exe.
    void MakeWave(const MEVector3& p_position, float p_radius);

    // CFloatingControl::Update calls these with its position: the first
    // when a boat drops into the water fast, with the height set 3 below the
    // water; the second gives the water's height there. names guessed
    void Splash(const MEVector3& p_position);  // a splash there
    float GetHeight(const MEVector3& p_position); // the water's height there

    // Loads the water grid's file: the WTCL chunk with the grid size, which
    // must be m_gridSize, the two corners and one bit per grid cell.
    // names guessed
    bool Load(const char* p_name); // 0x00455fe0, name guessed

    // Draws the water: steps the ripples, sorts the blocks in view by
    // distance, gives the nearest ones grids of heights and builds their
    // mesh. names guessed
    void Draw(); // vtable+0x0c

    // Adds the blocks below p_node that p_planes can see to m_visibleNodes.
    // names guessed
    void CollectVisible(const MEVector3& p_eye, const MEPlaneList& p_planes, CWaterNode* p_node); // 0x00457460

    // Sets the area from the two corners and clears the cells. name guessed
    void Create(const MEVector2& p_min, const MEVector2& p_max); // 0x004561a0

    // Sets the texture and the transforms from the two corners. name guessed
    void SetArea(const MEVector2& p_min, const MEVector2& p_max); // 0x004561d0
    void SetCells(unsigned char* p_bits);                         // 0x00456360
    // Builds the records for the p_size by p_size cells from p_x, p_y, down to
    // blocks of 8 by 8, and returns the number of the record, or 0 when there
    // is no water there. names guessed
    int BuildTree(unsigned char* p_bits, int p_x, int p_y, int p_size); // 0x00456740

    // One cell of a grid of bits, m_gridSize by m_gridSize: water without
    // bits, none outside the grid. names guessed
    bool CellAt(unsigned char* p_bits, int p_x, int p_y)
    {
        if (!p_bits) {
            return true;
        }
        if (p_x >= 0 && p_x < m_gridSize && p_y >= 0 && p_y < m_gridSize) {
            return (p_bits[(p_y * m_gridSize + p_x) / 8] & (1 << (p_x % 8))) != 0;
        }
        return false;
    }

    // name guessed
    static void SetCellAt(unsigned char* p_bits, int p_size, int p_x, int p_y, bool p_water)
    {
        if (p_bits && p_x >= 0 && p_x < p_size && p_y >= 0 && p_y < p_size) {
            if (p_water) {
                p_bits[(p_y * p_size + p_x) / 8] |= 1 << (p_x % 8);
            }
            else {
                p_bits[(p_y * p_size + p_x) / 8] &= ~(1 << (p_x % 8));
            }
        }
    }

    // Works out the grid from the canal's bounds and writes it to p_name in
    // the format Load reads. name guessed
    void SaveCells(CCanalBounds* p_bounds, const char* p_name); // 0x00455920

    int m_gridSize; // 0xa0, the grid's cells along each side
    // The quality settings 0x00455750 writes, four per level. names guessed
    int m_cellCount;           // 0xa4
    int m_detailedCount;       // 0xa8
    float m_cellScreenSize;    // 0xac
    float m_waveHeight;        // 0xb0
    float m_rippleSpeed;       // 0xb4
    int m_stirStrength;        // 0xb8
    float m_damping;           // 0xbc, the damping factor of the table
    int m_dampingStart;        // 0xc0, where the table stops being linear
    MEFace m_face;             // 0xc4, name guessed
    METransform m_worldToGrid; // 0xf4
    CWaterNode* m_nodes;       // 0x124, the first block; 0x00456360 fills the array and 0x00455550 walks it
    int m_nodeCount;           // 0x128, how many blocks there are
    // Three lists of blocks. names guessed
    std::vector<CWaterNode*> m_waterNodes;    // 0x12c
    std::vector<CWaterNode*> m_visibleNodes;  // 0x13c
    std::vector<CWaterNode*> m_detailedNodes; // 0x14c
    float m_lastStepTime;                     // 0x15c
    float m_stepTime;                         // 0x160

    // Sets the water quality p_level: the grid size and three settings per
    // level, then fills the damping table. name guessed
    void SetQuality(int p_level); // 0x00455750

    void FillDampingTable(); // 0x00455890, fills the damping table from the two above
};

#endif // WATERCONTROL_H
