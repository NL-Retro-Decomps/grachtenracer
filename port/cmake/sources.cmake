# The original source includes its headers next to each other ("gameinfo.h"), so
# a changed header must sit in the same folder as the files that use it. The
# build therefore copies src/ to one tree and puts the files of port/src/ on
# top. Edit the files in src/ and port/src/, never the copies.
set(GAME_TREE ${CMAKE_CURRENT_BINARY_DIR}/game-src)
set(ORIGINAL_SRC ${CMAKE_CURRENT_SOURCE_DIR}/../src)
set(PORT_SRC ${CMAKE_CURRENT_SOURCE_DIR}/src)

function(copy_source file)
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
