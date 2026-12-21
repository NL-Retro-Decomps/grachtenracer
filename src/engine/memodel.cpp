#include "engine/mecontrol.h"
#include "engine/memodellist.h"
#include "engine/memodelreader.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"
#include "engine/mefile.h"
#include "engine/mepickray.h"
#include "game/gameinfo.h"

#include <string.h>

// The copies of the two chunk IDs in this file's part of the exe
// (engine/iffids/ids_004816c0.cpp). names guessed
extern MEIffID g_modelIdMDL;
extern MEIffID g_modelIdSPHT;
extern MEIffID g_modelIdSMDL;
extern MEIffID g_modelIdPROP;
// The folder MELoadTexture looks in (engine/mematerial.cpp). name guessed
extern CString g_unk0x522d48;

// In engine/iffids/ids_0048e740.cpp. name guessed
void ReadSphereTree(CGameInfoParams& p_params, CGameInfoFile& p_file, MEControlUnk0x50* p_node); // 0x0048f270

// FUNCTION: GRACHTEN 0x00481b20
MEModelChoice* MEModelChoiceList::Pick()
{
    int count = m_choices.size();
    if (count == 0) {
        return NULL;
    }
    if (count == 1) {
        return &m_choices[0];
    }
    int pick = GetTickCount() % m_choices[count - 1].m_weight;
    unsigned int i = 0;
    while (i < m_choices.size() && m_choices[i].m_weight <= pick) {
        i++;
    }
    if (i >= m_choices.size()) {
        i = m_choices.size() - 1;
    }
    return &m_choices[i];
}

// 99%: the original's linker folded the vector<MERefPtr<...> >::insert copies
// into one (0x0044d570), so the call goes to the MEControl copy there.
// FUNCTION: GRACHTEN 0x00481c00
MEModel::MEModel()
{
    m_unk0x08 = true;
    m_name = "Empty";
    m_unk0x10 = "Empty";
    m_frameCount = 0;
    m_frame = 0;
    g_models.Vec().push_back(MERefPtr<MEModel>(this));
}

// The name is made lower case before it is searched for ".MEO" in capitals.
// 99%: the same folded insert as the constructor above.
// FUNCTION: GRACHTEN 0x00481d50
MEModel::MEModel(const CString& p_file)
{
    m_unk0x08 = true;
    m_name = "Empty";
    m_unk0x10 = "Empty";
    m_frameCount = 0;
    m_frame = 0;
    m_name = m_unk0x10 = MEGetFileName(p_file);
    g_models.Vec().push_back(MERefPtr<MEModel>(this));
    m_unk0x10.MakeUpper();
    if (m_unk0x10.Find(".MEO") >= 0) {
        m_unk0x08 = Load(p_file);
    }
    else {
        m_unk0x08 = false;
    }
}

// FUNCTION: GRACHTEN 0x00481ef0
MEModel::~MEModel()
{
    while (m_parts.size() != 0) {
        delete m_parts.back();
        m_parts.back() = NULL;
        m_parts.pop_back();
    }
}

// FUNCTION: GRACHTEN 0x00482030
MEModelPart* MEModel::AddPart() // name guessed
{
    MEModelPart* part = new MEModelPart(this); // name guessed
    m_parts.push_back(part);
    return part;
}

// 0x004822a0 here is the folded copy of MEModelPart::GetName, which reccmp
// knows as MEAudioSource::GetName; our build keeps the two apart.
// FUNCTION: GRACHTEN 0x00482220
MEModelPart* MEModel::FindPart(const char* p_name)
{
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        if ((*it)->GetName() == p_name) {
            return *it;
        }
    }
    return NULL;
}

// FUNCTION: GRACHTEN 0x004822c0
void MEModel::Transform(METransform p_matrix)
{
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        (*it)->Transform(p_matrix);
    }
}

// Works out every part's boxes, the model's box around them and the number
// of frames: the latest start among the parts' transform lists. It is inline:
// ReadModel (0x00482ad0) has it expanded, while LoadFILE calls this copy.
// names guessed
// FUNCTION: GRACHTEN 0x00482300
inline bool MEModel::FUN_00482300()
{
    m_box = MEBoundingBox();
    std::vector<MEModelPart*>::iterator it;
    for (it = m_parts.begin(); it != m_parts.end(); it++) {
        (*it)->UpdateBounds();
#pragma inline_depth(1) // ReadModel calls the box copy. This standalone function expands it.
        MEBoundingBox box = (*it)->m_unk0x4c; // name guessed
#pragma inline_depth()
        m_box.Add(box);
    }
    m_frameCount = 0;
    for (it = m_parts.begin(); it != m_parts.end(); it++) {
        (*it)->FUN_00499450();
        MEModelPart* part = *it; // name guessed
        int frames = part->m_unk0x3c.size() ? (int) part->m_unk0x3c[part->m_unk0x3c.size() - 1].m_unk0x00 : 0; // name guessed
        if (frames > m_frameCount) {
            m_frameCount = frames;
        }
    }
    return true;
#pragma inline_depth(1) // VC6 generates the box copy here. Its centre copy stays a call at the next level.
}
#pragma inline_depth()

// LoadFILE, in another file, calls the inline update above: taking its
// address keeps the out-of-line copy in this file. name guessed
static bool (MEModel::*g_modelUpdateBounds)() = &MEModel::FUN_00482300;

// FUNCTION: GRACHTEN 0x00482420
void MEModel::FUN_00482420()
{
    if (m_unk0x08) {
        MESphere bounds(m_box);
        bounds.Transform(g_unk0x522e6c->m_unk0x330);
        if (bounds.IsInside(g_unk0x522e6c->m_unk0x18c)) {
            for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
                (*it)->FUN_004992f0();
            }
        }
    }
}

// FUNCTION: GRACHTEN 0x004824a0
bool MEModel::Pick(const MEPickRay& p_ray, MEPick& p_pick)
{
    bool found = false; // name guessed
    float best = 0.0f;  // name guessed
    MEPick pick; // name guessed
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        if ((*it)->Pick(p_ray, pick)) {
            float distance = (pick.m_position - p_ray.m_from).Length(); // name guessed
            if (!found || distance < best) {
                best = distance;
                found = true;
                p_pick = pick;
            }
        }
    }
    return found;
}

// FUNCTION: GRACHTEN 0x00482630
int MEModel::FUN_00482630() // the number of triangles?
{
    int count = 0; // name guessed
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        count += (*it)->m_face.GetIndexCount() / 3;
    }
    return count;
}

// FUNCTION: GRACHTEN 0x00482680
void MEModel::FUN_00482680(undefined4 p_unk)
{
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        (*it)->m_face.m_unk0x04->m_unk0x1d = true;
        (*it)->m_unk0x9c = false;
    }
}

// Loads a model file. The first four bytes say which loader reads it: ME00
// and FILE have loaders of their own, anything else is an IFF file with an
// MDL chunk. Before that the sphere tree is read from the file of the same
// name that ends in _ST.IFF instead of .MEO, when there is one. names guessed
// FUNCTION: GRACHTEN 0x004826b0
bool MEModel::Load(const CString& p_file)
{
    CString name = MENormalizeName(p_file); // name guessed
    char magic[5] = "1234"; // name guessed
    {
        MEFile file(name, 0, 1); // name guessed
        if (!file.m_ok || !file.Read(magic, 4)) {
            return false;
        }
        _strupr(magic);
    }

    CString sphereFile(p_file); // name guessed
    sphereFile.MakeUpper();
    sphereFile.Replace(".MEO", "_ST.IFF");
    {
        CGameInfoParams params((const char*) sphereFile);
        if (params.m_unk0x00) {
            params.SetRange(0, 0.1f);
            CGameInfoFile file(params);
            if (file.m_unk0x04.m_id != g_modelIdSPHT.m_id) {
                CString strExpected = g_modelIdSPHT.GetIdString();
                CString strGot = file.m_unk0x04.GetIdString();
                MEDebugPrint(
                    "ERROR: %s, unexpected chunk %s, expected %s.\n",
                    (const char*) sphereFile,
                    (const char*) strGot,
                    (const char*) strExpected
                );
            }
            else {
                ReadSphereTree(params, file, &m_sphereTree);
                file.Close();
            }
        }
    }

    bool loaded; // name guessed
    if (strcmp(magic, "ME00") == 0) {
        loaded = LoadME00(name);
    }
    else if (strcmp(magic, "FILE") == 0) {
        loaded = LoadFILE(name);
    }
    else {
        loaded = false;
        g_unk0x522d48 = (const char*) MEGetFolder(name);
        CGameInfoParams params((const char*) name);
        if (params.m_unk0x00) {
            params.SetRange(0, 0.1f);
            CGameInfoFile file(params);
            if (file.m_unk0x04.m_id != g_modelIdMDL.m_id) {
                CString strExpected = g_modelIdMDL.GetIdString();
                CString strGot = file.m_unk0x04.GetIdString();
                MEDebugPrint(
                    "ERROR: %s, unexpected chunk %s, expected %s.\n",
                    (const char*) name,
                    (const char*) strGot,
                    (const char*) strExpected
                );
            }
            else {
                ReadModel(params, file, this);
                file.Close();
                loaded = true;
            }
        }
    }
    return loaded;
}

// Reads the MDL chunk of a model file: the PROP chunk's names, box and frame
// numbers, and one part for each SMDL group; then the bounds. names guessed
// FUNCTION: GRACHTEN 0x00482ad0
void ReadModel(CGameInfoParams& p_params, CGameInfoFile& p_file, MEModel* p_model)
{
    if (p_file.m_unk0x10 && p_file.m_unk0x04.m_id == g_modelIdMDL.m_id) {
        if (p_file.NextChunk()) {
            do {
                CGameInfoFile chunk(p_params); // name guessed
                if (!chunk.m_unk0x10) {
                    if (chunk.m_unk0x04.m_id == g_modelIdPROP.m_id) {
                        ReadParamToken(p_params, p_model->m_name);
                        ReadParamToken(p_params, p_model->m_unk0x10);
                        ReadParamValue(p_params, p_model->m_box);
                        ReadParamSignedLong(p_params, (long*) &p_model->m_frameCount);
                        ReadParamSignedLong(p_params, (long*) &p_model->m_frame);
                    }
                }
                else if (chunk.m_unk0x04.m_id == g_modelIdSMDL.m_id) {
                    MEModelPart* part = new MEModelPart(p_model); // name guessed
                    ReadModelPart(p_params, chunk, part);
                    p_model->m_parts.push_back(part);
                }
                chunk.Close();
            } while (p_file.NextChunk());
        }
        p_model->FUN_00482300();
    }
    p_file.Close();
}
