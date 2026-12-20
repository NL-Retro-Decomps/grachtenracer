#ifndef MEMODELREADER_H
#define MEMODELREADER_H

class CGameInfoFile;
class CGameInfoParams;
class MEBoundingBox;
class MEModel;

// Shared by the model and sector readers. Names guessed.
void ReadParamValue(CGameInfoParams& p_params, MEBoundingBox& p_box); // 0x00481400
void ReadModel(CGameInfoParams& p_params, CGameInfoFile& p_file, MEModel* p_model); // 0x00482ad0

#endif // MEMODELREADER_H
