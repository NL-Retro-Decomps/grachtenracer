/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEMODELREADER_H
#define MEMODELREADER_H

class MEIFFReadChunk;
class MEIFFReader;
class MEBoundingBox;
class MEModel;

// Shared by the model and sector readers. Names guessed.
void ReadIffFloat(MEIFFReader& p_reader, MEBoundingBox& p_box); // 0x00481400
void ReadModel(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, MEModel* p_model); // 0x00482ad0

#endif // MEMODELREADER_H
