# Builds every test that runs on the computer.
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
add_small_test(panel_brightness_test "${repo}/main/apps/common/panel_brightness.cpp")

# The file of a pack: main/apps/app_eyes/engine/pack/FORMAT.md.
add_small_test(pack_fields_test)
target_compile_definitions(pack_fields_test PRIVATE PACK_PAGE="${repo}/main/apps/app_eyes/engine/pack/FORMAT.md")
# Eyes with all that an eye can have, as a pack that is then broken in every way.
add_small_test(pack_broken_test "${repo}/main/apps/app_eyes/packs/eye_designs.cpp")
target_include_directories(pack_broken_test PRIVATE "${repo}")
target_compile_definitions(pack_broken_test PRIVATE EYES_ORDER=itachi,nagato,orochimaru,makima,sasuke,sasuke_eternal)
