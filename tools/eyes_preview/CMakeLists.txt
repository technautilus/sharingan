# Draws the eyes on the computer with the watch's own code.
#
#   cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
#   build/eyes_preview/eyes_preview build/eyes_preview/out
#
# Only eyes_preview itself, which writes PNG files, needs a component: `python3 fetch_repos.py mooncake-ui` fetches it.
# Everything else is built without it.
cmake_minimum_required(VERSION 3.21)
project(eyes_preview LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
set(repo "${CMAKE_CURRENT_SOURCE_DIR}/../..")
set(eyes "${repo}/main/apps/app_eyes")
# What this build chooses of the eye, as the build of the watch does: -DEYES_PACK=<name>, or one style or character
# alone. See app_eyes/choice.cmake.
include("${eyes}/choice.cmake")
eyes_choice(eyes_chosen eyes_built)
message(STATUS "${eyes_built}")

option(SANITIZE "Check memory accesses, slowly" OFF)
option(SANITIZE_THREADS "Check what the two halves of a frame share, slowly" OFF)
# The eye as it is; eyes_still with feel::Alive off: then the iris fills the screen; eyes_round with the example of
# another shape of the eye, app_eyes/styles/round.h; eyes_restless with the example of another character,
# app_eyes/characters/restless.h; eyes_all_changes with the changes that are not on the watch too, and
# eyes_still_all_changes with them in the iris that fills the screen; eyes_all_effects with the effects that are not on
# the watch too; and eyes_six_effects with the six effects that the test of the life is written for, whatever the watch
# has by now.
# The styles and the characters that are not on the watch have a library each: eyes_style_<name> with the character of the
# watch, and eyes_character_<name> with its style. A style and a character may have the same name.
# Every pack has one too, eyes_pack_<name>: a new folder of app_eyes/packs/ is found by itself. The watch as it comes
# is the pack uchiha, and that is the library eyes.
set(styles cold cold_right gentle gentle_right konpeito renzu sleepy sleepy_right tokage)
set(characters curious konpeito renzu sleepy tokage veteran)
eyes_packs(packs)
list(REMOVE_ITEM packs uchiha)
list(TRANSFORM styles PREPEND eyes_style_ OUTPUT_VARIABLE style_libraries)
list(TRANSFORM characters PREPEND eyes_character_ OUTPUT_VARIABLE character_libraries)
list(TRANSFORM packs PREPEND eyes_pack_ OUTPUT_VARIABLE pack_libraries)
foreach(library eyes eyes_still eyes_round eyes_restless eyes_all_changes eyes_still_all_changes eyes_all_effects
        eyes_six_effects ${style_libraries} ${character_libraries} ${pack_libraries})
    add_library(${library} STATIC "${eyes}/model/eye_designs.cpp" "${eyes}/view/eye_figure.cpp"
                "${eyes}/view/eye_raster.cpp" "${eyes}/view/eye_screen.cpp" "${eyes}/view/halo.cpp"
                "${eyes}/view/inversion.cpp" "${eyes}/view/iris.cpp" "${eyes}/view/lids.cpp"
                "${eyes}/view/tears.cpp")
    target_compile_features(${library} PUBLIC cxx_std_20)
    target_compile_options(${library} PUBLIC -Wall -Wextra)
    if(SANITIZE)
        target_compile_options(${library} PUBLIC -fsanitize=address,undefined)
        target_link_options(${library} PUBLIC -fsanitize=address,undefined)
    elseif(SANITIZE_THREADS)
        target_compile_options(${library} PUBLIC -fsanitize=thread)
        target_link_options(${library} PUBLIC -fsanitize=thread)
    endif()
    target_include_directories(${library} PUBLIC "${repo}/main")
endforeach()
foreach(library eyes_still eyes_still_all_changes)
    target_compile_definitions(${library} PUBLIC STOPWATCH_EYES_STILL)
endforeach()
target_compile_definitions(eyes_round PUBLIC EYES_STYLE=round)
target_compile_definitions(eyes_restless PUBLIC EYES_CHARACTER=restless)
foreach(style ${styles})
    target_compile_definitions(eyes_style_${style} PUBLIC EYES_STYLE=${style})
endforeach()
foreach(character ${characters})
    target_compile_definitions(eyes_character_${character} PUBLIC EYES_CHARACTER=${character})
endforeach()
foreach(library eyes_all_changes eyes_still_all_changes)
    target_compile_definitions(${library} PUBLIC
                               EYES_CHANGES=Ripples,Tomoe,Awakening,Eternal,Kamui,Snap,Dilate,Rings)
endforeach()
target_compile_definitions(eyes_all_effects PUBLIC
                           EYES_EFFECTS=Turn,Afterimage,RingPush,Glow,Negative,Blood,Heartbeat,Clench)
target_compile_definitions(eyes_six_effects PUBLIC EYES_EFFECTS=Turn,Afterimage,RingPush,Glow,Negative,Blood)
foreach(pack ${packs})
    target_compile_definitions(eyes_pack_${pack} PUBLIC EYES_PACK=${pack})
endforeach()
# What the build has chosen is the eye as it is.
foreach(library eyes eyes_still)
    target_compile_definitions(${library} PUBLIC ${eyes_chosen})
endforeach()

if(EXISTS "${repo}/components/mooncake-ui/CMakeLists.txt")
    add_subdirectory("${repo}/components/mooncake-ui" mooncake-ui EXCLUDE_FROM_ALL)
    find_package(ZLIB REQUIRED)  # Part of macOS; zlib1g-dev on Debian and Ubuntu.
    foreach(changes "" _all_changes)
        add_executable(eyes_preview${changes} main.cpp ../talk_preview/sheet.cpp)
        target_include_directories(eyes_preview${changes} PRIVATE "${repo}/tools/talk_preview" "${repo}/main/assets/fonts"
                                   "${repo}/main/apps/app_talk")
        target_link_libraries(eyes_preview${changes} PRIVATE eyes${changes} mcui::core ZLIB::ZLIB)
    endforeach()
else()
    message(NOTICE "Without eyes_preview, which writes PNG files: python3 fetch_repos.py mooncake-ui fetches what it needs.")
endif()

# Pictures and films of the gaze: see gaze_preview.cpp.
add_executable(gaze_preview gaze_preview.cpp)
target_link_libraries(gaze_preview PRIVATE eyes)
add_executable(gaze_preview_round gaze_preview.cpp)
target_link_libraries(gaze_preview_round PRIVATE eyes_round)
add_executable(gaze_preview_restless gaze_preview.cpp)
target_link_libraries(gaze_preview_restless PRIVATE eyes_restless)
# With the effects that are not on the watch too: one of them alone, before a pack names it.
add_executable(gaze_preview_all_effects gaze_preview.cpp)
target_link_libraries(gaze_preview_all_effects PRIVATE eyes_all_effects)
foreach(pack ${packs})
    add_executable(gaze_preview_pack_${pack} gaze_preview.cpp)
    target_link_libraries(gaze_preview_pack_${pack} PRIVATE eyes_pack_${pack})
endforeach()

# The tests that compare pictures: ctest --test-dir build/eyes_preview
enable_testing()
# What every pack must keep: for the eye as it is, and for every pack.
foreach(pack eyes ${pack_libraries})
    add_executable(eye_pack_test_${pack} "${repo}/tests/eye_pack_test.cpp")
    target_link_libraries(eye_pack_test_${pack} PRIVATE ${pack})
    add_test(NAME eye_pack_test_${pack} COMMAND eye_pack_test_${pack})
endforeach()
# What a choice asks of the drawing and of the fast memory, beside the watch as it comes: see eye_cost_test.cpp. Only the
# watch as it comes can fail, so only the sheet of the eye as it is is a test, and with a choice it tells and passes.
# The others are there to be read: eye_cost_<name>, and eye_cost_pack_<name> for a pack.
get_filename_component(cost_measured "${repo}/tests/cost_measured.txt" ABSOLUTE)
foreach(library eyes eyes_round eyes_restless eyes_all_changes eyes_all_effects ${style_libraries} ${character_libraries}
        ${pack_libraries})
    string(REGEX REPLACE "^eyes" "eye_cost" name "${library}")
    if(library STREQUAL "eyes")
        set(name eye_cost_test)
        add_test(NAME ${name} COMMAND ${name})
    endif()
    add_executable(${name} "${repo}/tests/eye_cost_test.cpp")
    target_link_libraries(${name} PRIVATE ${library})
    target_compile_definitions(${name} PRIVATE COST_MEASURED="${cost_measured}")
endforeach()
if(eyes_chosen)
    # All other tests are written for the watch as it comes.
    return()
endif()
foreach(test eye_spin_test eye_rest_test eye_change_test eye_screen_test eye_iris_test)
    add_executable(${test} "${repo}/tests/${test}.cpp")
    target_link_libraries(${test} PRIVATE eyes)
    add_test(NAME ${test} COMMAND ${test})
    add_executable(${test}_still "${repo}/tests/${test}.cpp")
    target_link_libraries(${test}_still PRIVATE eyes_still)
    add_test(NAME ${test}_still COMMAND ${test}_still)
endforeach()
# Those in which one eye becomes another, with all changes: at the size of the watch, and in the iris that fills the
# screen, where a fault is larger.
foreach(test eye_rest_test eye_change_test eye_screen_test)
    foreach(changes _all_changes _still_all_changes)
        add_executable(${test}${changes} "${repo}/tests/${test}.cpp")
        target_link_libraries(${test}${changes} PRIVATE eyes${changes})
        add_test(NAME ${test}${changes} COMMAND ${test}${changes})
    endforeach()
endforeach()
# Those in which the eye uses its power, with all effects.
foreach(test eye_rest_test eye_screen_test eye_style_test eye_character_test)
    add_executable(${test}_all_effects "${repo}/tests/${test}.cpp")
    target_link_libraries(${test}_all_effects PRIVATE eyes_all_effects)
    add_test(NAME ${test}_all_effects COMMAND ${test}_all_effects)
endforeach()
# What every shape of the eye must keep: for the one that is chosen, for the example, and for those that wait.
foreach(style eyes eyes_round ${style_libraries})
    add_executable(eye_style_test_${style} "${repo}/tests/eye_style_test.cpp")
    target_link_libraries(eye_style_test_${style} PRIVATE ${style})
    add_test(NAME eye_style_test_${style} COMMAND eye_style_test_${style})
endforeach()
# What every character of the eye must keep: for the one that is chosen, for the example, and for those that wait.
foreach(character eyes eyes_restless ${character_libraries})
    add_executable(eye_character_test_${character} "${repo}/tests/eye_character_test.cpp")
    target_link_libraries(eye_character_test_${character} PRIVATE ${character})
    add_test(NAME eye_character_test_${character} COMMAND eye_character_test_${character})
endforeach()
# What every change from one eye to another must keep, and their list: that of the watch, and the one with all changes.
foreach(changes "" _all_changes)
    add_executable(eye_changes_test${changes} "${repo}/tests/eye_changes_test.cpp")
    target_link_libraries(eye_changes_test${changes} PRIVATE eyes${changes})
    add_test(NAME eye_changes_test${changes} COMMAND eye_changes_test${changes})
endforeach()
# One for each change that has something of its own to test: a new file there is found by itself.
file(GLOB change_tests CONFIGURE_DEPENDS "${repo}/tests/changes/*_test.cpp")
foreach(source ${change_tests})
    get_filename_component(name "${source}" NAME_WE)
    add_executable(change_${name} "${source}")
    target_link_libraries(change_${name} PRIVATE eyes_all_changes)
    add_test(NAME change_${name} COMMAND change_${name})
endforeach()
# The life, with the effects that its test counts: a new effect changes what the dice pick, and so every count there.
# The new effect has its own test, below.
add_executable(eye_life_test "${repo}/tests/eye_life_test.cpp")
target_link_libraries(eye_life_test PRIVATE eyes_six_effects)
add_test(NAME eye_life_test COMMAND eye_life_test)
# One for each effect of the power, and one for their roster: a new file there is found by itself. With the effects of
# the watch, and with all.
file(GLOB effect_tests CONFIGURE_DEPENDS "${repo}/tests/effects/*_test.cpp")
foreach(source ${effect_tests})
    get_filename_component(name "${source}" NAME_WE)
    foreach(effects "" _all_effects)
        add_executable(effect_${name}${effects} "${source}")
        target_link_libraries(effect_${name}${effects} PRIVATE eyes${effects})
        add_test(NAME effect_${name}${effects} COMMAND effect_${name}${effects})
    endforeach()
endforeach()
