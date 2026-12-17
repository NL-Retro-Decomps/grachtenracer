#ifndef MEPICKRAY_H
#define MEPICKRAY_H

#include "engine/mevector3.h"

// What the models' pick functions test: the segment from m_from to m_to, and
// its direction of length 1. MEModelControl's slot 0x28 (0x0047f920) and
// MEModelPart::Pick build one inline. Struct and member names guessed.
struct MEPickRay { // SIZE 0x24
    MEPickRay() {}
    MEPickRay(const MEVector3& p_from, const MEVector3& p_to)
        : m_from(0.0f, 0.0f, 0.0f), m_to(0.0f, 0.0f, 0.0f), m_direction(0.0f, 0.0f, 0.0f)
    {
        m_from = p_from;
        m_to = p_to;
        // The exe calls MEVector3::operator- (0x00440a70) here. Written out,
        // because a call would move that COMDAT into engine/memodelpart.obj,
        // and reccmp then loses the guard initializers 0x00440a50 and
        // 0x004989c0 (Pick 96.19% that way).
        m_direction.m_x = m_to.m_x - m_from.m_x;
        m_direction.m_y = m_to.m_y - m_from.m_y;
        m_direction.m_z = m_to.m_z - m_from.m_z;
        float length = (float) sqrt(m_direction.LengthSquared()); // name guessed
        m_direction.Scale(1.0f / length);
    }

    // The first two members, as the segment tests take them.
    const MESegment& GetSegment() const { return *(const MESegment*) this; }

    MEVector3 m_from;      // 0x00
    MEVector3 m_to;        // 0x0c
    MEVector3 m_direction; // 0x18
};

#endif // MEPICKRAY_H
