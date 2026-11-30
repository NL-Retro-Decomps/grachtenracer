#ifndef MEVECTOR3_H
#define MEVECTOR3_H

// Class name not known yet. Three floats, passed by value.
struct MEVector3 {
    MEVector3() {}
    MEVector3(float p_x, float p_y, float p_z) : m_x(p_x), m_y(p_y), m_z(p_z) {}
    MEVector3(const MEVector3& p_other) : m_x(p_other.m_x), m_y(p_other.m_y), m_z(p_other.m_z) {}

    // Operators guessed from 0x0046bf50.
    MEVector3 operator-(const MEVector3& p_other) const
    {
        return MEVector3(m_x - p_other.m_x, m_y - p_other.m_y, m_z - p_other.m_z);
    }

    MEVector3 operator+(const MEVector3& p_other) const
    {
        return MEVector3(m_x + p_other.m_x, m_y + p_other.m_y, m_z + p_other.m_z);
    }

    // name guessed
    MEVector3 Cross(const MEVector3& p_other) const
    {
        return MEVector3(
            m_y * p_other.m_z - m_z * p_other.m_y,
            m_z * p_other.m_x - m_x * p_other.m_z,
            m_x * p_other.m_y - m_y * p_other.m_x
        );
    }

    float m_x; // 0x00
    float m_y; // 0x04
    float m_z; // 0x08
};

#endif // MEVECTOR3_H
