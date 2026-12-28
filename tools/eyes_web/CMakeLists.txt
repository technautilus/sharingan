# The page with the living eye. Emscripten turns the engine of the watch into WebAssembly, once for every pack:
#
#   emcmake cmake -S tools/eyes_web -B build/eyes_web -G Ninja && cmake --build build/eyes_web
#   open build/eyes_web/page/index.html
#
# The page is a folder of plain files. It needs no server: a browser opens index.html from the disk as well.
#
# Without emcmake the same functions of C are built for this computer, each pack behind small programs that play a
# scene: scene_<pack> is built as the page is, and plain_<pack> as the watch and the tests are, without styles that change
# while it runs. test/same_pictures.mjs and test/styles.mjs hold their pictures against each other: see README.md.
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

# own_eyes.cpp brings the table of the eyes. The shelf of the editor is every drawing of the repository.
file(GLOB shelf CONFIGURE_DEPENDS "${CMAKE_CURRENT_LIST_DIR}/../eyes/patterns/*.py")
list(TRANSFORM shelf REPLACE "^.*/(.*)\\.py$" "\\1")
list(REMOVE_ITEM shelf __init__)
list(JOIN shelf "," shelf)
eyes_parts(style_files styles)
list(JOIN style_files "," style_files)
eyes_parts(character_files characters)
list(JOIN character_files "," character_files)
# The editor offers every change that changes/changes.h includes, whatever the pack names.
eyes_parts(change_files changes)
file(READ "${eyes}/changes/changes.h" list_text)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${eyes}/changes/changes.h")
set(every_change "")
foreach(name ${change_files})
    if("${list_text}" MATCHES "#include \"${name}.h\"")
        eyes_class(class changes ${name})
        list(APPEND every_change ${class})
    endif()
endforeach()
list(JOIN every_change "," every_change)

# With LIVE as an option behind its sources an eye can have a style and a character that the pack does not name.
function(add_eye name pack)
    cmake_parse_arguments(eye "LIVE" "" "" ${ARGN})
    add_executable(${name} eye_api.cpp own_character.cpp own_eyes.cpp own_style.cpp ${eyes_engine} ${eye_UNPARSED_ARGUMENTS})
    if(eye_LIVE)
        target_compile_definitions(${name} PRIVATE EYES_STYLES_LIVE EYES_CHARACTERS_LIVE EYES_ORDER_GIVEN)
    endif()
    target_compile_features(${name} PRIVATE cxx_std_20)
    target_compile_options(${name} PRIVATE -Wall -Wextra ${eyes_engine_options})
    target_include_directories(${name} PRIVATE "${CMAKE_CURRENT_LIST_DIR}" "${eyes}" "${eyes}/../..")
    target_compile_definitions(${name} PRIVATE EYES_PACK=${pack} EYES_SHELF=${shelf}
                               EYES_STYLE_FILES=${style_files} EYES_CHARACTER_FILES=${character_files}
                               EYES_EVERY_CHANGE=${every_change})
endfunction()

if(NOT EMSCRIPTEN)
    foreach(pack ${packs})
        add_eye(scene_${pack} ${pack} test/scene.cpp LIVE)
        add_eye(plain_${pack} ${pack} test/scene.cpp)
    endforeach()
    # The packs that test/styles.mjs has written: each names a style that the editor of the page has written.
    set(EYES_WEB_WRITTEN "" CACHE PATH "A folder with packs of the test of the styles")
    if(EYES_WEB_WRITTEN)
        file(RELATIVE_PATH written "${eyes}/packs" "${EYES_WEB_WRITTEN}")
        foreach(pack ${packs})
            add_eye(written_${pack} ${written}/${pack} test/scene.cpp)
        endforeach()
    endif()
    return()
endif()

set(page "${CMAKE_CURRENT_BINARY_DIR}/page")
get_filename_component(tests "${CMAKE_CURRENT_LIST_DIR}/../../tests" ABSOLUTE)
# All of a module is in its one script, the machine code too: so it can be read from the disk. Its name is that of the
# function that makes it. Node is for the tests.
set(module -O2 --no-entry -sMODULARIZE=1 -sSINGLE_FILE=1 -sENVIRONMENT=web,worker,node -sALLOW_MEMORY_GROWTH=1
           -sEXPORTED_RUNTIME_METHODS=UTF8ToString,HEAPU8,HEAPF32)
foreach(pack ${packs})
    add_eye(pack_${pack} ${pack} pack_api.cpp LIVE)
    set_target_properties(pack_${pack} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${page}")
    target_link_options(pack_${pack} PRIVATE ${module} -sEXPORT_NAME=pack_${pack} -sFILESYSTEM=0)

    # The cost sheet, which the test tests/eye_cost_test.cpp makes. It reads a file.
    add_eye(cost_${pack} ${pack} cost.cpp pack_api.cpp LIVE)
    set_target_properties(cost_${pack} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${page}")
    target_compile_definitions(cost_${pack} PRIVATE COST_MEASURED="/cost_measured.txt")
    target_link_options(cost_${pack} PRIVATE ${module} -sEXPORT_NAME=cost_${pack}
                        "SHELL:--embed-file \"${tests}/cost_measured.txt@/cost_measured.txt\"")
    set_property(TARGET cost_${pack} APPEND PROPERTY LINK_DEPENDS "${tests}/cost_measured.txt")
endforeach()

# A pack that is gone leaves the page: an older build may have made its modules.
file(GLOB modules RELATIVE "${page}" "${page}/pack_*.js" "${page}/cost_*.js")
foreach(module ${modules})
    string(REGEX REPLACE "^(pack|cost)_(.*)\\.js$" "\\2" pack "${module}")
    if(NOT pack IN_LIST packs)
        file(REMOVE "${page}/${module}")
    endif()
endforeach()

file(GLOB files CONFIGURE_DEPENDS "page/*.*")
foreach(file ${files})
    get_filename_component(name "${file}" NAME)
    configure_file("${file}" "${page}/${name}" COPYONLY)
endforeach()
list(JOIN packs "\", \"" names)
file(CONFIGURE OUTPUT "${page}/packs.js" CONTENT "// Written by CMake.\nconst PACKS = [\"${names}\"];\n")

# What the page says, in every language, with the names of the eyes from the pages of the packs.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
file(GLOB words CONFIGURE_DEPENDS "page/words/*.js")
file(GLOB of_packs CONFIGURE_DEPENDS "${eyes}/packs/*/README.md" "${eyes}/packs/*/pack.h"
     "${eyes}/packs/*/pack.bin" "${eyes}/packs/eye_designs.cpp" "${eyes}/CREDITS.md")
add_custom_command(OUTPUT "${page}/words.js"
    COMMAND Python3::Interpreter "${CMAKE_CURRENT_LIST_DIR}/words.py" "${page}/words.js" ${packs}
    DEPENDS words.py ../readme_media/eye_list.py ../eyes/write_packs.py ${words} ${of_packs}
    VERBATIM)
add_custom_target(words ALL DEPENDS "${page}/words.js")
