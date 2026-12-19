#include "ingameinfocontrol.h"
#include "boatcontrol.h"
#include "level.h"

#include <math.h>

extern char g_unk0x520028[]; // an empty text, from game/module.cpp
#include "hudstyle.h"
#include "engine/memath.h"
#include "engine/methreedwords.h"
#include "engine/mematerial.h"
#include "engine/meutil.h"
#include "grachtenapp.h" // theApp
#include "engine/mevertexbuffer.h"
#include "engine/mevertexindexbuffer.h"
#include "objectlist.h"
#include "unknowns.h" // CRefHolder::AddRefHolder (0x00403f20)

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x005217b0
static MESize2 g_unk0x5217b0 = MESize2(-1500.0f, -1500.0f);

// GLOBAL: GRACHTEN 0x005217a8
static MESize2 g_unk0x5217a8 = MESize2(1500.0f, 1500.0f);

// GLOBAL: GRACHTEN 0x00521788
static MESize2 g_unk0x521788[4] = {
    MESize2(0.0078125f, 0.4453125f),
    MESize2(0.99609375f, 0.4453125f),
    MESize2(0.99609375f, 0.9921875f),
    MESize2(0.0078125f, 0.9921875f),
};

// GLOBAL: GRACHTEN 0x00521780
static MESize2 g_unk0x521780 = MESize2(g_unk0x521788[2].m_x - g_unk0x521788[0].m_x, g_unk0x521788[2].m_y - g_unk0x521788[0].m_y);

// GLOBAL: GRACHTEN 0x00521768
static MESize2 g_unk0x521768[3] = {
    MESize2(0.6386719f, 0.19726562f),
    MESize2(0.5800781f, 0.41210938f),
    MESize2(0.5214844f, 0.19726562f),
};

// GLOBAL: GRACHTEN 0x00521748
static MESize2 g_unk0x521748[4] = {
    MESize2(0.6582031f, 0.20117188f),
    MESize2(0.7636719f, 0.20117188f),
    MESize2(0.7636719f, 0.30664062f),
    MESize2(0.6582031f, 0.30664062f),
};

// GLOBAL: GRACHTEN 0x00521728
static MESize2 g_unk0x521728[4] = {
    MESize2(0.77734375f, 0.25f),
    MESize2(0.8046875f, 0.25f),
    MESize2(0.8046875f, 0.40625f),
    MESize2(0.77734375f, 0.40625f),
};

// GLOBAL: GRACHTEN 0x00521708
static MESize2 g_unk0x521708[4] = {
    MESize2(0.00390625f, 0.00390625f),
    MESize2(0.171875f, 0.00390625f),
    MESize2(0.171875f, 0.171875f),
    MESize2(0.00390625f, 0.171875f),
};

// GLOBAL: GRACHTEN 0x005216e8
static MESize2 g_unk0x5216e8[4] = {
    MESize2(0.0f, 0.19921875f),
    MESize2(0.08203125f, 0.19921875f),
    MESize2(0.08203125f, 0.29296875f),
    MESize2(0.0f, 0.29296875f),
};

// The texture coordinates of a 4 x 4 grid, in 256ths: the corners and edges
// of a frame. The last row divides where the others multiply.
// GLOBAL: GRACHTEN 0x00521668
static MEVector2 g_unk0x521668[16] = {
    MEVector2(208.0f, 50.0f) * 0.00390625f,
    MEVector2(223.0f, 50.0f) * 0.00390625f,
    MEVector2(239.0f, 50.0f) * 0.00390625f,
    MEVector2(255.0f, 50.0f) * 0.00390625f,
    MEVector2(208.0f, 65.0f) * 0.00390625f,
    MEVector2(223.0f, 65.0f) * 0.00390625f,
    MEVector2(239.0f, 65.0f) * 0.00390625f,
    MEVector2(255.0f, 65.0f) * 0.00390625f,
    MEVector2(208.0f, 81.0f) * 0.00390625f,
    MEVector2(223.0f, 81.0f) * 0.00390625f,
    MEVector2(239.0f, 81.0f) * 0.00390625f,
    MEVector2(255.0f, 81.0f) * 0.00390625f,
    MEVector2(208.0f, 97.0f) / 256.0f,
    MEVector2(223.0f, 97.0f) / 256.0f,
    MEVector2(239.0f, 97.0f) / 256.0f,
    MEVector2(255.0f, 97.0f) / 256.0f
};

// GLOBAL: GRACHTEN 0x00521660
static MESize2 g_unk0x521660 = MESize2(0.17578125f, 0.0f);

// GLOBAL: GRACHTEN 0x00521658
static MESize2 g_unk0x521658 = MESize2(0.08203125f, 0.0f);

// GLOBAL: GRACHTEN 0x00521650
static MESize2 g_unk0x521650 = MESize2(0.33984375f, 0.71875f);

// GLOBAL: GRACHTEN 0x00521648
static MESize2 g_unk0x521648 = MESize2(0.03125f, 0.16015625f);

// GLOBAL: GRACHTEN 0x00521640
static MESize2 g_unk0x521640 = MESize2(0.0f, 0.056640625f);

// GLOBAL: GRACHTEN 0x00521638
static MESize2 g_unk0x521638 = MESize2(0.16015625f, 0.1640625f);

// GLOBAL: GRACHTEN 0x00521630
static MESize2 g_unk0x521630 = MESize2(0.7753906f, 0.8046875f);

// GLOBAL: GRACHTEN 0x00521628
static MESize2 g_unk0x521628 = MESize2(0.0390625f, 0.046875f);

// GLOBAL: GRACHTEN 0x00521620
static MESize2 g_unk0x521620 = MESize2(0.046875f, 0.046875f);

// GLOBAL: GRACHTEN 0x00521618
static MESize2 g_unk0x521618 = g_unk0x521630 + g_unk0x521638 * 0.2f;

// GLOBAL: GRACHTEN 0x00521610
static MESize2 g_unk0x521610 = MESize2(g_unk0x521638.m_x * 0.2f, g_unk0x521638.m_y * 0.2f);

// GLOBAL: GRACHTEN 0x00521608
static MESize2 g_unk0x521608 = MESize2(0.075f, 0.075f);

// GLOBAL: GRACHTEN 0x00521604
static float g_unk0x521604 = MEDegToRad(-135.0f);

// GLOBAL: GRACHTEN 0x00521600
static float g_unk0x521600 = MEDegToRad(135.0f);

// GLOBAL: GRACHTEN 0x005215f8
static MESize2 g_unk0x5215f8 = MESize2(0.546875f, 0.46289062f);

// GLOBAL: GRACHTEN 0x005215f0
static MESize2 g_unk0x5215f0 = MESize2(0.62109375f, 0.55859375f);

// GLOBAL: GRACHTEN 0x005215e8
static MESize2 g_unk0x5215e8 = MESize2(0.22265625f, 0.05859375f);

// GLOBAL: GRACHTEN 0x005215e0
static MESize2 g_unk0x5215e0 = MESize2(0.0f, 0.1171875f);

// Two colours the map's marks are drawn with, red and yellow; the code that
// uses them (0x00447cf0, not decompiled yet) loads them as whole dwords.
// names guessed
// GLOBAL: GRACHTEN 0x005215d8
static MEColor g_unk0x5215d8[2] = { MEColor(0xff, 0x00, 0x00), MEColor(0xff, 0xff, 0x00) };

// Points p_ref at p_object like MERefPtr's assignment, but drops the old
// object through the out-of-line MEReferencable::ReleaseCount. The
// constructor's temporaries live until it is done. name guessed
template <class T>
inline void SetRefCounted(MERefPtr<T>& p_ref, T* p_object)
{
    if (p_ref.m_ptr != p_object) {
        if (p_ref.m_ptr) {
            p_ref.m_ptr->ReleaseCount();
            p_ref.m_ptr = NULL;
        }
        p_ref.m_ptr = p_object;
        if (p_object) {
            p_object->AddRef();
        }
    }
}

// The display's faces and texts, and the pointer model, whose materials get
// no light and (names guessed) neither of the flags at 0x39 and 0x3a.
// 93.88%: the original copies the 0.8 for m_unk0x1b8 from a constant at
// 0x004ed744, which an annotated `static const float` reproduces (an effective
// match); but that constant moves how reccmp labels the 5.0 at 0x004ed790, and
// CRipplingTextControl::VTable0x08 and CMissileControl::VTable0x08 drop.
// FUNCTION: GRACHTEN 0x00443c40
CInGameInfoControl::CInGameInfoControl()
    : m_unk0xa0(NULL), m_unk0x178(0), m_unk0x17c(0), m_mapX(0.0f), m_mapY(0.0f), m_mapWidth(0.0f),
      m_mapHeight(0.0f), m_unk0x190(false), m_unk0x194(0), m_unk0x198(false),
      m_unk0x199(theApp.FUN_00405cc0()->m_unk0x0d), m_unk0x19c(0), m_unk0x1a0(0), m_unk0x1a4(false),
      m_unk0x1a8(0.0f), m_unk0x1ac(0), m_unk0x1b0(0), m_unk0x1b4(-1), m_unk0x1b8(0.8f), m_unk0x1bc(1),
      m_unk0x1c0(-1), m_unk0x1c4(1.0f), m_unk0x1c8(0), m_unk0x1cc(0)
{
    SetUpMap();
    SetUpInfo();
    SetUpInfo3();
    SetUpInfo2();
    SetUpTexts();

    SetRefCounted(m_unk0x174, (MEReferencable*) new MEModel("Media\\InGameInfo\\way_pointer.meo"));
    MEModel* model = (MEModel*) m_unk0x174.m_ptr; // name guessed
    model->Transform(METransform(0.5f, 0.75f, 0.75f));
    for (int i = 0; i < ((MEModel*) m_unk0x174.m_ptr)->GetPartCount(); i++) {
        ((MEMaterial*) ((MEModel*) m_unk0x174.m_ptr)->GetPart(i)->m_face.m_unk0x04.m_ptr)->m_unk0x1c = false;
        ((MEMaterial*) ((MEModel*) m_unk0x174.m_ptr)->GetPart(i)->m_face.m_unk0x04.m_ptr)->m_unk0x39 = false;
        ((MEMaterial*) ((MEModel*) m_unk0x174.m_ptr)->GetPart(i)->m_face.m_unk0x04.m_ptr)->m_unk0x3a = false;
    }
}

// FUNCTION: GRACHTEN 0x00443f10
CString CInGameInfoControl::GetName()
{
    return "InGameInfoControl";
}

// FUNCTION: GRACHTEN 0x00443f60
CInGameInfoControl::~CInGameInfoControl()
{
}

// FUNCTION: GRACHTEN 0x00444090
void CInGameInfoControl::SetTarget(MEControl* p_target) // name guessed
{
    m_unk0xa0 = p_target;
    m_unk0xa4 = dynamic_cast<CBoatControl*>(p_target);
    m_unk0x1b4 = -1;
}

// Points p_ref at p_object the way this file's code does it: through the
// out-of-line MEReferencable::ReleaseCount and CRefHolder::AddRefHolder, as
// racemodule.cpp writes it out. name guessed
template <class T>
inline void SetRef(MERefPtr<T>& p_ref, T* p_object)
{
    if (p_ref.m_ptr != p_object) {
        if (p_ref.m_ptr) {
            p_ref.m_ptr->ReleaseCount();
            p_ref.m_ptr = NULL;
        }
        p_ref.m_ptr = p_object;
        ((CRefHolder*) &p_ref)->AddRefHolder();
    }
}

template <class T>
inline void SetRef(MERefPtr<T>& p_ref, const MERefPtr<T>& p_other)
{
    if (p_ref.m_ptr != p_other.m_ptr) {
        if (p_ref.m_ptr) {
            p_ref.m_ptr->ReleaseCount();
            p_ref.m_ptr = NULL;
        }
        p_ref.m_ptr = p_other.m_ptr;
        ((CRefHolder*) &p_ref)->AddRefHolder();
    }
}

// The name of the sector that holds p_position, or an empty string when no
// sector holds it. Defined here rather than in level.cpp because that is
// where the exe puts it (between the CInGameInfoControl functions). name guessed
// FUNCTION: GRACHTEN 0x00444680
CString CLevel::GetSectorName(const MEVector3& p_position)
{
    int index = FindSector(MEVector2(p_position.m_x, p_position.m_z));
    MEControl* sector = index < 0 ? NULL : (MEControl*) m_unk0xa4[index]; // name guessed
    if (sector != NULL) {
        CString name = sector->GetName(); // name guessed
        return name;
    }
    CString empty = g_unk0x520028; // name guessed
    return empty;
}

// The map in the corner: a square face with the level's in_game_kaart.bmp.
// Textures then come from the level's folder. names guessed
// Initialize the two material flags before setting m_unk0x28.
// VC6 keeps these stores in that order while setting up the
// MELoadTexture call.
// FUNCTION: GRACHTEN 0x004450b0
void CInGameInfoControl::SetUpMap()
{
    CString folder; // name guessed
    if (g_objectList.m_unk0x04) {
        folder = MEGetFolder(g_objectList.m_unk0x04->m_unk0x00);
    }
    else if (g_objectList.m_unk0x00) {
        folder = MEGetFolder(g_objectList.m_unk0x00->m_unk0x00);
    }
    else {
        folder = "Media\\Locations\\Amsterdam\\";
    }
    g_unk0x522d48 = (const char*) MEGetFolder(folder);

    MEMaterial material; // name guessed
    material.m_unk0x20 = "in_game_kaart.bmp";
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x28 = 1;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;
    SetRef(m_unk0xa8.m_unk0x04, (MERefPtr<MEModelPartUnk0x10>&) MELoadTexture(material));
    SetRef(m_unk0xa8.m_vertices, MECreateVertexBuffer(4, true));
    SetRef(m_unk0xa8.m_indices, MECreateIndexBuffer(6));
    m_unk0xa8.m_indices->m_indices[0] = 0;
    m_unk0xa8.m_indices->m_indices[1] = 1;
    m_unk0xa8.m_indices->m_indices[2] = 2;
    m_unk0xa8.m_indices->m_indices[3] = 0;
    m_unk0xa8.m_indices->m_indices[4] = 2;
    m_unk0xa8.m_indices->m_indices[5] = 3;
}

// The constructor's second face: in_game_info.bmp on a quad, then one triangle
// per entry of the level and a quad after them. names guessed
// FUNCTION: GRACHTEN 0x00445310
void CInGameInfoControl::SetUpInfo()
{
    g_unk0x522d48 = (const char*) MEGetFolder("media\\ingameinfo\\in_game_info.bmp");

    MEMaterial material; // name guessed
    material.m_unk0x20 = "media\\ingameinfo\\in_game_info.bmp";
    material.m_unk0x24 = "media\\ingameinfo\\in_game_info_alpha.bmp";
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x28 = 7;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;

    // The swap goes through the out-of-line MERefPtr::Clear (0x0041b700) and
    // CRefHolder::AddRefHolder (0x00403f20), as objectlist.cpp writes it; the
    // loaded texture is let go after it, at the end of the block.
    // names guessed
#pragma inline_depth(0)
    {
        MERefPtr<MEReferencable> texture = MELoadTexture(material); // name guessed
        if (m_unk0xd8.m_unk0x04.m_ptr != (MEModelPartUnk0x10*) texture.m_ptr) {
            ((MERefPtr<MEReferencable>*)&m_unk0xd8.m_unk0x04)->Clear();
            ((CRefHolder*)&m_unk0xd8.m_unk0x04)->m_unk0x00 = texture.m_ptr;
            ((CRefHolder*)&m_unk0xd8.m_unk0x04)->AddRefHolder();
        }
    }
#pragma inline_depth()

    CObjectEntry* pFirst = g_objectList.m_block.m_first; // name guessed
    int count; // name guessed: the level's entries, three vertices each
    if (pFirst == NULL) {
        count = 0;
    }
    else {
        count = g_objectList.m_block.m_last - pFirst;
    }
    MEVertexBuffer* pVertices = MECreateVertexBuffer(count * 3 + 8, true); // name guessed
#pragma inline_depth(0)
    if (m_unk0xd8.m_vertices.m_ptr != pVertices) {
        ((MERefPtr<MEReferencable>*)&m_unk0xd8.m_vertices)->Clear();
        ((CRefHolder*)&m_unk0xd8.m_vertices)->m_unk0x00 = pVertices;
        ((CRefHolder*)&m_unk0xd8.m_vertices)->AddRefHolder();
    }
#pragma inline_depth()

    pFirst = g_objectList.m_block.m_first; // name guessed
    if (pFirst == NULL) {
        count = 0;
    }
    else {
        count = g_objectList.m_block.m_last - pFirst;
    }
    MEVertexIndexBuffer* pIndices = MECreateIndexBuffer(count * 3 + 0xc); // name guessed
#pragma inline_depth(0)
    if (m_unk0xd8.m_indices.m_ptr != pIndices) {
        ((MERefPtr<MEReferencable>*)&m_unk0xd8.m_indices)->Clear();
        ((CRefHolder*)&m_unk0xd8.m_indices)->m_unk0x00 = pIndices;
        ((CRefHolder*)&m_unk0xd8.m_indices)->AddRefHolder();
    }
#pragma inline_depth()

    m_unk0xd8.m_indices->m_indices[0] = 0;
    m_unk0xd8.m_indices->m_indices[1] = 1;
    m_unk0xd8.m_indices->m_indices[2] = 2;
    m_unk0xd8.m_indices->m_indices[3] = 0;
    m_unk0xd8.m_indices->m_indices[4] = 2;
    m_unk0xd8.m_indices->m_indices[5] = 3;

    int vertex = 4; // name guessed: the quad above used 0 to 3
    int index = 6; // name guessed: the quad above used 0 to 5
    for (int i = 0; i < count; i++) {
        m_unk0xd8.m_indices->m_indices[index] = vertex;
        m_unk0xd8.m_indices->m_indices[index + 1] = vertex + 1;
        m_unk0xd8.m_indices->m_indices[index + 2] = vertex + 2;
        vertex += 3;
        index += 3;
    }
    m_unk0xd8.m_indices->m_indices[index] = vertex;
    m_unk0xd8.m_indices->m_indices[index + 1] = vertex + 1;
    m_unk0xd8.m_indices->m_indices[index + 2] = vertex + 2;
    m_unk0xd8.m_indices->m_indices[index + 3] = vertex;
    m_unk0xd8.m_indices->m_indices[index + 4] = vertex + 2;
    m_unk0xd8.m_indices->m_indices[index + 5] = vertex + 3;
}

// The constructor's third face: in_game_info.bmp on two quads and one
// triangle. names guessed
// FUNCTION: GRACHTEN 0x004455c0
void CInGameInfoControl::SetUpInfo3()
{
    g_unk0x522d48 = (const char*) MEGetFolder("media\\ingameinfo\\in_game_info.bmp");

    MEMaterial material; // name guessed
    material.m_unk0x20 = "media\\ingameinfo\\in_game_info.bmp";
    material.m_unk0x24 = "media\\ingameinfo\\in_game_info_alpha.bmp";
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x28 = 7;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;

    // As in SetUpInfo: the out-of-line MERefPtr::Clear and
    // CRefHolder::AddRefHolder. The original lets the texture go after the
    // swap, ours before it (97.97%); SetUpInfo's block form scored 64.65%
    // here. names guessed
#pragma inline_depth(0)
    MERefPtr<MEModelPartUnk0x10>& texture = (MERefPtr<MEModelPartUnk0x10>&) MELoadTexture(material);
    if (m_unk0x108.m_unk0x04.m_ptr != texture.m_ptr) {
        ((MERefPtr<MEReferencable>*)&m_unk0x108.m_unk0x04)->Clear();
        ((CRefHolder*)&m_unk0x108.m_unk0x04)->m_unk0x00 = texture.m_ptr;
        ((CRefHolder*)&m_unk0x108.m_unk0x04)->AddRefHolder();
    }
#pragma inline_depth()

    MEVertexBuffer* pVertices = MECreateVertexBuffer(0xb, true); // name guessed
#pragma inline_depth(0)
    if (m_unk0x108.m_vertices.m_ptr != pVertices) {
        ((MERefPtr<MEReferencable>*)&m_unk0x108.m_vertices)->Clear();
        ((CRefHolder*)&m_unk0x108.m_vertices)->m_unk0x00 = pVertices;
        ((CRefHolder*)&m_unk0x108.m_vertices)->AddRefHolder();
    }
#pragma inline_depth()

    MEVertexIndexBuffer* pIndices = MECreateIndexBuffer(0xf); // name guessed
#pragma inline_depth(0)
    if (m_unk0x108.m_indices.m_ptr != pIndices) {
        ((MERefPtr<MEReferencable>*)&m_unk0x108.m_indices)->Clear();
        ((CRefHolder*)&m_unk0x108.m_indices)->m_unk0x00 = pIndices;
        ((CRefHolder*)&m_unk0x108.m_indices)->AddRefHolder();
    }
#pragma inline_depth()

    m_unk0x108.m_indices->m_indices[0] = 0;
    m_unk0x108.m_indices->m_indices[1] = 1;
    m_unk0x108.m_indices->m_indices[2] = 2;
    m_unk0x108.m_indices->m_indices[3] = 0;
    m_unk0x108.m_indices->m_indices[4] = 2;
    m_unk0x108.m_indices->m_indices[5] = 3;
    m_unk0x108.m_indices->m_indices[6] = 4;
    m_unk0x108.m_indices->m_indices[7] = 5;
    m_unk0x108.m_indices->m_indices[8] = 6;
    m_unk0x108.m_indices->m_indices[9] = 4;
    m_unk0x108.m_indices->m_indices[10] = 6;
    m_unk0x108.m_indices->m_indices[11] = 7;
    m_unk0x108.m_indices->m_indices[12] = 8;
    m_unk0x108.m_indices->m_indices[13] = 9;
    m_unk0x108.m_indices->m_indices[14] = 10;
}

// The constructor's fourth face: in_game_info.bmp on two quads and on a 3 x 3
// grid of quads. names guessed
// FUNCTION: GRACHTEN 0x004457d0
void CInGameInfoControl::SetUpInfo2()
{
    g_unk0x522d48 = (const char*) MEGetFolder("media\\ingameinfo\\in_game_info.bmp");

    MEMaterial material; // name guessed
    material.m_unk0x20 = "media\\ingameinfo\\in_game_info.bmp";
    material.m_unk0x24 = "media\\ingameinfo\\in_game_info_alpha.bmp";
    material.m_unk0x39 = false;
    material.m_unk0x3a = false;
    material.m_unk0x28 = 7;
    material.m_unk0x34 = 0;
    material.m_unk0x40 = true;

    // As in SetUpInfo: the out-of-line MERefPtr::Clear and
    // CRefHolder::AddRefHolder. names guessed
#pragma inline_depth(0)
    {
        MERefPtr<MEReferencable> texture = MELoadTexture(material); // name guessed
        if (m_unk0x138.m_unk0x04.m_ptr != (MEModelPartUnk0x10*) texture.m_ptr) {
            ((MERefPtr<MEReferencable>*)&m_unk0x138.m_unk0x04)->Clear();
            ((CRefHolder*)&m_unk0x138.m_unk0x04)->m_unk0x00 = texture.m_ptr;
            ((CRefHolder*)&m_unk0x138.m_unk0x04)->AddRefHolder();
        }
    }
#pragma inline_depth()

    MEVertexBuffer* pVertices = MECreateVertexBuffer(0x18, true); // name guessed
#pragma inline_depth(0)
    if (m_unk0x138.m_vertices.m_ptr != pVertices) {
        ((MERefPtr<MEReferencable>*)&m_unk0x138.m_vertices)->Clear();
        ((CRefHolder*)&m_unk0x138.m_vertices)->m_unk0x00 = pVertices;
        ((CRefHolder*)&m_unk0x138.m_vertices)->AddRefHolder();
    }
#pragma inline_depth()

    MEVertexIndexBuffer* pIndices = MECreateIndexBuffer(0x42); // name guessed
#pragma inline_depth(0)
    if (m_unk0x138.m_indices.m_ptr != pIndices) {
        ((MERefPtr<MEReferencable>*)&m_unk0x138.m_indices)->Clear();
        ((CRefHolder*)&m_unk0x138.m_indices)->m_unk0x00 = pIndices;
        ((CRefHolder*)&m_unk0x138.m_indices)->AddRefHolder();
    }
#pragma inline_depth()

    m_unk0x138.m_indices->m_indices[0] = 0;
    m_unk0x138.m_indices->m_indices[1] = 1;
    m_unk0x138.m_indices->m_indices[2] = 2;
    m_unk0x138.m_indices->m_indices[3] = 0;
    m_unk0x138.m_indices->m_indices[4] = 2;
    m_unk0x138.m_indices->m_indices[5] = 3;
    m_unk0x138.m_indices->m_indices[6] = 4;
    m_unk0x138.m_indices->m_indices[7] = 5;
    m_unk0x138.m_indices->m_indices[8] = 6;
    m_unk0x138.m_indices->m_indices[9] = 4;
    m_unk0x138.m_indices->m_indices[10] = 6;
    m_unk0x138.m_indices->m_indices[11] = 7;

    for (int row = 0; row < 3; row++) { // name guessed: the grid's rows
        for (int col = 0; col < 3; col++) { // name guessed: the grid's columns
            int first = 8 + row * 4 + col; // name guessed: the quad's first vertex
            int index = 12 + (row * 3 + col) * 6; // name guessed
            m_unk0x138.m_indices->m_indices[index] = first;
            m_unk0x138.m_indices->m_indices[index + 1] = first + 1;
            m_unk0x138.m_indices->m_indices[index + 2] = first + 13;
            m_unk0x138.m_indices->m_indices[index + 3] = first;
            m_unk0x138.m_indices->m_indices[index + 4] = first + 13;
            m_unk0x138.m_indices->m_indices[index + 5] = first + 12;
        }
    }
}

// The three texts the display draws with: two in the normal font, one in the
// shadow font. names guessed
// FUNCTION: GRACHTEN 0x00445a70
void CInGameInfoControl::SetUpTexts()
{
    m_unk0x168 = new METextControl(
        0.0f, 0.0f, 1.0f, 1.0f, 0.2f, g_unk0x520028, g_colorBlack, "media\\textures\\Font_Normal.bmp", true, false, 0
    );
    m_unk0x16c = new METextControl(
        0.0f, 0.0f, 1.0f, 1.0f, 0.2f, g_unk0x520028, g_colorBlack, "media\\textures\\Font_Normal.bmp", true, false, 0
    );
    m_unk0x170 = new METextControl(
        0.0f, 0.0f, 1.0f, 1.0f, 0.1f, g_unk0x520028, g_colorWhite, "media\\textures\\Font_Shadow.bmp", true, false, 4
    );
}

// The texture coordinates are the corners of the view, turned back into the
// map and scaled by the range around its centre; on the screen the quad
// covers the view's rectangle. names guessed
// FUNCTION: GRACHTEN 0x00445c70
void CInGameInfoControl::UpdateMapQuad()
{
    std::vector<MESize2> corners; // name guessed
    corners.resize(4);
    // The rows of the turn: corner (x, y) of the view is x * row 0 + y * row 1.
    const MESize2& row0 = m_viewTurn0; // name guessed
    const MESize2& row1 = m_viewTurn1; // name guessed
    corners[0] = (-row0 - row1) * m_viewRange * 0.5f + m_viewCenter;
    corners[1] = (row0 - row1) * m_viewRange * 0.5f + m_viewCenter;
    corners[2] = (row0 + row1) * m_viewRange * 0.5f + m_viewCenter;
    corners[3] = (-row0 + row1) * m_viewRange * 0.5f + m_viewCenter;

    m_unk0xa8.m_vertices->VTable0x0c(6);
    m_unk0xa8.m_vertices->m_vertices[0] = MEVertex(
        MEVector3(m_viewPosition.m_x, m_viewPosition.m_y, 0.0f), g_colorWhite, (const MEVector2&) corners[0]
    );
    m_unk0xa8.m_vertices->m_vertices[1] = MEVertex(
        MEVector3(m_viewPosition.m_x + m_viewSize.m_x, m_viewPosition.m_y, 0.0f), g_colorWhite, (const MEVector2&) corners[1]
    );
    // The last two corners go through the out-of-line constructor 0x00413490
    // (engine/methreedwords.h).
    m_unk0xa8.m_vertices->m_vertices[2] = MEVertex(
        (const MEVector3&) CThreeDwords(m_viewPosition.m_x + m_viewSize.m_x, m_viewSize.m_y + m_viewPosition.m_y, 0.0f),
        g_colorWhite, (const MEVector2&) corners[2]
    );
    m_unk0xa8.m_vertices->m_vertices[3] = MEVertex(
        (const MEVector3&) CThreeDwords(m_viewPosition.m_x, m_viewSize.m_y + m_viewPosition.m_y, 0.0f), g_colorWhite,
        (const MEVector2&) corners[3]
    );
    m_unk0xa8.m_vertices->VTable0x10();
}

// FUNCTION: GRACHTEN 0x00448880
void CInGameInfoControl::SetModelColor(const MEColor& p_color)
{
    for (int i = 0; i < ((MEModel*) m_unk0x174.m_ptr)->GetPartCount(); i++) {
        MEFace& face = ((MEModel*) m_unk0x174.m_ptr)->GetPart(i)->m_face; // name guessed
        face.m_vertices->VTable0x0c(3);
        for (int j = 0; j < face.m_vertices->m_count; j++) {
            if (face.m_vertices->m_vertices[j].m_position.m_z > 0.0f) {
                face.m_vertices->m_vertices[j].m_color = p_color;
            }
            else {
                face.m_vertices->m_vertices[j].m_color = MEColor(p_color.m_red * 0.5f, p_color.m_green * 0.5f, p_color.m_blue * 0.5f);
            }
        }
        face.m_vertices->VTable0x10();
    }
}

// The way a transform faces, seen from above as on the map, length 1: the
// third axis, or the second when the third points straight up or down.
// name guessed
// FUNCTION: GRACHTEN 0x004489a0
MESize2 CInGameInfoControl::MapHeading(const METransform& p_matrix)
{
    MEVector2 heading; // name guessed
    heading = MEVector2(p_matrix.m_unk0x00[2], -p_matrix.m_unk0x00[10]);
    if (MEExponent(heading.m_x * heading.m_x + heading.m_y * heading.m_y) <= -15) {
        heading = MEVector2(p_matrix.m_unk0x00[1], -p_matrix.m_unk0x00[9]);
    }
    float scale = 1.0f / heading.Length(); // name guessed
    heading.m_x = scale * heading.m_x;
    heading.m_y = scale * heading.m_y;
    return MESize2(-heading.m_x, -heading.m_y);
}

// FUNCTION: GRACHTEN 0x00448a60
MESize2 CInGameInfoControl::ToMap(const MEVector3& p_position)
{
    return MESize2(
        (p_position.m_x - g_unk0x5217b0.m_x) / (g_unk0x5217a8.m_x - g_unk0x5217b0.m_x),
        (g_unk0x5217a8.m_y - p_position.m_z) / (g_unk0x5217a8.m_y - g_unk0x5217b0.m_y)
    );
}

// Moves p_point from around the view's centre into the view: turned,
// scaled to the view's size over the range and placed from its middle.
// name guessed
// The y term of each row is in parentheses: without them VC6 multiplies the
// x term first (93.07%).
// FUNCTION: GRACHTEN 0x00448aa0
void CInGameInfoControl::ToView(MESize2& p_point)
{
    p_point.m_x -= m_viewCenter.m_x;
    p_point.m_y -= m_viewCenter.m_y;
    MESize2 turned( // name guessed
        (m_viewTurn0.m_x * p_point.m_x + (m_viewTurn0.m_y * p_point.m_y)) * m_viewSize.m_x,
        (m_viewTurn1.m_x * p_point.m_x + (m_viewTurn1.m_y * p_point.m_y)) * m_viewSize.m_y
    );
    turned = turned / m_viewRange;
    p_point = m_viewSize * 0.5f + m_viewPosition + turned;
}

// FUNCTION: GRACHTEN 0x00448b70
MEVector3 CInGameInfoControl::ToScreen(const MESize2& p_point, bool p_place)
{
    MESize2 scale(m_mapWidth / g_unk0x521780.m_x, m_mapHeight / g_unk0x521780.m_y); // name guessed
    MESize2 corner(g_unk0x521788[0].m_x * scale.m_x, g_unk0x521788[0].m_y * scale.m_y); // name guessed
    MESize2 offset(m_mapX - corner.m_x, m_mapY - corner.m_y); // name guessed
    if (p_place) {
        return MEVector3(scale.m_x * p_point.m_x + offset.m_x, scale.m_y * p_point.m_y + offset.m_y, 0.0f);
    }
    return MEVector3(scale.m_x * p_point.m_x, scale.m_y * p_point.m_y, 0.0f);
}

// FUNCTION: GRACHTEN 0x00448c20
void CInGameInfoControl::ToScreen(std::vector<MESize2>& p_points)
{
    MESize2 scale(m_mapWidth / g_unk0x521780.m_x, m_mapHeight / g_unk0x521780.m_y); // name guessed
    MESize2 corner(g_unk0x521788[0].m_x * scale.m_x, g_unk0x521788[0].m_y * scale.m_y); // name guessed
    MESize2 offset(m_mapX - corner.m_x, m_mapY - corner.m_y); // name guessed
    for (std::vector<MESize2>::iterator it = p_points.begin(); it != p_points.end(); it++) {
        MESize2 point(scale.m_x * it->m_x, scale.m_y * it->m_y); // name guessed
        *it = point + offset;
    }
}

// A time in seconds as minutes, seconds and hundredths. names guessed
// 39.02%: the original keeps an ebp frame and converts each floor to int with
// frndint/fistp; ours uses esp and __ftol.
// FUNCTION: GRACHTEN 0x00448cd0
CString CInGameInfoControl::FormatTime(float p_seconds)
{
    int minutes = (int) (float) floor(p_seconds / 60.0);              // name guessed
    int seconds = (int) (float) floor(fmod(p_seconds, 60.0));         // name guessed
    int hundredths = (int) (float) (fmod(p_seconds, 0.99) * 100.0); // name guessed
    CString text; // name guessed
    text.Format("%.2d:%.2d.%.2d", minutes, seconds, hundredths);
    return text;
}

// The exe keeps MESize2's negation out of line after this file's code
// (0x004490b0); the map code (0x00444770, 0x004460a0, 0x00447100, not
// decompiled yet) calls it. Calling it through a member pointer makes VC6
// emit that copy here until those callers are decompiled. names guessed
static MESize2 (MESize2::*g_negateSize)() const = &MESize2::operator-;

static float (MESize2::*g_dotSize)(const MESize2&) const = &MESize2::Dot;
static MESize2 (MESize2::*g_perpendicularSize)() const = &MESize2::Perpendicular;

MESize2 FUN_size_negate_holder(const MESize2& p_size) // name guessed
{
    (p_size.*g_dotSize)(p_size);
    (p_size.*g_perpendicularSize)();
    return (p_size.*g_negateSize)();
}
