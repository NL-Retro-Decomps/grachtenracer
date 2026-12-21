#include "boatcontrol.h"
#include "grachtenapp.h" // theApp.m_config

#include "aicontroller.h"
#include "game.h"
#include "gameinfo.h"
#include "gameconfig.h"
#include "missiletrail.h"
#include "unknowns.h" // CRefHolder (0x00403f20)
#include "engine/memath.h"
#include "engine/audio/meaudio.h"
#include "engine/mevector3.h"
#include "engine/methreedwords.h"
#include "engine/me3dapi.h"
#include "objectlist.h"
#include "watercontrol.h"

DECOMP_SIZE_ASSERT(CBoatControlAnim, 0x20)

// The boat camera calls this copy of GetAxisZ. In the exe it follows
// the guard initializer at 0x00430290, just before the boat's chunk IDs.
// FUNCTION: GRACHTEN 0x004302b0
MEVector3 METransform::GetForward() const
{
    return MEVector3(m_unk0x00[2], m_unk0x00[6], m_unk0x00[10]);
}

// This file's copies of constants that several files define the same way.
// What they are for is not known yet.

// GLOBAL: GRACHTEN 0x00520cf8
static MEVector3 g_unk0x520cf8 = MEVector3(0.0f, -0.4f, 3.4f);

// GLOBAL: GRACHTEN 0x00520ce8
static MEVector3 g_unk0x520ce8 = MEVector3(0.0f, -0.2f, 3.4f);

// GLOBAL: GRACHTEN 0x00520cd8
static MEVector3 g_unk0x520cd8 = MEVector3(0.0f, -0.5f, -2.5f);

// GLOBAL: GRACHTEN 0x00520cc8
static MEVector3 g_unk0x520cc8 = MEVector3(0.0f, -0.5f, 4.0f);

// GLOBAL: GRACHTEN 0x00520cc4
static float g_unk0x520cc4 = sin(MEDegToRad(45.0f));

// GLOBAL: GRACHTEN 0x00520cc0
static float g_unk0x520cc0 = sin(3.1415927f * 0.2f);

// The boat's limits, copied into the members by the constructor.
// names guessed

// GLOBAL: GRACHTEN 0x004ed140
static const float g_defaultSteering = 0.2f;

// GLOBAL: GRACHTEN 0x004ed144
static const float g_defaultUnk0x120 = 1500.0f;

// GLOBAL: GRACHTEN 0x004ed148
static const float g_defaultUnk0x124 = 100.0f / 3.6f;

// GLOBAL: GRACHTEN 0x004ed14c
static const float g_defaultUnk0x128 = 150.0f / 3.6f;

// In game/iffids/ids_004302d0.cpp, this file's copy of the ID list.
extern MEIffID g_boatIdBTCL;

// Reads the boat's file; false when it can't be read or holds no BTCL group.
// The constructor inlines it. names guessed
static bool ReadBoatFile(CBoatControl* p_boat, const char* p_path)
{
    CGameInfoParams params(p_path); // name guessed
    if (!params.m_unk0x00) {
        return false;
    }
    params.SetRange(NULL, 0.1f);
    CGameInfoFile file(params); // name guessed
    if (file.m_unk0x04.m_id != g_boatIdBTCL.m_id) {
        MEDebugPrint("ERROR: %s, unexpected chunk %s, expected %s.\n", p_path,
                     file.m_unk0x04.GetIdString(), g_boatIdBTCL.GetIdString());
        return false;
    }
    ReadBoatControl(params, file, p_boat);
    file.Close();
    return true;
}


// Inline accessors for the globals and casts the constructor repeats; each
// site is an inline call, as in the original. names guessed
static inline MEParticleSystem*& JetOf(CBoatControl* p_boat)
{
    return p_boat->m_unk0x12c.m_ptr;
}

static inline int RandomControlDelay()
{
    return rand() % 6;
}

static inline MEAudioManager* AudioManager()
{
    return g_audioManager;
}

static inline MEObject* AsObject(CBoatControl* p_object)
{
    return (MEObject*) p_object;
}

static inline MEWorld* World()
{
    return g_world;
}

static inline CGame* Game()
{
    return g_game;
}

static inline MECameraControl* CameraControlOf(CBoatControl* p_object)
{
    return (MECameraControl*) p_object;
}

static inline MEAudioSource* BoatSound(CBoatControl* p_boat, const char* p_name)
{
    return AudioManager()->Get3DSource(p_name, AsObject(p_boat));
}

// Sets up the boat: the sounds (as many numbered bump sounds as there are
// files), the engine's jet in the world, the controller, and the rest from
// the boat's file p_path. names guessed
// FUNCTION: GRACHTEN 0x00430be0
CBoatControl::CBoatControl(const char* p_path, CController* p_controller)
    : m_controller(NULL), m_userControlled(false), m_unk0xd0(NULL), m_sound(NULL), m_scrape(NULL),
      m_unk0xfc(0.0f), m_turbo(NULL), m_unk0x104(g_unk0x520cf8), m_unk0x110(g_unk0x520ce8),
      m_unk0x11c(g_defaultSteering), m_unk0x120(g_defaultUnk0x120), m_unk0x124(g_defaultUnk0x124),
      m_unk0x128(g_defaultUnk0x128), m_unk0x134(g_unk0x520cd8), m_unk0x140(g_unk0x520cc8), m_unk0x154(true),
      m_unk0x158(0), m_throttle(0.0f), m_steering(0.0f), m_inWater(false), m_turboTime(0.0f),
      m_unk0x16c(0.0f), m_unk0x170(0.0f), m_unk0x174(false), m_unk0x175(false), m_unk0x178(Game()->GetTime()),
      m_controlDelay(RandomControlDelay())
{
    SetController(p_controller);

    for (int i = 0;; i++) {
        CString name; // name guessed
        name.Format("Media/Boats/SmallCollision%d.wav", i);
        if (!MEFileExists(name)) {
            break;
        }
        m_softBumps.push_back(BoatSound(this, name));
    }
    for (int j = 0;; j++) {
        CString name; // name guessed
        name.Format("Media/Boats/Collision%d.wav", j);
        if (!MEFileExists(name)) {
            break;
        }
        m_hardBumps.push_back(BoatSound(this, name));
    }
    delete m_scrape;
    m_scrape = BoatSound(this, "Media/Boats/Scrape.wav");
    delete m_turbo;
    m_turbo = BoatSound(this, "Media/Boats/Turboloop.wav");

    // The two getters are MEControl's, claimed in engine/mecameracontrol.cpp
    // as MECameraControl's; the cast reaches them.
    MECameraControl* control = CameraControlOf(this); // name guessed
    MEParticleSystem* jet = MECreateEffect(*control->GetMatrixPtr() * METransform(m_unk0x104), *(CThreeDwords*) control->GetUnk0x94Ptr(), "Media\\Boats\\EngineJet.iff"); // name guessed
    if (JetOf(this) != jet) {
        if (JetOf(this)) {
            JetOf(this)->ReleaseCount();
            JetOf(this) = NULL;
        }
        JetOf(this) = jet;
        if (jet) {
            jet->AddRef();
        }
    }
    m_unk0x130 = JetOf(this)->m_unk0xf0;
    World()->AddChild(JetOf(this));

    m_unk0x18 = ReadBoatFile(this, p_path);
}

// Takes a control out of the world and drops the reference; the destructor
// does this for the two wake trails. As an inline function it counts against
// the destructor's inline budget, which leaves the list's post-increment
// (in m_anims' destructor) a call, as in the original. name guessed
template <class T>
inline void RemoveControl(MERefPtr<T>& p_control)
{
    if (p_control.m_ptr) {
        p_control.m_ptr->VTable0x04();
        if (p_control.m_ptr) {
            p_control.m_ptr->ReleaseCount();
            p_control.m_ptr = NULL;
        }
    }
}

// Deletes the controller and the sounds, and takes the jet and the two wake
// trails out of the world before it lets them go. names guessed
// FUNCTION: GRACHTEN 0x004311c0
CBoatControl::~CBoatControl()
{
    delete m_unk0xd0;
    m_unk0xd0 = NULL;
    delete m_sound;
    m_sound = NULL;
    for (unsigned int i = 0; i < m_hardBumps.size(); i++) {
        delete m_hardBumps[i];
        m_hardBumps[i] = NULL;
    }
    for (unsigned int j = 0; j < m_softBumps.size(); j++) {
        delete m_softBumps[j];
        m_softBumps[j] = NULL;
    }
    delete m_scrape;
    m_scrape = NULL;
    delete m_turbo;
    m_turbo = NULL;
    delete m_controller;
    m_controller = NULL;
    if (m_unk0x12c.m_ptr) {
        m_unk0x12c.m_ptr->VTable0x04();
        if (m_unk0x12c.m_ptr) {
            m_unk0x12c.m_ptr->ReleaseCount();
            m_unk0x12c.m_ptr = NULL;
        }
    }
    RemoveControl(m_wake[0]);
    RemoveControl(m_wake[1]);
}

// The speeds of a bump, in km/h. names guessed
// GLOBAL: GRACHTEN 0x004ed150
static const float g_softBumpSpeed = 7.5f / 3.6f;

// GLOBAL: GRACHTEN 0x004ed154
static const float g_hardBumpSpeed = 15.0f / 3.6f;

// GLOBAL: GRACHTEN 0x004ed158
static const float g_loudestBumpSpeed = 50.0f / 3.6f;

// GLOBAL: GRACHTEN 0x004ed15c
static const float g_scrapeTime = 0.1f;

// GLOBAL: GRACHTEN 0x004ed160
static const float g_scrapeSpeed = 10.0f / 3.6f;

// GLOBAL: GRACHTEN 0x004ed164
static const float g_loudestScrapeSpeed = 100.0f / 3.6f;

// The next of the bump sounds to play. names guessed
// GLOBAL: GRACHTEN 0x00520f20
unsigned int g_hardBumpIndex = 0;

// GLOBAL: GRACHTEN 0x00520f24
unsigned int g_softBumpIndex = 0;

// The boat hit something: p_hit's 0x0c is the normal. Fast into it plays one
// of the bump sounds, louder with the speed; along it plays the scrape.
// FUNCTION: GRACHTEN 0x004319f0
void CBoatControl::VTable0x10(const MEHit& p_hit, const MEVector3& p_velocity)
{
    float speed = -p_hit.m_unk0x0c.Dot(p_velocity); // name guessed
    if (speed > g_softBumpSpeed) {
        MEAudioSource* sound; // name guessed
        if (speed < g_hardBumpSpeed) {
#pragma inline_depth(0)
            if (m_softBumps.size() == 0) {
                return;
            }
#pragma inline_depth()
            g_softBumpIndex++;
            if (g_softBumpIndex >= m_softBumps.size()) {
                g_softBumpIndex = 0;
            }
            sound = m_softBumps[g_softBumpIndex];
            if (sound == NULL) {
                return;
            }
            sound->VTable0x10(min(1.0f, ((speed - g_softBumpSpeed) / (g_hardBumpSpeed - g_softBumpSpeed) + 1.0f) * 0.5f));
        }
        else {
#pragma inline_depth(0)
            if (m_hardBumps.size() == 0) {
                return;
            }
#pragma inline_depth()
            g_hardBumpIndex++;
            if (g_hardBumpIndex >= m_hardBumps.size()) {
                g_hardBumpIndex = 0;
            }
            sound = m_hardBumps[g_hardBumpIndex];
            if (sound == NULL) {
                return;
            }
            sound->VTable0x10(min(1.0f, ((speed - g_hardBumpSpeed) / (g_loudestBumpSpeed - g_hardBumpSpeed) + 1.0f) * 0.5f));
        }
        sound->VTable0x24();
        sound->VTable0x2c();
        sound->VTable0x1c(false);
    }
    else {
        MEVector3 slide = p_hit.m_unk0x0c * speed + p_velocity; // name guessed
        float length = slide.Length();                            // name guessed
        if (length > g_scrapeSpeed) {
            m_scrape->VTable0x10(min(1.0f, (length - g_scrapeSpeed) / g_loudestScrapeSpeed));
            m_scrape->VTable0x1c(true);
            m_unk0xfc = g_scrapeTime;
        }
    }
}

// How hard the boat is turned back upright, times its mass. name guessed
// GLOBAL: GRACHTEN 0x004ed184
static const float g_uprightForce = 5.0f;

// name guessed: as in floatingcontrol.cpp
static inline CWaterControl* GetWater()
{
    return g_objectList.m_unk0x00->m_unk0x20;
}

// The step below runs out of VC6's inline budget, as the fixed camera does
// (fixedcamera.cpp): it inlines these but calls the vector constructor
// (0x00413490, engine/methreedwords.h) inside them. names guessed
static inline CThreeDwords AxisZOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_unk0x00[2], p_matrix.m_unk0x00[6], p_matrix.m_unk0x00[10]);
}

static inline CThreeDwords AxisXOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_unk0x00[0], p_matrix.m_unk0x00[4], p_matrix.m_unk0x00[8]);
}

static inline CThreeDwords TranslationOf(const METransform& p_matrix)
{
    return CThreeDwords(p_matrix.m_unk0x00[3], p_matrix.m_unk0x00[7], p_matrix.m_unk0x00[11]);
}

static inline CThreeDwords Difference(const MEVector3& p_a, const MEVector3& p_b)
{
    return CThreeDwords(p_a.m_x - p_b.m_x, p_a.m_y - p_b.m_y, p_a.m_z - p_b.m_z);
}

static inline CThreeDwords Negated(const CThreeDwords& p_vector)
{
    return CThreeDwords(-p_vector.m_unk0x00, -p_vector.m_unk0x04, -p_vector.m_unk0x08);
}

static inline CThreeDwords Scaled(const CThreeDwords& p_vector, float p_scale)
{
    return CThreeDwords(p_vector.m_unk0x00 * p_scale, p_vector.m_unk0x04 * p_scale, p_vector.m_unk0x08 * p_scale);
}

// Copying the outer components by value keeps the scale on the x87 stack
// for all three products. names guessed
static inline float CopyValue(float p_value)
{
    float value = p_value; // name guessed
    return value;
}

// name guessed
static inline MEVector3 TurboPush(float p_scale, const CThreeDwords& p_heading)
{
    return MEVector3(
        CopyValue(p_heading.m_unk0x00) * p_scale,
        p_heading.m_unk0x04 * p_scale,
        CopyValue(p_heading.m_unk0x08) * p_scale
    );
}

// The length seen from above. As in MapHeading, VC6 folds the zero
// and squares x first. name guessed
static inline float FlatLength(const MEVector2& p_vector)
{
    return sqrt(p_vector.m_x * (p_vector.m_x + 0.0f) + p_vector.m_y * p_vector.m_y);
}

// VC6 loads y and z together, then adds the squares in x, z, y order.
// name guessed
static inline float DriftLength(const CThreeDwords& p_drift)
{
    MEVector2 yz(p_drift.m_unk0x04, p_drift.m_unk0x08); // name guessed
    return sqrt(((p_drift.m_unk0x00 * p_drift.m_unk0x00) + yz.m_y * yz.m_y) + yz.m_x * yz.m_x);
}

static inline int ExponentOf(float p_value)
{
    return MEExponent(p_value);
}

// The propeller, bow and stern offsets and the time to turn a capsized
// boat upright. names guessed
// GLOBAL: GRACHTEN 0x004ed168
static const float g_motorDepth = 0.5f;

// GLOBAL: GRACHTEN 0x004ed16c
static const float g_bowMinSpeed = 0.075f;

// GLOBAL: GRACHTEN 0x004ed170
static const float g_bowOffset = 0.5f;

// GLOBAL: GRACHTEN 0x004ed174
static const float g_sternMinSpeed = 0.075f;

// GLOBAL: GRACHTEN 0x004ed178
static const float g_sternOffset = 0.5f;

// GLOBAL: GRACHTEN 0x004ed17c
static const float g_capsizeDelay = 0.5f;

// GLOBAL: GRACHTEN 0x004ed180
static const float g_uprightTime = 1.0f;

// name guessed
static inline void SetPartTransform(MEModelPart* p_part, const METransform& p_transform)
{
    std::vector<MEModelPartUnk0x3c>& frames = p_part->m_unk0x3c;
    frames.clear();
    frames.push_back(MEModelPartUnk0x3c(0.0f, p_transform));
}

// name guessed
static inline float Height(const MEVector3& p_point)
{
    return p_point.m_y;
}

// Update the boat once per frame. The forces are applied in VTable0x40.
// names guessed
// FUNCTION: GRACHTEN 0x00431c50
void CBoatControl::VTable0x08()
{
    CFloatingControl::VTable0x08();
    int frameTime = g_game->m_frameTime;
    float dt = min(0.5f, frameTime * 0.001f);
    bool running = ExponentOf(m_throttle) > -15 && !(m_unk0x170 > 0.0f);
    MEVector3 velocity(m_unk0x94.m_x, 0.0f, m_unk0x94.m_z);
    float factor = velocity.Length() / m_unk0x124;
    float speed = min(1.0f, factor);
    MEVector3 forward = m_matrix.GetAxisZ();
    float forwardSpeed = speed * (forward.Dot(velocity) > 0.0f);
    float direction = -1.0f;
    if (forwardSpeed == 0.0f) {
        direction = 1.0f;
    }

    if (m_turboTime > 0.0f) {
        m_turboTime -= dt;
    }
    if (m_unk0x175 && m_unk0xd0 && m_matrix.m_unk0x00[5] > 0.0f &&
        !(TranslationOf(m_matrix).m_unk0x04 > 1.0f) && g_game->GetTime() - m_unk0x178 > 500) {
        // Pick-ups still use the partial boat layout declared in boat.h.
        m_unk0xd0->Use((CBoat*) this);
        m_unk0x178 = g_game->GetTime();
        if (m_unk0xd0->IsUsedUp()) {
            SetUnk0xd0(NULL);
        }
    }
    if (m_unk0x174) {
        SetUnk0xd0(NULL);
    }

    // Each ramp reads the pitch twice. Keep both virtual calls in the expression.
    if (m_sound) {
        if (running) {
            m_sound->VTable0x10(1.0f);
        }
        else {
            m_sound->VTable0x10(0.5f);
        }
        if (m_unk0x154) {
            if (running) {
                if (m_inWater) {
                    m_sound->VTable0x14(MERandomFloat(0.05f) + speed * 1.45f + 0.5f);
                }
                else {
                    m_sound->VTable0x14(2.0f);
                }
            }
            else {
                m_sound->VTable0x14(m_sound->VTable0x18() - (m_sound->VTable0x18() - 0.5f) * dt * 0.8f);
            }
        }
        else if (running) {
            float pitch = (2.0f - m_sound->VTable0x18()) * dt * 2.0f + m_sound->VTable0x18();
            m_sound->VTable0x14(min(2.0f, pitch));
        }
        else {
            float pitch = m_sound->VTable0x18() - (m_sound->VTable0x18() - 0.5f) * dt * 2.5f;
            m_sound->VTable0x14(max(0.5f, pitch));
        }
    }
    if (m_turbo) {
        if (m_turboTime > 0.0f) {
            m_turbo->VTable0x1c(true);
            m_turbo->VTable0x14((2.0f - m_turbo->VTable0x18()) * dt * 0.8f + m_turbo->VTable0x18());
        }
        else {
            m_turbo->VTable0x14(m_turbo->VTable0x18() - (m_turbo->VTable0x18() - 0.5f) * dt * 0.8f);
            if (m_turbo->VTable0x18() < 0.6f) {
                m_turbo->VTable0x24();
            }
        }
    }
    if (m_scrape) {
        if (m_unk0xfc > 0.0f) {
            m_unk0xfc -= dt;
        }
        else {
            m_scrape->VTable0x24();
        }
    }

    for (std::list<CBoatControlAnim>::iterator it = m_anims.begin(); it != m_anims.end(); ++it) {
        if (running && m_inWater) {
            it->m_unk0x1c = (it->m_unk0x14 - it->m_unk0x10) * speed + it->m_unk0x10;
        }
        else {
            it->m_unk0x1c -= (it->m_unk0x1c - it->m_unk0x10) * dt * 0.8f;
        }
        it->m_unk0x18 += dt * it->m_unk0x1c;
        MEModelPart* part = GetModel()->FindPart(it->m_name);
        if (part) {
            SetPartTransform(part, METransform(MEVector3(0.0f, 0.0f, it->m_unk0x18), it->m_position));
        }
    }
    UpdateJet();
    UpdateWake();

    if (running && m_unk0x154 && m_inWater) {
        MEVector3 motor = m_matrix.TransformPoint(m_unk0x104);
        GetWater()->FUN_004576c0(MEVector3(motor.m_x, motor.m_y - g_motorDepth * speed, motor.m_z));
    }
    const METransform& matrix = m_matrix;
    MEVector3 bow = matrix.TransformPoint(m_unk0x134);
    float bowWater = GetWater()->FUN_00457c60(bow);
    if (Height(bow) < bowWater && speed > g_bowMinSpeed) {
        bow.m_y += g_bowOffset * direction;
        GetWater()->FUN_004576c0(bow);
    }
    MEVector3 stern = matrix.TransformPoint(m_unk0x140);
    float sternWater = GetWater()->FUN_00457c60(stern);
    if (Height(stern) < sternWater && speed > g_sternMinSpeed) {
        stern.m_y -= g_sternOffset * direction;
        GetWater()->FUN_004576c0(stern);
    }

    if (m_unk0x170 > 0.0f) {
        m_unk0x170 -= dt;
    }
    else {
        MEVector3 up(matrix.m_unk0x00[1], matrix.m_unk0x00[5], matrix.m_unk0x00[9]);
        if (up.Dot(MEVector3(0.0f, -1.0f, 0.0f)) > g_unk0x520cc0) {
            m_unk0x16c += dt;
            if (m_unk0x16c >= g_capsizeDelay) {
                m_unk0x16c = 0.0f;
                m_unk0x170 = g_uprightTime;
            }
        }
    }
}

// These inline, but MEVector3::LengthSquared and MEVector3::Dot inside them
// stay calls. names guessed
#pragma inline_depth(0)
static inline MEVector3 Normalized(const MEVector3& p_vector)
{
    float length = sqrt(p_vector.LengthSquared()); // name guessed
    return p_vector / length;
}

static inline float DotOf(const MEVector3& p_a, const MEVector3& p_b)
{
    return p_a.Dot(p_b);
}
#pragma inline_depth()

// Store each component separately so VC6 loads the navigator while scaling
// the engine force, before applying throttle and the horizontal factor.
// names guessed
static inline MEVector3 EngineForce(const MEVector3& p_direction, float p_scale)
{
    MEVector3 result;
    result.m_x = p_direction.m_x * p_scale;
    result.m_y = p_direction.m_y * p_scale;
    result.m_z = p_direction.m_z * p_scale;
    return result;
}

// One physics step of the boat: the controller's input, the engine's push
// and the turbo while the bow is in the water, and turning the boat back
// upright. names guessed
// FUNCTION: GRACHTEN 0x00432400
void CBoatControl::VTable0x40(undefined4 p_unk)
{
    MEControl::VTable0x40(p_unk);
    MEPhysicsNavigator* physics = (MEPhysicsNavigator*) p_unk; // name guessed

    if (++m_controlDelay > (m_userControlled ? 2 : 5)) {
        float throttle = m_throttle; // name guessed: the one before
        m_throttle = 0.0f;
        m_steering = 0.0f;
        m_unk0x175 = false;
        if (m_controller) {
            m_controller->VTable0x04(&m_throttle, &m_steering, &m_unk0x175, &m_unk0x174);
            // Full throttle within a quarter second of the start gives a
            // turbo. name guessed
            if (m_unk0x158 && g_game->m_time - m_unk0x158 < 250 && m_userControlled && m_throttle >= 0.5f &&
                throttle < 0.5f) {
                m_unk0x158 = 0;
                m_turboTime = 0.35f;
            }
        }
        m_controlDelay = 0;
    }

    MEVector3 bow = m_matrix.TransformPoint(m_unk0x104); // name guessed
    float water = GetWater()->FUN_00457c60(bow); // name guessed: the water's height there
    m_inWater = bow.m_y < water;

    if (m_unk0x170 <= 0.0f && m_unk0x154 && m_inWater) {
        CThreeDwords heading = AxisZOf(m_matrix); // name guessed
        MEVector3 push = Normalized(MEVector3(-(m_steering * m_unk0x11c), 0.0f, 1.0f)); // name guessed
        if (m_throttle < 0.0f && DotOf((const MEVector3&) heading, m_unk0x94) < 0.0f) {
            push.m_x = -push.m_x;
        }
        if ((m_throttle < 0.0f && DotOf((const MEVector3&) heading, m_unk0x94) > 0.0f &&
             MEVector2(m_unk0x94.m_x, m_unk0x94.m_z).Length() >= m_unk0x124 * 0.5f) ||
            MEVector2(m_unk0x94.m_x, m_unk0x94.m_z).Length() >= m_unk0x124) {
            push.m_z = 0.0f;
        }

        float level = FlatLength(MEVector2(heading.m_unk0x00, heading.m_unk0x08)); // name guessed
        MEVector3 engine = m_matrix.TransformPoint(m_unk0x110); // name guessed
        {
            MEVector3 position = m_matrix.GetTranslation(); // name guessed
            physics->AddForceAt(EngineForce(m_matrix.TransformPoint(push) - position, -m_unk0x120) * m_throttle * level, engine);
        }

        if (m_turboTime > 0.0f && m_throttle > 0.0f && ExponentOf(m_throttle) > -15 && m_unk0x94.Length() < m_unk0x128) {
            physics->AddForceAt(
                TurboPush(-((physics->GetMass() * m_unk0x128) * level), heading),
                m_matrix.TransformPoint(MEVector3(m_unk0x110.m_x, 0.0f, m_unk0x110.m_z))
            );
        }
    }

    if (m_unk0x170 > 0.0f) {
        const float* m = m_matrix.m_unk0x00; // name guessed
        MEVector3 side(m[0], m[4], m[8]); // name guessed
        MEVector3 top; // name guessed
        {
            MEVector3 up(m[1], m[5], m[9]); // name guessed
            MEVector3 position = m_matrix.GetTranslation(); // name guessed
            top.m_x = up.m_x + position.m_x;
            top.m_y = up.m_y + position.m_y;
            top.m_z = up.m_z + position.m_z;
        }
        MEVector3 bottom; // name guessed
        {
            MEVector3 up(m[1], m[5], m[9]); // name guessed
            MEVector3 position = m_matrix.GetTranslation(); // name guessed
            bottom.m_x = position.m_x - up.m_x;
            bottom.m_y = position.m_y - up.m_y;
            bottom.m_z = position.m_z - up.m_z;
        }
        float force = physics->GetMass() * g_uprightForce; // name guessed
        float upright = MEVector3(m[1], m[5], m[9]).Dot(MEVector3(0.0f, 1.0f, 0.0f)); // name guessed
        if (upright < 0.0f) {
            // Upside down: roll it over. name guessed
            physics->AddForceAt(side * force, top);
            physics->AddForceAt(-side * force, bottom);
        }
        else {
            CThreeDwords drift = Difference(physics->GetVelocityAt(top), m_unk0x94); // name guessed
            if (upright > g_unk0x520cc4 && DriftLength(drift) < 1.0f) {
                m_unk0x170 = -1.0f;
            }
            // The original calls MEVector3::operator* out of line here, after
            // pushing top. name guessed
            CThreeDwords pull = Scaled(Negated(drift), force); // name guessed
#pragma inline_depth(0)
            physics->AddForceAt((const MEVector3&) pull * upright, top);
#pragma inline_depth()
        }
    }
}

// FUNCTION: GRACHTEN 0x00432ae0
void CBoatControl::SetController(CController* p_controller) // name guessed
{
    delete m_controller;
    m_controller = p_controller;
    if (p_controller) {
        p_controller->m_control = this;
        m_userControlled = dynamic_cast<CUserController*>(p_controller) != NULL;
    }
}

// FUNCTION: GRACHTEN 0x00432b30
void CBoatControl::FUN_00432b30(bool p_on)
{
    if (p_on && p_on != m_unk0x154) {
        m_unk0x158 = g_game->m_time;
    }
    m_unk0x154 = p_on;
}

// FUNCTION: GRACHTEN 0x00432b60
void CBoatControl::SetUnk0xd0(CPickUp* p_pickUp) // name guessed
{
    delete m_unk0xd0;
    m_unk0xd0 = p_pickUp;
}

// The boat's transform with its tilt taken out (0x00464cd0, not decompiled
// yet; it sits in a file of its own). name guessed
METransform FUN_00464cd0(const METransform& p_transform);

// How far the jet tilts up, in degrees. name guessed
// GLOBAL: GRACHTEN 0x004ed188
static const float g_jetTilt = 30.0f;

// Points the engine's jet out behind the boat, tilted up 30 degrees, while
// the boat races, upright and in the water with the throttle open; its
// strength follows the throttle. Otherwise the jet is off. names guessed
// FUNCTION: GRACHTEN 0x00432b90
void CBoatControl::UpdateJet()
{
    if (m_unk0x12c.m_ptr) {
        if (m_throttle > 0.0f && m_matrix.m_unk0x00[5] > 0.0f && m_unk0x154 && m_inWater) {
            METransform jet = FUN_00464cd0(m_matrix * METransform(m_unk0x104)); // name guessed
            MEVector3 position = jet.GetPosition(); // name guessed
            jet.SetPosition(MEVector3(0.0f, 0.0f, 0.0f));
            // The parentheses, as a degrees macro would leave them, change how VC6
            // loads the product (docs/COMPILER.md, float parentheses).
            jet = jet * METransform(MEVector3(0.0f, (g_jetTilt * 0.017453292f), 0.0f), MEVector3(0.0f, 0.0f, 0.0f));
            jet.SetPosition(position);
            m_unk0x12c.m_ptr->m_matrix = jet;
            m_unk0x12c.m_ptr->m_unk0x94 = m_unk0x94;
            m_unk0x12c.m_ptr->m_unk0xf0 = m_unk0x130 * m_throttle;
        }
        else {
            m_unk0x12c.m_ptr->m_unk0xf0 = 0.0f;
        }
    }
}

// name guessed
static inline CThreeDwords SternPosition(const METransform& p_matrix, const MEVector3& p_point)
{
    CThreeDwords offset(p_point.m_x, p_point.m_y + 0.5f, p_point.m_z); // name guessed
    return TranslationOf(p_matrix * METransform((const MEVector3&) offset));
}

// Two trails behind the boat while it goes forward fast enough, upright,
// with its stern low in the water; otherwise the trails are let go. Each
// trail point drifts away sideways. The references change through the
// out-of-line MERefPtr::Clear (0x0041b700), CRefHolder::AddRefHolder
// (0x00403f20) and MEReferencable::ReleaseCount (0x00404530), as in
// gamemodule.cpp. names guessed
// FUNCTION: GRACHTEN 0x00432d40
void CBoatControl::UpdateWake()
{
    if (theApp.m_config.GetUnk0x48()) {
        if (DotOf((const MEVector3&) Negated(AxisZOf(m_matrix)), m_unk0x94) / m_unk0x124 < 0.2 ||
            m_matrix.m_unk0x00[5] <= 0.0f) {
#pragma inline_depth(0)
            if (m_wake[0].m_ptr) {
                ((CMissileTrail*) m_wake[0].m_ptr)->Start();
                if (m_wake[0].m_ptr != NULL) {
                    ((MERefPtr<MEReferencable>*) &m_wake[0])->Clear();
                    m_wake[0].m_ptr = NULL;
                    ((CRefHolder*) &m_wake[0])->AddRefHolder();
                }
            }
            if (m_wake[1].m_ptr) {
                ((CMissileTrail*) m_wake[1].m_ptr)->Start();
                if (m_wake[1].m_ptr != NULL) {
                    ((MERefPtr<MEReferencable>*) &m_wake[1])->Clear();
                    m_wake[1].m_ptr = NULL;
                    ((CRefHolder*) &m_wake[1])->AddRefHolder();
                }
            }
#pragma inline_depth()
            return;
        }
        CThreeDwords stern = SternPosition(m_matrix, m_unk0x134); // name guessed
        if (stern.m_unk0x04 < 1.0f) {
            MEVector3 drift( // name guessed
                AxisXOf(m_matrix).m_unk0x00 * 10.0f, 0.0f, AxisXOf(m_matrix).m_unk0x08 * 10.0f
            );
#pragma inline_depth(0)
            if (m_wake[0].m_ptr == NULL) {
                MEControl* trail = new CMissileTrail(); // name guessed
                if (m_wake[0].m_ptr != trail) {
                    ((MERefPtr<MEReferencable>*) &m_wake[0])->Clear();
                    m_wake[0].m_ptr = trail;
                    ((CRefHolder*) &m_wake[0])->AddRefHolder();
                }
#pragma inline_depth()
                g_world->AddChild(m_wake[0]);
            }
            ((CMissileTrail*) (MEControl*) m_wake[0])->FUN_0044c040((const MEVector3&) stern);
            m_wake[0]->m_unk0x94 = drift;
#pragma inline_depth(0)
            if (m_wake[1].m_ptr == NULL) {
                MEControl* trail = new CMissileTrail(); // name guessed
                if (m_wake[1].m_ptr != trail) {
                    if (m_wake[1].m_ptr) {
                        m_wake[1].m_ptr->ReleaseCount();
                        m_wake[1].m_ptr = NULL;
                    }
                    m_wake[1].m_ptr = trail;
                    ((CRefHolder*) &m_wake[1])->AddRefHolder();
                }
                g_world->AddChild(m_wake[1].m_ptr);
            }
            ((CMissileTrail*) m_wake[1].m_ptr)->FUN_0044c040((const MEVector3&) stern);
#pragma inline_depth()
            m_wake[1].m_ptr->m_unk0x94 = MEVector3(-drift.m_x, 0.0f, -drift.m_z);
        }
        else {
#pragma inline_depth(0)
            if (m_wake[0].m_ptr) {
                ((CMissileTrail*) m_wake[0].m_ptr)->Start();
                if (m_wake[0].m_ptr) {
                    m_wake[0].m_ptr->ReleaseCount();
                    m_wake[0].m_ptr = NULL;
                }
            }
            if (m_wake[1].m_ptr) {
                ((CMissileTrail*) m_wake[1].m_ptr)->Start();
#pragma inline_depth()
                m_wake[1].Clear();
            }
        }
    }
}

// The exe has an out-of-line copy of std::list<CBoatControlAnim>'s
// destructor (0x00433100) that nothing calls; this build emits it as well.
// The boat's destructor (0x004311c0) walks the list with the iterator's
// out-of-line post-increment (0x00433230), which this unused call keeps the
// build emitting. name guessed
#pragma inline_depth(0)
void FUN_anims_iterator_holder(std::list<CBoatControlAnim>& p_list) // name guessed
{
    std::list<CBoatControlAnim>::iterator it = p_list.begin();
    it++;
}
#pragma inline_depth()

// FUNCTION: GRACHTEN 0x00433360
void WriteVector(CGameInfoParams& p_params, const MEVector3* p_vector) // name guessed
{
    WriteParamValue(p_params, p_vector->m_x);
    WriteParamValue(p_params, p_vector->m_y);
    WriteParamValue(p_params, p_vector->m_z);
}



// The boat's constructor (0x00430be0) inlines the m_anims list constructor,
// which calls std::list<CBoatControlAnim>::_Buynode (0x004331c0) out of line
// for the sentinel node, with both default arguments pushed as zero. Nothing
// in the decompiled code calls it yet; this unused call keeps the build
// emitting that copy. The derived class is only there so the protected member
// can be named. names guessed
struct CBoatAnimListHolder : std::list<CBoatControlAnim> { // name guessed
    void KeepNode(); // name guessed
};

#pragma inline_depth(0)
void CBoatAnimListHolder::KeepNode() // name guessed
{
    _Buynode();
}
#pragma inline_depth()
