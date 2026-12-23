// The port's tests. They use a small game folder of our own in tests/game, not
// the files of the game.

#include <math.h>
#include <stdio.h>

#include "files.h"
#include "game/appfile.h"
#include "game/gameinfo.h"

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

static void TestFiles()
{
    CHECK(!PortFindFile("C:\\MEDIA\\GAMEINFO.IFF").empty());
    CHECK(!PortFindFile("media/GameInfo.iff").empty());
    CHECK(PortFindFile("C:\\MEDIA\\NOTHING.IFF").empty());
    CHECK(PortFindFile("..\\tests.cpp").empty());
    CHECK(PortOpenFile("C:\\MEDIA\\NOTHING.IFF", "rb") == NULL);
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
    CHECK(inverse.FUN_0046a9b0());
    METransform one = transform * inverse;
    for (int i = 0; i < 12; i++) {
        CHECK(fabs(one.m_unk0x00[i] - (i % 5 == 0 ? 1.0f : 0.0f)) < 0.0001f);
    }
}

int main(int argc, char* argv[])
{
    if (argc != 2) {
        printf("Usage: port_tests GAME_FOLDER\n");
        return 2;
    }
    PortSetGameFolder(argv[1]);
    TestString();
    TestFiles();
    TestGameInfo();
    TestWriting(false);
    TestWriting(true);
    TestTransform();
    printf(g_failures ? "%d checks failed\n" : "all checks passed\n", g_failures);
    return g_failures ? 1 : 0;
}
