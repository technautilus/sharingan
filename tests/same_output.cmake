# Two programs say the same: a test fails if they do not, or if one of them fails.
#
#   cmake -DONE=<program> -DOTHER=<program> -DSAY=<what both are asked> -P tests/same_output.cmake
#
# With -DSAY_OTHER=<...> the second program is asked something else.
if(NOT DEFINED SAY_OTHER)
    set(SAY_OTHER "${SAY}")
endif()
set(SAY_ONE "${SAY}")
foreach(which ONE OTHER)
    execute_process(COMMAND "${${which}}" ${SAY_${which}} OUTPUT_VARIABLE said_${which} RESULT_VARIABLE ended_${which})
    if(NOT ended_${which} EQUAL 0)
        message(FATAL_ERROR "${${which}} ${SAY_${which}} failed: ${ended_${which}}")
    endif()
    if("${said_${which}}" STREQUAL "")
        message(FATAL_ERROR "${${which}} ${SAY_${which}} says nothing")
    endif()
endforeach()
if(NOT "${said_ONE}" STREQUAL "${said_OTHER}")
    message(FATAL_ERROR "${ONE} ${SAY_ONE} and ${OTHER} ${SAY_OTHER} do not say the same.\nThe first:\n${said_ONE}\nThe second:\n${said_OTHER}")
endif()
