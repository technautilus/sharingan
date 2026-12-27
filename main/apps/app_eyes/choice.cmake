# What a build may choose of the eye. The firmware (main/CMakeLists.txt) and the build on the computer
# (tools/eyes_preview/CMakeLists.txt) both include this file, so both take the same three options:
#
#   -DEYES_PACK=<name>        all that a watch has: a folder of packs/. Without it: uchiha, the watch as it comes.
#   -DEYES_STYLE=<name>       one shape of the eye in place of that of the pack: a file of styles/.
#   -DEYES_CHARACTER=<name>   one character in place of that of the pack: a file of characters/.
#
# CMake keeps an option in its build folder until it is given again: -DEYES_PACK= takes it back. A folder for each
# choice (idf.py -B build/<name> ...) never builds the pack of the last time by mistake.
set(EYES_PACK "" CACHE STRING "Sharingan: the pack of the watch, a folder of main/apps/app_eyes/packs (uchiha without one)")
set(EYES_STYLE "" CACHE STRING "Sharingan: one shape of the eye in place of the pack's, a file of main/apps/app_eyes/styles")
set(EYES_CHARACTER "" CACHE STRING "Sharingan: one character in place of the pack's, a file of main/apps/app_eyes/characters")

# The names of the packs that there are.
function(eyes_packs names)
    file(GLOB files CONFIGURE_DEPENDS "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/packs/*/pack.h")
    set(found "")
    foreach(file ${files})
        get_filename_component(folder "${file}" DIRECTORY)
        get_filename_component(name "${folder}" NAME)
        list(APPEND found "${name}")
    endforeach()
    set(${names} "${found}" PARENT_SCOPE)
endfunction()

# eyes_choice(<definitions> <built>): what choice.h must be told of this build, as definitions for the compiler, and
# one line that says what is built. A name that is not there stops the build here, with a plain word: the compiler
# would only say that it cannot find a file.
function(eyes_choice definitions built)
    set(here "${CMAKE_CURRENT_FUNCTION_LIST_DIR}")
    set(given "")
    set(says "Sharingan: the watch as it comes (the pack uchiha)")
    if(EYES_PACK AND NOT EYES_PACK STREQUAL "uchiha")
        if(NOT EXISTS "${here}/packs/${EYES_PACK}/pack.h")
            eyes_packs(packs)
            list(JOIN packs ", " packs)
            message(FATAL_ERROR "EYES_PACK=${EYES_PACK}: there is no ${here}/packs/${EYES_PACK}/pack.h. The packs are: ${packs}")
        endif()
        list(APPEND given "EYES_PACK=${EYES_PACK}")
        set(says "Sharingan: the pack ${EYES_PACK}")
    endif()
    foreach(part STYLE CHARACTER)
        string(TOLOWER "${part}" folder)
        if(EYES_${part})
            if(NOT EXISTS "${here}/${folder}s/${EYES_${part}}.h")
                message(FATAL_ERROR "EYES_${part}=${EYES_${part}}: there is no ${here}/${folder}s/${EYES_${part}}.h")
            endif()
            list(APPEND given "EYES_BUILD_${part}=${EYES_${part}}")
            string(APPEND says ", with the ${folder} ${EYES_${part}}")
        endif()
    endforeach()
    if(given)
        string(APPEND says ". This build folder keeps that choice until another one is given.")
    endif()
    set(${definitions} "${given}" PARENT_SCOPE)
    set(${built} "${says}" PARENT_SCOPE)
endfunction()
