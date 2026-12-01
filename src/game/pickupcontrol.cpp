#include "pickupcontrol.h"

// The code is the same as the original's, but the original's size in
// data/functions.csv stops before the switch's jump table (at 0x00463e2c), so
// reccmp compares our table against nothing and reports 93.75%.
// FUNCTION: GRACHTEN 0x00463d50
CPickUpControl::CPickUpControl(const METransform& p_matrix, int p_type) :
    MEModelControl(METransform(), NULL), m_type(p_type), m_unk0xc4(0)
{
    m_matrix = p_matrix;
    switch (p_type) {
    case 0:
        SetModel("Media\\Powerups\\turbo.meo");
        break;
    case 1:
        SetModel("Media\\Powerups\\torpedo.meo");
        break;
    case 2:
        SetModel("Media\\Powerups\\missile.meo");
        break;
    case 3:
        SetModel("Media\\Powerups\\mines.meo");
        break;
    case 4:
        SetModel("Media\\Powerups\\spring.meo");
        break;
    case 5:
        SetModel("Media\\Powerups\\random.meo");
        break;
    }
    m_unk0xc0 = g_audioManager->GetStereoSource("Media\\Powerups\\PickUpUp.wav", (MEObject*) this, false);
}

// FUNCTION: GRACHTEN 0x00463e70
CPickUpControl::~CPickUpControl()
{
    delete m_unk0xc0;
    m_unk0xc0 = NULL;
}
