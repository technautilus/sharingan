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
# The file of the pack on the watch.
add_small_test(watch_pack_test "${repo}/main/apps/app_eyes/watch_pack.cpp")
target_include_directories(watch_pack_test PRIVATE chip "${repo}")
# The words of a pack: those of the watch as it comes, a pack with others, and one that has none.
add_small_test(eye_words_test)
foreach(words few none)
    add_executable(eye_words_test_${words} eye_words_test.cpp)
    target_compile_features(eye_words_test_${words} PRIVATE cxx_std_20)
    target_compile_options(eye_words_test_${words} PRIVATE -Wall -Wextra)
    target_include_directories(eye_words_test_${words} PRIVATE "${repo}/main")
    add_test(NAME eye_words_test_${words} COMMAND eye_words_test_${words})
endforeach()
target_compile_definitions(eye_words_test_few PRIVATE "EYES_KINDS=calm,wild" "EYES_TAGS=glows" WORDS_FEW)
target_compile_definitions(eye_words_test_none PRIVATE EYES_KINDS= EYES_TAGS= WORDS_NONE)
# And eyes that have none of the words of their build: what asks for a word is for none of them.
add_small_test(eye_strangers_test "${repo}/main/apps/app_eyes/packs/eye_designs.cpp")
target_compile_definitions(eye_strangers_test PRIVATE "EYES_KINDS=calm,wild" "EYES_TAGS=sings" EYES_EFFECTS=Blood)
add_small_test(panel_brightness_test "${repo}/main/apps/common/panel_brightness.cpp")

# The file of a pack: main/apps/app_eyes/engine/pack/FORMAT.md.
add_small_test(pack_fields_test)
target_compile_definitions(pack_fields_test PRIVATE PACK_PAGE="${repo}/main/apps/app_eyes/engine/pack/FORMAT.md")
# Eyes with all that an eye can have, as a pack that is then broken in every way.
add_small_test(pack_broken_test "${repo}/main/apps/app_eyes/packs/eye_designs.cpp")
target_include_directories(pack_broken_test PRIVATE "${repo}")
target_compile_definitions(pack_broken_test PRIVATE EYES_ORDER=itachi,nagato,orochimaru,makima,sasuke,sasuke_eternal)
