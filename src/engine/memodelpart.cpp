#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"

// 0x00419870, which used to stand here as a row lookup, is the iterator of
// the main menu's std::deque (library/deque.h, game/mainmenu.cpp).

// The name stays "?" until the model's loader sets it. name guessed
// FUNCTION: GRACHTEN 0x00498e40
MEModelPart::MEModelPart(MEModel* p_model) : m_unk0x00(true), m_model(p_model), m_unk0x08("?")
{
}

// FUNCTION: GRACHTEN 0x00498ec0
MEModelPart::~MEModelPart()
{
}

// Works out the box of the part's vertices through every transform of the
// list at 0x3c; the box of the vertices as they are stays in m_unk0x74.
// name guessed
// FUNCTION: GRACHTEN 0x00498f30
void MEModelPart::UpdateBounds() // name guessed
{
    MEBoundingBox box = m_face.GetBox();
    m_unk0x4c = box;
    m_unk0x74 = box;
    MEVector3 point(0.0f, 0.0f, 0.0f); // name guessed
    if (m_unk0x3c.size() == 0) {
        return;
    }
    m_face.m_vertices->VTable0x0c(1);
    for (int i = 0; i < m_unk0x3c.size(); i++) {
        for (int v = m_face.m_vertexStart; v < m_face.GetVertexCount(); v++) {
            point = m_unk0x3c[i].m_transform.TransformPoint(m_face.m_vertices->m_vertices[v].m_position);
            if (i == 0 && v == m_face.m_vertexStart) {
                m_unk0x4c = MEBoundingBox(point);
            } else {
                m_unk0x4c.AddPoint(point);
            }
        }
    }
    m_face.m_vertices->VTable0x10();
}

// FUNCTION: GRACHTEN 0x004990a0
void MEModelPart::Transform(METransform p_matrix)
{
    if (m_unk0x3c.size() == 0) {
        m_face.m_vertices->Transform(p_matrix);
        if (p_matrix.Determinant() < 0.0f) {
            m_face.FlipWinding();
        }
        return;
    }
    for (unsigned int i = 0; i < m_unk0x3c.size(); i++) {
        m_unk0x3c[i].m_transform = p_matrix * m_unk0x3c[i].m_transform;
    }
}

// FUNCTION: GRACHTEN 0x00499160
METransform MEModelPart::GetTransform() const
{
    if (m_unk0x3c.size() == 0) {
        return METransform();
    }
    if (m_unk0x3c.size() == 1) {
        return m_unk0x3c[0].m_transform;
    }
    int frame = m_model->m_frame; // name guessed
    if (frame == m_model->m_frameCount) {
        return m_unk0x3c[m_unk0x3c.size() - 1].m_transform;
    }
    unsigned int i = 0;
    while (i < m_unk0x3c.size() && m_unk0x3c[i].m_unk0x00 <= frame) {
        i++;
    }
    if (i >= m_unk0x3c.size()) {
        i = m_unk0x3c.size() - 1;
    }
    return m_unk0x3c[i].m_transform;
}

// STUB: GRACHTEN 0x004992f0
void MEModelPart::FUN_004992f0()
{
    // TODO
}

// Draws the part through UpdateBounds and always reports success. name guessed
// FUNCTION: GRACHTEN 0x00499450
bool MEModelPart::FUN_00499450() // name guessed
{
    UpdateBounds();
    return true;
}

// STUB: GRACHTEN 0x00499460
bool MEModelPart::Pick(const MEVector3& p_point, MEPick& p_pick)
{
    // TODO
    return false;
}

// The holder below is not in the exe, names guessed. The exe keeps the
// transform list of MEModelPart (the vector at 0x3c) out of line: its size
// at 0x00419250, called by the menu's scene builder (0x00418197 and the
// like) and by MEModel::Load (through 0x004ad040); those callers are not
// decompiled yet. Keep turns the inline depth off for one statement, which
// keeps the call as a call and makes VC6 emit the member; the derived class
// is only there so the protected _Destroy can be named. Delete all of it
// once the callers are decompiled.
struct CModelPartVectorHolder : std::vector<MEModelPartUnk0x3c> {
    static void Keep(); // name guessed
};

#pragma inline_depth(0)
void CModelPartVectorHolder::Keep() // name guessed
{
    CModelPartVectorHolder v;
    if (v.size() == 0) {
        v._Destroy(v.begin(), v.end());
    }
}

// The scene builder and the model loader also insert into and erase from
// such lists; the exe keeps both inserts and the erase out of line
// (0x00419040, 0x00419570, 0x00419280).
void FUN_transform_list_holder(std::vector<MEModelPartUnk0x3c>& p_list, const MEModelPartUnk0x3c& p_entry) // name guessed
{
    p_list.insert(p_list.end(), p_entry);
    p_list.insert(p_list.end(), 2, p_entry);
    p_list.erase(p_list.begin(), p_list.end());
}
#pragma inline_depth()
