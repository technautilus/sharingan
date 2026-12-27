# Which eyes of its pack the measuring firmware measures. A run of it on the watch may take 300 seconds, and a pack with
# four eyes and many effects does not fit into that: so it can be measured in two runs, each with a build of its own.
#
#   -DSTOPWATCH_EYES_PROFILE_FROM=<n>   begin at the n-th eye of the pack, the first is 1. Without it: at the first.
#   -DSTOPWATCH_EYES_PROFILE_TO=<m>     end after the m-th eye. Without it: after the last.
#
# Without both it is the whole pack. CMake keeps them in the build folder as it keeps EYES_PACK: see choice.cmake, which
# must be included before this file.
set(STOPWATCH_EYES_PROFILE_FROM "" CACHE STRING "Irisling: measure only from this eye of the pack on (1 is the first)")
set(STOPWATCH_EYES_PROFILE_TO "" CACHE STRING "Irisling: measure only up to this eye of the pack")

# eyes_part(<definitions> <says>): what profile_part.h must be told of this build, and one line that says which eyes are
# measured. Both are empty for the whole pack. A number that the pack does not have stops the build here.
function(eyes_part definitions says)
    set(${definitions} "" PARENT_SCOPE)
    set(${says} "" PARENT_SCOPE)
    set(from "${STOPWATCH_EYES_PROFILE_FROM}")
    set(to "${STOPWATCH_EYES_PROFILE_TO}")
    if(from STREQUAL "" AND to STREQUAL "")
        return()
    endif()
    set(given "STOPWATCH_EYES_PROFILE_FROM=${from} STOPWATCH_EYES_PROFILE_TO=${to}")
    if(NOT STOPWATCH_EYES_PROFILE OR STOPWATCH_EYES_SOAK)
        message(FATAL_ERROR "${given}: these are for the measuring firmware, -DSTOPWATCH_EYES_PROFILE=ON without "
                            "-DSTOPWATCH_EYES_SOAK. The build folder keeps them: -DSTOPWATCH_EYES_PROFILE_FROM= "
                            "-DSTOPWATCH_EYES_PROFILE_TO= takes them back.")
    endif()
    set(pack "${EYES_PACK}")
    if(NOT pack)
        set(pack uchiha)
    endif()
    eyes_named(eyes EYES_ORDER ${pack})
    if(NOT eyes)
        eyes_named(eyes EYES_ORDER uchiha)  # What a pack leaves out is as in the watch as it comes.
    endif()
    list(LENGTH eyes count)
    if(from STREQUAL "")
        set(from 1)
    endif()
    if(to STREQUAL "")
        set(to ${count})
    endif()
    foreach(number "${from}" "${to}")
        if(NOT number MATCHES "^[1-9][0-9]*$" OR number GREATER count)
            message(FATAL_ERROR "${given}: the pack ${pack} has no eye ${number}. The number of its eyes is ${count}, "
                                "and the first is 1.")
        endif()
    endforeach()
    if(from GREATER to)
        message(FATAL_ERROR "${given}: a part of the pack ${pack} (its number of eyes is ${count}) goes from an eye to "
                            "the same or a later one.")
    endif()
    set(${definitions} STOPWATCH_EYES_PROFILE_FROM=${from} STOPWATCH_EYES_PROFILE_TO=${to} PARENT_SCOPE)
    set(${says} "Irisling: measures only the eyes ${from} to ${to} of ${count} of the pack ${pack}. This build folder keeps that until other numbers are given." PARENT_SCOPE)
endfunction()
