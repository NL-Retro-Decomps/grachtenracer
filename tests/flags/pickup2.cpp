/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
class CBoat { public: char pad[0x168]; float m_turbo; };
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
    CTurboPickUp();
    virtual void Spawn();
    virtual void Use(CBoat* boat);
};
CTurboPickUp::CTurboPickUp() { m_count = 1; }
void CTurboPickUp::Spawn() {}
void CTurboPickUp::Use(CBoat* boat) { m_count--; }
