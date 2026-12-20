// Keep the input stream in its own file. In canalbounds.cpp it takes
// the out-of-line locale helpers away from gameinfo.cpp.
#include "library/newfstream.h"
#include "canalbounds.h"

#include <algorithm>

// Sort the nodes in both directions, just like SortByPoints in awardmodule.cpp.
// Names guessed.
static inline void SortNodes(std::vector<CCanalBoundsNode*>& p_nodes)
{
    if (p_nodes.end() - p_nodes.begin() <= 1) {
        return;
    }
    CCanalBoundsNode** low = p_nodes.begin();
    CCanalBoundsNode** last = p_nodes.end() - 1;
    CCanalBoundsNode** high = p_nodes.end() - 1;
    while (low < high) {
        CCanalBoundsNode** swapped = NULL;
        CCanalBoundsNode** p;
        for (p = low; p < high; p++) {
            if (ComparePoints(p[1], p[0])) {
                std::swap(p[0], p[1]);
                swapped = p;
            }
        }
        high = swapped;
        swapped = last;
        for (p = high; p > low; p--) {
            if (ComparePoints(p[0], p[-1])) {
                std::swap(p[-1], p[0]);
                swapped = p;
            }
        }
        low = swapped;
    }
}

static inline CCanalBoundsNode* NewNode() // name guessed
{
    return new CCanalBoundsNode;
}

// The editor's bounds.txt contains the positions followed by polygons
// indexing them. The original expects valid indices and at least one polygon.
// VC6 still calls the position vector's _Destroy on the way out, where the
// original inlines it. Names guessed.
// FUNCTION: GRACHTEN 0x0043ba40
bool CCanalBounds::LoadText(const char* p_path)
{
    std::vector<CCanalBoundsNode*> nodes;
    std::ifstream file(p_path);
    if (!file.is_open()) {
        return false;
    }

    std::vector<MEVector3> positions;
    int positionCount;
    file >> positionCount;
    for (int i = 0; i < positionCount; i++) {
        MEVector3 position(0.0f, 0.0f, 0.0f);
        file >> position.m_x >> position.m_y >> position.m_z;
        position.m_y = 0.0f;
        positions.push_back(position);
    }

    int nodeCount;
    file >> nodeCount;
    for (int j = 0; j < nodeCount; j++) {
        CCanalBoundsNode* node = NewNode();
        int pointCount;
        file >> pointCount;
        for (int k = 0; k < pointCount; k++) {
            int index;
            file >> index;
            node->AddPoint(CCanalBoundsPoint(positions[index]));
        }
        if (m_unk0xb4.m_x > node->m_unk0x00) {
            m_unk0xb4.m_x = node->m_unk0x00;
        }
        if (m_unk0xb4.m_z > node->m_unk0x04) {
            m_unk0xb4.m_z = node->m_unk0x04;
        }
        if (m_unk0xc0.m_x < node->m_unk0x08) {
            m_unk0xc0.m_x = node->m_unk0x08;
        }
        if (m_unk0xc0.m_z < node->m_unk0x0c) {
            m_unk0xc0.m_z = node->m_unk0x0c;
        }
        nodes.push_back(node);
    }

    while (JoinPass(nodes) > 0) {
    }
    for (unsigned int a = 0; a < nodes.size(); a++) {
        for (unsigned int b = a + 1; b < nodes.size(); b++) {
            LinkNodes(nodes[a], nodes[b]);
        }
    }
    SortNodes(nodes);
    m_unk0xb0 = BuildTree(nodes);
    return true;
}
