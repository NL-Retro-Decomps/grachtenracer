#include "leveleditor.h"
#include <afxdlgs.h> // CColorDialog

#include "engine/audio/meaudio.h"
#include "engine/me3dapi.h"
#include "engine/melight.h"
#include "engine/memath.h"
#include "engine/meinput.h"
#include "engine/meutil.h"
#include "engine/metextureinfo.h"
#include "appfile.h"
#include "game.h"
#include "gameinfo.h" // GetModulePath
#include "grachtenapp.h"
#include "mainwindow.h"
#include "objectlist.h"
#include "level.h" // CLevel, for the VTable0x28 FUN_0042ad20 calls
#include "waterarea.h" // the waypoints FindWater picks through
#include "watercontrol.h" // the water LoadScenery makes
#include "unknowns.h" // CRefHolder
#include "ingameinfocontrol.h"
#include "aicontroller.h" // CUserController
#include "boatcamera.h"
#include "boatcontrol.h"
#include "canalbounds.h" // CCanalBounds, for the FindNode FUN_0042ab20 uses
#include "gameconfig.h"
#include "library/newxstringerase.h"

extern char g_unk0x520028[]; // game/module.cpp
extern const float g_waypointMargin; // game/waterarea.cpp, name guessed

DECOMP_SIZE_ASSERT(CEditorPick, 0x24)

// The level editor's file names and file-dialog filters. The exe builds
// these at start-up and registers the CString destructor with _atexit
// (thunks 0x00423ae0 up to 0x00423de0). Every name here is a guess.

// GLOBAL: GRACHTEN 0x00520a7c
static CString g_mediaLocations = "\\Media\\Locations"; // name guessed

// GLOBAL: GRACHTEN 0x00520a78
static CString g_levelFileName = "level.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a74
static CString g_boundsFileName = "bounds.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a70
static CString g_boundsTxtFileName = "bounds.txt"; // name guessed

// GLOBAL: GRACHTEN 0x00520a6c
static CString g_waterLowFileName = "water_low.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a68
static CString g_waterMediumFileName = "water_medium.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a64
static CString g_waterHighFileName = "water_high.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a60
static CString g_sceneryFileName = "scenery.iff"; // name guessed

// GLOBAL: GRACHTEN 0x00520a5c
static CString g_sceneryFilter = "Scenery files (scenery.iff)|scenery.iff|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a58
static CString g_stagesDir = "Stages\\"; // name guessed

// GLOBAL: GRACHTEN 0x00520a54
static CString g_stageFilter = "Stage files (stage.iff)|stage.iff|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a50
static CString g_mediaBoats = "\\Media\\Boats"; // name guessed

// GLOBAL: GRACHTEN 0x00520a4c
static CString g_boatFilter = "Boat files (*.bct)|*.bct|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a48
static CString g_bitmapFilter = "Bitmap files (*.bmp)|*.bmp|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a44
static CString g_meoFilter = "MEO files (*.meo)|*.meo|WAV files (*.wav)|*.wav|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a40
static CString g_mesFilter = "MES files (*.mes)|*.mes|All Files (*.*)|*.*||"; // name guessed

// GLOBAL: GRACHTEN 0x00520a3c
static CString g_editorSoundFile = "Media\\Editor\\Sound.meo"; // name guessed

// 98.11%: as in the destructor, the original passes MERefPtr::Clear to the
// array helper (its linker folded ~MERefPtr into it), and the vtable at
// 0x004ece9c is not annotated yet because most of its slots are not declared.
// FUNCTION: GRACHTEN 0x00423df0
CLevelEditor::CLevelEditor() :
    m_unk0x18(2), m_unk0x1c(250), m_unk0x24(2), m_unk0x28(-1), m_unk0x2c(-1), m_unk0x30(-1), m_unk0x34(false),
    m_unk0x35(false), m_unk0x38(GetModulePath() + g_mediaLocations), m_unk0x40(GetModulePath() + g_mediaLocations),
    m_unk0x48(GetModulePath() + "\\Media\\Locations\\"), m_unk0x4c(GetModulePath() + "\\Media\\Locations\\"),
    m_unk0x54(0.0f), m_unk0x58(false), m_unk0x5c(0), m_unk0x60(0), m_unk0x64(0), m_unk0x68(0), m_unk0x6c(0)
{
}

// Every message box in this file reads the text and then the window before
// it calls GetEditorTitle, the order of an inline function's arguments.
// name guessed
inline bool AskYesNo(CWnd* p_window, const char* p_text)
{
    return p_window->MessageBox(p_text, GetEditorTitle(), MB_YESNO | MB_ICONQUESTION) == IDYES;
}

// FUNCTION: GRACHTEN 0x00423f70
bool CLevelEditor::VTable0x08()
{
    CString text("Quit this excellent editor?"); // name guessed
    g_game->SetPaused(true);
    g_unk0x5226d4->VTable0x0c(false);
    g_unk0x522e6c->VTable0x44(true);
    bool quit = AskYesNo(theApp.m_pMainWnd, text); // name guessed
    g_unk0x522e6c->VTable0x44(false);
    g_unk0x5226d4->VTable0x0c(true);
    g_game->SetPaused(false);
    m_unk0x1c = 250;
    return quit;
}

// Only the editor makes the free camera, and it inlines the constructor.
inline MEStrafingCamera::MEStrafingCamera() : MECameraControl(NULL), m_yaw(0.0f), m_pitch(0.0f), m_unk0xb4(0.0f)
{
}

// The level the object list holds. name guessed
static inline CItemListSource*& LevelSource()
{
    return g_objectList.m_unk0x04;
}

// Entering the editor: a new world with the free camera, the boat camera
// and the pointer, the waypoint and start markers' models, and an empty stage.
// names guessed
// LevelSource is one more site for VC6's inline budget, so the waypoint model's
// first assignment calls ReleaseCount as the exe does (once per line it
// overspent the second). LoadScenery (0x00429040) and the CItemListSource constructor below
// are stubs; claiming their addresses pairs those two calls with the original.
// FUNCTION: GRACHTEN 0x00424160
void CLevelEditor::VTable0x0c()
{
    g_textureCache.FUN_0046f1a0();
    g_game->SetPaused(true);
    g_objectList.Reset();
    m_unk0x20 = theApp.m_config.GetUnk0x4c();
    theApp.m_config.SetUnk0x4c(2);

    MEWorld* world = new MEWorld(); // name guessed
    if (g_world != world) {
        if (g_world) {
            g_world->ReleaseCount();
        }
        g_world = world;
        if (world) {
            world->AddRef();
        }
    }

    m_unk0x5c = new MEStrafingCamera();
    g_world->AddChild(m_unk0x5c);
    m_unk0x60 = new CBoatCamera();
    g_world->AddChild(m_unk0x60);
    m_unk0x64 = new MEModelControl(METransform(), "Media/Editor/pointer.meo");
    g_world->AddChild(m_unk0x64);

    m_unk0x70 = MEFindModel("Media/Editor/waypoint.meo");
    if (!m_unk0x70) {
        m_unk0x70 = new MEModel("Media/Editor/waypoint.meo");
    }
    for (int i = 0; i < 6; i++) {
        CString name; // name guessed
        name.Format("Media/Editor/start%i.meo", i + 1);
        m_unk0x74[i] = new MEModel(name);
    }

    LoadScenery();
    CItemListSource*& source = LevelSource(); // name guessed
    delete source;
    source = NULL;
    source = new CItemListSource();
    g_game->SetPaused(false);
    MEReadInput();
}

// Leaving the editor: puts the cameras back, offers to save the stage and
// the scenery when they changed, and lets go of everything it made. names
// guessed
// The original calls Suspend, Resume and the stage source's scalar deleting
// destructor (0x004247d0) but inlines AskYesNo, the second Suspend and the
// scenery source's delete. /Ob2 would inline them all; inline_depth(0) around
// single statements keeps those calls. The two camera stores also use other
// registers.
// FUNCTION: GRACHTEN 0x00424580
void CLevelEditor::VTable0x10()
{
    m_unk0x60->VTable0x44(NULL);
    m_unk0x5c->SetUnk0xa4(true);
    m_unk0x60->SetUnk0xa4(false);
    m_unk0x64->SetUnk0x19(true);
    if (m_unk0x6c) {
        m_unk0x6c->SetTarget(m_unk0x5c);
    }
    if (m_unk0x68) {
        m_unk0x68->VTable0x04();
        m_unk0x68 = NULL;
    }

    if (g_objectList.m_unk0x04 && m_unk0x35) {
        bool save; // name guessed
        {
            CString text("Save changes to stage?"); // name guessed
#pragma inline_depth(0)
            Suspend();
#pragma inline_depth()
            save = AskYesNo(theApp.m_pMainWnd, text);
#pragma inline_depth(0)
            Resume();
#pragma inline_depth()
        }
        if (save) {
            SaveStage();
        }
    }
    m_unk0x30 = -1;
    m_unk0x28 = -1;
    m_unk0x2c = -1;
    m_unk0x35 = false;
#pragma inline_depth(0)
    delete g_objectList.m_unk0x04;
#pragma inline_depth()
    g_objectList.m_unk0x04 = NULL;

    if (g_objectList.m_unk0x00 && m_unk0x34) {
        bool save; // name guessed
        {
            CString text("Save changes to scenery?"); // name guessed
            g_game->SetPaused(true);
            g_unk0x5226d4->VTable0x0c(false);
            g_unk0x522e6c->VTable0x44(true);
            save = AskYesNo(theApp.m_pMainWnd, text);
#pragma inline_depth(0)
            Resume();
#pragma inline_depth()
        }
        if (save) {
            SaveScenery();
        }
    }
    delete g_objectList.m_unk0x00;
    g_objectList.m_unk0x00 = NULL;

    for (int i = 0; i < 6; i++) {
        if (m_unk0x74[i]) {
            m_unk0x74[i]->ReleaseCount();
            m_unk0x74[i].m_ptr = NULL;
        }
    }
    if (m_unk0x6c) {
        m_unk0x6c->VTable0x04();
        m_unk0x6c = NULL;
    }
    if (m_unk0x70) {
        m_unk0x70->ReleaseCount();
        m_unk0x70.m_ptr = NULL;
    }
    if (m_unk0x64) {
        m_unk0x64->VTable0x04();
        m_unk0x64 = NULL;
    }
    if (m_unk0x5c) {
        m_unk0x5c->VTable0x04();
        m_unk0x5c = NULL;
    }
    if (m_unk0x60) {
        m_unk0x60->VTable0x04();
        m_unk0x60 = NULL;
    }
    theApp.m_config.SetUnk0x4c(m_unk0x20);
}

// The pick's two CStrings (m_unk0x00, m_unk0x04) are destroyed here.
// FUNCTION: GRACHTEN 0x00427fb0
CEditorPick::~CEditorPick() // name guessed
{
}

// The editor inlines these three matrix column assignments in Draw and PlaceBoat.
// The separate SetAxisX/Y/Z functions still have other callers.
// names guessed
static inline void SetEditorAxis(METransform& p_transform, int p_column, const MEVector3& p_axis)
{
    p_transform.m_unk0x00[p_column] = p_axis.m_x;
    p_transform.m_unk0x00[p_column + 4] = p_axis.m_y;
    p_transform.m_unk0x00[p_column + 8] = p_axis.m_z;
}

// Map a point or direction from the editor plane onto XZ. names guessed
static inline MEVector3 EditorXZ(const MEVector2& p_vector)
{
    return MEVector3(p_vector.m_x, 0.0f, p_vector.m_y);
}

// Clamp the blend between the two selection colors. names guessed
static inline float EditorAmount(float p_fraction)
{
    float t;
    if (0.0f > p_fraction) {
        t = 0.0f;
    }
    else {
        t = p_fraction;
        if (1.0f < p_fraction) {
            return 1.0f;
        }
    }
    return t;
}

// In mode 1 the selected object gets a red or green box based on clearance.
// Mode 2 shows start points and the selected waypoint. names guessed
// FUNCTION: GRACHTEN 0x00428080
void CLevelEditor::Draw()
{
    g_unk0x522e6c->FUN_00479850();
    if (m_unk0x18 == 1) {
        MEControl* selected = m_unk0x50; // name guessed
        if (selected) {
            MEBoundingBox box = selected->VTable0x14(); // name guessed
            box.Update();
            MEColor color = g_colorRed; // name guessed
            float fraction = (m_unk0x54 - 1.5f) / (max(2.0f, box.m_radius) - 1.5f); // name guessed
            color.Lerp(g_colorGreen, EditorAmount(fraction));
            METransform& matrix = selected->m_matrix; // name guessed
            MEVector3 position = matrix.GetTranslation(); // name guessed
            // These three vector constructors are out of line in the box path.
#pragma inline_depth(0)
            MEVector3 offset(-position.m_x, -position.m_y, -position.m_z); // name guessed
            g_unk0x522e6c->VTable0x18(matrix * METransform(offset));
            FUN_0048dd80(
                &MEVector3(box.m_minX, box.m_minY, box.m_minZ),
                &MEVector3(box.m_maxX, box.m_maxY, box.m_maxZ),
                &color
            );
#pragma inline_depth()
        }
    }
    if (m_unk0x18 == 2 && g_objectList.m_unk0x04) {
        for (int i = 0; i < g_objectList.m_unk0x04->m_unk0x08.size(); i++) {
            METransform transform; // name guessed
            const MEVector2& direction = g_objectList.m_unk0x04->m_unk0x08[i].m_unk0x08; // name guessed
            float length = sqrt(direction.LengthSquared()); // name guessed
            MEVector2 axis = direction / length; // name guessed
            SetEditorAxis(transform, 0, MEVector3(-axis.m_y, 0.0f, axis.m_x));
            SetEditorAxis(transform, 1, MEVector3(0.0f, 1.0f, 0.0f));
            SetEditorAxis(transform, 2, EditorXZ(axis));

            const std::vector<CItemListPoint>& points = g_objectList.m_unk0x04->m_unk0x08; // name guessed
            transform = METransform(MEVector3(points[i].m_unk0x00.m_x, 0.0f, points[i].m_unk0x00.m_y)) * transform;
            g_unk0x522e6c->VTable0x18(transform);
            ((MEModel*) m_unk0x74[min(i, 5)].m_ptr)->FUN_00482420();
        }
        if (m_unk0x28 != -1 && m_unk0x70) {
            METransform transform; // name guessed
            const int& index = m_unk0x28; // name guessed
            const MEVector2& direction = g_objectList.m_unk0x04->m_waypoints[index]->m_size; // name guessed
            MEVector2 size; // name guessed
            size.m_x = direction.m_x;
            size.m_y = direction.m_y;
            MEVector2 right = -MEVector2(-size.m_y, size.m_x); // name guessed
            SetEditorAxis(transform, 0, EditorXZ(right));
            SetEditorAxis(transform, 1, MEVector3(0.0f, 1.0f, 0.0f));
            SetEditorAxis(transform, 2, EditorXZ(size));

            float span = g_objectList.m_unk0x04->m_waypoints[index]->m_unk0x10; // name guessed
            span += g_waypointMargin * 2.0f;
            g_unk0x522e6c->VTable0x18(
                METransform(EditorXZ(g_objectList.m_unk0x04->m_waypoints[index]->m_position)) * transform *
                METransform(span, 1.0f, 1.0f)
            );
            ((MEModel*) m_unk0x70.m_ptr)->FUN_00482420();
        }
    }
    g_unk0x522e6c->FUN_00479870();
}

// Draws the editor's on-screen status text: mode banner, FPS, detail level,
// camera position, and mode-specific details (stage lights/fog/laps/selection,
// scenery object info, or test boat speed). The original converts the camera
// x and z to integers via an inline frndint/fistp helper. names guessed
// FUNCTION: GRACHTEN 0x004284b0
void CLevelEditor::DrawInfo()
{
    CString text; // name guessed
    MEColor color(0xff, 0xff, 0, 0xff); // name guessed
    CString fpsText; // name guessed
    if (g_game->m_averageFrameTime != 0) {
        fpsText.Format("   (FPS %.1f)", 1000.0f / (float) g_game->m_averageFrameTime);
    }

    CString detailText = "   (Detail Bug)"; // name guessed
    if (m_unk0x24 == 0) {
        detailText = CString("   (Detail Low)");
    }
    else if (m_unk0x24 == 1) {
        detailText = CString("   (Detail Medium)");
    }
    else if (m_unk0x24 == 2) {
        detailText = CString("   (Detail High)");
    }

    switch (m_unk0x18) {
    case 0:
        g_unk0x522e6c->DrawString(MEVector2(10.0f, 15.0f), "E D I T O R   M O D E   (Test)" + fpsText + detailText, color);
        break;
    case 1:
        g_unk0x522e6c->DrawString(MEVector2(10.0f, 15.0f), "E D I T O R   M O D E   (Scenery)" + fpsText + detailText, color);
        break;
    case 2:
        g_unk0x522e6c->DrawString(MEVector2(10.0f, 15.0f), "E D I T O R   M O D E   (Stage)" + fpsText + detailText, color);
        break;
    }

    MEVector3 camPos; // name guessed
    if (m_unk0x18 == 0 && m_unk0x60) {
        camPos = m_unk0x60->m_matrix.GetTranslation();
    }
    else {
        camPos = m_unk0x5c->m_matrix.GetTranslation();
    }
    text.Format("Camera position: (%d, %d)", (int) camPos.m_x, (int) camPos.m_z);
    g_unk0x522e6c->DrawString(MEVector2(10.0f, 30.0f), text, color);

    color = MEColor(0xff, 0, 0, 0xff);
    int y = 60; // name guessed
    switch (m_unk0x18) {
    case 0:
        if (m_unk0x68) {
            MEVector3 vel = m_unk0x68->m_unk0x94 - MEVector3(0.0f, 0.0f, 0.0f); // name guessed
            text.Format("%.1f km/h", vel.Length() * 3.6f);
            g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
            y += 15;
        }
        break;
    case 1:
        if (m_unk0x50) {
            CItemSourceEntry* entry = g_objectList.m_unk0x00->FindControl(m_unk0x50); // name guessed
            if (entry) {
                CString level = "Bug"; // name guessed
                switch (entry->m_unk0x3c) {
                case 0:
                    level = "Low";
                    break;
                case 1:
                    level = "Medium";
                    break;
                case 2:
                    level = "High";
                    break;
                }
                text.Format("Object detail level: %s", (LPCTSTR) level);
                g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
                y += 15;
                text.Format("Distance to nearest: %f", m_unk0x54);
                g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
                y += 15;
                if (g_objectList.m_unk0x04->FUN_00411d00(m_unk0x50)) {
                    g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), "Object is stage-specific!", color);
                    y += 15;
                }
            }
        }
        break;
    case 2:
        if (g_objectList.m_unk0x04) {
            if (g_objectList.m_unk0x04->m_ambientLight) {
                MELightControl* ambient = g_objectList.m_unk0x04->m_ambientLight; // name guessed
                MEColor lightColor = ambient->m_light ? ambient->m_light->m_color : g_colorWhite; // name guessed
                float intensity = ambient->m_light ? ambient->m_light->m_intensity : 0.0f; // name guessed
                text.Format(
                    "Ambient light (%d %d %d) %.3f",
                    lightColor.m_red,
                    lightColor.m_green,
                    lightColor.m_blue,
                    intensity
                );
                g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
                y += 15;
            }
            if (g_objectList.m_unk0x04->m_directionalLight) {
                MELightControl* directional = g_objectList.m_unk0x04->m_directionalLight; // name guessed
                MEColor lightColor = directional->m_light ? directional->m_light->m_color : g_colorWhite; // name guessed
                float intensity = directional->m_light ? directional->m_light->m_intensity : 0.0f; // name guessed
                text.Format(
                    "Directional light (%d %d %d) %.3f",
                    lightColor.m_red,
                    lightColor.m_green,
                    lightColor.m_blue,
                    intensity
                );
                g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
                y += 15;
            }
            text.Format(
                "Fog (%d %d %d) %.3f -> %.3f",
                g_objectList.m_unk0x04->m_fog.m_color.m_red,
                g_objectList.m_unk0x04->m_fog.m_color.m_green,
                g_objectList.m_unk0x04->m_fog.m_color.m_blue,
                g_objectList.m_unk0x04->m_fog.m_start,
                g_objectList.m_unk0x04->m_fog.m_end
            );
            g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
            y += 15;
            text.Format("Lap count %d", g_objectList.m_unk0x04->m_unk0x04);
            g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
            y += 15;
            if (m_unk0x28 != -1) {
                MEControl* leftControl = g_objectList.m_unk0x04->m_waypoints[m_unk0x28]->m_unk0x1c; // name guessed
                MEControlUnk0x50 leftTree = leftControl->m_unk0x40; // name guessed
                leftTree.TransformTree(leftControl->m_matrix);
                bool leftColliding = g_world->VTable0x30((MERay*) &leftTree, NULL, leftControl); // name guessed

                MEControl* rightControl = g_objectList.m_unk0x04->m_waypoints[m_unk0x28]->m_unk0x20; // name guessed
                MEControlUnk0x50 rightTree = rightControl->m_unk0x40; // name guessed
                rightTree.TransformTree(rightControl->m_matrix);
                bool rightColliding = g_world->VTable0x30((MERay*) &rightTree, NULL, rightControl); // name guessed

                CWaterArea* waypoint = g_objectList.m_unk0x04->m_waypoints[m_unk0x28]; // name guessed
                text.Format(
                    "Waypoint %d (%.3f, %.3f) width %.3f",
                    m_unk0x28 + 1,
                    waypoint->m_position.m_x,
                    waypoint->m_position.m_y,
                    waypoint->m_unk0x10
                );
                g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
                y += 15;
                text.Format(
                    "Left %s - Right %s",
                    leftColliding ? "colliding" : "not colliding",
                    rightColliding ? "colliding" : "not colliding"
                );
                g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
                y += 15;
            }
            else if (m_unk0x2c != -1) {
                text.Format("Pick up type %s", (LPCTSTR) g_objectList.m_unk0x04->m_pickups[m_unk0x2c]->GetName());
                g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
                y += 15;
            }
            else if (m_unk0x30 != -1) {
                text.Format("Start position for boat number %d", m_unk0x30 + 1);
                g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
                y += 15;
            }
        }
        break;
    }

    y += 15;
    if (m_unk0x18 == 1 && m_unk0x50) {
        color = MEColor(0, 0xff, 0, 0xff);
        g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), m_unk0x50->GetName(), color);
        y += 15;
        text.Format(
            "Position %f %f %f",
            m_unk0x50->m_matrix.m_unk0x00[3],
            m_unk0x50->m_matrix.m_unk0x00[7],
            m_unk0x50->m_matrix.m_unk0x00[11]
        );
        g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
        y += 15;
        MEVector3 rotX; // name guessed
        MEVector3 rotY; // name guessed
        MEVector3 rotZ; // name guessed
        m_unk0x50->m_matrix.GetAngles(&rotZ);
        m_unk0x50->m_matrix.GetAngles(&rotY);
        m_unk0x50->m_matrix.GetAngles(&rotX);
        text.Format(
            "Rotation %f %f %f",
            rotX.m_x * (180.0f / 3.1415927f),
            rotY.m_y * (180.0f / 3.1415927f),
            rotZ.m_z * (180.0f / 3.1415927f)
        );
        g_unk0x522e6c->DrawString(MEVector2(10.0f, (float) y), text, color);
    }
}


// File dialogs for scenery, stages and boats. name guessed
static const DWORD g_editorFileFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_FILEMUSTEXIST |
                                       OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;

// The file dialog arguments in the order the original fills them. names guessed
struct CLevelEditorBrowseArgs { // SIZE 0x0c
    const char* m_path;   // 0x00
    const char* m_filter; // 0x04
    CWnd* m_parent;       // 0x08
};
DECOMP_SIZE_ASSERT(CLevelEditorBrowseArgs, 0x0c)

// names guessed
static inline void SetEditorTransform(MEControl* p_control, const METransform& p_matrix)
{
    p_control->m_matrix = p_matrix;
}

// Like AskYesNo, take the window and text before getting the title. names guessed
static inline void WarnWindow(CWnd* p_window, const char* p_text)
{
    p_window->MessageBox(p_text, GetEditorTitle(), MB_ICONEXCLAMATION);
}

// Keep both strings of the warning alive until the editor resumes. names guessed
static inline void WarnEditor(CLevelEditor* p_editor, const CString& p_text)
{
    p_editor->Suspend();
    WarnWindow(theApp.m_pMainWnd, p_text);
#pragma inline_depth(0)
    p_editor->Resume();
#pragma inline_depth()
}

// The editor calls ReleaseCount and clears the same slot after the call.
// names guessed
template <class T>
static inline void ClearEditorRef(MERefPtr<T>& p_ref)
{
    if (p_ref.m_ptr) {
        p_ref.m_ptr->ReleaseCount();
        p_ref.m_ptr = NULL;
    }
}

// The selection, canal bounds and first water control use the shared
// AddRefHolder at 0x00403f20. names guessed
template <class T>
static inline void SetEditorRef(MERefPtr<T>& p_ref, T* p_item)
{
    if (p_ref.m_ptr != p_item) {
        ClearEditorRef(p_ref);
        p_ref.m_ptr = p_item;
        ((CRefHolder*) &p_ref)->AddRefHolder();
    }
}

// The two replacements inline AddRefHolder. names guessed
static inline void SetEditorWater(MERefPtr<CWaterControl>& p_ref, CWaterControl* p_item)
{
    if (p_ref.m_ptr != p_item) {
        ClearEditorRef(p_ref);
        p_ref.m_ptr = p_item;
        p_ref.AddRefHolder();
    }
}

// names guessed
static inline void SetMapRotation(CInGameInfoControl* p_info, bool p_turn)
{
    p_info->m_unk0x199 = p_turn;
}

// names guessed
static inline void ShowRaceInfo(CInGameInfoControl* p_info, bool p_show)
{
    p_info->m_unk0x190 = p_show;
}

// name guessed
static inline void DropWater()
{
    if (g_objectList.m_unk0x00->m_unk0x20.m_ptr) {
        g_objectList.m_unk0x00->m_unk0x20->VTable0x04();
        ClearEditorRef(g_objectList.m_unk0x00->m_unk0x20);
    }
}

void WriteItemSource(CGameInfoParams& p_params, CItemSource* p_source); // 0x0040fe80, in game/iffids/ids_0040db40.cpp

// Writes the scenery to a file. name guessed
inline bool SaveItemSource(const char* p_path, bool p_binary, CItemSource* p_object)
{
    CAppFile file(p_path, p_binary); // name guessed
    if (!file.good()) {
        return false;
    }
    WriteItemSource((CGameInfoParams&) file, p_object);
    return true;
}

void WriteCanalBounds(CGameInfoParams& p_params, CCanalBounds* p_bounds); // 0x0043d5f0, in game/iffids/ids_0043adc0.cpp

// Writes the canal bounds to a file. name guessed
inline bool SaveCanalBounds(const char* p_path, bool p_binary, CCanalBounds* p_bounds)
{
    CAppFile file(p_path, p_binary); // name guessed
    if (!file.good()) {
        return false;
    }
    WriteCanalBounds((CGameInfoParams&) file, p_bounds);
    // The successful write calls the complete destructor at 0x0040a770.
#pragma inline_depth(0)
    return true;
#pragma inline_depth()
}

// Lets the user pick a scenery file, offers to save the stage and the scenery
// that are open when they changed, and loads the new scenery. A scenery
// without canal bounds gets them from the bounds.txt next to it (saved once
// more as bounds.iff), one without water gets the three water files made
// from those bounds. Then the in-game display is made anew. names guessed
#pragma auto_inline(off) // the original's body is too big to inline
// FUNCTION: GRACHTEN 0x00429040
void CLevelEditor::LoadScenery()
{
    Suspend();
    CLevelEditorBrowseArgs args; // name guessed
    args.m_path = m_unk0x3c == g_unk0x520028 ? NULL : (const char*) m_unk0x3c;
    args.m_parent = theApp.m_pMainWnd;
    args.m_filter = g_sceneryFilter;
    CFileDialog dialog(TRUE, ".iff", args.m_path, g_editorFileFlags, args.m_filter, args.m_parent); // name guessed
    CString folder(m_unk0x38); // name guessed
    dialog.m_ofn.lpstrInitialDir = folder;
    if (dialog.DoModal() == IDOK) {
        m_unk0x38 = MEGetFolder(dialog.GetPathName());
        m_unk0x3c = MEGetFileName(dialog.GetPathName());
        SetEditorRef(m_unk0x50, (MEControl*) NULL);
        if (g_objectList.m_unk0x04 && m_unk0x35) {
#pragma inline_depth(0)
            if (Ask("Save changes to stage?")) {
#pragma inline_depth()
                SaveStage();
            }
        }
        m_unk0x35 = false;
        m_unk0x30 = -1;
        m_unk0x28 = -1;
        m_unk0x2c = -1;
        delete g_objectList.m_unk0x04;
        g_objectList.m_unk0x04 = NULL;
        if (g_objectList.m_unk0x00 && m_unk0x34) {
            bool save; // name guessed
            {
                CString text("Save changes to scenery?"); // name guessed
                Suspend();
                save = AskYesNo(theApp.m_pMainWnd, text);
#pragma inline_depth(0)
                Resume();
#pragma inline_depth()
            }
            if (save) {
                SaveScenery();
            }
        }
        delete g_objectList.m_unk0x00;
        g_objectList.m_unk0x00 = NULL;
        m_unk0x34 = false;
        g_objectList.m_unk0x00 = new CItemSource(dialog.GetPathName());
        if (!g_objectList.m_unk0x00->m_unk0x10.m_ptr) {
            if (MEFileExists(m_unk0x38 + g_boundsTxtFileName)) {
                SetEditorRef(g_objectList.m_unk0x00->m_unk0x10, new CCanalBounds);
                if (g_objectList.m_unk0x00->m_unk0x10->LoadText(m_unk0x38 + g_boundsTxtFileName)) {
                    SaveCanalBounds(m_unk0x38 + g_boundsFileName, true, g_objectList.m_unk0x00->m_unk0x10);
                }
            }
            else {
                WarnEditor(this, m_unk0x38 + g_boundsTxtFileName + " does not exist.");
            }
        }
        if (!g_objectList.m_unk0x00->m_unk0x20.m_ptr) {
            SetEditorRef(g_objectList.m_unk0x00->m_unk0x20, new CWaterControl);
            g_objectList.m_unk0x00->m_unk0x20->SetQuality(0);
            g_objectList.m_unk0x00->m_unk0x20->SaveCells(g_objectList.m_unk0x00->m_unk0x10, m_unk0x38 + g_waterLowFileName);
            DropWater();
            SetEditorWater(g_objectList.m_unk0x00->m_unk0x20, new CWaterControl);
            g_objectList.m_unk0x00->m_unk0x20->SetQuality(1);
            g_objectList.m_unk0x00->m_unk0x20->SaveCells(g_objectList.m_unk0x00->m_unk0x10, m_unk0x38 + g_waterMediumFileName);
            DropWater();
            SetEditorWater(g_objectList.m_unk0x00->m_unk0x20, new CWaterControl);
            g_objectList.m_unk0x00->m_unk0x20->SetQuality(2);
            g_objectList.m_unk0x00->m_unk0x20->SaveCells(g_objectList.m_unk0x00->m_unk0x10, m_unk0x38 + g_waterHighFileName);
            g_objectList.m_unk0x00->m_unk0x20->Load(m_unk0x38 + g_waterHighFileName);
        }
        g_objectList.m_unk0x00->FUN_0040eae0();
        if (m_unk0x6c) {
            m_unk0x6c->VTable0x04();
            m_unk0x6c = NULL;
        }
        m_unk0x6c = new CInGameInfoControl;
        g_world->AddChild(m_unk0x6c);
        SetMapRotation(m_unk0x6c, false);
        m_unk0x6c->SetTarget(m_unk0x5c);
        ShowRaceInfo(m_unk0x6c, true);
    }
    Resume();
}
#pragma auto_inline(on)

// Lets the user choose where to save the scenery, with its ambient sounds
// off, and writes it there and once more next to it as .bin, with the file
// in binary. names guessed
#pragma auto_inline(off) // the original's body is too big to inline
// FUNCTION: GRACHTEN 0x00429930
void CLevelEditor::SaveScenery()
{
    if (g_objectList.m_unk0x00 && m_unk0x38 != g_unk0x520028) {
        g_objectList.m_unk0x00->EnableAmbientSounds(false);
        Suspend();
        CLevelEditorBrowseArgs args; // name guessed
        args.m_path = m_unk0x3c == g_unk0x520028 ? NULL : (const char*) m_unk0x3c;
        args.m_parent = theApp.m_pMainWnd;
        args.m_filter = g_sceneryFilter;
        CFileDialog dialog(FALSE, ".iff", args.m_path, g_editorFileFlags, args.m_filter, args.m_parent); // name guessed
        CString folder(m_unk0x38); // name guessed
        dialog.m_ofn.lpstrInitialDir = folder;
        if (dialog.DoModal() == IDOK) {
            m_unk0x38 = MEGetFolder(dialog.GetPathName());
            m_unk0x3c = MEGetFileName(dialog.GetPathName());
            SaveItemSource(dialog.GetPathName(), false, g_objectList.m_unk0x00);
            SaveItemSource(dialog.GetPathName() + ".bin", true, g_objectList.m_unk0x00);
            m_unk0x34 = false;
        }
        Resume();
    }
}
#pragma auto_inline(on)

// Lets the user pick a stage file, offers to save the stage that is open when
// it changed, loads the new one and puts the camera above its first start
// point. names guessed
// FUNCTION: GRACHTEN 0x00429cd0
void CLevelEditor::LoadStage()
{
    Suspend();
    CLevelEditorBrowseArgs args; // name guessed
    args.m_path = m_unk0x44 == g_unk0x520028 ? NULL : (const char*) m_unk0x44;
    args.m_parent = theApp.m_pMainWnd;
    args.m_filter = g_stageFilter;
    CFileDialog dialog(TRUE, ".iff", args.m_path, g_editorFileFlags, args.m_filter, args.m_parent); // name guessed
    CString folder(m_unk0x40); // name guessed
    dialog.m_ofn.lpstrInitialDir = folder;
    if (dialog.DoModal() == IDOK) {
        m_unk0x40 = MEGetFolder(dialog.GetPathName());
        m_unk0x44 = MEGetFileName(dialog.GetPathName());
        if (g_objectList.m_unk0x04 && m_unk0x35) {
            bool save; // name guessed
            {
                CString text("Save changes to stage?"); // name guessed
#pragma inline_depth(0)
                Suspend();
#pragma inline_depth()
                save = AskYesNo(theApp.m_pMainWnd, text);
#pragma inline_depth(0)
                Resume();
#pragma inline_depth()
            }
            if (save) {
                SaveStage();
            }
        }
        m_unk0x35 = false;
        m_unk0x30 = -1;
        m_unk0x28 = -1;
        m_unk0x2c = -1;
#pragma inline_depth(0)
        delete g_objectList.m_unk0x04;
#pragma inline_depth()
        g_objectList.m_unk0x04 = NULL;
        g_objectList.m_unk0x04 = new CItemListSource(dialog.GetPathName());
        m_unk0x35 = false;
        g_objectList.m_unk0x04->FUN_004119e0();
        g_objectList.m_unk0x00->FUN_0040f210();
        if (g_objectList.m_unk0x04->m_unk0x08.size() != 0) {
            SetEditorTransform(m_unk0x5c,
                               METransform(MEVector3(0.0f, 2.0f, 0.0f)) * g_objectList.m_unk0x04->m_unk0x08[0].GetTransform());
        }
    }
    Resume();
}

void WriteItemListSource(CGameInfoParams& p_params, CItemListSource* p_source); // 0x00412700, in game/itemlistsource.cpp

// Writes the stage to a file. name guessed
inline bool SaveItemListSource(const char* p_path, bool p_binary, CItemListSource* p_object)
{
    CAppFile file(p_path, p_binary); // name guessed
    if (!file.good()) {
        return false;
    }
    WriteItemListSource((CGameInfoParams&) file, p_object);
    return true;
}

// Lets the user choose where to save the stage that is open, and writes it
// there and once more next to it as .bin, with the file in binary.
// names guessed
#pragma auto_inline(off) // the original's body is too big to inline
// FUNCTION: GRACHTEN 0x0042a040
void CLevelEditor::SaveStage()
{
    if (g_objectList.m_unk0x04 && m_unk0x38 != g_unk0x520028) {
        Suspend();
        CLevelEditorBrowseArgs args; // name guessed
        args.m_path = m_unk0x44 == g_unk0x520028 ? NULL : (const char*) m_unk0x44;
        args.m_parent = theApp.m_pMainWnd;
        args.m_filter = g_stageFilter;
        CFileDialog dialog(FALSE, ".iff", args.m_path, g_editorFileFlags, args.m_filter, args.m_parent); // name guessed
        CString folder(m_unk0x40); // name guessed
        dialog.m_ofn.lpstrInitialDir = folder;
        if (dialog.DoModal() == IDOK) {
            m_unk0x44 = MEGetFileName(dialog.GetPathName());
            SaveItemListSource(dialog.GetPathName(), false, g_objectList.m_unk0x04);
            SaveItemListSource(dialog.GetPathName() + ".bin", true, g_objectList.m_unk0x04);
            m_unk0x35 = false;
        }
        Resume();
    }
}
#pragma auto_inline(on)

// The distance from the selected object to the nearest other placed
// object, or 10000 when there is none. names guessed
// FUNCTION: GRACHTEN 0x0042a390
void CLevelEditor::UpdateNearestDistance()
{
    m_unk0x54 = 10000.0f;
    MEControl* selected = m_unk0x50; // name guessed
    if (selected) {
        MEVector3 position = selected->m_matrix.GetPosition(); // name guessed
        for (CItemSourceEntry* entry = g_objectList.m_unk0x00->m_unk0x38.begin(); entry != g_objectList.m_unk0x00->m_unk0x38.end(); entry++) {
            MEControl* control = entry->m_unk0x40; // name guessed
            if (control && control != selected) {
                float distance = (control->m_matrix.GetPosition() - position).Length(); // name guessed
                if (distance < m_unk0x54) {
                    m_unk0x54 = distance;
                }
            }
        }
    }
}

// The point of the item list within 1 of the place under the mouse, seen
// from above. names guessed
// FUNCTION: GRACHTEN 0x0042a450
bool CLevelEditor::FindPoint(int* p_index)
{
    CEditorPick pick; // name guessed
    if (FUN_0042ab20(&pick)) {
        MEVector2 point(pick.m_unk0x08.m_x, pick.m_unk0x08.m_z); // name guessed
        for (int i = 0; i < g_objectList.m_unk0x04->m_unk0x08.size(); i++) {
            const MEVector2& other = g_objectList.m_unk0x04->m_unk0x08[i].m_unk0x00; // name guessed
            MEVector2 offset(point.m_x - other.m_x, point.m_y - other.m_y);         // name guessed
            if (offset.Dot(offset) < 1.0f) {
                *p_index = i;
                return true;
            }
        }
    }
    return false;
}

// The first pick-up within one unit of the picked point in the x-z plane.
// The exe builds the position for z, then reads x from the list again.
// names guessed
// FUNCTION: GRACHTEN 0x0042a5a0
bool CLevelEditor::FindPickup(int* p_index)
{
    CEditorPick pick(0);
    if (FUN_0042ab20(&pick)) {
        MEVector2 point(pick.m_unk0x08.m_x, pick.m_unk0x08.m_z);
        for (int i = 0; i < g_objectList.m_unk0x04->m_pickups.size(); i++) {
            const METransform& matrix = g_objectList.m_unk0x04->m_pickups[i]->m_matrix;
#pragma inline_depth(0)
            MEVector3 position(matrix.m_unk0x00[3], matrix.m_unk0x00[7], matrix.m_unk0x00[11]);
#pragma inline_depth()
            MEVector2 other(g_objectList.m_unk0x04->m_pickups[i]->m_matrix.GetPosition().m_x, position.m_z);
            MEVector2 offset(point.m_x - other.m_x, point.m_y - other.m_y);
            if (offset.Dot(offset) < 1.0f) {
                *p_index = i;
                return true;
            }
        }
    }
    return false;
}

// The index of the water area the line through the viewport's centre hits,
// when there is one: the camera's forward ray. names guessed
// x goes to an int in a statement of its own: the original converts it before
// it works out y, where passing both floats converts y first.
// FUNCTION: GRACHTEN 0x0042a730
bool CLevelEditor::FindWater(int* p_index) // name guessed
{
    float x = (g_unk0x522e6c->m_viewport.right + g_unk0x522e6c->m_viewport.left) / 2;
    int screenX = x; // name guessed
    float y = (g_unk0x522e6c->m_viewport.bottom + g_unk0x522e6c->m_viewport.top) / 2;
    MELine line = g_unk0x522e6c->Unproject(screenX, y);
    line.Transform(g_unk0x522e6c->m_unk0x300);
    MEVector3 to = line.m_origin + line.m_direction * 1000.0f;
    MEVector3 from = line.m_origin;
    *p_index = 0;
    for (std::vector<CWaterArea*>::iterator it = g_objectList.m_unk0x04->m_waypoints.begin();
         it != g_objectList.m_unk0x04->m_waypoints.end();
         it++) {
        MEPick pick;
        if ((*it)->Pick(from, to, pick)) {
            return true;
        }
        (*p_index)++;
    }
    return false;
}

// The item whose control the line through the viewport's centre hits, like
// FindWater: p_item points at its control, or at nothing. The reference
// changes through the out-of-line MEReferencable::ReleaseCount. names guessed
// FUNCTION: GRACHTEN 0x0042a910
bool CLevelEditor::FindItem(MERefPtr<MEControl>* p_item) // name guessed
{
    float x = (g_unk0x522e6c->m_viewport.right + g_unk0x522e6c->m_viewport.left) / 2;
    int screenX = x; // name guessed
    float y = (g_unk0x522e6c->m_viewport.bottom + g_unk0x522e6c->m_viewport.top) / 2;
    MELine line = g_unk0x522e6c->Unproject(screenX, y);
    line.Transform(g_unk0x522e6c->m_unk0x300);
    MEVector3 to = line.m_origin + line.m_direction * 1000.0f;
    MEVector3 from = line.m_origin;
    for (std::vector<CItemSourceEntry>::iterator it = g_objectList.m_unk0x00->m_unk0x38.begin();
         it != g_objectList.m_unk0x00->m_unk0x38.end();
         it++) {
        CEditorPick pick(0); // name guessed
        if (it->m_unk0x40.m_ptr && it->m_unk0x40->VTable0x28(from, to, (MEPick&) pick)) {
            if (p_item->m_ptr != it->m_unk0x40.m_ptr) {
                if (p_item->m_ptr) {
                    p_item->m_ptr->ReleaseCount();
                    p_item->m_ptr = NULL;
                }
                p_item->m_ptr = it->m_unk0x40.m_ptr;
                if (p_item->m_ptr) {
                    p_item->m_ptr->AddRef();
                }
            }
            return true;
        }
    }
    if (p_item->m_ptr) {
        p_item->m_ptr->ReleaseCount();
        p_item->m_ptr = NULL;
    }
    return false;
}

// The point where the line through the viewport's centre meets the y=0 plane,
// and the canal bounds node there: fills p_pick's two strings and the point.
// names guessed
// FUNCTION: GRACHTEN 0x0042ab20
bool CLevelEditor::FUN_0042ab20(CEditorPick* p_pick)
{
    if (g_objectList.m_unk0x00 != NULL && g_objectList.m_unk0x00->m_unk0x10 != NULL) {
        float x = (g_unk0x522e6c->m_viewport.right + g_unk0x522e6c->m_viewport.left) / 2;
        int screenX = x; // name guessed
        float y = (g_unk0x522e6c->m_viewport.bottom + g_unk0x522e6c->m_viewport.top) / 2;
        MELine line = g_unk0x522e6c->Unproject(screenX, y);
        line.Transform(g_unk0x522e6c->m_unk0x300);
        MEVector3 point(0.0f, 0.0f, 0.0f); // name guessed
        MEPlane plane(MEVector3(0.0f, 1.0f, 0.0f), 0.0f);
        if (MEIntersectPlane(plane, line, &point)) {
            CCanalBounds* bounds = (CCanalBounds*) g_objectList.m_unk0x00->m_unk0x10; // name guessed
            if (bounds->FindNode(MEVector2(point.m_x, point.m_z)) != NULL) {
                p_pick->m_unk0x00 = g_objectList.m_unk0x00->m_unk0x10->GetName();
                p_pick->m_unk0x04 = g_unk0x520028;
                p_pick->m_unk0x08 = MEVector3(point.m_x, 0.0f, point.m_z);
                p_pick->m_unk0x14 = MEVector3(0.0f, 0.0f, 0.0f);
                p_pick->m_unk0x20 = 0;
                return true;
            }
        }
    }
    return false;
}

// The exe has one call of the out-of-line copy of MEWorldUnk0xb0's
// constructor (0x0042c870), at 0x00427d1f in a level editor function that
// is not decompiled yet. This holder keeps that copy in the build until it
// is; inline_depth(0) stops the call being inlined away here. name guessed
#pragma inline_depth(0)
void FUN_world_fog_holder()
{
    MEWorldUnk0xb0 fog;
    fog.m_mode = 0; // keep it "used"
}
#pragma inline_depth()

// Like GetAxisY, but inlined here as in boatcamera.cpp. name guessed
static inline MEVector3 AxisY(const METransform& p_matrix)
{
    return MEVector3(p_matrix.m_unk0x00[1], p_matrix.m_unk0x00[5], p_matrix.m_unk0x00[9]);
}

// The point under the mouse and the direction it faces: the sectors' pick of
// the line from the viewport centre when p_unk2 asks for it, the point FUN_
// 0042ab20 picks otherwise. The direction is the camera's axis until its
// square is too small, then the other axis; it is scaled to unit length.
// names guessed
#pragma auto_inline(off) // the original's body is too big to inline; keep the callers calling it
// FUNCTION: GRACHTEN 0x0042ad20
bool CLevelEditor::FUN_0042ad20(MEVector3* p_point, MEVector2* p_unk, bool p_unk2)
{
    CEditorPick pick(0); // name guessed
    bool found = false; // name guessed
    if (p_unk2 && g_objectList.m_unk0x00->m_unk0x08 != NULL) {
        int screenX, screenY; // names guessed
        {
            MEVector2 center; // name guessed
            screenX = g_unk0x522e6c->GetViewportCenter(&center)->m_x;
            screenY = g_unk0x522e6c->GetViewportCenter(&center)->m_y;
        }
        MELine line = g_unk0x522e6c->Unproject(screenX, screenY);
        line.Transform(g_unk0x522e6c->m_unk0x300);
        // The exe builds these through the out-of-line copy constructor
        // (0x00419e20) and the vector operators (0x0041f070, 0x00415a20);
        // inline_depth(0) keeps VC6 from inlining them here. See also
        // engine/mevector3.cpp that keeps those copies in the build.
#pragma inline_depth(0)
        MEVector3 from = line.m_origin; // name guessed
        MEVector3 to = line.m_origin + line.m_direction * 1000.0f; // name guessed
#pragma inline_depth()
        // CEditorPick and MEPick have the same layout; the exe gets both from
        found = g_objectList.m_unk0x00->m_unk0x08->VTable0x28(from, to, (MEPick&) pick);
    }
    if (!found) {
        found = FUN_0042ab20(&pick);
    }
    if (found) {
        *p_point = pick.m_unk0x08;
        *p_unk = MEVector2(m_unk0x5c->m_matrix.GetAxisZ().m_x, m_unk0x5c->m_matrix.GetAxisZ().m_z);
        if (MEExponent(p_unk->m_x * p_unk->m_x + p_unk->m_y * p_unk->m_y) <= -15) {
            *p_unk = MEVector2(AxisY(m_unk0x5c->m_matrix).m_x, AxisY(m_unk0x5c->m_matrix).m_z);
        }
        float fLen = sqrt(p_unk->LengthSquared()); // name guessed
        float fScale = 1.0f / fLen; // name guessed
        p_unk->m_x *= fScale;
        p_unk->m_y *= fScale;
        return true;
    }
    return false;
}
#pragma auto_inline(on)

// The point FUN_0042ad20 finds, seen from above. names guessed
// FUNCTION: GRACHTEN 0x0042af80
bool CLevelEditor::PickPointXZ(MEVector2* p_point, MEVector2* p_unk, bool p_unk2)
{
    MEVector3 point(0.0f, 0.0f, 0.0f); // name guessed
    if (FUN_0042ad20(&point, p_unk, p_unk2)) {
        *p_point = MEVector2(point.m_x, point.m_z);
        return true;
    }
    return false;
}

// The point FUN_0042ad20 finds, as a transform turned about the y axis to
// face along the direction it gives. names guessed
// FUNCTION: GRACHTEN 0x0042aff0
bool CLevelEditor::PickTransform(METransform* p_transform, bool p_unk)
{
    MEVector3 point(0.0f, 0.0f, 0.0f);  // name guessed
    MEVector2 direction(0.0f, 0.0f);    // name guessed
    if (FUN_0042ad20(&point, &direction, p_unk)) {
        *p_transform = METransform();
        MEVector3 axis(-direction.m_y, 0.0f, direction.m_x); // name guessed
        p_transform->m_unk0x00[0] = axis.m_x;
        p_transform->m_unk0x00[4] = axis.m_y;
        p_transform->m_unk0x00[8] = axis.m_z;
        p_transform->m_unk0x00[1] = 0.0f;
        p_transform->m_unk0x00[5] = 1.0f;
        p_transform->m_unk0x00[9] = 0.0f;
        axis = MEVector3(-direction.m_x, 0.0f, -direction.m_y);
        p_transform->m_unk0x00[2] = axis.m_x;
        p_transform->m_unk0x00[6] = axis.m_y;
        p_transform->m_unk0x00[10] = axis.m_z;
        p_transform->SetPosition(point);
        return true;
    }
    return false;
}

void WriteBoatControl(CGameInfoParams& p_params, CBoatControl* p_boat); // 0x00431740, in game/iffids/ids_004302d0.cpp

// Writes the boat to a file. name guessed
inline bool SaveBoatControl(const char* p_path, bool p_binary, CBoatControl* p_object)
{
    CAppFile file(p_path, p_binary); // name guessed
    if (!file.good()) {
        return false;
    }
    WriteBoatControl((CGameInfoParams&) file, p_object);
    // As in SaveCanalBounds, call the complete file destructor on success.
#pragma inline_depth(0)
    return true;
#pragma inline_depth()
}

// Lets the user choose a boat file and puts that boat at p_point, facing
// along p_direction, with the user's controller; the cameras follow it. The
// boat is saved next to its file, as .bin. names guessed
// FUNCTION: GRACHTEN 0x0042b0b0
void CLevelEditor::PlaceBoat(const MEVector2* p_point, const MEVector2* p_direction)
{
    m_unk0x60->VTable0x44(NULL);
    m_unk0x5c->SetUnk0xa4(true);
    m_unk0x60->SetUnk0xa4(false);
    m_unk0x64->SetUnk0x19(true);
    if (m_unk0x6c) {
        m_unk0x6c->SetTarget(m_unk0x5c);
    }
    if (m_unk0x68) {
        m_unk0x68->VTable0x04();
        m_unk0x68 = NULL;
    }

    METransform transform; // name guessed
    float length = sqrt(p_direction->LengthSquared()); // name guessed
    MEVector2 direction = *p_direction / length;       // name guessed
    SetEditorAxis(transform, 0, MEVector3(direction.m_y, 0.0f, -direction.m_x));
    SetEditorAxis(transform, 1, MEVector3(0.0f, 1.0f, 0.0f));
    SetEditorAxis(transform, 2, EditorXZ(direction));
    transform.SetPosition(EditorXZ(*p_point));

    Suspend();
    CLevelEditorBrowseArgs args; // name guessed
    args.m_parent = theApp.m_pMainWnd;
    args.m_filter = g_boatFilter;
    CFileDialog dialog(TRUE, ".bct", NULL, g_editorFileFlags, args.m_filter, args.m_parent); // name guessed
    CString folder = GetModulePath() + g_mediaBoats; // name guessed
    dialog.m_ofn.lpstrInitialDir = folder;
    if (dialog.DoModal() == IDOK) {
        m_unk0x68 = new CBoatControl((const char*) dialog.GetPathName(), new CUserController);
        SetEditorTransform(m_unk0x68, transform);
        g_world->AddChild(m_unk0x68);
        SaveBoatControl(dialog.GetPathName() + ".bin", true, (CBoatControl*) m_unk0x68);
        m_unk0x5c->SetUnk0xa4(false);
        m_unk0x60->SetUnk0xa4(true);
        m_unk0x60->VTable0x44(m_unk0x68);
        m_unk0x6c->SetTarget(m_unk0x68);
        m_unk0x64->SetUnk0x19(false);
    }
    Resume();
}

// The same question as VTable0x08 asks, for any text. name guessed
// FUNCTION: GRACHTEN 0x0042b4b0
bool CLevelEditor::Ask(const CString& p_question)
{
    g_game->SetPaused(true);
    g_unk0x5226d4->VTable0x0c(false);
    g_unk0x522e6c->VTable0x44(true);
    bool yes = AskYesNo(theApp.m_pMainWnd, p_question); // name guessed
    g_unk0x522e6c->VTable0x44(false);
    g_unk0x5226d4->VTable0x0c(true);
    g_game->SetPaused(false);
    m_unk0x1c = 250;
    return yes;
}

// Inputs to the colour picker. names guessed
struct CLevelEditorColorArgs { // SIZE 0x08
    CWnd* m_parent;   // 0x00
    MEColor* m_color; // 0x04
};
DECOMP_SIZE_ASSERT(CLevelEditorColorArgs, 0x08)

// Lets the user choose a colour and returns true for OK.
// name guessed
// FUNCTION: GRACHTEN 0x0042b540
bool CLevelEditor::PickColor(MEColor* p_color)
{
    bool picked = false; // name guessed
    g_game->SetPaused(true);
    g_unk0x5226d4->VTable0x0c(false);
    g_unk0x522e6c->VTable0x44(true);
    CLevelEditorColorArgs args; // name guessed
    args.m_parent = theApp.m_pMainWnd;
    args.m_color = p_color;
    CColorDialog dialog(RGB(args.m_color->m_red, args.m_color->m_green, args.m_color->m_blue),
                        CC_FULLOPEN | CC_ANYCOLOR, args.m_parent); // name guessed
    if (dialog.DoModal() == IDOK) {
        COLORREF color = dialog.GetColor(); // name guessed
        p_color->m_red = GetRValue(color);
        p_color->m_green = GetGValue(color);
        p_color->m_blue = GetBValue(color);
        picked = true;
    }
    g_unk0x522e6c->VTable0x44(false);
    g_unk0x5226d4->VTable0x0c(true);
    g_game->SetPaused(false);
    m_unk0x1c = 250;
    return picked;
}

inline CLevelEditorBrowseArgs GetBrowseArgs(CString* p_path, const CString* p_filter, CWnd* p_parent) // name guessed
{
    CLevelEditorBrowseArgs args;
    args.m_parent = p_parent;
    args.m_filter = *p_filter;
    args.m_path = *p_path;
    return args;
}

// Lets the user choose a file to open, starting in the folder of p_path;
// true when the dialog was closed with OK, and p_path is then the chosen
// file. The original reads the dialog's arguments strictly right to left
// (the filter pointer, the main window, then the two strings); building them
// through the helper above reproduces VC6's schedule. names guessed
// FUNCTION: GRACHTEN 0x0042b650
bool CLevelEditor::BrowseFile(CString* p_path, const CString* p_filter)
{
    g_game->SetPaused(true);
    g_unk0x5226d4->VTable0x0c(false);
    g_unk0x522e6c->VTable0x44(true);
    CString folder = MEGetFolder(*p_path); // name guessed
    *p_path = MEGetFileName(*p_path);
    CLevelEditorBrowseArgs args = GetBrowseArgs(p_path, p_filter, theApp.m_pMainWnd); // name guessed
    CFileDialog dialog(TRUE, NULL, args.m_path, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR, args.m_filter, args.m_parent); // name guessed
    dialog.m_ofn.lpstrInitialDir = folder;
    if (dialog.DoModal() == IDOK) {
        *p_path = dialog.GetPathName();
        g_unk0x522e6c->VTable0x44(false);
        g_unk0x5226d4->VTable0x0c(true);
        g_game->SetPaused(false);
        m_unk0x1c = 250;
        return true;
    }
    g_unk0x522e6c->VTable0x44(false);
    g_unk0x5226d4->VTable0x0c(true);
    g_game->SetPaused(false);
    m_unk0x1c = 250;
    return false;
}

// FUNCTION: GRACHTEN 0x0042b860
void CLevelEditor::Suspend() // name guessed
{
    g_game->SetPaused(true);
    g_unk0x5226d4->VTable0x0c(false);
    g_unk0x522e6c->VTable0x44(true);
}

// FUNCTION: GRACHTEN 0x0042b890
void CLevelEditor::Resume() // name guessed
{
    g_unk0x522e6c->VTable0x44(false);
    g_unk0x5226d4->VTable0x0c(true);
    g_game->SetPaused(false);
    m_unk0x1c = 250;
}

// The caption of the editor's message boxes: one of these jokes at random.
// FUNCTION: GRACHTEN 0x0042b8d0
const char* GetEditorTitle() // name guessed
{
    const char* titles[] = { // name guessed
        "29A, the hexadecimal of the Beast.",
        "A bug in the code is worth two in the documentation.",
        "A)bort, R)etry or S)elf-destruct?",
        "A)bort, R)etry, I)nfluence with large hammer.",
        "APATHY ERROR:  Don't bother striking any key.",
        "Artificial Intelligence: Making computers behave like they do in the movies.",
        "Beware of programmers who carry screwdrivers.",
        "God is REAL, unless explicitly declared INTEGER.",
        "How do I set my laser printer on stun?",
        "I just found the last bug.",
        "If it was easy, the hardware people would take care of it.",
        "It works better when you turn the brightness up.",
        "f u cn rd ths, u cn gt a gd jb n cmptr prgmmng",
        "Feet smell? Nose runs? Hey, you're upside down!",
        "Goalie for the dart team.",
        "Twisted mind? No, just bent in several strategic places.",
        "Nothing is so smiple that it can't be screwed up",
        "How complicated can it be? A loop's a loop isn't it?",
        "Black holes are where God divided by zero.",
        "Vote anarchist",
        "I'm a Lumberjack and I'm Okay...",
        "I can see clearly now, the brain is gone...",
        "Perhaps a sedative?",
        "May fortune favor the foolish.",
        "What you get when you don't get what you want.",
        "#define struct union /* great space saver */",
        "It'll be in v1.2....I promise!",
        "(c) 2000 Elmer Fudd.  All wights weserwved. Hehehehe.",
        NULL
    };
    int count = 1; // name guessed
    while (titles[count]) {
        count++;
    }
    return titles[MERandom(count)];
}

// The larger of two floats, by value. The exe keeps it out of line among
// this file's copies; see the holder at the end. name guessed
// FUNCTION: GRACHTEN 0x0042c5b0
inline float EditorMax(float p_a, float p_b)
{
    return p_a > p_b ? p_a : p_b;
}

// The compiler's out-of-line std::_Rotate over four-byte elements; the level
// editor's slot 0x14 (0x004247f0) calls it. The loop is the rotate algorithm
// from the toolchain's <algorithm>, with the unused iterator arguments gone.
// name guessed
// FUNCTION: GRACHTEN 0x0042c6a0
void FUN_0042c6a0(int* p_first, int* p_middle, int* p_last)
{
    int distance = p_middle - p_first;
    int count = p_last - p_first;
    for (int i = distance; i != 0; )
    {
        int remainder = count % i;
        count = i, i = remainder;
    }
    if (count < p_last - p_first)
        for (; 0 < count; --count)
        {
            int* element = p_first + count;
            int* dest = element;
            int value = *element;
            int* source = dest + distance == p_last ? p_first : dest + distance;
            while (source != element)
            {
                *dest = *source;
                dest = source;
                source = distance < p_last - source ? source + distance
                    : p_first + (distance - (p_last - source));
            }
            *dest = value;
        }
}

// The exe keeps one out-of-line copy of this getter of the audio manager
// global; this file's camera code calls it three times. name guessed
// FUNCTION: GRACHTEN 0x0042c9b0
MEAudioManager* GetAudioManager() // name guessed
{
    return g_audioManager;
}

// The editor's slot 0x14 (0x004247f0, not decompiled yet) calls this
// vector's erase out of line. The element type is not known: the code is the
// same for any MERefPtr. name guessed
#pragma inline_depth(0)
void FUN_editor_erase_holder(std::vector<MERefPtr<MEReferencable> >& p_list) // name guessed
{
    p_list.erase(p_list.begin());
}
#pragma inline_depth()

// The editor's slot 0x14 (0x004247f0) calls EditorMax, these constructors
// and the start point vector's count insert (0x004271d5 and 0x00427438)
// out of line. Keep them here until that slot is decompiled. names guessed
static float (*g_editorMax)(float, float) = &EditorMax;

#pragma inline_depth(0)
void FUN_editor_helpers_holder(MESize2* p_size, MERefPtr<MEReferencable>* p_ref, MEReferencable* p_object,
                               CItemListPoint* p_point, std::vector<CItemListPoint>& p_points) // name guessed
{
    g_editorMax(0.0f, 1.0f);
    new (p_size) MESize2();
    new (p_point) CItemListPoint();
    p_points.insert(p_points.end(), 1, *p_point);
    new (p_ref) MERefPtr<MEReferencable>(p_object);
}
#pragma inline_depth()

// The editor's slot 0x14 (0x004247f0) cuts a string with substr and adds
// to one with append(const char*, size_type), both out of line. Keep them
// here until that slot is decompiled. names guessed
#pragma inline_depth(0)
void FUN_editor_string_holder(std::string& p_text, const char* p_more) // name guessed
{
    p_text.append(p_more, 1);
    p_text = p_text.substr(0, 1);
}
#pragma inline_depth()

// TEMPLATE: GRACHTEN 0x0042b9f0
// ?substr@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBE?AV12@II@Z

// TEMPLATE: GRACHTEN 0x0042bf50
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z
