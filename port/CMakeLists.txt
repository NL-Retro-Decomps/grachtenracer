# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 The Grachten Racer decomp contributors
# Additional attribution term under GPL section 7(b): see NOTICE.md
# The port of Grachten Racer to modern systems. README.md says how to build it.
cmake_minimum_required(VERSION 3.24)
project(grachtenracer_port CXX C)

# The original code counts on 4-byte pointers and longs: it checks its class
# sizes when it compiles.
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    message(FATAL_ERROR "The port is 32-bit for now. On Linux: cmake --preset linux. "
        "With Visual Studio: cmake --preset windows.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo)
endif()

# The game throws one when a file isn't there.
if(EMSCRIPTEN)
    add_compile_options(-fwasm-exceptions)
    add_link_options(-fwasm-exceptions)
endif()

include(cmake/sources.cmake)

# In GCC the vector would be gone before its first use: only VC6 keeps it to the
# end of the function, and naming it there changes the machine code.
patch_source(game/usepowerupbehaviour.cpp
    "const MESize2& direction = (const MESize2&) (const MEVector2&) theirs.Difference(mine).Normalized()"
    "MESize2 direction = (const MESize2&) (const MEVector2&) theirs.Difference(mine).Normalized()")

# These are inline in their file and used in others. VC6 keeps a copy for them,
# today's compilers don't.
patch_source(game/unknowns.cpp
    "inline unsigned int CEntryBuffer::GetCount() const" "unsigned int CEntryBuffer::GetCount() const")
patch_source(game/missilecontrol.cpp
    "MEVector2 GetGroundPosition(const MEVector3& p_position);" "#include \"pathvectors.h\"")

# The original never sets this flag at first, so whether a new text is laid out
# once more depends on what was in memory. That is nearly always "yes".
patch_source(engine/metextcontrol.cpp
    "m_width(0.0f), m_height(0)" "m_changed(true), m_width(0.0f), m_height(0)")

# The same: whether the part of a model has had its light. Without it some parts
# would stay unlit, depending on what was in memory.
patch_source(engine/memodelpart.cpp
    "m_name(\"?\")\n{" "m_name(\"?\")\n{\n    m_lit = false;")

# The same: how fast the camera of the menus turns. The menu reads it before the camera has
# moved once, and with the wrong thing in memory the camera is nowhere for good.
patch_source(engine/mepivotfocuscam.cpp
    "m_speed(0.001f), m_turnSound(NULL)" "m_turnSpeed(0.0f), m_speed(0.001f), m_turnSound(NULL)")

# Other files use these two as well, so a compiler has to make them.
patch_source(engine/meface.cpp "inline MEFace::MEFace()" "MEFace::MEFace()")
patch_source(engine/melightcontrol.cpp "inline MELightControl::~MELightControl()" "MELightControl::~MELightControl()")

# On a wide screen (platform/widescreen.h) a race goes on beside the 4 by 3 screen of the
# original: the instruments and the map are at the edges, the numbers of the countdown
# come from there, the sun is still seen there, and so are the houses.
patch_source(game/ingameinfocontrol_draw.cpp
    "MESize2(-0.01f, ScreenAspect()" "MESize2(-0.01f - PortSideSpace(), ScreenAspect()")
patch_source(game/ingameinfocontrol_draw.cpp
    "- m_frameSize.m_x * 0.5f - 0.01f, m_frame" "- m_frameSize.m_x * 0.5f - 0.01f + PortSideSpace(), m_frame")
patch_source(game/ingameinfocontrol.cpp
    "/ g_countdownIn * (width + 0.5f)" "/ g_countdownIn * (width + 0.5f + PortSideSpace())")
patch_source(game/ingameinfocontrol.cpp
    "- g_countdownOut) * (width + 0.5f) - width;" "- g_countdownOut) * (width + 0.5f + PortSideSpace()) - width - PortSideSpace();")
patch_source(game/ingameinfocontrol.cpp
    "        x = -width;" "        x = -width - PortSideSpace();")
patch_source(engine/melensflarecontrol.cpp
    "light.m_z <= 0.0f || screen.m_x <= 0.0f)" "light.m_z <= 0.0f)")
patch_source(engine/melensflarecontrol.cpp
    "screen.m_x >= width ||" "screen.m_x <= -width * PortSideSpace() || screen.m_x >= width * (1.0f + PortSideSpace()) ||")
patch_source(game/sector.cpp
    "float fov = g_3dAPI->m_fovX;" "float fov = PortWideAngle(g_3dAPI->m_fovX);")
# In the enhanced game (platform/settings.h) a race can be seen farther, with less fog. Each
# frame asks, because the player can switch it during the race.
patch_source(game/gamemodule.cpp
    "g_3dAPI->SetPerspective(0.1f, m_viewDistance, m_camera->GetFieldOfView());"
    "MEFog fog = !g_objectList.m_stage ? MEFog(0) : g_objectList.m_stage->m_fog;
    if (!PortFogRange(&fog.m_start, &fog.m_end)) {
        fog.m_mode = 0;
    }
    g_world->SetFog(fog);
    g_3dAPI->SetPerspective(0.1f, PortViewDistance(m_viewDistance), m_camera->GetFieldOfView());")
patch_source(game/level.cpp
    "MarkVisible(m_cameraSector, p_view, 10);" "MarkVisible(m_cameraSector, p_view, PortSectorDepth(10));")
# That view has hundreds of blocks of water, and the time of the original's bubble sort goes up
# with the square of them. This one gives the same order: both keep equal ones as they were.
patch_source(game/watercontrol.cpp
    "SortNearestFirst(m_visibleNodes.begin(), m_visibleNodes.end());"
    "std::stable_sort(m_visibleNodes.begin(), m_visibleNodes.end(), IsNearer);")
# The enhanced game has waves on all of the water.
patch_source(game/watercontrol.cpp
    "    int vertices = 0; // name guessed
    int indices = 0;  // name guessed
"
    "    if (PortGetWater() == PORT_WATER_FINE) {
        PortDrawFineWater(this, view, steps, phase);
        return;
    }
    int vertices = 0; // name guessed
    int indices = 0;  // name guessed
")
patch_source(game/watercontrol.cpp
    "#include \"watercontrol.h\"
"
    "#include \"watercontrol.h\"
#include \"finewater.h\"
")

# The shutter has a picture of 4 by 3, so it gets black sides.
patch_source(game/shuttercontrol.cpp
    "MEDrawRectangle(0.0f, position.m_y, 1.0f, 1.0f, &m_panel, &g_colorWhite);"
    "MEDrawRectangle(0.0f, position.m_y, 1.0f, 1.0f, &m_panel, &g_colorWhite);
        if (PortSideSpace() > 0.0f) {
            MEDrawRectangle(-PortSideSpace(), position.m_y, PortSideSpace(), 1.0f, &m_panel, &g_colorBlack);
            MEDrawRectangle(1.0f, position.m_y, PortSideSpace(), 1.0f, &m_panel, &g_colorBlack);
        }")

# The drops of spray get random numbers of their own, see compare/racelog.h.
patch_source(engine/meparticlesystem.cpp
    "#include \"engine/memath.h\""
    "#include \"engine/memath.h\"
float RaceLogSpray(float p_max);
#define MERandomFloat RaceLogSpray")

# A damaged file must not keep the game from starting. The original closes one that is
# too small twice, and never gets to the end of one that was cut off.
patch_source(game/gameinfoparamsopen.cpp
    "fclose(m_file);
            MEDebugPrint" "fclose(m_file);
            m_file = NULL;
            MEDebugPrint")
patch_source(game/gameinfoparams.cpp
    "return GetReader()->m_depth > m_outerDepth;"
    "return GetReader()->m_depth > m_outerDepth && CanRead(*GetReader());")

# Typed text comes from SDL, already in letters: gameshow.cpp adds it.
patch_source(game/editcontrol.cpp
    "ToAscii(p_key, 0, keys, (LPWORD) ch, 0) > 0" "false")

# The original asks for GetBackChoice by its place in VC6's table of virtual
# functions. Other compilers have something else there.
patch_source(game/menumodule.cpp
    "void** vtable = *(void***) this; // name guessed
                    return ((int (__fastcall *)(CMenuModule*)) vtable[9])(this);"
    "return GetBackChoice();")

# Files of src/ that build as they are, or that port/src/ has its own version of.
game_sources(GAME_SOURCES
    engine/assets/meiffid.cpp
    engine/audio/meaudio.cpp
    engine/audio/meaudioconfig.cpp
    engine/audio/menullaudio.cpp
    engine/currentworld.cpp
    engine/genesis.cpp
    engine/iffids/ids_00464ef0.cpp
    engine/iffids/ids_0046b210.cpp
    engine/iffids/ids_0046e5c0.cpp
    engine/iffids/ids_00473420.cpp
    engine/iffids/ids_00474ba0.cpp
    engine/iffids/ids_00477f10.cpp
    engine/iffids/ids_0047c510.cpp
    engine/iffids/ids_0047ec40.cpp
    engine/iffids/ids_004816c0.cpp
    engine/iffids/ids_00482d40.cpp
    engine/iffids/ids_00484a90.cpp
    engine/iffids/ids_00488990.cpp
    engine/iffids/ids_0048e740.cpp
    engine/iffids/ids_00492d70.cpp
    engine/iffids/ids_00495200.cpp
    engine/iffids/ids_00497170.cpp
    engine/iffids/ids_004a8be0.cpp
    engine/iffids/ids_004acbe0.cpp
    engine/me3dapi.cpp
    engine/me3dstack.cpp
    engine/me3dswapi.cpp
    engine/meambientlightcontrol.cpp
    engine/mebackground.cpp
    engine/meboundingbox.cpp
    engine/mecameracontrol.cpp
    engine/mecameratarget.cpp
    engine/mecolor.cpp
    engine/mecontainercontrol.cpp
    engine/mecontrol.cpp
    engine/mecpu.cpp
    engine/med3denum.cpp
    engine/medefvertexbuffer.cpp
    engine/medirectionallight.cpp
    engine/medisplayconfig.cpp
    engine/meface.cpp
    engine/mefacebuilder.cpp
    engine/mefile.cpp
    engine/megravityactuator.cpp
    engine/meimage.cpp
    engine/meinputdevice.cpp
    engine/meinputsystem.cpp
    engine/mejoystick.cpp
    engine/mekeyboard.cpp
    engine/melensflarecontrol.cpp
    engine/melight.cpp
    engine/melightcontrol.cpp
    engine/meline.cpp
    engine/melines.cpp
    engine/mematerial.cpp
    engine/memath.cpp
    engine/memodel.cpp
    engine/memodelcontrol.cpp
    engine/memodelfile.cpp
    engine/memodellist.cpp
    engine/memodelloader.cpp
    engine/memodelpart.cpp
    engine/memouse.cpp
    engine/memtransform.cpp
    engine/menavigator.cpp
    engine/meparticlesystem.cpp
    engine/mephysicscollision.cpp
    engine/mephysicsnavigator.cpp
    engine/mepivotfocuscam.cpp
    engine/meplane.cpp
    engine/meplanelist.cpp
    engine/mepointlightcontrol.cpp
    engine/mepolygon.cpp
    engine/mequaternion.cpp
    engine/mereferencable.cpp
    engine/mescriptreader.cpp
    engine/meskyboxcontrol.cpp
    engine/mesphere.cpp
    engine/mesplinenavigator.cpp
    engine/mespringactuator.cpp
    engine/mesprites.cpp
    engine/mestrafingcamera.cpp
    engine/metextcontrol.cpp
    engine/metexture.cpp
    engine/metextureinfo.cpp
    engine/metexturelist.cpp
    engine/metransformaxes.cpp
    engine/meutil.cpp
    engine/mevector2.cpp
    engine/mevector3.cpp
    engine/mevertexindexbuffer.cpp
    engine/meworld.cpp
    engine/unknown_004a89e0.cpp
    game/3dmenucontrol.cpp
    game/aipathids.cpp
    game/ambientsoundcontrol.cpp
    game/antibackflipbehaviour.cpp
    game/appentry.cpp
    game/avoidboatsbehaviour.cpp
    game/awardmodule.cpp
    game/behaviour.cpp
    game/behaviourset.cpp
    game/boatcamera.cpp
    game/boatcontrol.cpp
    game/bridgebounds.cpp
    game/canalbounds.cpp
    game/championshipmenu.cpp
    game/championshipracemodule.cpp
    game/charactermenu.cpp
    game/chasecamera.cpp
    game/collisionavoidancebehaviour.cpp
    game/controller.cpp
    game/controlsmenu.cpp
    game/creditsmodule.cpp
    game/demomodule.cpp
    game/difficultymenu.cpp
    game/directorcamera.cpp
    game/editcontrol.cpp
    game/enhancedmenu.cpp
    game/finewater.cpp
    game/fixedcamera.cpp
    game/floatingcontrol.cpp
    game/game.cpp
    game/gameconfig.cpp
    game/gameinfo.cpp
    game/gameinfoparams.cpp
    game/gameinfoparamsopen.cpp
    game/gamemodule.cpp
    game/gamestrings.cpp
    game/grachtenapp.cpp
    game/helicamera.cpp
    game/helptextcontrol.cpp
    game/highscoremodule.cpp
    game/highscoretable.cpp
    game/iffids.cpp
    game/iffids/ids_0040ccd0.cpp
    game/iffids/ids_0040db40.cpp
    game/iffids/ids_00413480.cpp
    game/iffids/ids_00423250.cpp
    game/iffids/ids_004302d0.cpp
    game/iffids/ids_0043adc0.cpp
    game/iffids/ids_0043fbc0.cpp
    game/iffids/ids_00441490.cpp
    game/iffids/ids_00449150.cpp
    game/iffids/ids_0044d8b0.cpp
    game/iffids/ids_00452f30.cpp
    game/iffids/ids_00458120.cpp
    game/iffids/ids_0045f8d0.cpp
    game/iffids4.cpp
    game/ingameinfocontrol.cpp
    game/ingameinfocontrol_draw.cpp
    game/ingameinfocontrol_setupinfo3.cpp
    game/itemlistsource.cpp
    game/itemsource.cpp
    game/jumppickup.cpp
    game/keydef.cpp
    game/level.cpp
    game/loadbridgebounds.cpp
    game/machobehaviour.cpp
    game/mainmenu.cpp
    game/meiffid.cpp
    game/menuitems.cpp
    game/menumodule.cpp
    game/minecontrol.cpp
    game/minepickup.cpp
    game/missilecontrol.cpp
    game/missilepickup.cpp
    game/missiletrail.cpp
    game/module.cpp
    game/moviemodule.cpp
    game/modulemusic.cpp
    game/music.cpp
    game/newprofilemenu.cpp
    game/objectlist.cpp
    game/optionsmenu.cpp
    game/path.cpp
    game/pathfollowingbehaviour.cpp
    game/pedaltothemetalbehaviour.cpp
    game/pickup.cpp
    game/pickupbase.cpp
    game/pickupcontrol.cpp
    game/profilemenu.cpp
    game/raceinput.cpp
    game/racemodule.cpp
    game/racerai.cpp
    game/ripplingtextcontrol.cpp
    game/sector.cpp
    game/shuttercontrol.cpp
    game/simplemenu.cpp
    game/sound.cpp
    game/soundvolumemenu.cpp
    game/speedlimitbehaviour.cpp
    game/staticcreditsmodule.cpp
    game/stayonpathbehaviour.cpp
    game/sweptcollision.cpp
    game/textboxcontrol.cpp
    game/torpedocontrol.cpp
    game/torpedopickup.cpp
    game/trackmenu.cpp
    game/unknown_00464eb0.cpp
    game/unknowns.cpp
    game/uprighttransform.cpp
    game/usepowerupbehaviour.cpp
    game/usercontroller.cpp
    game/waterarea.cpp
    game/watercontrol.cpp
    game/waterphysics.cpp
    stubs/winmain.cpp
)

# Finds the game's files. It has no game code in it, so it is built without
# compat/vc6.h, which the standard <filesystem> can't be read after.
add_library(files STATIC platform/files.cpp)
# The same goes for the mixer.
add_library(mixer STATIC platform/mixer.cpp)
target_include_directories(mixer PUBLIC platform)
# And for the videos, with the decoder.
add_library(movie STATIC platform/movie.cpp third_party/pl_mpeg/pl_mpeg.c)
target_include_directories(movie PUBLIC platform PRIVATE third_party/pl_mpeg)

add_library(game STATIC ${GAME_SOURCES}
    compat/cfile.cpp
    compat/cstring.cpp
    compare/racelog.cpp
    platform/clock.cpp
    platform/mesdlaudio.cpp
    platform/meframe.cpp
    platform/mesdlinput.cpp
    platform/mesdljoystick.cpp
    platform/settings.cpp
    platform/widescreen.cpp
)
if(EMSCRIPTEN)
    target_sources(game PRIVATE platform/mewebgl.cpp)
else()
    target_sources(game PRIVATE platform/mesdlgpu.cpp)
endif()
if(MSVC)
    set(SPECIALIZE "/FI${CMAKE_CURRENT_SOURCE_DIR}/compat/specialize.h")
else()
    set(SPECIALIZE "-include;${CMAKE_CURRENT_SOURCE_DIR}/compat/specialize.h")
endif()
set_source_files_properties(
    ${GAME_TREE}/game/textboxcontrol.cpp
    ${GAME_TREE}/game/loadbridgebounds.cpp
    ${GAME_TREE}/game/iffids/ids_0043adc0.cpp
    PROPERTIES COMPILE_OPTIONS "${SPECIALIZE}")
target_include_directories(game PUBLIC ${GAME_TREE} compat platform)
if(NOT WIN32)
    target_include_directories(game PUBLIC compat/linux)
    target_sources(game PRIVATE compat/linux/windows.cpp)
endif()
if(MSVC)
    # x87 maths, like the original.
    target_compile_options(game PUBLIC /arch:IA32 /fp:precise /FI${CMAKE_CURRENT_SOURCE_DIR}/compat/vc6.h)
    target_compile_definitions(game PUBLIC _CRT_SECURE_NO_WARNINGS)
else()
    # The original reads one type as another in many places, and now and then
    # asks whether "this" is NULL.
    if(NOT EMSCRIPTEN)
        target_compile_options(game PUBLIC -mfpmath=387)
    endif()
    target_compile_options(game PUBLIC -fno-strict-aliasing -fno-delete-null-pointer-checks
        "$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/compat/vc6.h>"
        -Wno-unknown-pragmas -Wno-unused-result)
endif()

# SDL3: the installed one if there is one for 32-bit programs, else its source.
option(PORT_SYSTEM_SDL "Use the SDL3 of the system" OFF)
if(PORT_SYSTEM_SDL)
    find_package(SDL3 REQUIRED CONFIG)
else()
    include(FetchContent)
    set(SDL_SHARED OFF CACHE BOOL "" FORCE)
    set(SDL_STATIC ON CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    # Only for programs that send fake key presses.
    set(SDL_X11_XTEST OFF CACHE BOOL "" FORCE)
    set(SDL_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(SDL3
        URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-3.4.22.tar.gz
        URL_HASH SHA256=60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427
    )
    FetchContent_MakeAvailable(SDL3)
endif()

target_link_libraries(mixer PUBLIC SDL3::SDL3)
target_link_libraries(movie PUBLIC mixer)
target_link_libraries(game PUBLIC files mixer movie SDL3::SDL3)

add_executable(grachtenracer main.cpp boatshow.cpp gameshow.cpp trackshow.cpp)
target_link_libraries(grachtenracer PRIVATE game)
if(NOT EMSCRIPTEN) # there the page asks for the game
    target_sources(grachtenracer PRIVATE chooser.cpp licence.cpp)
endif()
if(WIN32)
    # No black console window beside the game.
    set_target_properties(grachtenracer PROPERTIES WIN32_EXECUTABLE ON)
    if(MSVC)
        target_sources(grachtenracer PRIVATE platform/program.manifest)
        target_link_options(grachtenracer PRIVATE /MANIFESTUAC:NO)
    else()
        enable_language(RC)
        target_sources(grachtenracer PRIVATE platform/program.rc)
        set_source_files_properties(platform/program.rc PROPERTIES
            OBJECT_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/platform/program.manifest)
    endif()
endif()
# Include the license and attribution files in every build directory.
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../LICENSE ${CMAKE_CURRENT_BINARY_DIR}/LICENSE COPYONLY)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../NOTICE.md ${CMAKE_CURRENT_BINARY_DIR}/NOTICE.md COPYONLY)
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../LICENSES/MIT.txt ${CMAKE_CURRENT_BINARY_DIR}/LICENSES/MIT.txt COPYONLY)

if(EMSCRIPTEN)
    # The page starts it, once the player's files are there.
    target_link_options(grachtenracer PRIVATE -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -sALLOW_MEMORY_GROWTH
        -sINITIAL_MEMORY=128MB -sSTACK_SIZE=1MB -sINVOKE_RUN=0 -sEXIT_RUNTIME -sFORCE_FILESYSTEM -lidbfs.js
        "-sEXPORTED_RUNTIME_METHODS=callMain,FS,IDBFS")
    foreach(file cd.js game.js index.html index.js savedgames.js)
        configure_file(web/${file} ${CMAKE_CURRENT_BINARY_DIR}/site/${file} COPYONLY)
    endforeach()
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../LICENSE ${CMAKE_CURRENT_BINARY_DIR}/site/LICENSE COPYONLY)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../NOTICE.md ${CMAKE_CURRENT_BINARY_DIR}/site/NOTICE.md COPYONLY)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/../LICENSES/MIT.txt ${CMAKE_CURRENT_BINARY_DIR}/site/LICENSES/MIT.txt COPYONLY)
    set_target_properties(grachtenracer PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/site)
endif()

# For packages, such as the Flatpak. The downloads of release/ are one program without all this.
if(UNIX AND NOT APPLE AND NOT EMSCRIPTEN)
    include(GNUInstallDirs)
    set(APP nl.retrodecomps.grachtenracer)
    install(PROGRAMS $<TARGET_FILE:grachtenracer> DESTINATION ${CMAKE_INSTALL_BINDIR} RENAME grachtenracer-port)
    install(FILES flatpak/${APP}.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
    install(FILES flatpak/${APP}.metainfo.xml DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo)
    install(FILES flatpak/${APP}.svg DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps)
    set(LICENSES ${CMAKE_INSTALL_DATADIR}/licenses/${APP})
    install(FILES ../LICENSE ../NOTICE.md DESTINATION ${LICENSES})
    install(FILES ../LICENSES/MIT.txt DESTINATION ${LICENSES}/LICENSES)
    install(FILES third_party/pl_mpeg/LICENSE DESTINATION ${LICENSES} RENAME LICENSE.pl_mpeg)
    if(NOT PORT_SYSTEM_SDL)
        install(FILES ${sdl3_SOURCE_DIR}/LICENSE.txt DESTINATION ${LICENSES} RENAME LICENSE.SDL3)
    endif()
endif()

enable_testing()
add_executable(port_tests tests/tests.cpp)
target_link_libraries(port_tests PRIVATE game)
add_test(NAME port_tests COMMAND port_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests/game)
if(EMSCRIPTEN)
    # In Node, with the files of the computer.
    target_link_options(port_tests PRIVATE -sNODERAWFS -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB -sEXIT_RUNTIME)
    add_test(NAME cd_images COMMAND ${CMAKE_CROSSCOMPILING_EMULATOR} ${CMAKE_CURRENT_SOURCE_DIR}/tests/cd_test.js)
    add_test(NAME saved_games COMMAND ${CMAKE_CROSSCOMPILING_EMULATOR} ${CMAKE_CURRENT_SOURCE_DIR}/tests/savedgames_test.js)
else()
    # Copying a game to an empty folder.
    set(COPIES ${CMAKE_CURRENT_BINARY_DIR}/copies)
    add_test(NAME empty_folder COMMAND ${CMAKE_COMMAND} -E rm -rf ${COPIES})
    add_test(NAME empty_folder_made COMMAND ${CMAKE_COMMAND} -E make_directory ${COPIES})
    add_test(NAME copy_game COMMAND port_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests/game ${COPIES})
    set_tests_properties(empty_folder_made PROPERTIES DEPENDS empty_folder)
    set_tests_properties(copy_game PROPERTIES DEPENDS empty_folder_made)
    # The program itself starts and reads a game folder.
    add_test(NAME list COMMAND grachtenracer --list --game ${CMAKE_CURRENT_SOURCE_DIR}/tests/game)
endif()
