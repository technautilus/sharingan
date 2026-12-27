# Builds every test that runs on the computer. Three tests of Talk need a component, which
# `python3 fetch_repos.py mooncake-ui` fetches; without it they are left out.
#
#   cmake -S tests -B build/tests -G Ninja && cmake --build build/tests && ctest --test-dir build/tests -j 4
cmake_minimum_required(VERSION 3.21)
project(stopwatch_tests LANGUAGES C CXX)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
enable_testing()

# The tests that compare pictures of the eyes are built together with the preview, and bring mooncake-ui with
# them if it is there.
set(repo "${CMAKE_CURRENT_SOURCE_DIR}/..")
add_subdirectory("${repo}/tools/eyes_preview" eyes_preview)

option(SANITIZE_TESTS "Check the memory accesses of the small tests" ON)
function(add_small_test name)
    add_executable(${name} ${name}.cpp ${ARGN})
    target_compile_features(${name} PRIVATE cxx_std_20)
    target_compile_options(${name} PRIVATE -Wall -Wextra)
    target_include_directories(${name} PRIVATE "${repo}/main")
    if(SANITIZE_TESTS)
        target_compile_options(${name} PRIVATE -fsanitize=address,undefined)
        target_link_options(${name} PRIVATE -fsanitize=address,undefined)
    endif()
    add_test(NAME ${name} COMMAND ${name})
endfunction()

add_small_test(eye_input_test)
add_small_test(eye_opening_test)
add_small_test(eye_rhythm_test)
add_small_test(eye_shaking_test)
add_small_test(turntable_test)

add_small_test(monitor_stats_test "${repo}/main/apps/app_monitor/model/mac_stats.cpp")

set(talk "${repo}/main/apps/app_talk")
set(talk_model "${talk}/model/talk_input.cpp" "${talk}/model/talk_slide.cpp" "${talk}/model/talk_session.cpp")
file(GLOB talk_stage "${talk}/view/stage/*.cpp")
file(GLOB talk_visual "${talk}/view/visual/*.cpp")
add_small_test(talk_control_test ${talk_model})
add_small_test(talk_gate_test "${talk}/model/talk_gate.cpp")
add_small_test(talk_slide_test ${talk_model})
if(TARGET mcui::core)
    add_small_test(talk_dots_test ${talk_stage} ${talk_visual})
    add_small_test(talk_press_test)
    add_small_test(talk_stage_test ${talk_stage})
    target_include_directories(talk_dots_test PRIVATE "${talk}")
    foreach(test talk_dots_test talk_press_test talk_stage_test)
        target_link_libraries(${test} PRIVATE mcui::core)
        set_tests_properties(${test} PROPERTIES LABELS mooncake-ui)
    endforeach()
endif()
