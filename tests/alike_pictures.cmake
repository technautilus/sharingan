# Two programs draw alike: the one writes its pictures into a file, and the other draws the same and says how near its
# own are to them. A test fails if one of them fails, which the second does when a picture is too far from the other.
#
#   cmake -DONE=<program> -DOTHER=<program> -DFILE=<a file to write> -DSAY=<what both are asked> -P tests/alike_pictures.cmake
execute_process(COMMAND "${ONE}" pictures "${FILE}" ${SAY} OUTPUT_VARIABLE said RESULT_VARIABLE ended)
if(NOT ended EQUAL 0)
    message(FATAL_ERROR "${ONE} pictures ${FILE} ${SAY} failed: ${ended}\n${said}")
endif()
execute_process(COMMAND "${OTHER}" alike "${FILE}" ${SAY} OUTPUT_VARIABLE said RESULT_VARIABLE ended)
file(REMOVE "${FILE}")
if(NOT ended EQUAL 0)
    message(FATAL_ERROR "${OTHER} alike ${FILE} ${SAY} failed: ${ended}\n${said}")
endif()
message(STATUS "${said}")
