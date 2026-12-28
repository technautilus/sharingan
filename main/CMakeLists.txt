include("${CMAKE_CURRENT_LIST_DIR}/../tools/asset_baker/assets.cmake")
file(GLOB_RECURSE MY_SRCS
    "apps/*.c"
    "apps/*.cc"
    "apps/*.cpp"
    "hal/*.c"
    "hal/*.cc"
    "hal/*.cpp"
)
# The eyes of the watch come from the file of its pack, below. This table is what the tools write that file from.
list(FILTER MY_SRCS EXCLUDE REGEX "/app_eyes/packs/eye_designs\\.cpp$")

set(MY_INCS
    "."
)

idf_component_register(
    SRCS 
        "main.cpp"
        ${MY_SRCS}
    INCLUDE_DIRS 
        ${MY_INCS}
    EMBED_FILES
        "assets/sfx/boot_sfx.bin"
)

idf_build_get_property(asset_python PYTHON)
stopwatch_bake_assets(${COMPONENT_LIB} "${asset_python}" "${CMAKE_CURRENT_LIST_DIR}" --rgb565-swapped)
idf_build_get_property(firmware_version PROJECT_VER)
target_compile_definitions(${COMPONENT_LIB} PRIVATE STOPWATCH_FIRMWARE_VERSION="${firmware_version}")
target_include_directories(${COMPONENT_LIB} PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/apps/common/arc_top_clock"
    "${CMAKE_CURRENT_LIST_DIR}/apps/common/status_bar")

option(STOPWATCH_EYES_PROFILE "Only the app with the eye, which switches by itself and measures" OFF)
if(STOPWATCH_EYES_PROFILE)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE STOPWATCH_EYES_PROFILE=1)
endif()
set(STOPWATCH_EYES_SOAK 0 CACHE STRING "One of the long tests of the eye, 1 to 6 (app_eyes/soak.h)")
if(STOPWATCH_EYES_SOAK)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE STOPWATCH_EYES_PROFILE=1
                               STOPWATCH_EYES_SOAK=${STOPWATCH_EYES_SOAK})
endif()

option(STOPWATCH_EYES_OPENS "The normal firmware, whose launcher opens the eyes by itself after a start (app_eyes/by_itself.h)" OFF)
if(STOPWATCH_EYES_OPENS)
    if(STOPWATCH_EYES_PROFILE OR STOPWATCH_EYES_SOAK)
        message(FATAL_ERROR "STOPWATCH_EYES_OPENS is for the normal firmware: the measuring one and the long tests open "
                            "the eyes themselves. The build folder keeps an option until it is given as OFF.")
    endif()
    target_compile_definitions(${COMPONENT_LIB} PRIVATE STOPWATCH_EYES_OPENS=1)
endif()

# What the eye of this watch is: -DEYES_PACK=<name>, or one style or character alone. See apps/app_eyes/choice.cmake.
include("${CMAKE_CURRENT_LIST_DIR}/apps/app_eyes/choice.cmake")
eyes_choice(eyes_chosen eyes_built)
# Its styles, characters, effects and changes are those of the file of its pack. The older way compiles them into the
# engine. It stays behind this option until issue 162 is through. A style or a character that the build names itself is
# not in that file: so such a build has them compiled, too.
option(STOPWATCH_EYES_COMPILED "Irisling: the styles, characters, effects and changes are compiled, and not read from the file of the pack" OFF)
if(STOPWATCH_EYES_COMPILED OR EYES_STYLE OR EYES_CHARACTER)
    set(eyes_way "Its eyes are compiled.")
else()
    set(eyes_way "Its eyes are those of its file, pack.bin.")
    target_compile_definitions(${COMPONENT_LIB} PRIVATE EYES_STYLES_LIVE EYES_CHARACTERS_LIVE)
endif()
string(REGEX REPLACE "[.]$" "" eyes_built "${eyes_built}")
string(APPEND eyes_built ". ${eyes_way}")
message(STATUS "${eyes_built}")
if(eyes_chosen)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE ${eyes_chosen})
endif()
if(eyes_chosen OR STOPWATCH_EYES_COMPILED)
    # The build folder remembers a choice: so every build of it says what it builds.
    add_custom_target(eyes_built ALL COMMAND ${CMAKE_COMMAND} -E true COMMENT "${eyes_built}" VERBATIM)
endif()
set(eyes_pack uchiha)
if(EYES_PACK)
    set(eyes_pack "${EYES_PACK}")
endif()
idf_build_get_property(EYES_PYTHON PYTHON)
eyes_pack_file(eyes_file "${eyes_pack}")
eyes_pack_source("${CMAKE_CURRENT_BINARY_DIR}/eyes_of_the_pack.cpp" "${eyes_file}")
target_sources(${COMPONENT_LIB} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/eyes_of_the_pack.cpp")
# And which of its eyes the measuring firmware measures. See apps/app_eyes/profile.cmake.
include("${CMAKE_CURRENT_LIST_DIR}/apps/app_eyes/profile.cmake")
eyes_part(eyes_part_given eyes_part_says)
if(eyes_part_given)
    message(STATUS "${eyes_part_says}")
    target_compile_definitions(${COMPONENT_LIB} PRIVATE ${eyes_part_given})
    add_custom_target(eyes_part ALL COMMAND ${CMAKE_COMMAND} -E true COMMENT "${eyes_part_says}" VERBATIM)
endif()

if(CONFIG_STOPWATCH_LAUNCHER_PROFILE)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE STOPWATCH_LAUNCHER_PROFILE=1)
    target_include_directories(${COMPONENT_LIB} PRIVATE "${CMAKE_CURRENT_LIST_DIR}/hal/display_probe")
endif()

set(STOPWATCH_LAUNCHER_STRIP_ROWS 16 CACHE STRING "Launcher RGB565 strip height")
set_source_files_properties("apps/app_launcher/view/view.cpp" PROPERTIES
    COMPILE_DEFINITIONS "STOPWATCH_LAUNCHER_STRIP_ROWS=${STOPWATCH_LAUNCHER_STRIP_ROWS}")

target_compile_options(${COMPONENT_LIB} PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++20>
    # A field that an initializer leaves out is zero, and the configurations of the drivers rely on that.
    -Wno-missing-field-initializers
)
# A function whose values are too large for the stack stops the build: else only a watch finds it, and restarts (issue
# 190). It may take a third of the stack of the main task, and the eyes, which draw on a task with half of that stack
# too, a quarter: half of the stack of that one.
math(EXPR largest_frame "${CONFIG_ESP_MAIN_TASK_STACK_SIZE} / 3")
math(EXPR largest_frame_of_the_eyes "${CONFIG_ESP_MAIN_TASK_STACK_SIZE} / 4")
target_compile_options(${COMPONENT_LIB} PRIVATE -Werror=frame-larger-than=${largest_frame})
file(GLOB_RECURSE eyes_sources "apps/app_eyes/*.cpp")
set_property(SOURCE ${eyes_sources} APPEND PROPERTY COMPILE_OPTIONS -Werror=frame-larger-than=${largest_frame_of_the_eyes})

# The firmware is built for debugging. The screen of the eye needs full speed for a smooth picture.
file(GLOB_RECURSE fast_sources "apps/app_eyes/engine/view/*.cpp")
set_property(SOURCE ${fast_sources} APPEND PROPERTY COMPILE_OPTIONS -O2)
