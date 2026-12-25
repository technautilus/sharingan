# Draws the Talk screen on the computer with the firmware's own components and renderer.
#
#   cmake -S tools/talk_preview -B build/talk_preview -G Ninja && cmake --build build/talk_preview
#   build/talk_preview/talk_preview build/talk_preview/frames
cmake_minimum_required(VERSION 3.21)
project(talk_preview LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
set(repo "${CMAKE_CURRENT_SOURCE_DIR}/../..")
set(MCUI_BUILD_HEADLESS ON CACHE BOOL "" FORCE)
set(MCUI_RENDER_VECTOR ON CACHE BOOL "" FORCE)
add_subdirectory("${repo}/components/mooncake-ui" mooncake-ui EXCLUDE_FROM_ALL)

file(GLOB_RECURSE view_sources CONFIGURE_DEPENDS "${repo}/main/apps/app_talk/view/*.cpp")
add_executable(talk_preview main.cpp ${view_sources})
target_compile_features(talk_preview PRIVATE cxx_std_20)
target_compile_options(talk_preview PRIVATE -Wall -Wextra)
target_include_directories(talk_preview PRIVATE "${repo}/main/apps/app_talk" "${repo}/main/assets/fonts")
target_link_libraries(talk_preview PRIVATE mcui_headless mcui::core)
