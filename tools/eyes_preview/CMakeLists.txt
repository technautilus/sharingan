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

add_executable(eyes_preview main.cpp ../talk_preview/sheet.cpp "${eyes}/model/eye_designs.cpp"
               "${eyes}/view/eye_figure.cpp" "${eyes}/view/eye_label.cpp" "${eyes}/view/eye_raster.cpp"
               "${eyes}/view/eye_screen.cpp" "${eyes}/view/iris.cpp")
target_compile_features(eyes_preview PRIVATE cxx_std_20)
target_compile_options(eyes_preview PRIVATE -Wall -Wextra)
option(SANITIZE "Check memory accesses, slowly" OFF)
option(SANITIZE_THREADS "Check what the two halves of a frame share, slowly" OFF)
if(SANITIZE)
    target_compile_options(eyes_preview PRIVATE -fsanitize=address,undefined)
    target_link_options(eyes_preview PRIVATE -fsanitize=address,undefined)
elseif(SANITIZE_THREADS)
    target_compile_options(eyes_preview PRIVATE -fsanitize=thread)
    target_link_options(eyes_preview PRIVATE -fsanitize=thread)
endif()
target_include_directories(eyes_preview PRIVATE "${repo}/main" "${repo}/main/assets/fonts" "${repo}/main/apps/app_talk"
                           "${repo}/tools/talk_preview")
target_link_libraries(eyes_preview PRIVATE mcui::core ZLIB::ZLIB)
