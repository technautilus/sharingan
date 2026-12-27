# Which numbers a build takes for a part of a pack, and what it says to the others: app_eyes/profile.cmake.
#
#   cmake -P tests/eye_profile_numbers_test.cmake
cmake_minimum_required(VERSION 3.21)
if(ONE)
    # One build, as main/CMakeLists.txt does it.
    include("${CMAKE_CURRENT_LIST_DIR}/../main/apps/app_eyes/choice.cmake")
    include("${CMAKE_CURRENT_LIST_DIR}/../main/apps/app_eyes/profile.cmake")
    eyes_part(given says)
    message(STATUS "[${given}] ${says}")
    return()
endif()

# expect(<whether it builds> <what it says> <options>...)
function(expect builds words)
    list(TRANSFORM ARGN PREPEND "-D" OUTPUT_VARIABLE options)
    execute_process(COMMAND "${CMAKE_COMMAND}" -DONE=ON ${options} -P "${CMAKE_CURRENT_FUNCTION_LIST_FILE}"
                    RESULT_VARIABLE result OUTPUT_VARIABLE said ERROR_VARIABLE said)
    string(REGEX REPLACE "[ \t\r\n]+" " " said "${said}")  # CMake breaks a long message into lines.
    string(FIND "${said}" "${words}" at)
    if((result EQUAL 0 AND NOT builds) OR (NOT result EQUAL 0 AND builds) OR at EQUAL -1)
        message(SEND_ERROR "${ARGN}: expected \"${words}\", and got ${result}: ${said}")
    endif()
endfunction()

set(FROM STOPWATCH_EYES_PROFILE_FROM)
set(TO STOPWATCH_EYES_PROFILE_TO)
set(measure STOPWATCH_EYES_PROFILE=ON EYES_PACK=byakugan)
expect(ON "[]")
expect(ON "[]" ${measure})
expect(ON "[]" ${measure} ${FROM}= ${TO}=)
expect(ON "[${FROM}=4;${TO}=4] Irisling: measures only the eyes 4 to 4 of 4 of the pack byakugan" ${measure} ${FROM}=4)
expect(ON "[${FROM}=1;${TO}=2]" ${measure} ${TO}=2)
expect(ON "[${FROM}=2;${TO}=3]" ${measure} ${FROM}=2 ${TO}=3)
expect(ON "[${FROM}=27;${TO}=27]" STOPWATCH_EYES_PROFILE=ON ${FROM}=27)  # The watch as it comes: a list of many lines.
expect(OFF "the pack byakugan has no eye 5. The number of its eyes is 4" ${measure} ${FROM}=5)
expect(OFF "the pack byakugan has no eye 5. The number of its eyes is 4" ${measure} ${FROM}=3 ${TO}=5)
expect(OFF "the pack uchiha has no eye 28. The number of its eyes is 27" STOPWATCH_EYES_PROFILE=ON ${FROM}=28)
foreach(number 0 -1 04 two)
    expect(OFF "the pack byakugan has no eye ${number}." ${measure} ${FROM}=${number})
endforeach()
expect(OFF "a part of the pack byakugan (its number of eyes is 4) goes from an eye to the same or a later one" ${measure}
       ${FROM}=3 ${TO}=2)
expect(OFF "these are for the measuring firmware" EYES_PACK=byakugan ${FROM}=4)
expect(OFF "these are for the measuring firmware" ${measure} STOPWATCH_EYES_SOAK=1 ${FROM}=4)
