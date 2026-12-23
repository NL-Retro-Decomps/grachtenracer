#include "engine/mecontrol.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"
#include "engine/memath.h"
#include "engine/mepickray.h"
#include "game/gameinfo.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h
#pragma hdrstop

// GLOBAL: GRACHTEN 0x00523bf8
bool g_unk0x523bf8; // name guessed: gates MEFace::Light in FUN_004992f0

// This file's copy of the chunk-ID list, at 0x00523bf4 down to 0x00523ae0. Its
// initializers (0x004989e0-0x00498e30) end where the functions below start.
// ReadModelPart uses it. names guessed

// GLOBAL: GRACHTEN 0x00523bf4
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523bf0
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523bec
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523be8
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523be4
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523be0
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523bdc
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523bd8
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523bd4
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523bd0
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523bcc
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523bc8
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523bc4
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523bc0
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523bbc
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523bb8
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523bb4
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523bb0
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523bac
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523ba8
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x00523ba4
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523ba0
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523b9c
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523b98
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523b94
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523b90
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523b8c
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523b88
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00523b84
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523b80
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523b7c
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523b78
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523b74
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523b70
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523b6c
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523b68
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523b64
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523b60
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x00523b5c
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523b58
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523b54
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523b50
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523b4c
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523b48
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523b44
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523b40
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523b3c
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523b38
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523b34
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523b30
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523b2c
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523b28
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523b24
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523b20
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523b1c
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523b18
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523b14
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523b10
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523b0c
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523b08
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523b04
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x00523b00
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00523afc
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523af8
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523af4
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523af0
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523aec
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523ae8
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed

// GLOBAL: GRACHTEN 0x00523ae4
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523ae0
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// 0x00419870, which used to stand here as a row lookup, is the iterator of
// the main menu's std::deque (library/deque.h, game/mainmenu.cpp).

// The name starts as "?"; ReadModelPart (0x004997d0) replaces it from the file.
// name guessed
// FUNCTION: GRACHTEN 0x00498e40
MEModelPart::MEModelPart(MEModel* p_model) :
    m_unk0x00(1),
    m_model(p_model),
    m_unk0x08("?")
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
    m_unk0x4c = m_face.GetBox();
    m_unk0x74 = m_unk0x4c;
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

// Draws the part when the sphere of the box at 0x74, turned by the part's
// transform, lies inside the view planes at 0x18c of the 3D API. names guessed
// FUNCTION: GRACHTEN 0x004992f0
void MEModelPart::FUN_004992f0()
{
    if (!m_unk0x00) {
        return;
    }
    const METransform& base = g_unk0x522e6c->m_unk0x330; // name guessed
    METransform combined = base * GetTransform();
    MESphere sphere(m_unk0x74);
    sphere.Transform(combined);
    if (sphere.IsInside(g_unk0x522e6c->m_unk0x18c)) {
        g_unk0x522e6c->FUN_00479850();
        g_unk0x522e6c->VTable0x18(combined);
        // The object m_unk0x04 points at is larger than MEModelPartUnk0x10 so
        // far; the byte at 0x38 is not decompiled yet.
        if (((undefined*)m_face.m_unk0x04.m_ptr)[0x38]) {
            MEVector3 point = g_unk0x522e6c->m_unk0x300.GetPosition();
            point = g_unk0x522e6c->m_unk0x360.TransformPoint(point);
            m_face.FUN_00495f00(point);
        }
        if (!g_unk0x523bf8 && (m_face.m_unk0x04.m_ptr->m_unk0x1d == 0 || !m_unk0x9c)) {
            m_face.Light((undefined4)this);
            m_unk0x9c = true;
        }
        g_unk0x522e6c->DrawFace(&m_face);
        g_unk0x522e6c->FUN_00479870();
    }
}

// Draws the part through UpdateBounds and always reports success. name guessed
// FUNCTION: GRACHTEN 0x00499450
bool MEModelPart::FUN_00499450() // name guessed
{
    UpdateBounds();
    return true;
}

// Tests the ray against the part's box, then against each triangle, in the
// part's own space when the list at 0x3c moves it. The nearest hit gives the
// model's and the part's names and the point, moved back. names guessed
// FUNCTION: GRACHTEN 0x00499460
bool MEModelPart::Pick(const MEPickRay& p_ray, MEPick& p_pick)
{
    MEVector3 entry(0.0f, 0.0f, 0.0f); // name guessed
    if (!m_unk0x4c.Intersects(p_ray.GetSegment(), &entry)) {
        return false;
    }
    MEPickRay ray = p_ray; // name guessed
    if (m_unk0x3c.size() != 0) {
        METransform matrix = GetTransform(); // name guessed
        matrix.FUN_0046a9b0();
        MEVector3 from = ray.m_from; // name guessed
        MEVector3 to = ray.m_to;     // name guessed
        ray = MEPickRay(matrix.TransformPoint(from), matrix.TransformPoint(to));
    }
    bool found = false; // name guessed
    float best = 0.0f;  // name guessed
    MEVector3 hit(0.0f, 0.0f, 0.0f); // name guessed
    for (int i = 0; i < m_face.GetIndexCount() / 3; i++) {
        MEPolygon triangle = m_face.GetTriangle(i); // name guessed
        if (MEIntersectPolygon(triangle, (const MESegment&) ray, &hit)) {
            float distance = (hit - ray.m_from).Length(); // name guessed
            if (!found || distance < best) {
                best = distance;
                found = true;
                p_pick.m_unk0x00 = m_model->m_name;
                p_pick.m_unk0x04 = m_unk0x08;
                if (m_unk0x3c.size() != 0) {
                    hit = GetTransform().TransformPoint(hit);
                }
                p_pick.m_unk0x14 = hit;
            }
        }
    }
    return found;
}

// Reads an SMDL chunk into p_part: its name and its face. names guessed
// FUNCTION: GRACHTEN 0x004997d0
void ReadModelPart(CGameInfoParams& p_params, CGameInfoFile& p_file, MEModelPart* p_part)
{
    if (p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_idSMDL.m_id && p_file.NextChunk()) {
        do {
            CGameInfoFile chunk(p_params); // name guessed
            if (chunk.m_unk0x04.m_id == g_idNAME.m_id) {
                ReadParamToken(p_params, p_part->m_unk0x08);
            }
            else if (chunk.m_unk0x04.m_id == g_idMESH.m_id) {
                ReadFace(p_params, chunk, &p_part->m_face);
            }
            chunk.Close();
        } while (p_file.NextChunk());
    }
    p_file.Close();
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
