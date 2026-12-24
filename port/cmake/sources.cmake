# The original source includes its headers next to each other ("gameinfo.h"), so
# a changed header must sit in the same folder as the files that use it. The
# build therefore copies src/ to one tree and puts the files of port/src/ on
# top. Edit the files in src/ and port/src/, never the copies.
set(GAME_TREE ${CMAKE_CURRENT_BINARY_DIR}/game-src)
set(ORIGINAL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/../src)
set(PORT_SRC ${CMAKE_CURRENT_SOURCE_DIR}/src)

# patch_source(file old new): one small change in the copy of a file of src/, where
# a version of its own would be too much. The old text has to be there.
function(patch_source file old new)
    set_property(GLOBAL APPEND PROPERTY PATCHED_SOURCES ${file})
    set_property(GLOBAL PROPERTY PATCH_OLD_${file} "${old}")
    set_property(GLOBAL PROPERTY PATCH_NEW_${file} "${new}")
endfunction()

function(copy_patched_source file)
    get_property(old GLOBAL PROPERTY PATCH_OLD_${file})
    get_property(new GLOBAL PROPERTY PATCH_NEW_${file})
    file(READ ${ORIGINAL_SRC}/${file} text)
    string(FIND "${text}" "${old}" found)
    if(found EQUAL -1)
        message(FATAL_ERROR "src/${file} changed: patch_source in CMakeLists.txt doesn't find its text.")
    endif()
    string(REPLACE "${old}" "${new}" text "${text}")
    # Only written when it is different, so that it isn't compiled again every time.
    set(before)
    if(EXISTS ${GAME_TREE}/${file})
        file(READ ${GAME_TREE}/${file} before)
    endif()
    if(NOT before STREQUAL text)
        file(WRITE ${GAME_TREE}/${file} "${text}")
    endif()
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${ORIGINAL_SRC}/${file})
endfunction()

function(copy_source file)
    get_property(patched GLOBAL PROPERTY PATCHED_SOURCES)
    if(file IN_LIST patched)
        copy_patched_source(${file})
        return()
    endif()
    if(EXISTS ${PORT_SRC}/${file})
        configure_file(${PORT_SRC}/${file} ${GAME_TREE}/${file} COPYONLY)
    else()
        configure_file(${ORIGINAL_SRC}/${file} ${GAME_TREE}/${file} COPYONLY)
    endif()
endfunction()

# game_sources(OUT files...): copies all headers and the named .cpp files, and
# sets OUT to the copies.
function(game_sources out)
    file(GLOB_RECURSE headers CONFIGURE_DEPENDS RELATIVE ${ORIGINAL_SRC} ${ORIGINAL_SRC}/*.h)
    file(GLOB_RECURSE port_headers CONFIGURE_DEPENDS RELATIVE ${PORT_SRC} ${PORT_SRC}/*.h)
    list(APPEND headers ${port_headers})
    list(REMOVE_DUPLICATES headers)
    set(result)
    foreach(file IN LISTS headers ARGN)
        copy_source(${file})
    endforeach()
    foreach(file IN LISTS ARGN)
        list(APPEND result ${GAME_TREE}/${file})
    endforeach()
    set(${out} ${result} PARENT_SCOPE)
endfunction()
