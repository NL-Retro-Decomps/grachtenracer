/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// The port's tests. They use a small game folder of our own in tests/game, not
// the files of the game.

#include <math.h>
#include <stdio.h>

#include "clock.h"
#include "engine/mecontrol.h"
#include "engine/memath.h"
#include "engine/meround.h"
#include "engine/mevertexbuffer.h"
#include "files.h"
#include "game/appfile.h"
#include "game/bridgebounds.h"
#include "game/game.h"
#include "game/gameinfo.h"
#include "game/grachtenapp.h"
#include "game/moviemodule.h"
#include "mesdlaudio.h"
#include "mesdlinput.h"
#include "mesdljoystick.h"
#include "mixer.h"
#include "movie.h"
#include "settings.h"

// game/meiffid.cpp and game/iffids.cpp
bool SaveProfiles(const char* p_path, bool p_binary, std::vector<CProfile>* p_list);
void ReadProfileEntry(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CProfile& p_entry);
void WriteHighScores(MEIFFOStream* p_writer, CHighScores* p_list);
void ReadHighScores(MEIFFReader& p_reader, MEIFFReadChunk& p_chunk, CHighScores* p_list);

static int g_failures;

#define CHECK(p_condition) \
    do { \
        if (!(p_condition)) { \
            printf("%s:%d: %s\n", __FILE__, __LINE__, #p_condition); \
            g_failures++; \
        } \
    } while (0)

static void TestString()
{
    CString text("Grachten");
    CString copy(text);
    copy += ' ';
    copy += "Racer";
    CHECK(sizeof(CString) == sizeof(char*));
    CHECK(text == "Grachten");
    CHECK(copy == "Grachten Racer" && copy.GetLength() == 14);
    CHECK(copy.Left(8) == text && copy.Right(5) == "Racer" && copy.Mid(9, 99) == "Racer");
    CHECK(copy.Left(-1) == "" && copy.Right(99) == copy);
    CHECK(copy.Find("Racer") == 9 && copy.Find("racer") == -1);
    CHECK(copy.Find('R') == 9 && copy.Find('x') == -1);
    CHECK(copy.CompareNoCase("GRACHTEN racer") == 0 && copy.CompareNoCase("Grachten") > 0);
    CHECK(copy.Delete(8, 1) == 13 && copy == "GrachtenRacer");
    copy += copy;
    CHECK(copy == "GrachtenRacerGrachtenRacer");
    copy = (const char*) copy + 13;
    CHECK(copy == "GrachtenRacer");
    text.Format("%d. %s", 2, "Amstel");
    CHECK(text == "2. Amstel" && text.GetLength() == 9);
    CHECK(text.Replace('2', '3') == 1 && text[0] == '3');
    CString quotes("a\"b\"");
    CHECK(quotes.Replace("\"", "\\\"") == 2 && quotes == "a\\\"b\\\"");
    text.MakeUpper();
    CHECK(text == "3. AMSTEL");
    strcpy(text.GetBufferSetLength(20), "short");
    text.ReleaseBuffer();
    CHECK(text.GetLength() == 5);
    CHECK("a" + CString("b") + "c" + 'd' == "abcd");
    CHECK(CString((const char*) NULL).IsEmpty());
}

// src/ has a check of the size of every class; port/src/decomp.h turns them off,
// as today's maps and streams have other sizes. The code reads and copies these
// as plain memory, so they have to be what they were.
static void TestSizes()
{
    CHECK(sizeof(void*) == 4);
    CHECK(sizeof(MEColor) == 0x04);
    CHECK(sizeof(MEVector2) == 0x08);
    CHECK(sizeof(MEVector3) == 0x0c);
    CHECK(sizeof(METransform) == 0x30);
    CHECK(sizeof(MEVertex) == 0x24);
    CHECK(sizeof(MEFace) == 0x30);
    CHECK(sizeof(MEBoundingBox) == 0x28);
    CHECK(sizeof(std::vector<int>) == 0x10);
    CHECK(sizeof(MERefPtr<MEReferencable>) == 0x04);
}

struct Counted {
    static int s_count;
    CString m_text;
    Counted(const char* p_text = "") : m_text(p_text) { s_count++; }
    Counted(const Counted& p_other) : m_text(p_other.m_text) { s_count++; }
    ~Counted() { s_count--; }
};
int Counted::s_count;

// The containers of compat/vc6.h.
static void TestContainers()
{
    {
        std::vector<Counted> list;
        CHECK(list.empty() && list.size() == 0 && list.begin() == list.end());
        for (int i = 0; i < 20; i++) {
            CString text;
            text.Format("%d", i);
            list.push_back(Counted(text));
        }
        CHECK(list.size() == 20 && Counted::s_count == 20 && list[13].m_text == "13");
        list.erase(list.begin() + 13);
        CHECK(list.size() == 19 && Counted::s_count == 19 && list[13].m_text == "14");
        // An element of the list itself, while the list moves to a larger place.
        for (int j = 0; j < 50; j++) {
            list.insert(list.begin(), list[18]);
        }
        CHECK(list.size() == 69 && Counted::s_count == 69);
        std::vector<Counted> copy(list);
        copy = list;
        copy.erase(copy.begin() + 1, copy.end());
        CHECK(copy.size() == 1 && Counted::s_count == 70);
        copy.clear();
        CHECK(copy.empty() && Counted::s_count == 69);
        copy.insert(copy.end(), 3, Counted("x"));
        CHECK(copy.size() == 3 && copy[2].m_text == "x");
    }
    CHECK(Counted::s_count == 0);

    std::map<CString, int> names;
    names["b"] = 2;
    names["a"] = 1;
    CHECK(names.size() == 2 && names.find("a")->second == 1 && names.find("c") == names.end());
    CHECK(!names.insert(std::pair<CString, int>("a", 9)).second && names["a"] == 1);
}

static void TestRounding()
{
    // To the nearest one, and to the even one from halfway, as the 387 does.
    CHECK(MERound(2.4f) == 2 && MERound(2.6f) == 3 && MERound(-2.6f) == -3);
    CHECK(MERound(0.5f) == 0 && MERound(1.5f) == 2 && MERound(2.5f) == 2 && MERound(-1.5f) == -2);
}

static void TestBinaryFile()
{
    bool thrown = false;
    TRY {
        CFile file("C:\\Media\\nothing.bin", CFile::modeRead);
    }
    CATCH (CFileException, e) {
        thrown = true;
    }
    END_CATCH
    CHECK(thrown);

    CFile file("C:\\MEDIA\\GAMEINFO.IFF", CFile::modeRead);
    char text[4];
    CHECK(file.GetLength() > 4 && file.Read(text, 4) == 4 && memcmp(text, "FORM", 4) == 0);
    CHECK(file.Seek(1, CFile::begin) == 1 && file.Read(text, 3) == 3 && memcmp(text, "ORM", 3) == 0);
    CHECK(file.Seek(0, CFile::end) == (LONG) file.GetLength() && file.Read(text, 4) == 0);
}

static void TestFiles()
{
    CHECK(!PortFindFile("C:\\MEDIA\\GAMEINFO.IFF").empty());
    CHECK(!PortFindFile("media/GameInfo.iff").empty());
    CHECK(PortFindFile("C:\\MEDIA\\NOTHING.IFF").empty());
    CHECK(PortFindFile("..\\tests.cpp").empty());
    CHECK(PortOpenFile("C:\\MEDIA\\NOTHING.IFF", "rb") == NULL);
}

static void TestBridges()
{
    CBridgeBounds* bridges = new CBridgeBounds;
    CHECK(!bridges->Load("C:\\MEDIA\\NOTHING.TXT"));
    CHECK(bridges->Load("C:\\MEDIA\\BRIDGE.TXT"));
    CHECK(bridges->m_spans.size() == 2);
    if (bridges->m_spans.size() == 2) {
        // Sorted from left to right, the other way round from the file.
        CHECK(bridges->m_spans[0].m_min.m_x == -30.0f && bridges->m_spans[0].m_height == 4.0f);
        CHECK(bridges->m_spans[1].m_max.m_x == 1.0f && bridges->m_spans[1].m_edges.size() == 4);
    }
    delete bridges;
}

static void TestGameInfo()
{
    CGameInfo* info = GetGameInfo();
    CHECK(info->m_ok);
    CHECK(info->GetCharacters().size() == 2 && info->GetChampionships().size() == 2);
    if (info->GetCharacters().size() != 2 || info->GetChampionships().size() != 2) {
        return;
    }
    CCharacterInfo* character = info->GetFirstCharacter();
    CHECK(character->m_name == "Tester \"One\"");
    CHECK(character->m_description2 == "second line" && character->m_description3 == "");
    CHECK(character->m_speed == 0 && character->m_acceleration == 1 && character->m_steering == 2);
    CHECK(character->m_boatFile == "Media\\Boats\\Test\\settings.bct");
    CHECK(character->m_transform.GetPosition().m_x == 1.5f && character->m_transform.GetPosition().m_z == -2.25f);
    CHECK(character->m_characterTransform.GetPosition().m_y == 5.0f);

    CChampionshipInfo* championship = info->GetFirstChampionship();
    CHECK(championship->m_info.m_name == "Test Cup" && championship->GetTracks().size() == 2);
    CHECK(info->GetFirstTrack()->m_stageFile == "media\\city\\1\\stage.iff");
    CHECK(info->GetFirstTrack()->m_ok && !championship->GetTracks()[1]->m_ok);
    CHECK(championship->GetCharacters().size() == 2 && championship->GetCharacters()[1] == character);
    CHECK(info->IsCharacterUnlocked(character) && !championship->IsCharacterUnlocked(character));
    CHECK(info->FindChampionshipByName("Empty Cup") == 1 && info->FindChampionshipByName("No Cup") == -1);
    CHECK(info->FindChampionship(championship) == 0);
    CHECK(info->m_sightseeing.GetTracks().size() == 1 && info->m_easterEggs.m_info.m_name == "Hidden");
    DeleteGameInfo();
}

// Writes a file with every kind of value and reads it back.
static void TestWriting(bool p_binary)
{
    const char* path = "\\Media\\written.iff";
    const MEIffID group = 0x54534554; // TEST
    const MEIffID values = 0x534c4156; // VALS
    const GUID guid = {0x12345678, 0x9abc, 0xdef0, {1, 2, 3, 4, 5, 6, 7, 255}};
    {
        MEIFFOStream writer(path, p_binary);
        CHECK(writer.good());
        CHECK(!writer.IsLinked(&writer) && writer.GetLinkId(&writer) == 1 && writer.IsLinked(&writer));
        CHECK(writer.GetLinkId(&writer) == 1 && writer.GetLinkId(&g_failures) == 2 && writer.GetLinkId(NULL) == 0);
        MEIFFWriteChunk root(writer, group, true);
        for (int i = 0; i < 2; i++) {
            MEIFFWriteChunk chunk(writer, values, false);
            WriteIffInt(writer, -5 - i);
            WriteIffFloat(writer, 0.25f);
            WriteIffString(writer, "a \"quoted\" text");
            WriteIffByte(writer, 200);
            WriteIffULong(writer, 4000000000ul);
            WriteIffGuid(writer, guid);
            WriteIffBool(writer, true);
            chunk.End();
        }
        root.End();
    }
    {
        MEIFFReader reader(path);
        CHECK(reader.m_ok && (reader.m_binary != 0) == p_binary);
        MEIFFReadChunk root(reader);
        CHECK(root.m_isGroup && root.m_id.m_id == group.m_id && root.m_id.GetText() == "TEST");
        int count = 0;
        while (count < 3 && root.NextChunk()) {
            MEIFFReadChunk chunk(reader);
            long number = 0;
            float fraction = 0.0f;
            CString text;
            unsigned char byte = 0;
            unsigned long large = 0;
            GUID id = {};
            bool flag = false;
            ReadIffInt(reader, &number);
            ReadIffFloat(reader, &fraction);
            ReadIffString(reader, text);
            ReadIffByte(reader, &byte);
            ReadIffULong(reader, &large);
            ReadIffGuid(reader, &id);
            ReadIffBool(reader, &flag);
            chunk.Close();
            CHECK(chunk.m_id.m_id == values.m_id && !chunk.m_isGroup);
            CHECK(number == -5 - count && fraction == 0.25f && text == "a \"quoted\" text");
            CHECK(byte == 200 && large == 4000000000ul && memcmp(&id, &guid, sizeof(id)) == 0 && flag);
            count++;
        }
        CHECK(count == 2);
        root.Close();
    }
    CHECK(remove(PortFindFile(path).c_str()) == 0);
}

static void TestTransform()
{
    METransform transform(MEVector3(0.3f, -1.2f, 2.0f), MEVector3(4.0f, 5.0f, 6.0f));
    METransform inverse = transform;
    CHECK(inverse.Invert());
    METransform one = transform * inverse;
    for (int i = 0; i < 12; i++) {
        CHECK(fabs(one.m_values[i] - (i % 5 == 0 ? 1.0f : 0.0f)) < 0.0001f);
    }
}

static void TestKeyboard()
{
    MESDLKeyboard* keyboard = new MESDLKeyboard; // becomes g_keyboard
    CHECK(g_keyboard == keyboard);
    CHECK(MEGetVirtualKey(SDLK_Z) == 'Z' && MEGetVirtualKey(SDLK_F12) == VK_F1 + 11);
    CHECK(MEGetVirtualKey(SDLK_KP_9) == VK_NUMPAD0 + 9 && MEGetVirtualKey(SDLK_MUTE) == 0);

    keyboard->HandleKey(SDLK_LEFT, true);
    keyboard->Read();
    CHECK(keyboard->m_keysHeld[VK_LEFT] && keyboard->IsKeyDown(VK_LEFT) && keyboard->m_x < 0.0f);

    // A key that went down and up between two reads still counts as pressed, once.
    keyboard->HandleKey(SDLK_LEFT, false);
    keyboard->HandleKey(SDLK_SPACE, true);
    keyboard->HandleKey(SDLK_SPACE, false);
    keyboard->Read();
    CHECK(!keyboard->m_keysHeld[VK_LEFT] && keyboard->m_x == 0.0f);
    CHECK(!keyboard->m_keysHeld[VK_SPACE] && keyboard->IsKeyDown(VK_SPACE));
    keyboard->Read();
    CHECK(!keyboard->IsKeyDown(VK_SPACE));
    delete keyboard;
    CHECK(g_keyboard == NULL);
}

static void PassEvents()
{
    SDL_Event event;
    SDL_UpdateJoysticks();
    while (SDL_PollEvent(&event)) {
        MEHandleSDLEvent(event);
    }
}

static SDL_Joystick* PlugIn(SDL_JoystickType p_type)
{
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = p_type;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    desc.name = "Test";
    SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
    SDL_Joystick* joystick = SDL_OpenJoystick(id);
    CHECK(joystick != NULL);
    // A trigger that isn't pressed is at the lowest value.
    SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
    SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
    PassEvents();
    return joystick;
}

static void PullOut(SDL_Joystick* p_joystick)
{
    SDL_JoystickID id = SDL_GetJoystickID(p_joystick);
    SDL_CloseJoystick(p_joystick);
    SDL_DetachVirtualJoystick(id);
    PassEvents();
}

// With gamepads that SDL makes up; not with the ones of this computer.
static void TestJoystick()
{
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "dummy");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1"); // there is no window
    SDL_Init(SDL_INIT_EVENTS);
    MESDLKeyboard* keyboard = new MESDLKeyboard;
    MESDLJoystick* joystick = new MESDLJoystick; // becomes g_joystick
    PassEvents();
    bool others = joystick->m_available;
    float scale = g_axisScale;
    g_axisScale = 1.0f; // as in a race

    SDL_Joystick* stick = PlugIn(SDL_JOYSTICK_TYPE_FLIGHT_STICK);
    SDL_Joystick* pad = PlugIn(SDL_JOYSTICK_TYPE_GAMEPAD);
    CHECK(joystick->m_available);

    // The buttons are keys of the menu, or of a race.
    SDL_SetJoystickVirtualButton(pad, SDL_GAMEPAD_BUTTON_SOUTH, true);
    PassEvents();
    joystick->UpdateKeys(ME_PAD_MENU);
    keyboard->Read();
    CHECK(keyboard->IsKeyDown(VK_RETURN) && keyboard->m_keysHeld[VK_RETURN] && !keyboard->IsKeyDown(VK_SPACE));
    joystick->UpdateKeys(ME_PAD_DRIVE); // still down from the menu
    keyboard->Read();
    CHECK(!keyboard->IsKeyDown(VK_RETURN) && !keyboard->IsKeyDown(VK_SPACE));
    SDL_SetJoystickVirtualButton(pad, SDL_GAMEPAD_BUTTON_SOUTH, false);
    PassEvents();
    joystick->UpdateKeys(ME_PAD_DRIVE);
    SDL_SetJoystickVirtualButton(pad, SDL_GAMEPAD_BUTTON_SOUTH, true);
    PassEvents();
    joystick->UpdateKeys(ME_PAD_DRIVE);
    keyboard->Read();
    CHECK(keyboard->IsKeyDown(VK_SPACE));
    joystick->Read();
    CHECK(!joystick->m_buttons[0]);

    // Forward and to the right in a circle is all the way in both.
    SDL_SetJoystickVirtualAxis(pad, SDL_GAMEPAD_AXIS_LEFTX, 23170);
    SDL_SetJoystickVirtualAxis(pad, SDL_GAMEPAD_AXIS_LEFTY, -23170);
    PassEvents();
    joystick->Read();
    CHECK(joystick->m_x > 0.9f && joystick->m_x <= 1.0f && joystick->m_y < -0.9f && joystick->m_y >= -1.0f);
    joystick->UpdateKeys(ME_PAD_DRIVE);
    CHECK(joystick->IsKeyDown(VK_RIGHT) && joystick->IsKeyDown(VK_UP) && !joystick->IsKeyDown(VK_LEFT));
    // Almost in the middle is the middle, and the triggers go before the stick.
    SDL_SetJoystickVirtualAxis(pad, SDL_GAMEPAD_AXIS_LEFTX, 3000);
    SDL_SetJoystickVirtualAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_JOYSTICK_AXIS_MAX);
    PassEvents();
    joystick->Read();
    CHECK(joystick->m_x == 0.0f && joystick->m_y == 1.0f);

    // Each press of Y is the next camera.
    for (int i = 2; i < 5; i++) {
        SDL_SetJoystickVirtualButton(pad, SDL_GAMEPAD_BUTTON_NORTH, true);
        PassEvents();
        joystick->UpdateKeys(ME_PAD_DRIVE);
        joystick->UpdateKeys(ME_PAD_DRIVE);
        CHECK(joystick->IsKeyDown('1' + i % 4));
        SDL_SetJoystickVirtualButton(pad, SDL_GAMEPAD_BUTTON_NORTH, false);
        PassEvents();
        joystick->UpdateKeys(ME_PAD_DRIVE);
        CHECK(!joystick->IsKeyDown('1' + i % 4));
    }

    // Any button of a joystick uses a power-up, and it presses no keys in a race. In a browser
    // SDL takes everything for a gamepad.
    SDL_SetJoystickVirtualAxis(stick, 0, SDL_JOYSTICK_AXIS_MIN);
    SDL_SetJoystickVirtualButton(stick, 7, true);
    PassEvents();
    joystick->UpdateKeys(ME_PAD_DRIVE);
    joystick->Read();
    if (!SDL_IsGamepad(SDL_GetJoystickID(stick))) {
        CHECK(joystick->m_x == -1.0f && joystick->m_buttons[7] && !joystick->IsKeyDown(VK_LEFT));
    }

    // Without it the other one counts again, and without any there is none.
    PullOut(stick);
    joystick->Read();
    CHECK(joystick->m_available && !joystick->m_buttons[7]);
    PullOut(pad);
    CHECK(joystick->m_available == others);
    if (!others) {
        joystick->Read();
        CHECK(joystick->m_x == 0.0f && joystick->m_y == 0.0f);
    }
    g_axisScale = scale;
    delete joystick;
    CHECK(g_joystick == NULL);
    delete keyboard;
    SDL_Quit();
}

// Without a sound device: the samples it makes.
static void TestMixer()
{
    float samples[100];
    for (int i = 0; i < 100; i++) {
        samples[i] = 0.5f;
    }
    std::shared_ptr<Sound> sound(new Sound(Mixer::c_rate / 2, 1, samples, 100));
    Mixer mixer;
    float out[400 * 2];
    Voice* voice = mixer.AddVoice();
    voice->m_sound = sound;
    voice->m_playing = true;
    voice->m_right = 0.5f;
    mixer.Mix(out, 150);
    CHECK(voice->m_playing && fabs(voice->m_position - 75.0) < 0.001);
    CHECK(fabs(out[200] - 0.25f) < 0.001f && fabs(out[201] - 0.125f) < 0.001f);
    mixer.Mix(out, 400); // it ends halfway, and starts at the start the next time
    CHECK(!voice->m_playing && voice->m_position == 0.0);
    CHECK(out[49 * 2] > 0.24f && out[51 * 2] == 0.0f);

    voice->m_playing = true;
    voice->m_loop = true;
    voice->m_pitch = 2.0f;
    mixer.Mix(out, 350);
    CHECK(voice->m_playing && fabs(voice->m_position - 50.0) < 0.01);

    // The volume glides to its new value, and the music has its own.
    voice->m_pitch = 1.0f;
    mixer.SetVolume(0.0f);
    mixer.Mix(out, 400);
    CHECK(out[0] > 0.2f && out[399 * 2] < 0.8f * out[0]);
    for (int i = 0; i < 40; i++) {
        mixer.Mix(out, 400);
    }
    CHECK(fabs(out[0]) < 0.001f);
    voice->m_music = true;
    for (int i = 0; i < 40; i++) {
        mixer.Mix(out, 400);
    }
    CHECK(fabs(out[0] - 0.25f) < 0.001f);
    // A video follows neither.
    mixer.SetMusicVolume(0.0f);
    voice->m_ownVolume = true;
    for (int i = 0; i < 40; i++) {
        mixer.Mix(out, 400);
    }
    CHECK(fabs(out[0] - 0.25f) < 0.001f);
    mixer.SetMusicVolume(1.0f);

    // However many there are, it never gets louder than a sound can be.
    for (int i = 0; i < 20; i++) {
        Voice* more = mixer.AddVoice();
        more->m_sound = sound;
        more->m_playing = true;
        more->m_music = true;
    }
    mixer.Mix(out, 10);
    CHECK(out[0] > 0.9f && out[0] <= 1.0f);
    mixer.RemoveVoice(voice);
}

static bool SendEvent(CMovieModule& p_module, Uint32 p_type, SDL_Keycode p_key, bool p_repeat)
{
    SDL_Event event = {};
    event.type = p_type;
    if (p_type == SDL_EVENT_KEY_DOWN) {
        event.key.key = p_key;
        event.key.repeat = p_repeat;
    }
    p_module.HandleEvent(event);
    return p_module.IsSkipped();
}

// Movie.mpg is our own: 64 by 48, half a second of blue and then of red, with a tone.
static void TestMovie()
{
    Movie movie;
    CHECK(!movie.Open("no such file") && movie.IsOver());
    CHECK(!movie.Open(PortFindFile("Media/GameInfo.iff")) && movie.IsOver());
    CHECK(movie.Open(PortFindFile("media\\movie.MPG")));
    CHECK(movie.GetWidth() == 64 && movie.GetHeight() == 48 && !movie.IsOver());
    std::shared_ptr<Sound> sound = movie.GetSound();
    CHECK(sound && sound->m_rate == 44100 && sound->m_channels == 2);
    CHECK(sound && abs(sound->m_length - 44100) < 3000);
    CHECK(fabs(movie.GetSoundLead()) < 0.1);
    float loudest = 0.0f;
    for (int i = 0; sound && i < sound->m_length * 2; i++) {
        loudest = SDL_max(loudest, fabsf(sound->m_samples[i]));
    }
    CHECK(loudest > 0.05f && loudest <= 1.0f);

    static unsigned char pixels[64 * 48 * 4];
    const unsigned char* middle = pixels + (24 * 64 + 32) * 4;
    movie.GetPixels(pixels);
    CHECK(middle[0] > 200 && middle[1] < 50 && middle[2] < 50);
    CHECK(!movie.Advance(0.01) && movie.Advance(0.1));
    movie.GetPixels(pixels);
    CHECK(middle[0] > 200 && middle[2] < 50);
    CHECK(movie.Advance(0.8) && !movie.IsOver());
    movie.GetPixels(pixels);
    CHECK(middle[0] < 50 && middle[2] > 200);
    movie.Advance(1.5);
    CHECK(movie.IsOver() && !movie.Advance(2.0));

    // Half of the file: it stops early, and that is all.
    size_t size = 0;
    void* data = SDL_LoadFile(PortFindFile("Media/Movie.mpg").c_str(), &size);
    CHECK(data && SDL_SaveFile("cut.mpg", data, size / 2));
    SDL_free(data);
    if (movie.Open("cut.mpg")) {
        movie.Advance(5.0);
    }
    CHECK(movie.IsOver());
    movie.Close();
    remove("cut.mpg");

    // Without the file the next screen comes at once.
    CGame game; // a screen asks it for the time
    CMovieModule missing("Media/Movies/None.mpg");
    missing.Open();
    CHECK(missing.Update() == CHOICE_MOVIE_DONE);
    missing.Close();

    CMovieModule keys("");
    CHECK(!SendEvent(keys, SDL_EVENT_KEY_DOWN, SDLK_A, false));
    CHECK(!SendEvent(keys, SDL_EVENT_KEY_DOWN, SDLK_RETURN, true)); // held since the last screen
    CHECK(SendEvent(keys, SDL_EVENT_KEY_DOWN, SDLK_RETURN, false));
    CMovieModule mouse("");
    CHECK(!SendEvent(mouse, SDL_EVENT_MOUSE_BUTTON_UP, 0, false)); // the click on the last screen
    CHECK(!SendEvent(mouse, SDL_EVENT_MOUSE_BUTTON_DOWN, 0, false));
    CHECK(SendEvent(mouse, SDL_EVENT_MOUSE_BUTTON_UP, 0, false));
}

// The profiles go to a folder of their own, and are looked for there first.
static void TestSaveFolder(const char* p_gameFolder)
{
    const char* path = "\\Profile.iff";
    CHECK(!PortHasSaveFolder() && PortFindFile(path).empty());
    {
        MEIFFOStream old(path, false); // as the original leaves it
        CHECK(old.good());
    }
    std::string inGame = PortFindFile(path);
    std::string saves = std::string(p_gameFolder) + "/Media";
    PortSetSaveFolder(saves);
    CHECK(PortFindFile(path) == inGame && !inGame.empty());
    std::vector<CProfile> profiles;
    CProfile profile("Jo\xe9 \"X\"");
    profile.m_championship = "Amsterdam";
    profile.m_difficulty = 2;
    profiles.push_back(profile);
    CHECK(SaveProfiles("\\profile.iff", false, &profiles));
    std::string saved = PortFindFile(path);
    CHECK(!saved.empty() && saved != inGame);
    CHECK(!PortFindFile("\\Media\\GameInfo.iff").empty()); // not looked for in the other one
    CHECK(PortPathToWrite("\\Media\\new.iff").find("Media") != std::string::npos);
    {
        MEIFFReader reader(path);
        MEIFFReadChunk root(reader);
        CHECK(reader.m_ok && root.NextChunk());
        MEIFFReadChunk chunk(reader);
        CProfile read;
        ReadProfileEntry(reader, chunk, read);
        CHECK(read.m_name == profile.m_name && read.m_championship == "Amsterdam" && read.m_difficulty == 2);
        chunk.Close();
        CHECK(!root.NextChunk());
    }
    CHECK(remove(inGame.c_str()) == 0);

    // The start of a file, and an empty one: they end.
    static const char* const damaged[] = {"FORM LIST {\n\tFORM PLYR {\n\t\tNAME {\n\t\t\t\"Sp", "FORM LIST {\n", ""};
    for (int i = 0; i < 3; i++) {
        FILE* file = PortOpenFile("\\new.tmp", "wb");
        fputs(damaged[i], file);
        fclose(file);
        CHECK(PortReplaceFile("\\new.tmp", path) && PortFindFile("\\new.tmp").empty());
        MEIFFReader reader(path);
        CHECK((reader.m_ok != 0) == (i != 2));
        if (reader.m_ok) {
            MEIFFReadChunk root(reader);
            int count = 0;
            while (count < 10 && root.NextChunk()) {
                MEIFFReadChunk chunk(reader);
                CProfile read;
                ReadProfileEntry(reader, chunk, read);
                chunk.Close();
                count++;
            }
            CHECK(count < 10);
        }
    }
    CHECK(!PortReplaceFile("\\new.tmp", path));
    CHECK(remove(saved.c_str()) == 0);

    // The times, with the original's lists that are closed twice.
    CHighScores* scores = new CHighScores;
    CTrackInfo* track = GetGameInfo()->GetFirstTrack();
    ((CHighScoreTable*) scores)->AddLapTime(track, 61.5f, "Anita");
    ((CHighScoreTable*) scores)->AddLapTime(track, 60.25f, "Karl");
    ((CHighScoreTable*) scores)->AddRaceTime(track, 182.75f, "Olga");
    scores->Sort();
    {
        MEIFFOStream writer("\\highscore.iff", false);
        WriteHighScores(&writer, scores);
    }
    delete scores;
    scores = new CHighScores;
    {
        MEIFFReader reader("\\highscore.iff");
        MEIFFReadChunk root(reader);
        ReadHighScores(reader, root, scores);
    }
    CHECK(scores->m_items.size() == 1);
    CTrackHighScores* times = ((CHighScoreTable*) scores)->GetTrack(track);
    CHECK(scores->m_items.size() == 1 && times->m_lapTimes.size() == 2 && times->m_raceTimes.size() == 1);
    CHECK(times->m_lapTimes[0]->m_name == "Karl" && times->m_lapTimes[0]->m_time == 60.25f);
    CHECK(times->m_raceTimes[0]->m_name == "Olga" && times->m_raceTimes[0]->m_time == 182.75f);
    delete scores;
    CHECK(remove(PortFindFile("\\highscore.iff").c_str()) == 0);
    PortSetSaveFolder("");
}

static bool CountProgress(unsigned long long p_done, unsigned long long p_total, void* p_data)
{
    CHECK(p_done <= p_total);
    return ++*(int*) p_data < 1000;
}

static bool StopCopying(unsigned long long, unsigned long long, void*)
{
    return false;
}

// Copying the game a player chooses. Run by itself: port_tests GAME_FOLDER EMPTY_FOLDER.
static void TestCopyGame(const std::string& p_game, const std::string& p_empty)
{
    std::string error;
    int calls = 0;
    CHECK(PortHasGame(p_game) && !PortHasGame(p_game + "/Media") && !PortHasGame(p_empty));

    CHECK(!PortCopyGame(p_empty, p_empty + "/none", CountProgress, &calls, error) && !error.empty() && calls == 0);
    CHECK(!PortCopyGame(p_game, p_empty + "/stopped", StopCopying, NULL, error) && error.empty());
    CHECK(!PortHasGame(p_empty + "/stopped") && !PortHasGame(p_empty + "/stopped.part"));

    // The whole game, and only the folder Media of it.
    CHECK(PortCopyGame(p_game, p_empty + "/game", CountProgress, &calls, error) && error.empty() && calls > 0);
    CHECK(PortCopyGame(p_game + "/Media", p_empty + "/media", CountProgress, &calls, error) && error.empty());
    static const char* const copies[] = {"/game", "/media"};
    for (int i = 0; i < 2; i++) {
        CHECK(PortHasGame(p_empty + copies[i]) && !PortHasGame(p_empty + copies[i] + ".part"));
        PortSetGameFolder(p_game);
        FILE* file = PortOpenFile("\\Media\\Movie.mpg", "rb");
        PortSetGameFolder(p_empty + copies[i]);
        FILE* copy = PortOpenFile("\\Media\\Movie.mpg", "rb");
        CHECK(file && copy);
        if (file && copy) {
            int byte;
            bool same = true;
            do {
                byte = fgetc(file);
                same = byte == fgetc(copy);
            } while (same && byte != EOF);
            CHECK(same);
            fclose(file);
            fclose(copy);
        }
    }
    // Never over something that is there.
    CHECK(!PortCopyGame(p_game, p_empty + "/game", CountProgress, &calls, error) && !error.empty());
    CHECK(PortHasGame(p_empty + "/game"));
    PortSetGameFolder(p_game);
}

// port.cfg, also one from before the enhanced game, and what the choices do.
static void TestSettings(const char* p_gameFolder)
{
    PortSettings before = g_portSettings;
    CHECK(!before.m_enhanced);
    CHECK(PortViewDistance(150.0f) == 150.0f && PortSectorDepth(10) == 10);
    CHECK(PortGetEdges() == PORT_EDGES_ORIGINAL && PortGetTextures() == PORT_TEXTURES_ORIGINAL);
    CHECK(PortGetWater() == PORT_WATER_ORIGINAL);
    float start = 0.5f, end = 0.75f; // exact, also in x87 registers
    CHECK(PortFogRange(&start, &end) && start == 0.5f && end == 0.75f);

    PortSetSaveFolder(std::string(p_gameFolder) + "/Media");
    FILE* file = PortOpenFile("\\port.cfg", "w");
    CHECK(file != NULL);
    fprintf(file, "fullscreen 1\n");
    fclose(file);
    PortLoadSettings();
    CHECK(g_portSettings.m_fullScreen && !g_portSettings.m_enhanced);
    CHECK(g_portSettings.m_view == PORT_VIEW_4X && g_portSettings.m_fog == PORT_FOG_LIGHT);

    g_portSettings.m_fullScreen = false;
    g_portSettings.m_enhanced = true;
    g_portSettings.m_view = PORT_VIEW_2X;
    g_portSettings.m_edges = PORT_EDGES_SMOOTHER;
    PortSaveSettings();
    g_portSettings = before;
    PortLoadSettings();
    CHECK(!g_portSettings.m_fullScreen && g_portSettings.m_enhanced && g_portSettings.m_view == PORT_VIEW_2X);
    CHECK(PortGetEdges() == PORT_EDGES_SMOOTHER && PortGetTextures() == PORT_TEXTURES_SHARP);
    CHECK(PortGetWater() == PORT_WATER_FINE);
    CHECK(PortViewDistance(150.0f) == 400.0f && PortSectorDepth(10) > 10);
    CHECK(PortFogRange(&start, &end) && start == 0.75f && end == 1.0f);
    g_portSettings.m_fog = PORT_FOG_OFF;
    CHECK(!PortFogRange(&start, &end));

    file = PortOpenFile("\\port.cfg", "w");
    fprintf(file, "view 77\nfog -1\nedges 9\ntextures -2\nwater 2\nunknown 3\nenhanced 0\n");
    fclose(file);
    PortLoadSettings();
    CHECK(g_portSettings.m_view == PORT_VIEW_4X && g_portSettings.m_fog == PORT_FOG_LIGHT && !g_portSettings.m_enhanced);
    CHECK(g_portSettings.m_edges == PORT_EDGES_SMOOTH && g_portSettings.m_textures == PORT_TEXTURES_SHARP);
    CHECK(g_portSettings.m_water == PORT_WATER_FINE);
    CHECK(remove(PortFindFile("\\port.cfg").c_str()) == 0);
    PortSetSaveFolder("");
    g_portSettings = before;
}

// A sound of the game around somebody who looks along z.
static void TestPlaces()
{
    float samples[Mixer::c_rate / 10];
    for (int i = 0; i < SDL_arraysize(samples); i++) {
        samples[i] = 0.5f;
    }
    Uint8 header[44] = "RIFF\0\0\0\0WAVEfmt \x10\0\0\0\3\0\1"; // float, one channel
    Uint32 sizes[] = {36 + sizeof(samples), Mixer::c_rate, Mixer::c_rate * 4, sizeof(samples)};
    memcpy(header + 4, &sizes[0], 4);
    memcpy(header + 24, &sizes[1], 8);
    header[32] = 4;
    header[34] = 32;
    memcpy(header + 36, "data", 4);
    memcpy(header + 40, &sizes[3], 4);
    const char* path = "C:\\Media\\test.wav";
    FILE* file = PortOpenFile(path, "wb");
    CHECK(file != NULL);
    fwrite(header, 1, sizeof(header), file);
    fwrite(samples, 1, sizeof(samples), file);
    fclose(file);

    SDL_SetHint(SDL_HINT_AUDIO_DRIVER, "none"); // no device: the test asks for the samples
    MESDLAudioManager* manager = new MESDLAudioManager(NULL);
    CHECK(!manager->m_ready);
    manager->GetListener()->SetOrientation(0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f);
    ME3DAudioSource* source = manager->Get3DSource(path, NULL);
    ME3DAudioSource* second = manager->Get3DSource(path, NULL); // shares the samples
    remove(PortFindFile(path).c_str());
    float out[3000 * 2];

    source->SetPosition(10.0f, 0.0f, 0.0f); // on the right
    source->Play(true);
    manager->m_mixer.Mix(out, 100);
    float loud = out[1];
    CHECK(loud > 0.0f && out[0] > 0.0f && out[0] < 0.5f * out[1]);

    source->SetPosition(-20.0f, 0.0f, 0.0f); // to the left, and further away
    manager->Flush();
    for (int i = 0; i < 4; i++) {
        manager->m_mixer.Mix(out, 3000);
    }
    CHECK(out[1] < 0.5f * out[0] && fabs(out[0] / loud - 0.5f) < 0.01f);

    source->SetDistanceScale(0.0f); // as loud everywhere
    source->SetPosition(0.0f, 0.0f, 500.0f);
    manager->Flush();
    for (int i = 0; i < 4; i++) {
        manager->m_mixer.Mix(out, 3000);
    }
    CHECK(fabs(out[0] - out[1]) < 0.001f && fabs(out[0] - 0.25f) < 0.001f);
    source->Stop();
    CHECK(!source->IsPlaying());

    // It comes nearer, so it sounds higher and is over sooner: 100 ms take 71.
    second->SetPosition(0.0f, 0.0f, 50.0f);
    second->Play(false);
    second->SetVelocity(0.0f, 0.0f, -100.0f);
    manager->Flush();
    manager->m_mixer.Mix(out, 3000);
    CHECK(second->IsPlaying());
    manager->m_mixer.Mix(out, 900);
    CHECK(!second->IsPlaying());
    delete manager;
    CHECK(g_audioManager == NULL);
}

static unsigned long TestTick()
{
    return 1234;
}

static void TestClock()
{
    PortSetClock(TestTick);
    CHECK(GetTickCount() == 1234);
    PortSetClock(NULL);
    unsigned long time = GetTickCount();
    SDL_Delay(5);
    CHECK(GetTickCount() >= time + 5 && GetTickCount() < time + 5000);

    // The first numbers of every program of Visual C++.
    srand(1);
    CHECK(rand() == 41);
    CHECK(rand() == 18467);
    CHECK(rand() == 6334);
    CHECK(rand() == 26500);
    CHECK(MERandomFloat(1.0f) < 1.0f);
}

static void TestWidescreen()
{
    // 90 degrees on a screen of 4 by 3 is 106.26 on one of 16 by 9.
    CHECK(fabs(PortWideAngle(1.0f) - 1.0f) < 0.00001f);
    PortSetSideSpace((16.0f / 9.0f / (4.0f / 3.0f) - 1.0f) * 0.5f);
    CHECK(fabs(PortWideAngle(1.5707964f) - 1.8545904f) < 0.0001f);
    PortSetSideSpace(0.0f);
}

int main(int argc, char* argv[])
{
    if (argc != 2 && argc != 3) {
        printf("Usage: port_tests GAME_FOLDER [EMPTY_FOLDER]\n");
        return 2;
    }
    PortSetGameFolder(argv[1]);
    if (argc == 3) {
        TestCopyGame(argv[1], argv[2]);
        printf(g_failures ? "%d checks failed\n" : "all checks passed\n", g_failures);
        return g_failures ? 1 : 0;
    }
    TestSizes();
    TestString();
    TestContainers();
    TestRounding();
    TestClock();
    TestWidescreen();
    TestBinaryFile();
    TestFiles();
    TestBridges();
    TestGameInfo();
    TestWriting(false);
    TestWriting(true);
    TestTransform();
    TestKeyboard();
    TestJoystick();
    TestMixer();
    TestMovie();
    TestPlaces();
    TestSaveFolder(argv[1]);
    TestSettings(argv[1]);
    printf(g_failures ? "%d checks failed\n" : "all checks passed\n", g_failures);
    return g_failures ? 1 : 0;
}
