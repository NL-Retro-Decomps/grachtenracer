/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "sound.h"
#include "engine/methreedwords.h"

// The menus build their camera vectors through this shared constructor.
// FUNCTION: GRACHTEN 0x00413490
CThreeDwords::CThreeDwords(float p_x, float p_y, float p_z) : // name guessed
    m_x(p_x), m_y(p_y), m_z(p_z)
{
}

// The game's own texts, in Dutch: the engine's string table (game/sound.cpp)
// starts with English ones, and the app (0x00405230) puts these over them
// before it loads \media\language.iff. A '#' in a text is a line break; the
// texts with an empty line are split in two literals there, as the source
// check refuses two '#' in a row.
// name guessed
// Declared in grachtenapp.cpp. An extra name in sound.h costs the track
// and championship menus (docs/COMPILER.md).
// FUNCTION: GRACHTEN 0x00413530
void SetGameStrings()
{
    g_stringTable.SetString(0, "OK");
    g_stringTable.SetString(1, "Annuleren");
    g_stringTable.SetString(2, "Ja");
    g_stringTable.SetString(3, "Nee");
    g_stringTable.SetString(100, "Weergave");
    g_stringTable.SetString(101, "Selecteer stuurprogramma:");
    g_stringTable.SetString(102, "Selecteer onderdeel:");
    g_stringTable.SetString(103, "Selecteer kleur diepte:");
    g_stringTable.SetString(104, "Selecteer resolutie:");
    g_stringTable.SetString(105, "Draai in een venster");
    g_stringTable.SetString(106, "DirectX 7");
    g_stringTable.SetString(107, "OpenGL (alleen als DirectX niet werkt)");
    g_stringTable.SetString(108, "Software mode");
    g_stringTable.SetString(109, "GDI");
    g_stringTable.SetString(110, "Software mode");
    g_stringTable.SetString(111, "Algemeen OpenGL");
    g_stringTable.SetString(112, "3dfx OpenGL (Voodoo 1 and 2)");
    g_stringTable.SetString(113, "256 Colors");
    g_stringTable.SetString(114, "Hoge kleuren (15 bit)");
    g_stringTable.SetString(115, "Hoge kleuren (16 bit)");
    g_stringTable.SetString(116, "Ware kleuren (24 bit)");
    g_stringTable.SetString(117, "Ware kleuren (32 bit)");
    g_stringTable.SetString(118, "%d bits kleur");
    g_stringTable.SetString(119, "%d bij %d pixels");
    g_stringTable.SetString(200, "Geluid");
    g_stringTable.SetString(201, "Selecteer stuurprogramma:");
    g_stringTable.SetString(202, "Aantal stemmen dat tegelijk speelt (minder is sneller):");
    g_stringTable.SetString(203, "Muziek volume:");
    g_stringTable.SetString(204, "Geluidseffecten volume:");
    g_stringTable.SetString(205, "Geen geluid");
    g_stringTable.SetString(206, "3D geluid");
    g_stringTable.SetString(207, "%d procent");
    g_stringTable.SetString(208, "%d stemmen");
    g_stringTable.SetString(10000, "Mijn");
    g_stringTable.SetString(10001, "Springveer");
    g_stringTable.SetString(10002, "Torpedo");
    g_stringTable.SetString(10003, "Raket");
    g_stringTable.SetString(10004, "Turbo");
    g_stringTable.SetString(10005, "Druk op Enter om door te gaan");
    g_stringTable.SetString(10006, "Wil je de race be\353indigen?");
    g_stringTable.SetString(10007, "Spel gepauzeerd. Druk op 'P' om verder te gaan.");
    g_stringTable.SetString(10008, "Etappe");
    g_stringTable.SetString(10009, "Ronde");
    g_stringTable.SetString(10010, "Rnd");
    g_stringTable.SetString(10011, "Pos");
    g_stringTable.SetString(10012, "Besturing met het toetsenbord");
    g_stringTable.SetString(10013, "Pijl omhoog#Gas geven");
    g_stringTable.SetString(10014, "Pijl omlaag#Remmen");
    g_stringTable.SetString(10015, "Pijl links/rechts#Sturen");
    g_stringTable.SetString(10016, "Ctrl#Gebruik bonus");
    g_stringTable.SetString(10017, "Enter#Gooi bonus weg");
    g_stringTable.SetString(10018, "1/2/3/4#Verander camerapositie");
    g_stringTable.SetString(10019, "Shift#Kijk naar achteren");
    g_stringTable.SetString(10020, "P#Pauzeer spel");
    g_stringTable.SetString(10021, "Kampioenschap");
    g_stringTable.SetString(10022, "In dit menu kun je een kampioenschap selecteren.#De namen van kampioenschappen die niet zijn#ingekleurd, kun je nog niet spelen.#" "#Om een kampioenschap te winnen, moet je het hoogste#aantal punten behalen. Het aantal punten dat je na#iedere race krijgt, is afhankelijk van de plaats waarop#je bent ge\353indigd. Je krijgt alleen maar punten als je#bij de eerste drie eindigt. De eerste plaats levert 5#punten op, de tweede plaats 3 punten en de derde#plaats 1 punt.#Als je een kampioenschap wint, krijg je toegang#tot andere boten en andere kampioenschappen.");
    g_stringTable.SetString(10023, "Quick race");
    g_stringTable.SetString(10024, "In dit menu kun je een etappe selecteren die je wilt#gaan racen.#" "#Je kiest in welk deel van de stad je wilt racen. De#etappe die je gaat varen verschijnt daaronder in beeld.");
    g_stringTable.SetString(10025, "Karakter en boot");
    g_stringTable.SetString(10026, "In dit menu selecteer je het karakter en de#boot waarmee je wilt racen. De namen van de#karakters en boten die niet zijn ingekleurd,#zijn nog niet beschikbaar. Om hiermee te racen,#moet je eerst de kampioenschappen winnen.#" "#Met de Esc-toets keer je terug naar het vorige scherm.");
    g_stringTable.SetString(10027, "Welkom bij Grachten Racer!");
    g_stringTable.SetString(10028, "Je bent nu in het hoofdmenu. Je kunt door het menu#bladeren met de pijltjestoetsen. Gebruik Enter om#een keuze te maken. Met de Esc-toets keer je terug#naar het vorige scherm.#" "#Je kunt in ieder scherm een korte uitleg krijgen#door op F1 te drukken.");
    g_stringTable.SetString(10029, "Etappe");
    g_stringTable.SetString(10030, "In dit menu kun je \351\351n van de etappes van het#kampioenschap selecteren.");
    g_stringTable.SetString(10031, "Stad");
    g_stringTable.SetString(10032, "In het onderdeel Sightseeing kun je vrij#rondvaren door de steden zonder tegenstanders.#Zo kun je alvast wennen aan de boot.#" "#Selecteer in het menu in welke stad je wilt varen.");
    g_stringTable.SetString(10033, "Sightseeing");
    g_stringTable.SetString(10034, "Je bent nu bij Sightseeing. Hier kom je geen#tegenstanders tegen. Je kunt op je gemak de#stad verkennen en genieten van de omgeving.#Zo kun je alvast wennen aan de boot waarmee#je in het Kampioenschap en de Quick race je#tegenstanders gaat verslaan.#" "#Besturing met het toetsenbord:#Pijltje omhoog  -  Gas geven#Pijltje omlaag  -  Remmen#Links/Rechts  -  Sturen#1/2/3/4  -  Verander camerapositie#Esc  -  Be\353indig spel");
    g_stringTable.SetString(10035, "Quick race");
    g_stringTable.SetString(10036, "Je bent nu in de Quick race. In de Quick race strijd#je in een etappe tegen andere racers.#" "#Besturing met het toetsenbord:#Pijltje omhoog  -  Gas geven#Pijltje omlaag  -  Remmen#Links/Rechts  -  Sturen#Spatiebalk of Ctrl  -  Gebruik bonus#Enter of Z  -  Gooi bonus weg#1/2/3/4  -  Verander camerapositie#Shift of 5  -  Kijk naar achteren#P  -  Pauzeer spel#Esc  -  Be\353indig spel#");
    g_stringTable.SetString(10037, "Kampioenschap");
    g_stringTable.SetString(10038, "Je bent nu in het Kampioenschap. Het Kampioenschap#bestaat uit vier delen, elk deel bestaat uit een#aantal etappes. In elke etappe moet een bepaald#traject drie keer worden gevaren.#" "#Besturing met het toetsenbord:#Pijltje omhoog  -  Gas geven#Pijltje omlaag  -  Remmen#Links/Rechts  -  Sturen#Spatiebalk of Ctrl  -  Gebruik bonus#Enter of Z  -  Gooi bonus weg#P  -  Pauzeer spel#Esc  -  Be\353indig spel");
    g_stringTable.SetString(10039, "Podium");
    g_stringTable.SetString(10040, "In dit scherm zie je de winnaars van het#kampioenschap. Als je als eerste geeindigd bent#dan krijg je toegang tot andere kampioenschappen#en beschikking over nieuwe boten.#" "#Je kunt door op de spatiebalk te drukken terug naar#het hoofdmenu.");
    g_stringTable.SetString(10041, "Opties");
    g_stringTable.SetString(10042, "In dit menu kun je een aantal opties kiezen.#" "#Als je voor de optie \"Geavanceerde instellingen\" kiest#zal Grachten Racer tijdelijk worden afgesloten. Er#verschijnt vervolgens een venster waarin je onder andere#je 3D kaart kunt instellen.");
    g_stringTable.SetString(10043, "Speler");
    g_stringTable.SetString(10044, "In dit scherm kun je \351\351n van de bestaande#spelernamen kiezen, of je kiest voor#\"Nieuwe speler\", waarna je je naam kunt invullen.#" "#De naam van de speler wordt gebruikt om#de beste tijden aan te geven en om bij te#houden bij welk kampioenschap je bent.");
    g_stringTable.SetString(10045, "Moeilijkheid");
    g_stringTable.SetString(10046, "De moeilijkheid bepaalt hoe snel de tegenstanders#varen.");
    g_stringTable.SetString(10047, "Besturing");
    g_stringTable.SetString(10048, "In dit menu kun je kiezen of je met het#toetsenbord of met een joystick wilt spelen.#Als de optie voor de joystick zwartgekleurd is,#dan heb je of geen joystick, of de joystick is#niet goed ge\357nstalleerd.");
    g_stringTable.SetString(10049, "Volume");
    g_stringTable.SetString(10050, "Bij deze instellingen kun je het volume instellen#van de muziek en van de effecten in het spel, zoals#het geluid van de motor.");
    g_stringTable.SetString(10051, "Je hebt een turbo opgepakt.");
    g_stringTable.SetString(10052, "Je hebt torpedo's opgepakt.");
    g_stringTable.SetString(10053, "Je hebt doelzoekende raketten opgepakt.");
    g_stringTable.SetString(10054, "Je hebt mijnen opgepakt.");
    g_stringTable.SetString(10055, "Je hebt een springveer opgepakt.");
    g_stringTable.SetString(10056, "Grachten Racer");
    g_stringTable.SetString(10057, "Kampioenschap");
    g_stringTable.SetString(10058, "Quick race");
    g_stringTable.SetString(10059, "Sightseeing");
    g_stringTable.SetString(10060, "Highscores");
    g_stringTable.SetString(10061, "Credits");
    g_stringTable.SetString(10062, "Opties");
    g_stringTable.SetString(10063, "Einde");
    g_stringTable.SetString(10064, "Grachten Racer afsluiten?");
    g_stringTable.SetString(10065, "Kies een kampioenschap");
    g_stringTable.SetString(10066, "Kies een Quick race");
    g_stringTable.SetString(10067, "Kies een stad");
    g_stringTable.SetString(10068, "Kies een karakter");
    g_stringTable.SetString(10069, "Snelheid");
    g_stringTable.SetString(10070, "Acceleratie");
    g_stringTable.SetString(10071, "Besturing");
    g_stringTable.SetString(10072, "Slecht");
    g_stringTable.SetString(10073, "Gemiddeld");
    g_stringTable.SetString(10074, "Goed");
    g_stringTable.SetString(10075, "Kies een etappe");
    g_stringTable.SetString(10076, "Uitslag");
    g_stringTable.SetString(10077, "Stand");
    g_stringTable.SetString(10078, "Programming:\n\nRemco Straatman\nArjen Beij\nJorrit Rouw\351");
    g_stringTable.SetString(10079, "3D Design/Modelling:\n\nLuuk Jonckbloedt");
    g_stringTable.SetString(10080, "Level Design:\n\nMichiel den Outer");
    g_stringTable.SetString(10081, "Sounddesign and Music:\n\nCoen Lagerweij\nHarry Koopman");
    g_stringTable.SetString(10082, "Project management:\n\nMichael Deen\nWim Elhorst");
    g_stringTable.SetString(10083, "Installer:\n\nDittmar Tukker\nMenno Zeilstra");
    g_stringTable.SetString(10084, "Driving Consultant:\n\nPeter Noordermeer");
    g_stringTable.SetString(10085, "");
    g_stringTable.SetString(10086, "");
    g_stringTable.SetString(10087, "");
    g_stringTable.SetString(10089, "3D Design/Modelling:\n\nEzra Szigetti\nFreek van Haagen\nFerdinand van der Horst\nDaan Wijlens");
    g_stringTable.SetString(10090, "Project management:\n\nLoek Wermerbol");
    g_stringTable.SetString(10091, "");
    g_stringTable.SetString(10092, "");
    g_stringTable.SetString(10093, "");
    g_stringTable.SetString(10094, "");
    g_stringTable.SetString(10095, "");
    g_stringTable.SetString(10096, "");
    g_stringTable.SetString(10097, "");
    g_stringTable.SetString(10098, "");
    g_stringTable.SetString(10100, "Beste ronde");
    g_stringTable.SetString(10101, "Beste etappe");
    g_stringTable.SetString(10102, "Eindstand");
    g_stringTable.SetString(10103, "Punten");
    g_stringTable.SetString(10104, "Gefeliciteerd! Je bent kampioen!");
    g_stringTable.SetString(10105, "Je kunt verder met het volgende");
    g_stringTable.SetString(10106, "kampioenschap. En je krijgt een");
    g_stringTable.SetString(10107, "nieuwe boot tot je beschikking.");
    g_stringTable.SetString(10115, "Helaas. Je hebt niet gewonnen.");
    g_stringTable.SetString(10116, "Probeer het nog een keer.");
    g_stringTable.SetString(10117, "");
    g_stringTable.SetString(10118, "");
    g_stringTable.SetString(10126, "Gefeliciteerd! Je bent kampioen!");
    g_stringTable.SetString(10127, "Je krijgt de laatste boot");
    g_stringTable.SetString(10128, "tot je beschikking.");
    g_stringTable.SetString(10129, "");
    g_stringTable.SetString(10137, "Opties");
    g_stringTable.SetString(10138, "Speler: ");
    g_stringTable.SetString(10139, "Moeilijkheid: ");
    g_stringTable.SetString(10140, "Besturing: ");
    g_stringTable.SetString(10141, "Roteer het route kaartje: ");
    g_stringTable.SetString(10142, "Extra help tijdens het spel: ");
    g_stringTable.SetString(10143, "Muziek volume: ");
    g_stringTable.SetString(10144, "Effecten volume: ");
    g_stringTable.SetString(10145, "Geavanceerde instellingen");
    g_stringTable.SetString(10146, "Terug naar hoofdmenu");
    g_stringTable.SetString(10147, "Speler");
    g_stringTable.SetString(10148, "SpeedyHenk");
    g_stringTable.SetString(10149, "Nieuwe speler");
    g_stringTable.SetString(10150, "Voer je naam in:");
    g_stringTable.SetString(10151, "Moeilijkheid");
    g_stringTable.SetString(10152, "Makkelijk");
    g_stringTable.SetString(10153, "Normaal");
    g_stringTable.SetString(10154, "Moeilijk");
    g_stringTable.SetString(10155, "Besturing");
    g_stringTable.SetString(10156, "Toetsenbord");
    g_stringTable.SetString(10157, "Joystick");
    g_stringTable.SetString(10158, "Muziek volume");
    g_stringTable.SetString(10159, "Effecten volume");
    g_stringTable.SetString(10160, "Zachtst");
    g_stringTable.SetString(10161, "Zacht");
    g_stringTable.SetString(10162, "Gemiddeld");
    g_stringTable.SetString(10163, "Hard");
    g_stringTable.SetString(10164, "Hardst");
    g_stringTable.SetString(10165, "Kan benodigde componenten niet vinden. Plaats de CD-ROM in de speler.");
    g_stringTable.SetString(10166, "Detaillering");
    g_stringTable.SetString(10167, "Probleem oplossen");
    g_stringTable.SetString(10168, "Terug naar spel");
    g_stringTable.SetString(10169, "Textures");
    g_stringTable.SetString(10170, "Laag detail (langzame computers)");
    g_stringTable.SetString(10171, "Normaal detail");
    g_stringTable.SetString(10172, "Hoog detail (snelle computers)");
    g_stringTable.SetString(10173, "Achtergrond");
    g_stringTable.SetString(10174, "Geen (langzame computers)");
    g_stringTable.SetString(10175, "Laag detail");
    g_stringTable.SetString(10176, "Normaal detail");
    g_stringTable.SetString(10177, "Hoog detail (snelle computers)");
    g_stringTable.SetString(10178, "Effecten");
    g_stringTable.SetString(10179, "Weinig (langzame computers)");
    g_stringTable.SetString(10180, "Normaal");
    g_stringTable.SetString(10181, "Veel (snelle computers)");
    g_stringTable.SetString(10182, "Zicht");
    g_stringTable.SetString(10183, "Laag (langzame computers)");
    g_stringTable.SetString(10184, "Middel");
    g_stringTable.SetString(10185, "Hoog (snelle computers)");
    g_stringTable.SetString(10186, "Water");
    g_stringTable.SetString(10187, "Laag detail (langzame computers)");
    g_stringTable.SetString(10188, "Normaal detail");
    g_stringTable.SetString(10189, "Hoog detail (snelle computers)");
    g_stringTable.SetString(10190, "Op advies van het Davilex Service Center kun je een van de volgende opties uitzetten.");
    g_stringTable.SetString(10191, "&Video's afspelen.");
    g_stringTable.SetString(10192, "&8-bits textures gebruiken om geheugen te besparen.");
    g_stringTable.SetString(10193, "&Mip-mapping gebruiken voor een rustiger beeld.");
    g_stringTable.SetString(10194, "&DirectX 7 gebruiken i.p.v. langzamere DirectX 5.");
}
