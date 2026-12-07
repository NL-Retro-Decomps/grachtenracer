#include "sound.h"

// GLOBAL: GRACHTEN 0x005226e0
CStringTable g_stringTable; // name guessed

// FUNCTION: GRACHTEN 0x0046c6d0
CStringTable::CStringTable()
{
    SetString(0, "OK");
    SetString(1, "Cancel");
    SetString(2, "Yes");
    SetString(3, "No");
    SetString(100, "Video Mode");
    SetString(101, "Select Driver:");
    SetString(102, "Select Device:");
    SetString(103, "Select Color Depth:");
    SetString(104, "Select Resolution:");
    SetString(105, "Windowed Mode");
    SetString(106, "DirectX 7");
    SetString(107, "OpenGL");
    SetString(108, "Software Rasterizer");
    SetString(109, "GDI");
    SetString(110, "Software Rasterizer");
    SetString(111, "General OpenGL");
    SetString(112, "3dfx OpenGL (Voodoo 1 and 2)");
    SetString(113, "256 Colors");
    SetString(114, "High Color (15 bit)");
    SetString(115, "High Color (16 bit)");
    SetString(116, "True Color (24 bit)");
    SetString(117, "True Color (32 bit)");
    SetString(118, "%d bits color");
    SetString(119, "%d by %d pixels");
    SetString(200, "Audio Driver");
    SetString(201, "Select Driver:");
    SetString(202, "Number of software voices to play (less is faster):");
    SetString(203, "Music volume:");
    SetString(204, "Sound effects volume:");
    SetString(205, "No Sound");
    SetString(206, "A3D Sound Driver");
    SetString(207, "%d percent");
    SetString(208, "%d voices");
}

// The text that belongs to a string table number, or "UNTRANSLATED!" when the
// number is not in the table. name guessed
// FUNCTION: GRACHTEN 0x0046d3a0
const char* CStringTable::GetString(int p_id) // name guessed
{
    std::map<int, std::string>::iterator it = m_strings.find(p_id); // name guessed
    if (it != m_strings.end()) {
        return (*it).second.c_str();
    }
    return "UNTRANSLATED!";
}
