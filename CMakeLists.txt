cmake_minimum_required(VERSION 3.21)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(irisling)

option(STOPWATCH_MCUI_OPTIMIZE "Compile the MooncakeUI component with -O2" ON)
if(STOPWATCH_MCUI_OPTIMIZE)
    idf_component_get_property(mcui_component mooncake-ui COMPONENT_LIB)
    target_compile_options(${mcui_component} PRIVATE -O2)
endif()

# One line if the pack of this build leaves too little of the fast memory of the watch: nothing else would say so. It is a
# warning, and stops nothing. See docs/PERFORMANCE.md, "Too little fast memory".
idf_build_get_property(fast_memory_python PYTHON)
add_custom_target(eyes_fast_memory ALL
    COMMAND "${fast_memory_python}" "${CMAKE_CURRENT_LIST_DIR}/tools/fast_memory.py" --build "${CMAKE_BINARY_DIR}/${CMAKE_PROJECT_NAME}.map"
    DEPENDS "${CMAKE_PROJECT_NAME}.elf" COMMENT "Counting the fast memory" VERBATIM)
