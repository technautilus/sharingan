# The engine of the eyes as the computer builds it: where it lies, and which files it has. This is the one place that
# knows it for tools/eyes_preview and tools/eyes_web, which both include this file. The engine asks for its eyes through
# designs(), and whoever builds it brings them: tools/eyes_pack/here.cpp, or tools/eyes_web/own_eyes.cpp.
set(eyes "${CMAKE_CURRENT_LIST_DIR}/../../main/apps/app_eyes")
file(GLOB eyes_engine CONFIGURE_DEPENDS "${eyes}/engine/model/*.cpp" "${eyes}/engine/view/*.cpp")
# Every compiler works out a multiplication and an addition in two steps, as WebAssembly does. In one step, which is
# finer, a few pictures of a minute differ by a step of a colour, and the page would not show what the tests look at.
set(eyes_engine_options -ffp-contract=off)
include("${eyes}/choice.cmake")
