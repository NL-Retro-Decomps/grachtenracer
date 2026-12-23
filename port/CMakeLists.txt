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

include(cmake/sources.cmake)

# Files of src/ that build as they are, or that port/src/ has its own version of.
game_sources(GAME_SOURCES
    engine/assets/meiffid.cpp
    engine/audio/meaudio.cpp
    engine/currentworld.cpp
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
    engine/medefvertexbuffer.cpp
    engine/medirectionallight.cpp
    engine/meface.cpp
    engine/mefacebuilder.cpp
    engine/mefile.cpp
    engine/megravityactuator.cpp
    engine/meimage.cpp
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
    engine/memtransform.cpp
    engine/menavigator.cpp
    engine/mephysicscollision.cpp
    engine/mephysicsnavigator.cpp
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
    game/gameinfo.cpp
    game/gameinfoparams.cpp
    game/gameinfoparamsopen.cpp
    game/game.cpp
    game/keydef.cpp
    game/unknowns.cpp
)

# Finds the game's files. It has no game code in it, so it is built without
# compat/vc6.h, which the standard <filesystem> can't be read after.
add_library(files STATIC platform/files.cpp)

add_library(game STATIC ${GAME_SOURCES}
    compat/cfile.cpp
    compat/cstring.cpp
    compat/standins.cpp
    platform/mesdlgpu.cpp
)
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
    # The original reads one type as another in many places.
    target_compile_options(game PUBLIC -mfpmath=387 -fno-strict-aliasing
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
        SYSTEM
    )
    FetchContent_MakeAvailable(SDL3)
endif()

target_link_libraries(game PUBLIC files SDL3::SDL3)

add_executable(grachtenracer main.cpp)
target_link_libraries(grachtenracer PRIVATE game)

enable_testing()
add_executable(port_tests tests/tests.cpp)
target_link_libraries(port_tests PRIVATE game)
add_test(NAME port_tests COMMAND port_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests/game)
# The program itself starts and reads a game folder.
add_test(NAME list COMMAND grachtenracer --list --game ${CMAKE_CURRENT_SOURCE_DIR}/tests/game)
