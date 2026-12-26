# Draws the eyes on the computer with the watch's own code.
#
#   cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
#   build/eyes_preview/eyes_preview build/eyes_preview/out
cmake_minimum_required(VERSION 3.21)
project(eyes_preview LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
set(repo "${CMAKE_CURRENT_SOURCE_DIR}/../..")
set(eyes "${repo}/main/apps/app_eyes")
add_subdirectory("${repo}/components/mooncake-ui" mooncake-ui EXCLUDE_FROM_ALL)
find_package(ZLIB REQUIRED)  # Part of macOS.

add_library(eyes STATIC "${eyes}/model/eye_designs.cpp" "${eyes}/view/eye_figure.cpp" "${eyes}/view/eye_label.cpp"
            "${eyes}/view/eye_raster.cpp" "${eyes}/view/eye_screen.cpp" "${eyes}/view/iris.cpp")
target_compile_features(eyes PUBLIC cxx_std_20)
target_compile_options(eyes PUBLIC -Wall -Wextra)
option(SANITIZE "Check memory accesses, slowly" OFF)
option(SANITIZE_THREADS "Check what the two halves of a frame share, slowly" OFF)
if(SANITIZE)
    target_compile_options(eyes PUBLIC -fsanitize=address,undefined)
    target_link_options(eyes PUBLIC -fsanitize=address,undefined)
elseif(SANITIZE_THREADS)
    target_compile_options(eyes PUBLIC -fsanitize=thread)
    target_link_options(eyes PUBLIC -fsanitize=thread)
endif()
target_include_directories(eyes PUBLIC "${repo}/main" "${repo}/main/assets/fonts" "${repo}/main/apps/app_talk")
target_link_libraries(eyes PUBLIC mcui::core)

add_executable(eyes_preview main.cpp ../talk_preview/sheet.cpp)
target_include_directories(eyes_preview PRIVATE "${repo}/tools/talk_preview")
target_link_libraries(eyes_preview PRIVATE eyes ZLIB::ZLIB)

# What the eye that is alive would look like: see life_preview.cpp.
add_executable(life_preview life_preview.cpp)
target_link_libraries(life_preview PRIVATE eyes)

# The tests that compare pictures: ctest --test-dir build/eyes_preview
enable_testing()
foreach(test eye_spin_test eye_rest_test eye_change_test eye_screen_test eye_life_test)
    add_executable(${test} "${repo}/tests/${test}.cpp")
    target_link_libraries(${test} PRIVATE eyes)
    add_test(NAME ${test} COMMAND ${test})
endforeach()
