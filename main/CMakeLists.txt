include("${CMAKE_CURRENT_LIST_DIR}/../tools/asset_baker/assets.cmake")
file(GLOB_RECURSE MY_SRCS
    "apps/*.c"
    "apps/*.cc"
    "apps/*.cpp"
    "hal/*.c"
    "hal/*.cc"
    "hal/*.cpp"
)
# This program runs on the Mac: see tools/asset_baker/assets.cmake.
list(FILTER MY_SRCS EXCLUDE REGEX "/apps/app_monitor/mac/")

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
    EMBED_TXTFILES
        "hal/utils/config_ap/assets/badge_config_ap.html"
)

idf_build_get_property(asset_python PYTHON)
stopwatch_bake_assets(${COMPONENT_LIB} "${asset_python}" "${CMAKE_CURRENT_LIST_DIR}" --rgb565-swapped)
idf_build_get_property(firmware_version PROJECT_VER)
target_compile_definitions(${COMPONENT_LIB} PRIVATE STOPWATCH_FIRMWARE_VERSION="${firmware_version}")
target_include_directories(${COMPONENT_LIB} PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/apps/common/arc_top_clock"
    "${CMAKE_CURRENT_LIST_DIR}/apps/common/status_bar")

option(STOPWATCH_EYES_PROFILE "Only the app Sharingan, which switches by itself and measures" OFF)
if(STOPWATCH_EYES_PROFILE)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE STOPWATCH_EYES_PROFILE=1)
endif()
set(STOPWATCH_EYES_SOAK 0 CACHE STRING "One of the long tests of Sharingan, 1 to 6 (app_eyes/soak.h)")
if(STOPWATCH_EYES_SOAK)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE STOPWATCH_EYES_PROFILE=1
                               STOPWATCH_EYES_SOAK=${STOPWATCH_EYES_SOAK})
endif()

# What the eye of this watch is: -DEYES_PACK=<name>, or one style or character alone. See apps/app_eyes/choice.cmake.
include("${CMAKE_CURRENT_LIST_DIR}/apps/app_eyes/choice.cmake")
eyes_choice(eyes_chosen eyes_built)
message(STATUS "${eyes_built}")
if(eyes_chosen)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE ${eyes_chosen})
    # The build folder remembers a choice: so every build of it says what it builds.
    add_custom_target(eyes_built ALL COMMAND ${CMAKE_COMMAND} -E true COMMENT "${eyes_built}" VERBATIM)
endif()

if(CONFIG_STOPWATCH_LAUNCHER_PROFILE)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE STOPWATCH_LAUNCHER_PROFILE=1)
    target_include_directories(${COMPONENT_LIB} PRIVATE "${CMAKE_CURRENT_LIST_DIR}/hal/display_probe")
endif()

set(STOPWATCH_LAUNCHER_STRIP_ROWS 16 CACHE STRING "Launcher RGB565 strip height")
set_source_files_properties("apps/app_launcher/view/view.cpp" PROPERTIES
    COMPILE_DEFINITIONS "STOPWATCH_LAUNCHER_STRIP_ROWS=${STOPWATCH_LAUNCHER_STRIP_ROWS}")

# TinyUSB is configured by its application: here for Talk and Monitor.
idf_component_get_property(tinyusb_lib espressif__tinyusb COMPONENT_LIB)
target_include_directories(${tinyusb_lib} PUBLIC "${CMAKE_CURRENT_LIST_DIR}/apps/common/usb")

target_compile_options(${COMPONENT_LIB} PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++20>
    # A field that an initializer leaves out is zero, and the configurations of the drivers rely on that.
    -Wno-missing-field-initializers
)

# The firmware is built for debugging. The screens of Talk and Sharingan need full speed for a smooth picture.
file(GLOB_RECURSE fast_sources "apps/app_talk/view/*.cpp" "apps/app_eyes/view/*.cpp")
set_property(SOURCE ${fast_sources} APPEND PROPERTY COMPILE_OPTIONS -O2)
