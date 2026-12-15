#ifndef MEUTIL_H
#define MEUTIL_H

#include <afx.h>

#include "decomp.h"
#include "engine/mereferencable.h"

class MEColor;
class MEReferencable;
struct MEVector3;

// Name guessed. Turns a resource name into the form sources are stored under.
CString MENormalizeName(CString p_name);
void MEDeleteLog(); // name guessed: deletes .\log.txt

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
const char* FUN_004af0f0(HRESULT p_result);

// Name guessed. Prints the text of GetLastError.
void MEPrintLastError();

// 0x00469f20, names guessed. Searches CD-ROM drives for p_path and copies
// the first full path into p_out, or an empty string if none was found.
bool FUN_00469f20(CString& p_path, CString& p_out);

// Name guessed. MEControl::VTable0x0c calls it between pushing and popping
// the 3D API's transform: draws the sphere tree at p_node, see the function.
struct MEControlUnk0x50;
void FUN_0048e640(MEControlUnk0x50* p_node, MEColor* p_color, bool p_c);
// Name guessed. The twelve edges of the box from p_min to p_max, drawn once.
void FUN_0048dd80(MEVector3* p_min, MEVector3* p_max, MEColor* p_color); // 0x0048dd80
// Name guessed. A circle of radius p_radius around p_center, at right angles
// to p_axis, with two diameters, drawn once.
void FUN_0048e1d0(MEVector3* p_center, float p_radius, MEVector3* p_axis, MEColor* p_color); // 0x0048e1d0
void FUN_00498640(const MEVector3& p_position, float p_width, float p_height, MERefPtr<MEReferencable>* p_texture, MEColor* p_color); // draws a sprite?
void FUN_00498250(float p_x, float p_y, float p_width, float p_height, MERefPtr<MEReferencable>* p_texture, MEColor* p_color); // draws a rectangle?
struct MEVector2;
void FUN_00498300(float p_x, float p_y, float p_width, float p_height, MEVector2* p_uvOffset, MEVector2* p_uvScale, MERefPtr<MEReferencable>* p_texture, MEColor* p_color); // names guessed: draws a rectangle flat on the screen

// Arguments not known yet. ME3DAPI::FUN_00478f30 calls both after setting up
// the API; the first walks a vector at 0x522d3c.
void FUN_00477510();
void FUN_00477550(); // empties the material list
void FUN_004775e0(); // 0x004775e0, empties the material and texture lists
void FUN_0047cfa0(); // empties the model list
void FUN_0047d020(); // drops the models only the list holds
void FUN_004968b0();
void FUN_004967c0(); // 0x004967c0, name guessed: ME3DAPI::FUN_00478f60 calls it

#endif // MEUTIL_H
