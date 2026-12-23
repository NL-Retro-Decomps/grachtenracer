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
    engine/iffids/ids_00464ef0.cpp
    engine/mequaternion.cpp
    engine/memtransform.cpp
    engine/meplane.cpp
    engine/metransformaxes.cpp
    engine/meutil.cpp
    engine/memath.cpp
    game/gameinfo.cpp
    game/gameinfoparams.cpp
    game/gameinfoparamsopen.cpp
)

add_library(game STATIC ${GAME_SOURCES} compat/cstring.cpp platform/files.cpp)
target_include_directories(game PUBLIC ${GAME_TREE} compat platform)
if(NOT WIN32)
    target_include_directories(game PUBLIC compat/linux)
endif()
if(MSVC)
    # x87 maths, like the original.
    target_compile_options(game PUBLIC /arch:IA32 /fp:precise)
    target_compile_definitions(game PUBLIC _CRT_SECURE_NO_WARNINGS)
else()
    # The original reads one type as another in many places.
    target_compile_options(game PUBLIC -mfpmath=387 -fno-strict-aliasing -Wno-unknown-pragmas -Wno-unused-result)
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

add_executable(grachtenracer main.cpp)
target_link_libraries(grachtenracer PRIVATE game SDL3::SDL3)

enable_testing()
add_executable(port_tests tests/tests.cpp)
target_link_libraries(port_tests PRIVATE game)
add_test(NAME port_tests COMMAND port_tests ${CMAKE_CURRENT_SOURCE_DIR}/tests/game)
