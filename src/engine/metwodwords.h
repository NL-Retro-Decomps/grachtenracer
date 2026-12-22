#ifndef METWODWORDS_H
#define METWODWORDS_H

// Two floats copied through 0x0043ad50. Likely MEVector2 with its copy
// constructor left out of line in some vertex constructors. Names guessed.
class CTwoDwords { // SIZE 0x08, name guessed
public:
    CTwoDwords(const CTwoDwords& p_other);

    float m_unk0x00; // 0x00
    float m_unk0x04; // 0x04
};

#endif // METWODWORDS_H
