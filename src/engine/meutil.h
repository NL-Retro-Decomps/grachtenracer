/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEUTIL_H
#define MEUTIL_H

#include <afx.h>
#include <istream> // VC6 initializes std::ctype<unsigned short>::id in each module.

#include "decomp.h"
#include "engine/mereferencable.h"

class MEColor;
class MEReferencable;
struct MEVector3;

// Name guessed. Turns a resource name into the form sources are stored under.
CString MENormalizeName(CString p_name);

void MESetWorkingDirectory(); // name guessed

// Name guessed. Whether the file can be opened for reading.
bool MEFileExists(const char* p_path); // 0x004695d0

// Name guessed. The time the file was last written; zero when it cannot be
// opened.
FILETIME MEGetFileTime(const char* p_path); // 0x00469670

// Names guessed: the folder of a path and its file name. The level editor
// splits the path for its file dialog with them.
CString MEGetFolder(CString p_path);   // 0x00469730, with the last separator
CString MEGetFileName(CString p_path); // 0x004697d0
CString MEGetExtension(const CString& p_path); // 0x00469880, name guessed: without the dot

// Name guessed. printf-style debug output.
void MEDebugPrint(const char* p_format, ...);

// Name not known. The text of a DirectX error code.
const char* MEGetDirectXErrorText(HRESULT p_result);

// Name guessed. Prints the text of GetLastError.
void MEPrintLastError();

// 0x00469f20. Searches CD-ROM drives for p_path and copies
// the first full path into p_out, or an empty string if none was found.
bool MEFindOnCD(CString& p_path, CString& p_out);

// Name guessed. MEControl::Draw calls it between pushing and popping
// the 3D API's transform: draws the sphere tree at p_node, see the function.
struct MESphereTree;
void MEDrawSphereTree(MESphereTree* p_node, MEColor* p_color, bool p_c);
// Name guessed. The twelve edges of the box from p_min to p_max, drawn once.
void MEDrawBox(MEVector3* p_min, MEVector3* p_max, MEColor* p_color); // 0x0048dd80
void MEDrawSprite(const MEVector3& p_position, float p_width, float p_height, MERefPtr<MEReferencable>* p_texture, MEColor* p_color); // draws a sprite?
void MEDrawRectangle(float p_x, float p_y, float p_width, float p_height, MERefPtr<MEReferencable>* p_texture, MEColor* p_color); // draws a rectangle?

// Every material's texture, for a 3D API that starts or stops.
void MELoadAllTextures();    // 0x00477510
void MEReleaseAllTextures(); // 0x00477550
void MEClearMaterials(); // 0x004775e0, empties the material and texture lists
void MEClearModels(); // empties the model list
void MEReleaseUnusedModels(); // drops the models only the list holds
// Copy the vertices of every face to new buffers, when a 3D API starts and
// stops. names guessed
void MERestoreVertexBuffers(); // 0x004968b0
void MESaveVertexBuffers();    // 0x004967c0

#endif // MEUTIL_H
