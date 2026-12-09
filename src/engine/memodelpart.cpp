#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"

// One row of the set below: 1024 entries the key's low bits pick from. The
// set and the query are the shape 0x004192c0 (not decompiled yet) fills in
// for the menu's scene builder. names guessed
struct CAnimRowSet { // name guessed
    undefined m_unk0x00;       // 0x00, name guessed
    undefined4** m_rows;       // 0x04, name guessed: one row per keyframe, each 1024 entries
    unsigned int m_count;      // 0x08, name guessed: the rows there are; the frame wraps by it
};

// name guessed
struct CAnimKeyQuery { // SIZE 0x08, name guessed
    unsigned int m_key;     // 0x00, name guessed: the frame in the bits above 10, the entry below
    CAnimRowSet* m_set;     // 0x04, name guessed

    // The entry of the row the key picks; the set wraps the frame by m_count
    // once. name guessed
    undefined4* GetRow(); // 0x00419870
};

// FUNCTION: GRACHTEN 0x00419870
undefined4* CAnimKeyQuery::GetRow() // name guessed
{
    unsigned int key = m_key;
    unsigned int frame = key >> 10;
    unsigned int sub = key - (frame << 10);
    if (m_set->m_count <= frame) {
        frame -= m_set->m_count;
    }
    return m_set->m_rows[frame] + sub;
}

// FUNCTION: GRACHTEN 0x00498ec0
MEModelPart::~MEModelPart()
{
}

#pragma auto_inline(off) // a stub: the original's body is too big to inline
// STUB: GRACHTEN 0x00498f30
void MEModelPart::FUN_00498f30()
{
    // TODO
}
#pragma auto_inline(on)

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

// Draws the part through FUN_00498f30 and always reports success. name guessed
// FUNCTION: GRACHTEN 0x00499450
bool MEModelPart::FUN_00499450() // name guessed
{
    FUN_00498f30();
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
