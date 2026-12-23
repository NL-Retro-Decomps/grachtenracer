#ifndef MEMODELREADER_H
#define MEMODELREADER_H

class MEIffReadChunk;
class MEIffReader;
class MEBoundingBox;
class MEModel;

// Shared by the model and sector readers. Names guessed.
void ReadIffFloat(MEIffReader& p_reader, MEBoundingBox& p_box); // 0x00481400
void ReadModel(MEIffReader& p_reader, MEIffReadChunk& p_chunk, MEModel* p_model); // 0x00482ad0

#endif // MEMODELREADER_H
