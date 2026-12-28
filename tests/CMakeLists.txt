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
        # With these three GCC no longer knows that two numbers have two places, which a pack with characters for single
        # eyes asks while it is compiled (characters/slot.h). An access through a null pointer is still found.
        target_compile_options(${name} PRIVATE -fsanitize=address,undefined
            "$<$<CXX_COMPILER_ID:GNU>:-fno-sanitize=null,nonnull-attribute,returns-nonnull-attribute>")
        target_link_options(${name} PRIVATE -fsanitize=address,undefined)
    endif()
    add_test(NAME ${name} COMMAND ${name})
endfunction()

add_small_test(by_itself_test)
add_small_test(eye_input_test)
add_small_test(eye_opening_test)
add_small_test(eye_rhythm_test)
add_small_test(eye_shaking_test)
add_small_test(turntable_test)
# The file of the pack on the watch, whose engine is built for that of any pack.
eyes_of_any_file(of_any_file)
foreach(test watch_pack_test watch_partition_test)
    add_executable(${test} ${test}.cpp "${repo}/main/apps/app_eyes/watch_pack.cpp")
    target_compile_features(${test} PRIVATE cxx_std_20)
    target_compile_options(${test} PRIVATE -Wall -Wextra -fsanitize=address)
    target_link_options(${test} PRIVATE -fsanitize=address)
    target_compile_definitions(${test} PRIVATE ${of_any_file})
    target_include_directories(${test} PRIVATE "${repo}/main" chip "${repo}")
endforeach()
set(packs "${repo}/main/apps/app_eyes/packs")
add_test(NAME watch_pack_test COMMAND watch_pack_test "${packs}/uchiha/pack.bin")
# It shows the pack that lies in its partition for packs, whichever that is.
foreach(places both erased torn none empty old)
    add_test(NAME watch_partition_test_${places}
             COMMAND watch_partition_test "${packs}/uchiha/pack.bin" "${packs}/gaara/pack.bin" "${packs}/kimetsu/pack.bin"
                     ${places})
endforeach()
# What a character does at each event.
add_small_test(eye_events_test)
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
# All have the character of the pack: a stare that is as short as that of shisui, and has no effect after it, is over within
# one picture, and the test asks whether it is there.
add_small_test(eye_strangers_test "${repo}/main/apps/app_eyes/packs/eye_designs.cpp")
target_compile_definitions(eye_strangers_test PRIVATE "EYES_KINDS=calm,wild" "EYES_TAGS=sings" EYES_EFFECTS=Blood
                           EYES_CHARACTER=uchiha)
add_executable(eye_strangers_test_taken eye_strangers_test.cpp "${repo}/main/apps/app_eyes/packs/eye_designs.cpp")
target_compile_features(eye_strangers_test_taken PRIVATE cxx_std_20)
target_compile_options(eye_strangers_test_taken PRIVATE -Wall -Wextra)
target_include_directories(eye_strangers_test_taken PRIVATE "${repo}/main")
target_compile_definitions(eye_strangers_test_taken PRIVATE EYES_EFFECTS=Blood EYES_CHARACTER=uchiha
                           STRANGERS_TAKEN)
add_test(NAME eye_strangers_test_taken COMMAND eye_strangers_test_taken)
# A pack that is taken from a file gives every word its number, whatever the lists of the build are. With all changes that
# ask for a word.
foreach(build watch scrambled)
    add_executable(eye_taken_test_${build} eye_taken_test.cpp "${repo}/main/apps/app_eyes/packs/eye_designs.cpp")
    target_compile_features(eye_taken_test_${build} PRIVATE cxx_std_20)
    target_compile_options(eye_taken_test_${build} PRIVATE -Wall -Wextra)
    target_include_directories(eye_taken_test_${build} PRIVATE "${repo}/main")
    target_compile_definitions(eye_taken_test_${build} PRIVATE "EYES_CHANGES=Ripples,Tomoe,Awakening,Eternal,Kamui,Snap,Rings")
    add_test(NAME eye_taken_test_${build} COMMAND eye_taken_test_${build})
endforeach()
target_compile_definitions(eye_taken_test_scrambled PRIVATE "EYES_KINDS=rinnegan, tomoe, eternal, mangekyo"
                           "EYES_TAGS=kamui, bleeds")
add_small_test(panel_brightness_test "${repo}/main/apps/common/panel_brightness.cpp")

# The file of a pack: main/apps/app_eyes/engine/pack/FORMAT.md.
add_small_test(pack_fields_test)
target_compile_definitions(pack_fields_test PRIVATE PACK_PAGE="${repo}/main/apps/app_eyes/engine/pack/FORMAT.md")
# Eyes with all that an eye can have, as a pack that is then broken in every way.
add_small_test(pack_broken_test "${repo}/main/apps/app_eyes/packs/eye_designs.cpp")
target_include_directories(pack_broken_test PRIVATE "${repo}")
target_compile_definitions(pack_broken_test PRIVATE EYES_ORDER=itachi,nagato,orochimaru,makima,sasuke,sasuke_eternal)
