#ifndef PORT_MMSYSTEM_H
#define PORT_MMSYSTEM_H

// Four letters in one number, the first in the lowest byte.
#define mmioFOURCC(p_a, p_b, p_c, p_d) \
    ((DWORD) (BYTE) (p_a) | ((DWORD) (BYTE) (p_b) << 8) | ((DWORD) (BYTE) (p_c) << 16) | ((DWORD) (BYTE) (p_d) << 24))

typedef UINT MMRESULT;

// What a joystick can do; only the parts the game reads.
struct JOYCAPS {
    char szPname[32];
    UINT wXmin, wXmax, wYmin, wYmax, wZmin, wZmax;
    UINT wNumButtons;
};

#endif // PORT_MMSYSTEM_H
