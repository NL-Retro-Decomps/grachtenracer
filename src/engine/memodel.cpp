/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "engine/mecontrol.h"
#include "engine/mematerial.h"
#include "engine/memodellist.h"
#include "engine/memodelreader.h"
#include "engine/mevertexbuffer.h"
#include "engine/meutil.h"
#include "engine/mefile.h"
#include "engine/mepickray.h"
#include "game/gameinfo.h"
#include "game/readrootchunk.h"

#include <string.h>

// The copies of the two chunk IDs in this file's part of the exe
// (engine/iffids/ids_004816c0.cpp). names guessed
extern MEIffID g_modelIdMDL;
extern MEIffID g_modelIdSPHT;
extern MEIffID g_modelIdSMDL;
extern MEIffID g_modelIdPROP;

// In engine/iffids/ids_0048e740.cpp. name guessed
void ReadSphereTree(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MESphereTree* p_node); // 0x0048f270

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

// The original's linker folded the vector<MERefPtr<...> >::insert copies into
// one (0x0044d570), so the call goes to the MEControl copy there.
// FUNCTION: GRACHTEN 0x00481c00
MEModel::MEModel()
{
    m_loaded = true;
    m_name = "Empty";
    m_file = "Empty";
    m_frameCount = 0;
    m_frame = 0;
    g_models.Vec().push_back(MERefPtr<MEModel>(this));
}

// The name is made lower case before it is searched for ".MEO" in capitals.
// The insert is the same folded copy as in the constructor above.
// FUNCTION: GRACHTEN 0x00481d50
MEModel::MEModel(const CString& p_file)
{
    m_loaded = true;
    m_name = "Empty";
    m_file = "Empty";
    m_frameCount = 0;
    m_frame = 0;
    m_name = m_file = MEGetFileName(p_file);
    g_models.Vec().push_back(MERefPtr<MEModel>(this));
    m_file.MakeUpper();
    if (m_file.Find(".MEO") >= 0) {
        m_loaded = Load(p_file);
    }
    else {
        m_loaded = false;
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
inline bool MEModel::UpdateBounds()
{
    m_box = MEBoundingBox();
    std::vector<MEModelPart*>::iterator it;
    for (it = m_parts.begin(); it != m_parts.end(); it++) {
        (*it)->UpdateBounds();
#pragma inline_depth(1) // ReadModel calls the box copy. This standalone function expands it.
        MEBoundingBox box = (*it)->m_box;
#pragma inline_depth()
        m_box.Add(box);
    }
    m_frameCount = 0;
    for (it = m_parts.begin(); it != m_parts.end(); it++) {
        (*it)->FUN_00499450();
        MEModelPart* part = *it; // name guessed
        int frames = part->m_frames.size() ? (int) part->m_frames[part->m_frames.size() - 1].m_frame : 0;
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
bool (MEModel::*g_modelUpdateBounds)() = &MEModel::UpdateBounds;

// FUNCTION: GRACHTEN 0x00482420
void MEModel::Draw()
{
    if (m_loaded) {
        MESphere bounds(m_box);
        bounds.Transform(g_3dAPI->m_modelTransform);
        if (bounds.IsInside(g_3dAPI->m_worldClipPlanes)) {
            for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
                (*it)->Draw();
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
int MEModel::GetTriangleCount() // the number of triangles?
{
    int count = 0; // name guessed
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        count += (*it)->m_face.GetIndexCount() / 3;
    }
    return count;
}

// FUNCTION: GRACHTEN 0x00482680
void MEModel::Relight(undefined4 p_unused)
{
    for (std::vector<MEModelPart*>::iterator it = m_parts.begin(); it != m_parts.end(); it++) {
        (*it)->m_face.m_material->m_lightOnce = true;
        (*it)->m_lit = false;
    }
}

// Set the texture folder only for the MDL reader. Names guessed.
static inline bool LoadModelIFF(const CString& p_name, MEModel* p_model)
{
    MEMaterial::s_textureFolder = (const char*) MEGetFolder(p_name);
    return ReadRootChunk(p_name, g_modelIdMDL, p_model, ReadModel);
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
        if (!file.m_ok) {
            return false;
        }
        if (!file.Read(magic, 4)) {
            return false;
        }
        _strupr(magic);
    }

    CString sphereFile(p_file); // name guessed
    sphereFile.MakeUpper();
    sphereFile.Replace(".MEO", "_ST.IFF");
    ReadRootChunk(sphereFile, g_modelIdSPHT, &m_sphereTree, ReadSphereTree);

    if (strcmp(magic, "ME00") == 0) {
        return LoadME00(name);
    }
    if (strcmp(magic, "FILE") == 0) {
        return LoadFILE(name);
    }
    return LoadModelIFF(name, this);
}

// Reads the MDL chunk of a model file: the PROP chunk's names, box and frame
// numbers, and one part for each SMDL group; then the bounds. names guessed
// FUNCTION: GRACHTEN 0x00482ad0
void ReadModel(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MEModel* p_model)
{
    if (p_chunk.m_isGroup && p_chunk.m_id.m_id == g_modelIdMDL.m_id) {
        if (p_chunk.NextChunk()) {
            do {
                MEIFFReadChunk chunk(p_reader);
                if (!chunk.m_isGroup) {
                    if (chunk.m_id.m_id == g_modelIdPROP.m_id) {
                        ReadIffString(p_reader, p_model->m_name);
                        ReadIffString(p_reader, p_model->m_file);
                        ReadIffFloat(p_reader, p_model->m_box);
                        ReadIffLong(p_reader, (long*) &p_model->m_frameCount);
                        ReadIffLong(p_reader, (long*) &p_model->m_frame);
                    }
                }
                else if (chunk.m_id.m_id == g_modelIdSMDL.m_id) {
                    MEModelPart* part = new MEModelPart(p_model); // name guessed
                    ReadModelPart(p_reader, chunk, part);
                    p_model->m_parts.push_back(part);
                }
                chunk.Close();
            } while (p_chunk.NextChunk());
        }
        p_model->UpdateBounds();
    }
    p_chunk.Close();
}
