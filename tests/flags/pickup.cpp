/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
static const float kTurboTime = 4.0f;
class CBoat { public: char pad[0x168]; float m_speed; };

class CPickUp {
public:
    virtual ~CPickUp() {}
    virtual void Spawn() = 0;
    virtual bool IsUsedUp() const { return m_count <= 0; }
    virtual void Use(CBoat* boat) = 0;
    int m_count;
};

class CTurboPickUp : public CPickUp {
public:
    virtual ~CTurboPickUp();
    virtual void Spawn();
    virtual void Use(CBoat* boat);
};

CTurboPickUp::~CTurboPickUp() {}
void CTurboPickUp::Spawn() {}
void CTurboPickUp::Use(CBoat* boat)
{
    if (!IsUsedUp())
        boat->m_speed = kTurboTime;
    m_count--;
}
