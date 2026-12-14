#include "game/gameinfo.h"
#include "engine/mecontrol.h"
#include "engine/memath.h"
#include <mmsystem.h> // mmioFOURCC; MEIffID comes from gameinfo.h

// One more copy of the chunk-ID list, for the globals at 0x0052378c down to
// 0x00523678. Each source file that included the ID list got its own copy; the
// initializers here are at 0x0048e740-0x0048eb90. Which file's copy it is is
// not known. The names are guesses, and `static` keeps the copies apart.

// GLOBAL: GRACHTEN 0x0052378c
static MEIffID g_idMDL = mmioFOURCC('M', 'D', 'L', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523788
static MEIffID g_idSMDL = mmioFOURCC('S', 'M', 'D', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523784
static MEIffID g_idMESH = mmioFOURCC('M', 'E', 'S', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523780
static MEIffID g_idMATR = mmioFOURCC('M', 'A', 'T', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x0052377c
static MEIffID g_idVTXB = mmioFOURCC('V', 'T', 'X', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523778
static MEIffID g_idVTIB = mmioFOURCC('V', 'T', 'I', 'B'); // name guessed

// GLOBAL: GRACHTEN 0x00523774
static MEIffID g_idSPLN = mmioFOURCC('S', 'P', 'L', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x00523770
static MEIffID g_idPHYS = mmioFOURCC('P', 'H', 'Y', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052376c
static MEIffID g_idFOG = mmioFOURCC('F', 'O', 'G', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523768
static MEIffID g_idAMBL = mmioFOURCC('A', 'M', 'B', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523764
static MEIffID g_idDIRL = mmioFOURCC('D', 'I', 'R', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523760
static MEIffID g_idLENS = mmioFOURCC('L', 'E', 'N', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052375c
static MEIffID g_id3DST = mmioFOURCC('3', 'D', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523758
static MEIffID g_idAUST = mmioFOURCC('A', 'U', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523754
static MEIffID g_idAUSS = mmioFOURCC('A', 'U', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523750
static MEIffID g_idPTCL = mmioFOURCC('P', 'T', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052374c
static MEIffID g_idTDBE = mmioFOURCC('T', 'D', 'B', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523748
static MEIffID g_idNAME = mmioFOURCC('N', 'A', 'M', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523744
static MEIffID g_idLIST = mmioFOURCC('L', 'I', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523740
static MEIffID g_idITEM = mmioFOURCC('I', 'T', 'E', 'M'); // name guessed

// GLOBAL: GRACHTEN 0x0052373c
static MEIffID g_idPROP = mmioFOURCC('P', 'R', 'O', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x00523738
static MEIffID g_idACOL = mmioFOURCC('A', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523734
static MEIffID g_idDCOL = mmioFOURCC('D', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523730
static MEIffID g_idSCOL = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x0052372c
static MEIffID g_idSLVL = mmioFOURCC('S', 'L', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523728
static MEIffID g_idGLOS = mmioFOURCC('G', 'L', 'O', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523724
static MEIffID g_idTEX = mmioFOURCC('T', 'E', 'X', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523720
static MEIffID g_idTEXA = mmioFOURCC('T', 'E', 'X', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x0052371c
static MEIffID g_idTEXE = mmioFOURCC('T', 'E', 'X', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x00523718
static MEIffID g_idALPH = mmioFOURCC('A', 'L', 'P', 'H'); // name guessed

// GLOBAL: GRACHTEN 0x00523714
static MEIffID g_idZRD = mmioFOURCC('Z', 'R', 'D', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523710
static MEIffID g_idZWR = mmioFOURCC('Z', 'W', 'R', ' '); // name guessed

// GLOBAL: GRACHTEN 0x0052370c
static MEIffID g_idSPHR = mmioFOURCC('S', 'P', 'H', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x00523708
static MEIffID g_idSPHT = mmioFOURCC('S', 'P', 'H', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x00523704
static MEIffID g_idDIM = mmioFOURCC('D', 'I', 'M', ' '); // name guessed

// GLOBAL: GRACHTEN 0x00523700
static MEIffID g_idMASS = mmioFOURCC('M', 'A', 'S', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005236fc
static MEIffID g_idELAS = mmioFOURCC('E', 'L', 'A', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005236f8
static MEIffID g_idFRIC = mmioFOURCC('F', 'R', 'I', 'C'); // name guessed

// GLOBAL: GRACHTEN 0x005236f4
static MEIffID g_idCDMP = mmioFOURCC('C', 'D', 'M', 'P'); // name guessed

// GLOBAL: GRACHTEN 0x005236f0
static MEIffID g_idDMP = mmioFOURCC('D', 'M', 'P', ' '); // name guessed

// GLOBAL: GRACHTEN 0x005236ec
static MEIffID g_idFLAR = mmioFOURCC('F', 'L', 'A', 'R'); // name guessed

// GLOBAL: GRACHTEN 0x005236e8
static MEIffID g_idSPRG = mmioFOURCC('S', 'P', 'R', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x005236e4
static MEIffID g_idDEST = mmioFOURCC('D', 'E', 'S', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005236e0
static MEIffID g_idEMIS = mmioFOURCC('E', 'M', 'I', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x005236dc
static MEIffID g_idLIFE = mmioFOURCC('L', 'I', 'F', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005236d8
static MEIffID g_idSPRD = mmioFOURCC('S', 'P', 'R', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005236d4
static MEIffID g_idSPEE = mmioFOURCC('S', 'P', 'E', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005236d0
static MEIffID g_idPLAN = mmioFOURCC('P', 'L', 'A', 'N'); // name guessed

// GLOBAL: GRACHTEN 0x005236cc
static MEIffID g_idISPD = mmioFOURCC('I', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005236c8
static MEIffID g_idACCL = mmioFOURCC('A', 'C', 'C', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005236c4
static MEIffID g_idLINE = mmioFOURCC('L', 'I', 'N', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005236c0
static MEIffID g_idRSPD = mmioFOURCC('R', 'S', 'P', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x005236bc
static MEIffID g_idSSZE = mmioFOURCC('S', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005236b8
static MEIffID g_idMSZE = mmioFOURCC('M', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005236b4
static MEIffID g_idESZE = mmioFOURCC('E', 'S', 'Z', 'E'); // name guessed

// GLOBAL: GRACHTEN 0x005236b0
static MEIffID g_idSCOL2 = mmioFOURCC('S', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005236ac
static MEIffID g_idMCOL = mmioFOURCC('M', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005236a8
static MEIffID g_idECOL = mmioFOURCC('E', 'C', 'O', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x005236a4
static MEIffID g_idANIT = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x005236a0
static MEIffID g_idANIT2 = mmioFOURCC('A', 'N', 'I', 'T'); // name guessed

// GLOBAL: GRACHTEN 0x0052369c
static MEIffID g_idLGT1 = mmioFOURCC('L', 'G', 'T', '1'); // name guessed

// GLOBAL: GRACHTEN 0x00523698
static MEIffID g_idLGTA = mmioFOURCC('L', 'G', 'T', 'A'); // name guessed

// GLOBAL: GRACHTEN 0x00523694
static MEIffID g_idREFL = mmioFOURCC('R', 'E', 'F', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523690
static MEIffID g_idMIPS = mmioFOURCC('M', 'I', 'P', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x0052368c
static MEIffID g_idATES = mmioFOURCC('A', 'T', 'E', 'S'); // name guessed

// GLOBAL: GRACHTEN 0x00523688
static MEIffID g_idATVL = mmioFOURCC('A', 'T', 'V', 'L'); // name guessed

// GLOBAL: GRACHTEN 0x00523684
static MEIffID g_idWIND = mmioFOURCC('W', 'I', 'N', 'D'); // name guessed

// GLOBAL: GRACHTEN 0x00523680
static MEIffID g_idSMOO = mmioFOURCC('S', 'M', 'O', 'O'); // name guessed

// GLOBAL: GRACHTEN 0x0052367c
static MEIffID g_idDFOG = mmioFOURCC('D', 'F', 'O', 'G'); // name guessed

// GLOBAL: GRACHTEN 0x00523678
static MEIffID g_idTEXF = mmioFOURCC('T', 'E', 'X', 'F'); // name guessed

// The node's sphere grown around each child's sphere: for every child whose
// sphere reaches past this one, the two are merged into the smallest sphere
// that holds both, or this one is replaced when the child holds it. The three
// distances go through the out-of-line vector constructor at 0x00413490
// (CThreeDwords, see methreedwords.h). names guessed
// FUNCTION: GRACHTEN 0x0048eba0
void MEControlUnk0x50::Grow()
{
    if (m_children.size() == 0) {
        return;
    }
    MEControlUnk0x50& first = m_children[0]; // name guessed
    m_center = first.m_center;
    m_radius = first.m_radius;
    for (int i = 1; i < m_children.size(); i++) {
        MEControlUnk0x50& child = m_children[i]; // name guessed
        CThreeDwords delta(child.m_center.m_x - m_center.m_x, child.m_center.m_y - m_center.m_y,
                           child.m_center.m_z - m_center.m_z); // name guessed
        // the three squares are written in the order the VC6 per-term float
        // pattern evaluates them (right to left); see docs/COMPILER.md
        float dist = sqrt(delta.m_unk0x04 * delta.m_unk0x04 + delta.m_unk0x00 * delta.m_unk0x00 +
                          delta.m_unk0x08 * delta.m_unk0x08); // name guessed
        if (m_radius < dist + child.m_radius) {
            CThreeDwords back(m_center.m_x - child.m_center.m_x, m_center.m_y - child.m_center.m_y,
                              m_center.m_z - child.m_center.m_z); // name guessed
            float backDist = sqrt(back.m_unk0x00 * back.m_unk0x00 + back.m_unk0x04 * back.m_unk0x04 +
                                  back.m_unk0x08 * back.m_unk0x08); // name guessed
            if (child.m_radius < backDist + m_radius) {
                CThreeDwords back2(m_center.m_x - child.m_center.m_x, m_center.m_y - child.m_center.m_y,
                                   m_center.m_z - child.m_center.m_z); // name guessed
                float dist2 = sqrt(back2.m_unk0x00 * back2.m_unk0x00 + back2.m_unk0x04 * back2.m_unk0x04 +
                                   back2.m_unk0x08 * back2.m_unk0x08); // name guessed
                float t = (child.m_radius - m_radius) / (dist2 + dist2) + 0.5f; // name guessed
                m_radius = (child.m_radius + m_radius + dist2) * 0.5f; // name guessed
                m_center = m_center + (child.m_center - m_center) * t; // name guessed
            }
            else {
                m_center = child.m_center;
                m_radius = child.m_radius;
            }
        }
    }
}

// Transforms this node's center and every child's center by p_transform.
// name guessed
// FUNCTION: GRACHTEN 0x0048edb0
void MEControlUnk0x50::TransformTree(const METransform& p_transform)
{
    m_center = p_transform.TransformPoint(m_center); // name guessed
    for (int i = 0; i < m_children.size(); i++) {
        m_children[i].TransformTree(p_transform);
    }
}

// Zeroes this node's sphere and drops its children. name guessed
// FUNCTION: GRACHTEN 0x0048ee10
void MEControlUnk0x50::Clear() // name guessed
{
    m_center = MEVector3(0.0f, 0.0f, 0.0f);
    m_radius = 0.0f;
    m_children.clear();
}

// Whether two sphere trees touch: the spheres must overlap, then two
// leaves touch; otherwise each child of either tree is tried. Without p_hit
// the first touch is enough. names guessed
// 99.32%: where the original scales the offset's x as `fld st(0); fmul x`
// ours loads x first (`fld x; fmul st(1)`). `scale * x`, a `*=` helper and
// `offset * (1 / length)` (81.09%) did not change it.
// FUNCTION: GRACHTEN 0x0048eed0
bool MERay::Collide(const MERay* p_other, const METransform* p_matrix, MEHit* p_hit)
{
    MESphere sphere = p_other->m_sphere; // name guessed
    if (p_matrix) {
        sphere.TransformUniform(*p_matrix);
    }
    MEVector3 offset = m_sphere.m_center - sphere.m_center; // name guessed
    float distance = offset.LengthSquared(); // name guessed: squared
    float reach = sphere.m_radius + m_sphere.m_radius; // name guessed
    if (distance >= reach * reach) {
        return false;
    }
    if (m_children.size() == 0 && p_other->m_children.size() == 0) {
        if (p_hit) {
            float length = sqrt(distance); // name guessed
            float size = length;            // name guessed
            if (MEExponent(size) > -15) {
                float scale = 1.0f / length; // name guessed
                offset.m_x *= scale;
                offset.m_y *= scale;
                offset.m_z *= scale;
            }
            else {
                offset = MEVector3(0.0f, 0.0f, 0.0f);
            }
            p_hit->m_unk0x00 = sphere.m_center + offset * sphere.m_radius;
            p_hit->m_unk0x0c = offset;
            p_hit->m_unk0x18 = sphere.m_radius + m_sphere.m_radius - length;
        }
        return true;
    }
    if (p_hit == NULL) {
        for (unsigned int i = 0; i < m_children.size(); i++) {
            if (m_children[i].Collide(p_other, p_matrix, NULL)) {
                return true;
            }
        }
        for (unsigned int j = 0; j < p_other->m_children.size(); j++) {
            if (Collide(&p_other->m_children[j], p_matrix, NULL)) {
                return true;
            }
        }
        return false;
    }
    bool found = false; // name guessed
    MEHit hit;          // name guessed
    for (unsigned int k = 0; k < m_children.size(); k++) {
        if (m_children[k].Collide(p_other, p_matrix, &hit)) {
            if (!found || hit.m_unk0x18 > p_hit->m_unk0x18) {
                *p_hit = hit;
            }
            found = true;
        }
    }
    for (k = 0; k < p_other->m_children.size(); k++) {
        if (Collide(&p_other->m_children[k], p_matrix, &hit)) {
            if (!found || hit.m_unk0x18 > p_hit->m_unk0x18) {
                *p_hit = hit;
            }
            found = true;
        }
    }
    return found;
}

// Reads a sphere tree: an SPHT group with the node's sphere (SPHR) and an
// SPHT group per child, each added to the children after the node's sphere
// is grown around it. names guessed
// FUNCTION: GRACHTEN 0x0048f270
void ReadSphereTree(CGameInfoParams& p_params, CGameInfoFile& p_file, MEControlUnk0x50* p_node) // name guessed
{
    if (p_file.m_unk0x04.m_id == g_idSPHT.m_id) {
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params); // name guessed
                if (chunk.m_unk0x04.m_id == g_idSPHR.m_id) {
                    ReadParamValue(p_params, &p_node->m_center.m_x);
                    ReadParamValue(p_params, &p_node->m_center.m_y);
                    ReadParamValue(p_params, &p_node->m_center.m_z);
                    ReadParamValue(p_params, &p_node->m_radius);
                }
                else if (chunk.m_unk0x04.m_id == g_idSPHT.m_id) {
                    MEControlUnk0x50 child; // name guessed
                    ReadSphereTree(p_params, chunk, &child);
                    p_node->m_children.push_back(child);
                    p_node->Grow();
                }
                chunk.Close();
            } while (p_file.NextChunk());
        }
    }
    p_file.Close();
}
