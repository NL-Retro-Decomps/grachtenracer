#ifndef GAMECONFIG_H
#define GAMECONFIG_H

#include "decomp.h"
#include "engine/meconfig.h"

// The game's settings: the display and audio choices plus six more values
// with a getter and a setter each. The setup dialogs and CGrachtenApp's
// constructor use it. The class name and all member names are guesses.
class CGameConfig { // SIZE 0x5c
public:
    CGameConfig();
    void UpdateAPI();   // name guessed: moves m_api between 0 and 1 to follow m_unk0x40
    int GetUnk0x44() const;
    void SetUnk0x44(int p_value);
    int GetUnk0x48() const; // 0 when no API is chosen
    void SetUnk0x48(int p_value);
    int GetUnk0x4c() const;
    void SetUnk0x4c(int p_value);
    int GetUnk0x50() const;
    void SetUnk0x50(int p_value);
    int GetUnk0x54() const;
    void SetUnk0x54(int p_value);
    void SetUnk0x58(bool p_value);
    int GetUnk0x58() const; // 1 when m_unk0x58 is set or DirectDraw 7 is missing

    // Same value read as a single byte, which is how the game code uses it.
    // name guessed
    char GetUnk0x58Byte() const { return (char)GetUnk0x58(); }
    bool Load(const char* p_path); // 0x00461e10, name guessed: the 3DST, AUST and PROP chunks
    void SetDefaults(); // 0x004622d0, name guessed: CGrachtenApp calls it when Load fails
    bool FUN_00462020(const char* p_path); // 0x00462020, name guessed: saves the settings; CGrachtenApp passes "\GrachtenRacer.cfg"

    MEDisplayConfig m_display; // 0x00, name guessed
    MEAudioConfig m_audio;     // 0x2c, name guessed
    int m_unk0x3c;             // 0x3c
    bool m_unk0x40;            // 0x40
    int m_unk0x44;             // 0x44
    int m_unk0x48;             // 0x48
    int m_unk0x4c;             // 0x4c
    int m_unk0x50;             // 0x50
    int m_unk0x54;             // 0x54
    bool m_unk0x58;            // 0x58
};

// The one settings object is CGrachtenApp's member at 0xf8 (theApp.m_config):
// only the application's constructor calls CGameConfig's (0x00461da0).

// The destructor is the compiler's. The exe's copy has the same code as
// MEDisplayConfig's, so the name is a guess between the two.
// FUNCTION: GRACHTEN 0x00404f20
// CGameConfig::~CGameConfig

#endif // GAMECONFIG_H
