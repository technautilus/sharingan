# What a build may choose of the eye. The firmware (main/CMakeLists.txt) and the build on the computer
# (tools/eyes_preview/CMakeLists.txt) both include this file, so both take the same three options. The firmware takes them
# for the file that it plays, and the computer compiles them into the engine:
#
#   -DEYES_PACK=<name>        all that a watch has: a folder of packs/. Without it: uchiha, the watch as it comes.
#   -DEYES_STYLE=<name>       one shape of the eye in place of that of the pack: a file of styles/.
#   -DEYES_CHARACTER=<name>   one character in place of that of the pack: a file of characters/.
#
# CMake keeps an option in its build folder until it is given again: -DEYES_PACK= takes it back. A folder for each
# choice (idf.py -B build/<name> ...) never builds the pack of the last time by mistake.
set(EYES_PACK "" CACHE STRING "Irisling: the pack of the watch, a folder of main/apps/app_eyes/packs (uchiha without one)")
set(EYES_STYLE "" CACHE STRING "Irisling: one shape of the eye in place of the pack's, a file of main/apps/app_eyes/styles")
set(EYES_CHARACTER "" CACHE STRING "Irisling: one character in place of the pack's, a file of main/apps/app_eyes/characters")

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

# eyes_parts(<names> <folder>): the names of the parts that there are in styles, characters, effects or changes: every
# file there is one, apart from those that the parts of its folder are made with.
function(eyes_parts names folder)
    set(styles_have styles slot)
    set(characters_have characters slot)
    set(effects_have effects)
    set(changes_have changes)
    file(GLOB files CONFIGURE_DEPENDS "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/${folder}/*.h")
    set(found "")
    foreach(file ${files})
        get_filename_component(name "${file}" NAME_WE)
        if(NOT name IN_LIST ${folder}_have)
            list(APPEND found "${name}")
        endif()
    endforeach()
    set(${names} "${found}" PARENT_SCOPE)
endfunction()

# eyes_named(<names> <macro> <pack>): the names in one line of a pack, such as EYES_EFFECTS, or none.
function(eyes_named names macro pack)
    set(file "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/packs/${pack}/pack.h")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${file}")
    file(READ "${file}" text)
    string(REGEX REPLACE "\\\\[ \t]*\n" " " text "${text}")  # A line that goes on in the next one.
    set(found "")
    if("${text}" MATCHES "#define[ \t]+${macro}[ \t]+([^\n]+)")
        string(REGEX MATCHALL "[A-Za-z0-9_]+" found "${CMAKE_MATCH_1}")
    endif()
    set(${names} "${found}" PARENT_SCOPE)
endfunction()

# eyes_class(<class> <folder> <name>): what the file of an effect or of a change holds. ring_push.h holds RingPush: a
# pack names the class, and a build finds the file.
function(eyes_class class folder name)
    string(REPLACE "_" ";" words "${name}")
    set(found "")
    foreach(word ${words})
        string(SUBSTRING "${word}" 0 1 first)
        string(SUBSTRING "${word}" 1 -1 rest)
        string(TOUPPER "${first}" first)
        string(APPEND found "${first}${rest}")
    endforeach()
    set(file "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/${folder}/${name}.h")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${file}")
    file(READ "${file}" text)
    if(NOT "${text}" MATCHES "(^|[^A-Za-z0-9_])${found}([^A-Za-z0-9_]|$)")
        message(FATAL_ERROR "${folder}/${name}.h does not hold ${found}. An effect or a change is called as its file "
                            "is: the class of ring_push.h is RingPush.")
    endif()
    set(${class} "${found}" PARENT_SCOPE)
endfunction()

# eyes_of_any_file(<definitions>): the definitions of an engine that plays the file of any pack. It has no eye, no style,
# no character and no effect of its own. For which two eyes a change is meant is still said by its code, and a file only
# names it: so this engine has every change that there is, in an order that means nothing.
function(eyes_of_any_file definitions)
    eyes_parts(names changes)
    set(changes "")
    foreach(name ${names})
        eyes_class(class changes ${name})
        file(READ "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/changes/changes.h" list)
        if(NOT "${list}" MATCHES "#include \"${name}.h\"")
            message(FATAL_ERROR "changes/changes.h needs the line #include \"${name}.h\": the watch has every change")
        endif()
        list(APPEND changes "${class}")
    endforeach()
    list(JOIN changes "," changes)
    set(${definitions} EYES_OF_A_FILE EYES_STYLES_LIVE EYES_CHARACTERS_LIVE "EYES_CHANGES=${changes}" PARENT_SCOPE)
endfunction()

# eyes_choice(<definitions> <built>): what choice.h must be told of this build, as definitions for the compiler, and
# one line that says what is built. A name that is not there stops the build here, with a plain word: the compiler
# would only say that it cannot find a file.
function(eyes_choice definitions built)
    set(here "${CMAKE_CURRENT_FUNCTION_LIST_DIR}")
    set(given "")
    set(says "Irisling: the watch as it comes (the pack uchiha)")
    if(EYES_PACK AND NOT EYES_PACK STREQUAL "uchiha")
        if(NOT EXISTS "${here}/packs/${EYES_PACK}/pack.h")
            eyes_packs(packs)
            list(JOIN packs ", " packs)
            message(FATAL_ERROR "EYES_PACK=${EYES_PACK}: there is no ${here}/packs/${EYES_PACK}/pack.h. The packs are: ${packs}")
        endif()
        list(APPEND given "EYES_PACK=${EYES_PACK}")
        set(says "Irisling: the pack ${EYES_PACK}")
        # An eye without a character or a shape of its own is nobody's (packs/left_out.h). That may be meant, while a pack
        # is being made, and is never left unsaid.
        foreach(part STYLE CHARACTER)
            eyes_named(named "EYES_${part}" "${EYES_PACK}")
            if(NOT named AND NOT EYES_${part})
                string(TOLOWER "${part}" folder)
                message(NOTICE "The pack ${EYES_PACK} has no line EYES_${part}: its eyes have ${folder}s/plain.h, which is nobody's.")
            endif()
        endforeach()
    endif()
    # What the pack gives to single eyes: the first name in each pair of brackets of its lines EYES_STYLES and
    # EYES_CHARACTERS is a file.
    set(pack "${EYES_PACK}")
    if(NOT pack)
        set(pack uchiha)
    endif()
    file(READ "${here}/packs/${pack}/pack.h" text)
    string(REGEX REPLACE "\\\\[ \t]*\n" " " text "${text}")
    foreach(part STYLE CHARACTER)
        string(TOLOWER "${part}" folder)
        if("${text}" MATCHES "#define[ \t]+EYES_${part}S[ \t]+([^\n]+)")
            string(REGEX MATCHALL "\\([ \t]*[A-Za-z0-9_]+" files "${CMAKE_MATCH_1}")
            foreach(file ${files})
                string(REGEX REPLACE "^\\([ \t]*" "" file "${file}")
                if(NOT EXISTS "${here}/${folder}s/${file}.h")
                    message(FATAL_ERROR "EYES_${part}S of the pack ${pack} names the ${folder} ${file}: there is no ${here}/${folder}s/${file}.h")
                endif()
            endforeach()
        endif()
    endforeach()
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

# eyes_pack_source(<source> <file>): the build writes the file of a pack, pack.bin, as a source file that gives its bytes
# to eyes::pack_bytes(). See pack_file.h.
function(eyes_pack_source source file)
    set(script "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/pack_source.cmake")
    # First it is asked whether the file is as new as what it was made from: eyes_pack_file().
    get_filename_component(folder "${file}" DIRECTORY)
    get_filename_component(pack "${folder}" NAME)
    set(fresh "")
    if(TARGET eyes_fresh_${pack})
        set(fresh eyes_fresh_${pack})
    endif()
    add_custom_command(OUTPUT "${source}"
        COMMAND ${CMAKE_COMMAND} "-DIN=${file}" "-DOUT=${source}" -P "${script}"
        DEPENDS "${file}" "${script}" ${fresh}
        COMMENT "The eyes of ${file}"
        VERBATIM)
endfunction()
# eyes_pack_file(<variable> <pack>): the file of a pack. A pack of packs/ has it in its folder, and without it the build
# stops here. It also stops, each time that it runs, if that file is older than what it was made from: a watch would show
# the old eyes, and nobody would know why. For a pack that lies elsewhere, as those of tests/packs do, the build writes
# the file, with a compiler of this computer: nobody keeps it. So it does with a style or a character in place of that of
# the pack: eyes_pack_file(<variable> <pack> <style> <character>), where either may be empty.
function(eyes_pack_file variable pack)
    set(here "${CMAKE_CURRENT_FUNCTION_LIST_DIR}")
    set(file "${here}/packs/${pack}/pack.bin")
    set(tool "${here}/../../../tools/eyes/write_packs.py")
    if(NOT EYES_PYTHON)  # The firmware has one from ESP-IDF.
        find_program(EYES_PYTHON NAMES python3 python REQUIRED)
    endif()
    set(instead "")
    set(called "")
    foreach(part style character)
        list(POP_FRONT ARGN its)
        if(its)
            list(APPEND instead "--${part}" "${its}")
            get_filename_component(its "${its}" NAME)
            string(APPEND called "-${its}")
        endif()
    endforeach()
    if(pack MATCHES "/" OR instead)
        get_filename_component(name "${pack}" NAME)
        string(APPEND name "${called}")
        set(file "${CMAKE_CURRENT_BINARY_DIR}/packs/${name}.bin")
        file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/packs")
        # All that a file may hold: the pack, the eyes, the styles, the characters and the effects, and what writes them.
        file(GLOB_RECURSE parts CONFIGURE_DEPENDS "${here}/packs/${pack}/*.h" "${here}/packs/${pack}/*.cpp" "${here}/styles/*.h"
             "${here}/characters/*.h" "${here}/effects/*.h" "${here}/engine/*.h" "${here}/../../../tools/eyes_pack/*")
        add_custom_command(OUTPUT "${file}"
            COMMAND "${EYES_PYTHON}" "${tool}" "${pack}" --to "${file}" ${instead}
            DEPENDS ${parts} "${tool}" "${here}/packs/eye_designs.cpp"
            COMMENT "The file of the pack ${name}"
            VERBATIM)
    elseif(NOT EXISTS "${file}")
        message(FATAL_ERROR "The pack ${pack} has no file with its eyes. This writes it: python3 tools/eyes/write_packs.py ${pack}")
    else()
        add_custom_target(eyes_fresh_${pack} COMMAND "${EYES_PYTHON}" "${tool}" --fresh "${pack}"
            COMMENT "Is the file of the pack ${pack} as new as its sources?" VERBATIM)
    endif()
    set(${variable} "${file}" PARENT_SCOPE)
endfunction()
