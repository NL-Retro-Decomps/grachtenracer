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

// The position list releases its buffer directly in LoadText. Iterating
// through the allocator lets VC6 drop the empty MEVector3 destruction loop.
namespace std {
template <>
inline vector<MEVector3>::~vector()
{
    for (iterator it = _First; it != _Last; ++it) {
        allocator.destroy(it);
    }
    allocator.deallocate(_First, _First ? _End - _First : 0);
    _End = _Last = _First = NULL;
}
}

// The editor's bounds.txt contains the positions followed by polygons
// indexing them. The original expects valid indices and at least one polygon.
// Names guessed.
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

namespace std {
// In JoinPass the temporary node calls _Destroy for its points. Depth 2
// still inlines that loop in the node's own destructor. Keep this local to
// the loader so deleting the root in canalbounds.cpp inlines it too.
template <>
inline vector<CCanalBoundsPoint>::~vector()
{
#pragma inline_depth(2)
    _Destroy(_First, _Last);
#pragma inline_depth()
    allocator.deallocate(_First, _End - _First);
    _First = 0;
    _Last = 0;
    _End = 0;
}
}

// The loader repeats this pass until no more pairs can be joined. The
// original erases the second pointer without deleting the node. Names guessed.
// FUNCTION: GRACHTEN 0x0043bf80
int CCanalBounds::JoinPass(std::vector<CCanalBoundsNode*>& p_nodes)
{
    int joined = 0; // name guessed
    for (unsigned int i = 0; i < p_nodes.size(); i++) {
        for (unsigned int j = i + 1; j < p_nodes.size(); j++) {
            CCanalBoundsNode merged; // name guessed
            if (TryJoin(p_nodes[i], p_nodes[j], &merged)) {
                joined++;
                *p_nodes[i] = merged;
                p_nodes.erase(p_nodes.begin() + j);
                j--;
            }
        }
    }
    return joined;
}
