# The page with the living eye. Emscripten turns the engine of the watch into WebAssembly, once for every pack:
#
#   emcmake cmake -S tools/eyes_web -B build/eyes_web -G Ninja && cmake --build build/eyes_web
#   open build/eyes_web/page/index.html
#
# The page is a folder of plain files. It needs no server: a browser opens index.html from the disk as well.
#
# Without emcmake the same functions of C are built for this computer, each pack behind a small program that plays a
# scene. test/same_pictures.mjs holds the pictures of the page against those: see README.md.
cmake_minimum_required(VERSION 3.21)
project(eyes_web LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
include("${CMAKE_CURRENT_LIST_DIR}/../eyes_preview/engine.cmake")

set(EYES_WEB_PACKS "" CACHE STRING "The packs of the page, separated by semicolons: all of them without this")
eyes_packs(packs)
if(EYES_WEB_PACKS)
    set(packs ${EYES_WEB_PACKS})
elseif("uchiha" IN_LIST packs)
    # The watch as it comes is the first.
    list(REMOVE_ITEM packs uchiha)
    list(PREPEND packs uchiha)
endif()

function(add_eye name pack)
    add_executable(${name} eye_api.cpp ${eyes_engine} ${ARGN})
    target_compile_features(${name} PRIVATE cxx_std_20)
    target_compile_options(${name} PRIVATE -Wall -Wextra ${eyes_engine_options})
    target_include_directories(${name} PRIVATE "${CMAKE_CURRENT_LIST_DIR}" "${eyes}")
    target_compile_definitions(${name} PRIVATE EYES_PACK=${pack})
endfunction()

if(NOT EMSCRIPTEN)
    foreach(pack ${packs})
        add_eye(scene_${pack} ${pack} test/scene.cpp)
    endforeach()
    return()
endif()

set(page "${CMAKE_CURRENT_BINARY_DIR}/page")
foreach(pack ${packs})
    # All of a pack is in its one script, the machine code too: so it can be read from the disk. Its name is that of
    # the function that makes it. Node is for the test.
    add_eye(pack_${pack} ${pack})
    set_target_properties(pack_${pack} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${page}")
    target_link_options(pack_${pack} PRIVATE -O2 --no-entry -sMODULARIZE=1 -sEXPORT_NAME=pack_${pack} -sSINGLE_FILE=1
                        -sENVIRONMENT=web,node -sALLOW_MEMORY_GROWTH=1 -sFILESYSTEM=0
                        -sEXPORTED_RUNTIME_METHODS=UTF8ToString,HEAPU8)
endforeach()

file(GLOB files CONFIGURE_DEPENDS "page/*")
foreach(file ${files})
    get_filename_component(name "${file}" NAME)
    configure_file("${file}" "${page}/${name}" COPYONLY)
endforeach()
list(JOIN packs "\", \"" names)
file(CONFIGURE OUTPUT "${page}/packs.js" CONTENT "// Written by CMake.\nconst PACKS = [\"${names}\"];\n")
