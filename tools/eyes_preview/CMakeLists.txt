# Draws the eyes on the computer with the watch's own code.
#
#   cmake -S tools/eyes_preview -B build/eyes_preview -G Ninja && cmake --build build/eyes_preview
#   build/eyes_preview/eyes_preview build/eyes_preview/out
#
# Only eyes_preview itself, which writes PNG files, needs a component: `python3 fetch_repos.py mooncake-ui` fetches it.
# Everything else is built without it.
cmake_minimum_required(VERSION 3.21)
project(eyes_preview LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
set(repo "${CMAKE_CURRENT_SOURCE_DIR}/../..")
# Where the engine lies, its files, and how they are compiled.
include("${CMAKE_CURRENT_SOURCE_DIR}/engine.cmake")
# What this build chooses of the eye, as the build of the watch does: -DEYES_PACK=<name>, or one style or character
# alone. See app_eyes/choice.cmake.
eyes_choice(eyes_chosen eyes_built)
message(STATUS "${eyes_built}")

option(SANITIZE "Check memory accesses, slowly" OFF)
option(SANITIZE_THREADS "Check what the two halves of a frame share, slowly" OFF)
# The eye as it is; eyes_still with feel::Alive off: then the iris fills the screen; eyes_all_changes with the changes
# that are not on the watch too, and eyes_still_all_changes with them in the iris that fills the screen;
# eyes_all_effects with the effects that are not on the watch too; eyes_few_effects with so few that every eye has only
# one to begin with, and none that glows; and eyes_six_effects with the six effects that the test of the life is written
# for, whatever the watch has by now.
#
# Every part has a library of its own, and nobody writes its name here: a new file in app_eyes/styles/, characters/ or
# changes/, and a new folder in packs/, is found by itself, with its previews and its tests.
#   eyes_style_<name>       this style, with one character for all eyes, and all else as in the watch as it comes
#   eyes_character_<name>   this character
#   eyes_change_<name>      this change, asked before all others: so it gets every pair of eyes that it is for
#   eyes_pack_<name>        this pack
# A new effect is found too, and is in eyes_all_effects: the previews and the tests call an effect there by its name.
# The watch as it comes is the pack uchiha, and what it names has no library of its own: it is in the library eyes.
set(watch uchiha)
eyes_named(watch_style EYES_STYLE ${watch})
eyes_named(watch_character EYES_CHARACTER ${watch})
eyes_named(watch_effects EYES_EFFECTS ${watch})
eyes_named(watch_changes EYES_CHANGES ${watch})
eyes_parts(styles styles)
eyes_parts(characters characters)
eyes_packs(packs)
list(REMOVE_ITEM styles ${watch_style})
list(REMOVE_ITEM characters ${watch_character})
list(REMOVE_ITEM packs ${watch})
# The effects and the changes that the watch does not name: their classes, and the files of those that the list of their
# folder does not include yet. Such a file is included here for it, so that it can be tried at once.
foreach(kind effects changes)
    eyes_parts(files ${kind})
    file(READ "${eyes}/${kind}/${kind}.h" list_text)
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${eyes}/${kind}/${kind}.h")
    set(waiting_${kind} "")
    set(new_${kind} "")
    foreach(name ${files})
        eyes_class(class ${kind} ${name})
        if(NOT class IN_LIST watch_${kind})
            list(APPEND waiting_${kind} ${name})
            set(class_of_${name} ${class})
        endif()
        if(NOT "${list_text}" MATCHES "#include \"${name}.h\"")
            list(APPEND new_${kind} "SHELL:-include \"${eyes}/${kind}/${name}.h\"")
            message(NOTICE "${kind}/${name}.h is new. Before a pack can name ${class}, ${kind}/${kind}.h needs the "
                           "line #include \"${name}.h\"")
        endif()
    endforeach()
endforeach()
# All effects: those of the watch keep their places, as the dice pick an effect by its place. And all changes: the last
# one of the watch stays the last, as it is the change between any two eyes that no other one takes.
set(all_effects ${watch_effects})
foreach(name ${waiting_effects})
    list(APPEND all_effects ${class_of_${name}})
endforeach()
set(all_changes ${watch_changes})
list(POP_BACK all_changes last_change)
foreach(name ${waiting_changes})
    list(APPEND all_changes ${class_of_${name}})
endforeach()
list(APPEND all_changes ${last_change})
list(JOIN all_effects "," all_effects)
list(JOIN all_changes "," all_changes)
list(TRANSFORM styles PREPEND eyes_style_ OUTPUT_VARIABLE style_libraries)
list(TRANSFORM characters PREPEND eyes_character_ OUTPUT_VARIABLE character_libraries)
list(TRANSFORM waiting_changes PREPEND eyes_change_ OUTPUT_VARIABLE change_libraries)
list(TRANSFORM packs PREPEND eyes_pack_ OUTPUT_VARIABLE pack_libraries)
set(eyes_libraries eyes eyes_still eyes_all_changes eyes_still_all_changes eyes_all_effects eyes_few_effects
    eyes_six_effects eyes_without_white eyes_never_stares eyes_standing eyes_upright eyes_steep eyes_lined eyes_two_lines
    eyes_skinned eyes_all_skin eyes_two_skins eyes_drawn eyes_six_eyes eyes_same_styles eyes_three_styles
    eyes_bright_ball eyes_three_sizes eyes_smaller eyes_small eyes_smallest eyes_beyond_sizes eyes_same_characters
    eyes_three_characters eyes_curious_turning eyes_short_temper eyes_drooping eyes_drawn_back eyes_given_styles
    eyes_given_characters eyes_given_lists eyes_given_shaken eyes_given_tall eyes_given_changes eyes_given_gestures
    eyes_beyond eyes_shaken eyes_fingers eyes_gestures eyes_taps eyes_blinks eyes_one_character eyes_leaning eyes_faces
    eyes_dims eyes_slants eyes_given_sizes eyes_many_outlines eyes_many_shapes eyes_scrambled eyes_given_tags eyes_other_tags eyes_own_lists
    eyes_bare eyes_own_changes eyes_tall eyes_skinned_tall eyes_many_characters eyes_crowded eyes_given_large
    eyes_given_little eyes_painted_one eyes_painted eyes_light eyes_given_light eyes_round_ends eyes_given_round_ends
    eyes_pupils eyes_inks eyes_unlike eyes_unlike_lamp eyes_unlike_goat eyes_unlike_shutter eyes_of_a_file
    ${style_libraries} ${character_libraries} ${change_libraries} ${pack_libraries})
foreach(library ${eyes_libraries})
    add_library(${library} STATIC ${eyes_engine} "${repo}/tools/eyes_pack/here.cpp")
    target_compile_features(${library} PUBLIC cxx_std_20)
    target_compile_options(${library} PUBLIC -Wall -Wextra ${eyes_engine_options})
    if(SANITIZE)
        target_compile_options(${library} PUBLIC -fsanitize=address,undefined  # The last line: see tests/CMakeLists.txt.
            "$<$<CXX_COMPILER_ID:GNU>:-fno-sanitize=null,nonnull-attribute,returns-nonnull-attribute>")
        target_link_options(${library} PUBLIC -fsanitize=address,undefined)
    elseif(SANITIZE_THREADS)
        target_compile_options(${library} PUBLIC -fsanitize=thread)
        target_link_options(${library} PUBLIC -fsanitize=thread)
    endif()
    target_include_directories(${library} PUBLIC "${repo}/main")
    set(eyes_of_${library} uchiha)
endforeach()
foreach(library eyes_still eyes_still_all_changes)
    target_compile_definitions(${library} PUBLIC STOPWATCH_EYES_STILL)
endforeach()
# One character for all eyes, as with eyes_one_character below: a style is looked at by itself. But for cold: its films are
# compared with those of the pack three_styles, whose eyes have the characters of the watch.
foreach(style ${styles})
    target_compile_definitions(eyes_style_${style} PUBLIC EYES_STYLE=${style})
    if(NOT style STREQUAL "cold")
        target_compile_definitions(eyes_style_${style} PUBLIC EYES_CHARACTER=uchiha)
    endif()
endforeach()
foreach(character ${characters})
    target_compile_definitions(eyes_character_${character} PUBLIC EYES_CHARACTER=${character})
endforeach()
foreach(library eyes_all_changes eyes_still_all_changes)
    target_compile_definitions(${library} PUBLIC EYES_CHANGES=${all_changes})
    target_compile_options(${library} PUBLIC ${new_changes})
endforeach()
string(REPLACE ";" "," watch_changes "${watch_changes}")
foreach(name ${waiting_changes})
    target_compile_definitions(eyes_change_${name} PUBLIC EYES_CHANGES=${class_of_${name}},${watch_changes})
    target_compile_options(eyes_change_${name} PUBLIC ${new_changes})
endforeach()
# Most eyes of the watch have a character of their own. The tests of the engine ask for an eye of a kind and not for
# somebody: for them all eyes have the one that the pack names for all. So do two packs whose test presses keys in a fight.
foreach(library eyes_one_character eyes_still eyes_all_changes eyes_still_all_changes eyes_all_effects eyes_few_effects
        eyes_six_effects eyes_beyond eyes_beyond_sizes eyes_skinned eyes_three_sizes eyes_small eyes_smallest eyes_leaning
        eyes_dims eyes_two_lines eyes_two_skins eyes_tall eyes_skinned_tall eyes_painted_one)
    target_compile_definitions(${library} PUBLIC EYES_CHARACTER=uchiha)
endforeach()
target_compile_definitions(eyes_all_effects PUBLIC EYES_EFFECTS=${all_effects})
target_compile_options(eyes_all_effects PUBLIC ${new_effects})
target_compile_definitions(eyes_few_effects PUBLIC EYES_EFFECTS=Turn,RingPush,Negative,Blood)
target_compile_definitions(eyes_six_effects PUBLIC EYES_EFFECTS=Turn,Afterimage,RingPush,Glow,Negative,Blood)
# A style that no part of the app has: see tests/eye_without_white.h. The path is from styles/.
target_compile_definitions(eyes_without_white PUBLIC EYES_STYLE=../../../../tests/eye_without_white)
# Nor has one lids as steep as these: see tests/eye_steep.h.
target_compile_definitions(eyes_steep PUBLIC EYES_STYLE=../../../../tests/eye_steep)
# Nor a line along its lids, as this one has: see tests/eye_lined.h. In the pack two_lines one eye has this line, another
# one another line, and all others none. The path is from packs/.
target_compile_definitions(eyes_lined PUBLIC EYES_STYLE=../../../../tests/eye_lined)
target_compile_definitions(eyes_two_lines PUBLIC EYES_PACK=../../../../tests/packs/two_lines)
# Nor a skin around the eye: tests/eye_skinned.h has a patch of it, with the line of eye_lined.h, and tests/eye_all_skin.h
# fills the screen with one. In the pack two_skins one eye has the first of them, another one the second.
target_compile_definitions(eyes_skinned PUBLIC EYES_STYLE=../../../../tests/eye_skinned)
target_compile_definitions(eyes_all_skin PUBLIC EYES_STYLE=../../../../tests/eye_all_skin)
target_compile_definitions(eyes_two_skins PUBLIC EYES_PACK=../../../../tests/packs/two_skins)
# Nor a shade and a fold on that skin as large as those of tests/eye_painted.h. In the pack painted one eye has them at
# a smaller size, and one has a skin without them.
target_compile_definitions(eyes_painted_one PUBLIC EYES_STYLE=../../../../tests/eye_painted)
target_compile_definitions(eyes_painted PUBLIC EYES_PACK=../../../../tests/packs/painted)
# Nor has it two eyes with an even 30 pictures a second in all that they do.
# And the pack drawn has them as a maker draws them: a run on the watch says what they cost.
target_compile_definitions(eyes_drawn PUBLIC EYES_PACK=../../../../tests/packs/drawn)
# Nor has one more than four eyes in several styles without those in which the watch as it comes is measured.
target_compile_definitions(eyes_six_eyes PUBLIC EYES_PACK=../../../../tests/packs/six_eyes)
# Nor has one eyes with 11 and 12 outlines, more than any other: they ask most of the drawing of the outlines.
target_compile_definitions(eyes_many_outlines PUBLIC EYES_PACK=../../../../tests/packs/many_outlines)
# Nor has one as many shapes as a file may give an eye, 36: this pack has two of those, and two with 24.
target_compile_definitions(eyes_many_shapes PUBLIC EYES_PACK=../../../../tests/packs/many_shapes)
# Nor has one eyes that have little in common with that of a face, as those of the pack unlike: see tests/packs/unlike.
# The eyes of the watch as it comes have the style and the character of each of them in a build of its own.
target_compile_definitions(eyes_unlike PUBLIC EYES_PACK=../../../../tests/packs/unlike)
target_compile_options(eyes_unlike PUBLIC "SHELL:-include \"${repo}/tests/eye_dims.h\"")
foreach(eye lamp goat shutter)
    target_compile_definitions(eyes_unlike_${eye} PUBLIC EYES_STYLE=../../../../tests/packs/unlike/${eye}_style
                               EYES_CHARACTER=../../../../tests/packs/unlike/${eye})
endforeach()
# And a character that no part of the app has: see tests/eye_never_stares.h.
target_compile_definitions(eyes_never_stares PUBLIC EYES_CHARACTER=../../../../tests/eye_never_stares)
# And an effect that no pack has, which takes a number of the pose further than it can be drawn: see tests/eye_beyond.h.
target_compile_definitions(eyes_beyond PUBLIC EYES_EFFECTS=Beyond)
target_compile_options(eyes_beyond PUBLIC "SHELL:-include \"${repo}/tests/eye_beyond.h\"")
# And two that move the lids and the look, with one that does not: see tests/eye_leaning.h.
target_compile_definitions(eyes_leaning PUBLIC EYES_EFFECTS=Glow,NodOff,Measure)
target_compile_options(eyes_leaning PUBLIC "SHELL:-include \"${repo}/tests/eye_leaning.h\"")
target_compile_options(eyes_gestures PUBLIC "SHELL:-include \"${repo}/tests/eye_leaning.h\"")
# And two that take light from the iris: see tests/eye_dims.h.
target_compile_definitions(eyes_dims PUBLIC EYES_EFFECTS=Glow,Dusk,Nightfall)
target_compile_options(eyes_dims PUBLIC "SHELL:-include \"${repo}/tests/eye_dims.h\"")
# Shapes in a colour.
target_compile_definitions(eyes_inks PUBLIC EYES_PACK=../../../../tests/packs/inks)
target_compile_options(eyes_inks PUBLIC "SHELL:-include \"${repo}/tests/eye_inks.h\"")
# And two that move the pupil, in a pack whose eyes have one: see tests/packs/pupils and tests/eye_pupils.h.
target_compile_definitions(eyes_pupils PUBLIC EYES_PACK=../../../../tests/packs/pupils)
target_compile_options(eyes_pupils PUBLIC "SHELL:-include \"${repo}/tests/eye_pupils.h\"")
# And one that moves the faces of the lids, in a pack with characters that have them: see tests/eye_faces.h.
target_compile_definitions(eyes_faces PUBLIC EYES_PACK=../../../../tests/packs/faces EYES_EFFECTS=Glow,Moods)
target_compile_options(eyes_faces PUBLIC "SHELL:-include \"${repo}/tests/eye_faces.h\"")
# The same effect in a pack with eyes whose lids slant by themselves.
target_compile_options(eyes_slants PUBLIC "SHELL:-include \"${repo}/tests/eye_faces.h\"")
foreach(pack ${packs})
    target_compile_definitions(eyes_pack_${pack} PUBLIC EYES_PACK=${pack})
    set(eyes_of_eyes_pack_${pack} ${pack})
endforeach()
# A pack that no watch has, with eyes of its own that stand upright: see tests/packs/standing. The path is from packs/.
# eyes_upright is the same pack with all effects that there are. These are more than the file of a pack may have.
target_compile_definitions(eyes_standing PUBLIC EYES_PACK=../../../../tests/packs/standing)
target_compile_definitions(eyes_upright PUBLIC EYES_PACK=../../../../tests/packs/standing EYES_EFFECTS=${all_effects})
target_compile_options(eyes_upright PUBLIC ${new_effects})
# Two packs that no watch has: the watch as it comes with styles for single eyes. In same_styles every second eye has
# a style of its own with the numbers of the first. In three_styles the eyes have three styles in turn: cold, which
# is that of the pack, that of the watch, and tests/eye_bright_ball.h, which says four things and has all else of the pack. What
# such an eye is, eyes_bright_ball has as the one style of all its eyes. See tests/packs. The paths are from packs/
# and from styles/.
foreach(pack same_styles three_styles)
    target_compile_definitions(eyes_${pack} PUBLIC EYES_PACK=../../../../tests/packs/${pack})
endforeach()
target_compile_definitions(eyes_three_styles PUBLIC EYES_STYLES_OF_THE_TEST)
target_compile_definitions(eyes_bright_ball PUBLIC EYES_STYLE=../../../../tests/eye_cold_bright_ball)
# And one whose eyes have three sizes: that of its own style, which has a line along the lids and a skin
# (tests/eye_skinned.h), and those of tests/eye_small.h and tests/eye_smallest.h, which say a size and have all else of
# the pack. What such an eye is, eyes_small and eyes_smallest have as the one style of all their eyes.
target_compile_definitions(eyes_three_sizes PUBLIC EYES_PACK=../../../../tests/packs/three_sizes)
# Eyes that are smaller than their pack, in styles whose lids open beyond the round screen.
target_compile_definitions(eyes_smaller PUBLIC EYES_PACK=../../../../tests/packs/smaller)
target_compile_definitions(eyes_small PUBLIC EYES_STYLE=../../../../tests/eye_skinned_small)
target_compile_definitions(eyes_smallest PUBLIC EYES_STYLE=../../../../tests/eye_skinned_smallest)
# The largest tables that a pack can have: see tests/eye_crowded.h.
target_compile_definitions(eyes_crowded PUBLIC EYES_STYLE=../../../../tests/eye_crowded)
# The pack with three sizes once more, with the effect of the tests that takes a number of the pose too far
# (tests/eye_beyond.h): how much of its own size an eye has is such a number.
target_compile_definitions(eyes_beyond_sizes PUBLIC EYES_PACK=../../../../tests/packs/three_sizes EYES_EFFECTS=Beyond)
target_compile_options(eyes_beyond_sizes PUBLIC "SHELL:-include \"${repo}/tests/eye_beyond.h\"")
# One whose eyes have three heights of the iris: round as its own style, a quarter higher than wide
# (tests/eye_tall.h), and as tall as an iris can be (tests/eye_tallest.h). And a watch whose one style is tall
# (tests/eye_skinned_tall.h): the pose of its ball holds the number for it, though it has one style.
target_compile_definitions(eyes_tall PUBLIC EYES_PACK=../../../../tests/packs/tall)
target_compile_definitions(eyes_skinned_tall PUBLIC EYES_STYLE=../../../../tests/eye_skinned_tall)
# One whose eyes have another light, other tears, and paces of their own for their glow.
target_compile_definitions(eyes_light PUBLIC EYES_PACK=../../../../tests/packs/light)
# One whose eyes have no corners, but for the first of them.
target_compile_definitions(eyes_round_ends PUBLIC EYES_PACK=../../../../tests/packs/round_ends)
# And two with characters for single eyes, in the same way. In same_characters every second eye has a character of its
# own with the numbers of the first. In three_characters the eyes have three characters in turn:
# tests/eye_curious_turning.h, which is that of the pack, veteran, and tests/eye_short_temper.h, which says a few things
# and has all else of the pack. What such an eye is, eyes_short_temper has as the one character of all its eyes, and an
# eye with the first, eyes_curious_turning. In own_lists seven characters say which effects they have, and nothing else.
# And bare says which eyes it has, and nothing else: all that it leaves out is nobody's. In shaken some eyes answer to
# shaking with something else than a fight, and in fingers three do not let a finger turn their pattern. In gestures
# three nod or shine by themselves, with the effects of tests/eye_leaning.h. In taps four take a tap each in another
# way, and one of them looks past you. In blinks four blink each in another way. In own_changes four
# name their own change into the next eye. In many_characters each of 32 eyes has one of its own.
foreach(pack same_characters three_characters own_lists own_changes bare shaken fingers gestures taps blinks slants many_characters)
    target_compile_definitions(eyes_${pack} PUBLIC EYES_PACK=../../../../tests/packs/${pack})
endforeach()
target_compile_definitions(eyes_three_characters PUBLIC EYES_CHARACTERS_OF_THE_TEST)
target_compile_definitions(eyes_bare PUBLIC EYES_BARE_OF_THE_TEST)
# The engine of the watch, for the file of any pack. Its program is given the file by its name (tests/pictures.cpp), or
# has it in it.
eyes_of_any_file(of_any_file)
target_compile_definitions(eyes_of_a_file PUBLIC ${of_any_file})
# The upper lid of this one hangs, and a second effect follows each time (tests/eye_droop_test.cpp).
target_compile_definitions(eyes_drooping PUBLIC EYES_CHARACTER=../../../../tests/eye_drooping)
target_compile_definitions(eyes_curious_turning PUBLIC EYES_CHARACTER=../../../../tests/eye_curious_turning)
target_compile_definitions(eyes_short_temper PUBLIC EYES_CHARACTER=../../../../tests/eye_curious_short_temper)
# The pack with three characters once more, with effects that draw the ball back: a key may come while one does.
target_compile_definitions(eyes_drawn_back PUBLIC EYES_PACK=../../../../tests/packs/three_characters
                           EYES_CHARACTERS_OF_THE_TEST EYES_BALL_DRAWN_BACK EYES_EFFECTS=Turn,Clench,Strike,Negative)
target_compile_options(eyes_drawn_back PUBLIC ${new_effects})
# The watch as it comes, which is given its styles and its characters while it runs: those of the file of another pack,
# three_styles, three_characters, own_lists, shaken, three_sizes or tall. The pattern of the last two has 0.44 of the
# screen and not 0.42. And of two whose only style has another size again: kimetsu with 0.54, and gaara with 0.275.
foreach(library eyes_given_styles eyes_given_characters eyes_given_lists eyes_given_shaken eyes_given_sizes
        eyes_given_large eyes_given_little eyes_given_tall)
    target_compile_definitions(${library} PUBLIC EYES_STYLES_LIVE EYES_CHARACTERS_LIVE)
endforeach()
# The build that is given the file of gestures has its eyes and its effects, and no character that makes a gesture.
target_compile_definitions(eyes_given_gestures PUBLIC EYES_STYLES_LIVE EYES_CHARACTERS_LIVE
                           EYES_EFFECTS=Glow,NodOff,Sulk,Turn EYES_ORDER=three_tomoe,itachi,shisui,sasuke_eternal,nagato,sasuke,madara,sarada)
target_compile_options(eyes_given_gestures PUBLIC "SHELL:-include \"${repo}/tests/eye_leaning.h\"")
# The one that is given the file of light has its eyes, in the style and the character of the watch as it comes.
target_compile_definitions(eyes_given_light PUBLIC EYES_STYLES_LIVE EYES_CHARACTERS_LIVE EYES_EFFECTS=Blood
                           EYES_ORDER=three_tomoe,itachi,sasuke,shisui)
# And so has the one that is given the file of round_ends.
target_compile_definitions(eyes_given_round_ends PUBLIC EYES_STYLES_LIVE EYES_CHARACTERS_LIVE EYES_EFFECTS=Blood
                           EYES_ORDER=three_tomoe,itachi,sasuke,shisui,madara)
# The watch as it comes, with other words than its file: a build that has them in an order that makes no sense, and the
# usual build with the file of the pack other_tags, which has its tags in another order, and one more. Both show what the
# watch as it comes shows, as the words are looked up in the file.
target_compile_definitions(eyes_scrambled PUBLIC "EYES_KINDS=rinnegan, tomoe, eternal, mangekyo" "EYES_TAGS=kamui, bleeds")
target_compile_definitions(eyes_other_tags PUBLIC EYES_PACK=../../../../tests/packs/other_tags)
# What the build has chosen is the eye as it is.
foreach(library eyes eyes_still)
    target_compile_definitions(${library} PUBLIC ${eyes_chosen})
    if(EYES_PACK)
        set(eyes_of_${library} ${EYES_PACK})
    endif()
endforeach()

# Where the eyes of a library come from: from the file of its pack, as on the watch (tools/eyes_pack/here.cpp). The packs
# of the tests have no file in the repository. The program that writes those of packs/ writes theirs here. The two whose
# name begins with style_ are the watch as it comes with that style, for the builds that are given one.
set(test_packs same_styles three_styles three_sizes smaller two_lines two_skins drawn six_eyes same_characters three_characters
    own_lists own_changes standing bare shaken fingers gestures taps blinks slants many_outlines other_tags tall
    many_characters style_kimetsu style_gaara painted many_shapes light round_ends pupils inks unlike)
foreach(pack ${test_packs})
    set(library eyes_${pack})
    set(eyes_of_${library} test_${pack})
    set(file_of_test_${pack} "${CMAKE_CURRENT_BINARY_DIR}/packs/${pack}.bin")
    add_executable(pack_write_${pack} "${repo}/tools/eyes_pack/pack_write.cpp")
    target_compile_features(pack_write_${pack} PRIVATE cxx_std_20)
    target_include_directories(pack_write_${pack} PRIVATE "${repo}/main" "${repo}")
    target_compile_definitions(pack_write_${pack} PRIVATE $<TARGET_PROPERTY:${library},INTERFACE_COMPILE_DEFINITIONS>)
    target_compile_options(pack_write_${pack} PRIVATE $<TARGET_PROPERTY:${library},INTERFACE_COMPILE_OPTIONS>)
    target_link_options(pack_write_${pack} PRIVATE $<TARGET_PROPERTY:${library},INTERFACE_LINK_OPTIONS>)
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/packs")
    add_custom_command(OUTPUT "${file_of_test_${pack}}"
        COMMAND pack_write_${pack} "${file_of_test_${pack}}" "${pack}"
        DEPENDS pack_write_${pack}
        VERBATIM)
endforeach()
# These two are packs of the tests too, only with other effects.
set(eyes_of_eyes_drawn_back test_three_characters)
set(eyes_of_eyes_upright test_standing)
# The eyes of standing are in a table of their own, which includes what lies beside that of the watch.
set(standing_table EYES_TABLE="tests/packs/standing/eye_designs.cpp")
target_compile_definitions(pack_write_standing PRIVATE ${standing_table})
target_include_directories(pack_write_standing PRIVATE "${eyes}/packs")
# And so are those of many_outlines, of many_shapes, of pupils, of inks and of unlike.
foreach(pack many_outlines many_shapes pupils inks unlike)
    target_compile_definitions(pack_write_${pack} PRIVATE EYES_TABLE="tests/packs/${pack}/eye_designs.cpp")
    target_include_directories(pack_write_${pack} PRIVATE "${eyes}/packs")
endforeach()
set(eyes_of_eyes_given_styles test_three_styles)
set(eyes_of_eyes_given_characters test_three_characters)
set(eyes_of_eyes_given_lists test_own_lists)
set(eyes_of_eyes_given_tags test_other_tags)
set(eyes_of_eyes_given_shaken test_shaken)
set(eyes_of_eyes_given_sizes test_three_sizes)
set(eyes_of_eyes_given_large test_style_kimetsu)
set(eyes_of_eyes_given_little test_style_gaara)
set(eyes_of_eyes_given_tall test_tall)
set(eyes_of_eyes_given_light test_light)
set(eyes_of_eyes_given_round_ends test_round_ends)
set(eyes_of_eyes_given_changes test_own_changes)
set(eyes_of_eyes_given_gestures test_gestures)
foreach(pack uchiha ${packs})
    eyes_pack_file(file_of_${pack} ${pack})
endforeach()
# Many libraries have the eyes of the watch: so the bytes of each file are a library of their own.
foreach(pack uchiha ${packs} ${test_packs})
    if(pack IN_LIST test_packs)
        set(pack test_${pack})
    endif()
    set(source "${CMAKE_CURRENT_BINARY_DIR}/packs/${pack}.cpp")
    eyes_pack_source("${source}" "${file_of_${pack}}")
    add_library(bytes_of_${pack} STATIC "${source}")
    target_compile_features(bytes_of_${pack} PRIVATE cxx_std_20)
endforeach()
foreach(library ${eyes_libraries})
    if(library STREQUAL "eyes_of_a_file")
        continue()  # Its program reads them.
    endif()
    target_link_libraries(${library} PUBLIC bytes_of_${eyes_of_${library}})
endforeach()

if(EXISTS "${repo}/components/mooncake-ui/CMakeLists.txt")
    add_subdirectory("${repo}/components/mooncake-ui" mooncake-ui EXCLUDE_FROM_ALL)
    find_package(ZLIB REQUIRED)  # Part of macOS; zlib1g-dev on Debian and Ubuntu.
    add_executable(eyes_preview main.cpp sheet.cpp)
    target_include_directories(eyes_preview PRIVATE "${repo}/main/assets/fonts")
    target_link_libraries(eyes_preview PRIVATE eyes mcui::core ZLIB::ZLIB)
else()
    message(NOTICE "Without eyes_preview, which writes PNG files: python3 fetch_repos.py mooncake-ui fetches what it needs.")
endif()

# Pictures and films of the gaze: see gaze_preview.cpp. gaze_preview is the eye as it is, and the others have the name
# of their library: gaze_preview_style_<name>, gaze_preview_character_<name>, gaze_preview_change_<name>,
# gaze_preview_pack_<name>, and gaze_preview_all_effects for one effect alone, before a pack names it.
# gaze_preview_standing shows the eyes of the tests that stand upright, and gaze_preview_three_sizes those of the pack
# of the tests whose eyes have three sizes, beside gaze_preview_small and gaze_preview_smallest with one of them.
# gaze_preview_one_character shows the eyes of the watch with one character for all of them, and gaze_preview_fingers
# those that do not turn under a finger. gaze_preview_tall shows those of the pack of the tests whose irises have three
# heights, gaze_preview_many_shapes those with 36 and 24 shapes, gaze_preview_pupils those whose pupils narrow and open,
# and gaze_preview_inks those with shapes in a colour.
foreach(library eyes eyes_all_effects eyes_standing eyes_fingers eyes_gestures eyes_taps eyes_blinks eyes_drooping
        eyes_three_sizes eyes_small eyes_smallest eyes_tall eyes_pupils eyes_inks eyes_one_character eyes_many_shapes
        ${style_libraries} ${character_libraries} ${change_libraries} ${pack_libraries})
    string(REGEX REPLACE "^eyes" "gaze_preview" name "${library}")
    add_executable(${name} gaze_preview.cpp)
    target_link_libraries(${name} PRIVATE ${library})
endforeach()
# And one with no eyes of its own: it is given the file of any pack, and shows what is in it.
add_executable(gaze_preview_file gaze_preview.cpp)
target_link_libraries(gaze_preview_file PRIVATE eyes_of_a_file)

# The tests that compare pictures: ctest --test-dir build/eyes_preview
enable_testing()
# A test of one part has the name of the part behind its own: eye_pack_test_<name>, eye_style_test_<name>,
# eye_character_test_<name>, eye_changes_test_<name>. Without a name it is that of the eye as it is.
function(add_eye_test name library source)
    add_executable(${name} "${repo}/tests/${source}.cpp")
    target_link_libraries(${name} PRIVATE ${library})
    add_test(NAME ${name} COMMAND ${name} ${ARGN})
endfunction()
# What every pack must keep: for the eye as it is, and for every pack.
add_eye_test(eye_pack_test eyes eye_pack_test)
# What it puts into the fast memory of the watch.
add_eye_test(eye_tables_test eyes eye_tables_test)
foreach(pack ${packs})
    add_eye_test(eye_tables_test_${pack} eyes_pack_${pack} eye_tables_test)
    # And in the engine of the watch, which makes them when it has read the file.
    add_eye_test(eye_tables_test_of_a_file_${pack} eyes_of_a_file eye_tables_test)
    target_link_libraries(eye_tables_test_of_a_file_${pack} PRIVATE bytes_of_${pack})
    add_eye_test(eye_pack_test_${pack} eyes_pack_${pack} eye_pack_test)
    # The outlines in a fast change, for the eyes of the pack, and what is picked from its effects.
    add_eye_test(eye_change_test_${pack} eyes_pack_${pack} eye_change_test)
    add_eye_test(effect_effects_test_${pack} eyes_pack_${pack} effects/effects_test)
endforeach()
# The sheet of every eye of a pack, and what its pack has left out: see tests/eye_sheet.cpp. It is there to be read, and
# `python3 tools/check.py sheets` asks it of every pack. eye_sheet is that of the eye as it is.
function(add_sheet name library pack)
    add_executable(${name} "${repo}/tests/eye_sheet.cpp")
    target_link_libraries(${name} PRIVATE ${library})
    target_compile_definitions(${name} PRIVATE PACK="${pack}")
endfunction()
add_sheet(eye_sheet eyes "${eyes_of_eyes}")
foreach(pack ${packs})
    add_sheet(eye_sheet_pack_${pack} eyes_pack_${pack} ${pack})
    # Nobody loses a fight in silence: every character of a pack says what it does when the watch is shaken.
    add_test(NAME eye_sheet_shaken_${pack} COMMAND eye_sheet_pack_${pack} shaken)
endforeach()
add_test(NAME eye_sheet_shaken COMMAND eye_sheet shaken)
# What the sheet must find, in packs of the tests that lack it.
function(add_sheet_test name sheet finds)
    add_test(NAME ${name} COMMAND ${sheet} found)
    set_tests_properties(${name} PROPERTIES PASS_REGULAR_EXPRESSION "${finds}")
endfunction()
add_sheet(eye_sheet_same_characters eyes_same_characters same_characters)
add_sheet(eye_sheet_character_still eyes_character_still "the character still")
add_sheet(eye_sheet_bare eyes_bare bare)
add_sheet_test(eye_sheet_test_no_character eye_sheet_bare "refused: the pack names no character")
add_sheet_test(eye_sheet_test_alike eye_sheet_same_characters "refused: [^\n]* are the same in every number and have the same effects")
add_sheet(eye_sheet_own_lists eyes_own_lists own_lists)
add_sheet_test(eye_sheet_test_not_built eye_sheet_own_lists "refused: [^\n]* names effects that the pack does not build")
add_sheet_test(eye_sheet_test_hardly_seen eye_sheet_pack_nova
               "left out: characters/curious.h, for nova: its fight is hardly seen")
add_sheet(eye_sheet_answers eyes_shaken shaken)
add_sheet_test(eye_sheet_test_unsaid eye_sheet_character_still
               "refused: characters/still.h, for all eyes: nobody has said what it does when the watch is shaken")
add_sheet_test(eye_sheet_test_from_the_pack eye_sheet_answers
               "left out: characters/bold.h, for sasuke: it says [^\n]* from characters/uchiha.h: inline constexpr Shake OnShake = Shake::Fight;")
# What an eye does under a finger, in words: for each thing that a character can say about it.
add_sheet(eye_sheet_fingers eyes_fingers fingers)
function(add_finger_test name eye says)
    add_test(NAME eye_sheet_test_finger_${name} COMMAND eye_sheet_fingers ${eye})
    set_tests_properties(eye_sheet_test_finger_${name} PROPERTIES PASS_REGULAR_EXPRESSION "finger +${says}\n")
endfunction()
add_finger_test(turns three_tomoe "turns its pattern, which stays as it is left")
add_finger_test(looks itachi "looks at it and goes with it")
add_finger_test(pushed shisui "is pushed along by it, blinks when it leaves")
add_finger_test(waits nagato "takes no notice of it, uses its power when it leaves and was more than a tap")
# Every word of the list Never, and every reason why it does not hold.
set(never 0)
foreach(finds "\"light\", but it glows by itself" "\"light\", but it glows after a fight"
        "\"light\", but its power shows Glow, which glows" "\"looks away\", but it loses interest" "\"stares\", but it stares"
        "\"tires\", but its lids sink" "\"power by itself\", but a stare may" "\"Glow\", but its power shows it"
        "\"Rings\", but it is the change between" "\"turns\", but a finger")
    math(EXPR never "${never} + 1")
    add_sheet_test(eye_sheet_test_never_${never} eye_sheet_own_lists "refused: [^\n]* says never ${finds}")
endforeach()
# So does a gesture with light, and it is told which one.
add_sheet(eye_sheet_gestures eyes_gestures gestures)
add_sheet_test(eye_sheet_test_never_gesture eye_sheet_gestures
               "refused: [^\n]* says never \"light\", but it makes the gesture Glow, which glows")
add_sheet_test(eye_sheet_test_signature eye_sheet_own_lists "shared: itachi [^\n]*, sarada [^\n]* have one signature, Glow")
# A build that is given its characters has all that a character can ask for, whatever those of the pack ask for.
add_sheet(eye_sheet_given_characters eyes_given_characters "${eyes_of_eyes}")
add_test(NAME eye_sheet_test_idle COMMAND eye_sheet_given_characters idle)
add_sheet_test(eye_sheet_test_left_out eye_sheet_character_still
               "left out: characters/still.h, for all eyes: inline constexpr uint32_t TwiceOf")
# It sees all 32 places of a line for single eyes: the last eye has the file of the last place, and that file says one
# number, in another type than its field has.
add_sheet(eye_sheet_many_characters eyes_many_characters many_characters)
add_test(NAME eye_sheet_test_last_place COMMAND eye_sheet_many_characters example)
set_tests_properties(eye_sheet_test_last_place PROPERTIES
                     PASS_REGULAR_EXPRESSION "characters/looks.h: it says 1 of [0-9]+ things")
# The eyes of a pack as bytes and back: for every pack, and for those of the tests. See engine/pack/FORMAT.md. A pack of
# packs/ also has a file with its eyes, which must be what tools/eyes/write_packs.py makes of the pack as it is.
function(add_bytes_test name library)
    add_eye_test(${name} ${library} eye_bytes_test ${ARGN})
    target_include_directories(${name} PRIVATE "${repo}")
endfunction()
add_bytes_test(eye_bytes_test eyes "${file_of_${eyes_of_eyes}}")
foreach(pack ${packs})
    add_bytes_test(eye_bytes_test_${pack} eyes_pack_${pack} "${file_of_${pack}}")
endforeach()
foreach(pack ${test_packs})
    add_bytes_test(eye_bytes_test_${pack} eyes_${pack})
endforeach()
target_compile_definitions(eye_bytes_test_standing PRIVATE ${standing_table})
target_include_directories(eye_bytes_test_standing PRIVATE "${eyes}/packs")
foreach(pack many_outlines many_shapes pupils inks unlike)
    target_compile_definitions(eye_bytes_test_${pack} PRIVATE EYES_TABLE="tests/packs/${pack}/eye_designs.cpp")
    target_include_directories(eye_bytes_test_${pack} PRIVATE "${eyes}/packs")
endforeach()
# The build of a firmware writes the file of a pack of the tests by itself (main/apps/app_eyes/choice.cmake): one that
# takes its eyes from the pack which it includes, one that names them, and one with a table of its own.
find_program(EYES_PYTHON NAMES python3 python REQUIRED)
foreach(pack two_skins six_eyes standing)
    add_test(NAME pack_written_test_${pack}
             COMMAND "${EYES_PYTHON}" "${repo}/tools/eyes/write_packs.py" "../../../../tests/packs/${pack}"
                     --to "${CMAKE_CURRENT_BINARY_DIR}/written_${pack}.bin")
endforeach()
# What a front end does with a file that it cannot show, and with one whose eyes no drawing gives.
add_eye_test(pack_shown_test eyes pack_shown_test)
# Whatever file the reader takes, the eye lives with it: real packs, and what the dice make of them. The compiler watches
# the memory and every sum.
add_executable(pack_lived_test "${repo}/tests/pack_lived_test.cpp" ${eyes_engine})
target_compile_features(pack_lived_test PRIVATE cxx_std_20)
target_compile_options(pack_lived_test PRIVATE -Wall -Wextra ${eyes_engine_options} -fsanitize=address,undefined
                       -fno-sanitize-recover=undefined  # The last line: see tests/CMakeLists.txt.
                       "$<$<CXX_COMPILER_ID:GNU>:-fno-sanitize=null,nonnull-attribute,returns-nonnull-attribute>")
target_link_options(pack_lived_test PRIVATE -fsanitize=address,undefined)
target_compile_definitions(pack_lived_test PRIVATE EYES_PACK=../../../../tests/packs/bare EYES_STYLES_LIVE
                           EYES_CHARACTERS_LIVE EYES_CHANGES=Ripples,Waves,Tomoe,Awakening,Eternal,Rings)
target_include_directories(pack_lived_test PRIVATE "${repo}/main")
add_test(NAME pack_lived_test COMMAND pack_lived_test "${file_of_${watch}}" "${file_of_kimetsu}" "${file_of_naruto}")
# What the measuring firmware plays, for a whole pack and for its parts: the parts together are the whole. And which
# numbers a build takes for a part.
function(add_profile_test name library)
    add_executable(${name} "${repo}/tests/eye_profile_test.cpp" "${eyes}/pack_says.cpp")
    target_link_libraries(${name} PRIVATE ${library})
    target_include_directories(${name} PRIVATE "${repo}/tests/chip")
    target_compile_definitions(${name} PRIVATE ${ARGN})
    add_test(NAME ${name} COMMAND ${name} "${CMAKE_CURRENT_BINARY_DIR}/${name}.log")
endfunction()
# Few eyes in several styles: all are measured, and the log names the style of each. An effect of a pack that glows is
# played as often as the glow.
add_profile_test(eye_profile_test_espada eyes_pack_espada
                 "PICKED=\"ulquiorra*:ulquiorra ulquiorra_segunda:ulquiorra_segunda\"")
add_profile_test(eye_profile_test_grandline eyes_pack_grandline
                 "PICKED=\"mihawk*:hawk imu_shadow:imu_shadow imu:imu\"")
add_test(NAME eye_profile_numbers_test COMMAND ${CMAKE_COMMAND} -P "${repo}/tests/eye_profile_numbers_test.cmake")
# What a choice asks of the drawing and of the fast memory, beside the watch as it comes: see eye_cost_test.cpp. Only the
# watch as it comes can fail, so only the sheet of the eye as it is is a test, and with a choice it tells and passes.
# The others are there to be read: eye_cost_style_<name>, eye_cost_character_<name>, eye_cost_change_<name>,
# eye_cost_pack_<name>, eye_cost_all_changes, eye_cost_all_effects, eye_cost_many_outlines and eye_cost_many_shapes.
get_filename_component(cost_measured "${repo}/tests/cost_measured.txt" ABSOLUTE)
foreach(library eyes eyes_all_changes eyes_all_effects eyes_many_outlines eyes_many_shapes ${style_libraries}
        ${character_libraries} ${change_libraries} ${pack_libraries})
    string(REGEX REPLACE "^eyes" "eye_cost" name "${library}")
    if(library STREQUAL "eyes")
        set(name eye_cost_test)
        add_test(NAME ${name} COMMAND ${name})
    endif()
    add_executable(${name} "${repo}/tests/eye_cost_test.cpp")
    target_link_libraries(${name} PRIVATE ${library})
    target_compile_definitions(${name} PRIVATE COST_MEASURED="${cost_measured}")
endforeach()
if(eyes_chosen)
    # All other tests are written for the watch as it comes.
    return()
endif()
# The watch as it comes has too many eyes to be measured in all of them: its parts are chosen from in the same way.
add_profile_test(eye_profile_test eyes)
add_profile_test(eye_profile_test_1_14 eyes STOPWATCH_EYES_PROFILE_FROM=1 STOPWATCH_EYES_PROFILE_TO=14)
add_profile_test(eye_profile_test_15_27 eyes STOPWATCH_EYES_PROFILE_FROM=15 STOPWATCH_EYES_PROFILE_TO=27)
# Eyes with several styles: one eye of each is measured, in a part too. Which ones is said here, with a star at the one
# whose heaviest scenes are played more than once, if it is in the part.
function(add_picked_test name library from to picked)
    add_profile_test(${name}_${from}_${to} ${library} STOPWATCH_EYES_PROFILE_FROM=${from}
                     STOPWATCH_EYES_PROFILE_TO=${to} "PICKED=\"${picked}\"")
endfunction()
set(round_and_skins "sasuke_eternal*:round itachi:eye_skinned sasuke:eye_all_skin")
add_profile_test(eye_profile_test_two_skins eyes_two_skins "PICKED=\"${round_and_skins}\"")
add_picked_test(eye_profile_test_two_skins eyes_two_skins 1 5 "three_tomoe:round itachi:eye_skinned sasuke:eye_all_skin")
add_picked_test(eye_profile_test_two_skins eyes_two_skins 5 7 "sasuke:eye_all_skin sasuke_eternal*:round sarada:round")
add_picked_test(eye_profile_test_two_skins eyes_two_skins 6 27 "sasuke_eternal*:round nagato:round indra:round")
add_profile_test(eye_profile_test_six_eyes eyes_six_eyes "PICKED=\"three_tomoe*:cold itachi:eye_heavy_lids izuna:eye_bright_ball\"")
add_picked_test(eye_profile_test_six_eyes eyes_six_eyes 2 6 "three_tomoe*:cold itachi:eye_heavy_lids izuna:eye_bright_ball")
add_picked_test(eye_profile_test_three_styles eyes_three_styles 12 27 "nagato:eye_bright_ball indra:uchiha madara:cold")
add_profile_test(eye_profile_test_drawn eyes_drawn "PICKED=\"tanjiro*:eye_drawn nezuko:eye_drawn_unlined sasuke_eternal:eye_drawn\"")
add_profile_test(eye_profile_test_example eyes_pack_example "PICKED=\"three_tomoe*:round example:round sasuke_eternal:dark\"")
# A pack of four eyes, which have a style each: every one of them is measured.
set(wake "byakugan*:byakugan byakugan_active:byakugan_active")
set(others "tenseigan:tenseigan jogan:jogan")
add_profile_test(eye_profile_test_byakugan eyes_pack_byakugan "PICKED=\"${wake} ${others}\"")
add_picked_test(eye_profile_test_byakugan eyes_pack_byakugan 1 2 "${wake}")
add_picked_test(eye_profile_test_byakugan eyes_pack_byakugan 3 4 "${others}")
add_picked_test(eye_profile_test_byakugan eyes_pack_byakugan 4 4 "jogan:jogan")
# And with the engine of the watch, for the file of any pack: of that build only pack_says.cpp knows the pack.
function(add_profile_test_of_a_file name pack)
    add_profile_test(eye_profile_test_of_a_file_${name} eyes_of_a_file EYES_PACK=${pack} ${ARGN})
    target_link_libraries(eye_profile_test_of_a_file_${name} PRIVATE bytes_of_${pack})
endfunction()
add_profile_test_of_a_file(uchiha uchiha)
add_profile_test_of_a_file(uchiha_15_27 uchiha STOPWATCH_EYES_PROFILE_FROM=15 STOPWATCH_EYES_PROFILE_TO=27)
add_profile_test_of_a_file(byakugan byakugan "PICKED=\"${wake} ${others}\"")
add_profile_test_of_a_file(byakugan_3_4 byakugan "PICKED=\"${others}\"" STOPWATCH_EYES_PROFILE_FROM=3
                           STOPWATCH_EYES_PROFILE_TO=4)
add_profile_test_of_a_file(example example "PICKED=\"three_tomoe*:round example:round sasuke_eternal:dark\"")
foreach(test eye_spin_test eye_rest_test eye_change_test eye_screen_test eye_iris_test)
    add_eye_test(${test} eyes_one_character ${test})
    add_eye_test(${test}_still eyes_still ${test})
endforeach()
# The outlines of the shapes, beside a picture that is worked out pixel by pixel. And the eyes that have most of them.
add_eye_test(eye_outlines_test eyes eye_outlines_test)
add_eye_test(eye_pack_test_many_outlines eyes_many_outlines eye_pack_test)
add_eye_test(eye_pack_test_many_shapes eyes_many_shapes eye_pack_test)
# Eyes that have little in common with that of a face keep what every eye keeps.
foreach(test eye_pack_test eye_sizes_test eye_styles_test eye_characters_test)
    add_eye_test(${test}_unlike eyes_unlike ${test})
endforeach()
add_eye_test(effect_effects_test_unlike eyes_unlike effects/effects_test)
foreach(eye lamp goat shutter)
    add_eye_test(eye_style_test_unlike_${eye} eyes_unlike_${eye} eye_style_test)
    add_eye_test(eye_character_test_unlike_${eye} eyes_unlike_${eye} eye_character_test)
endforeach()
# The pack has no character and no style of its own, as each of its eyes has one.
add_sheet(eye_sheet_unlike eyes_unlike unlike)
add_sheet_test(eye_sheet_test_unlike eye_sheet_unlike "unlike: 0 refused")
# Those in which one eye becomes another, with all changes: at the size of the watch, and in the iris that fills the
# screen, where a fault is larger.
foreach(test eye_rest_test eye_change_test eye_screen_test)
    foreach(changes _all_changes _still_all_changes)
        add_eye_test(${test}${changes} eyes${changes} ${test})
    endforeach()
endforeach()
# Those in which the eye uses its power, with all effects.
foreach(test eye_rest_test eye_screen_test eye_style_test eye_character_test)
    add_eye_test(${test}_all_effects eyes_all_effects ${test})
endforeach()
# How many pictures a second each scene has, by what its pictures cost.
add_eye_test(eye_pace_test eyes_one_character eye_pace_test)
# What every shape of the eye must keep: for the one of the watch, and for every other one that there is.
add_eye_test(eye_style_test eyes_one_character eye_style_test)
foreach(style ${styles})
    add_eye_test(eye_style_test_${style} eyes_style_${style} eye_style_test)
endforeach()
add_eye_test(eye_style_test_without_white eyes_without_white eye_style_test)
add_eye_test(eye_style_test_steep eyes_steep eye_style_test)
add_eye_test(eye_style_test_lined eyes_lined eye_style_test)
# The line along the lids: for the eye as it is, which has none, and for the style and the pack that have it.
add_eye_test(eye_lid_line_test eyes eye_lid_line_test)
add_eye_test(eye_lid_line_test_lined eyes_lined eye_lid_line_test)
add_eye_test(eye_lid_line_test_two_lines eyes_two_lines eye_lid_line_test)
# The skin around the eye, in the same way.
add_eye_test(eye_skin_test eyes eye_skin_test)
add_eye_test(eye_skin_test_skinned eyes_skinned eye_skin_test)
add_eye_test(eye_skin_test_all_skin eyes_all_skin eye_skin_test)
add_eye_test(eye_skin_test_two_skins eyes_two_skins eye_skin_test)
add_eye_test(eye_skin_test_drawn eyes_drawn eye_skin_test)
# What is painted on the skin, in the same way, and for the packs of the app that have it.
add_eye_test(eye_paint_test eyes eye_paint_test)
add_eye_test(eye_paint_test_one eyes_painted_one eye_paint_test)
add_eye_test(eye_paint_test_painted eyes_painted eye_paint_test)
foreach(pack chainsaw kimetsu naruto)
    add_eye_test(eye_paint_test_${pack} eyes_pack_${pack} eye_paint_test)
endforeach()
# The styles of single eyes: for the eye as it is, for every pack, and for the packs of the tests.
add_eye_test(eye_styles_test eyes eye_styles_test)
foreach(pack ${packs})
    add_eye_test(eye_styles_test_${pack} eyes_pack_${pack} eye_styles_test)
endforeach()
add_eye_test(eye_styles_test_same_styles eyes_same_styles eye_styles_test)
add_eye_test(eye_styles_test_three_styles eyes_three_styles eye_styles_test)
# A style with a line along the lids, which lies over the rim of the iris, and with a skin that is lighter than the white.
add_eye_test(eye_styles_test_six_eyes eyes_six_eyes eye_styles_test)
add_eye_test(eye_styles_test_two_lines eyes_two_lines eye_styles_test)
add_eye_test(eye_styles_test_drawn eyes_drawn eye_styles_test)
add_eye_test(eye_styles_test_two_skins eyes_two_skins eye_styles_test)
add_eye_test(eye_styles_test_cold eyes_style_cold eye_styles_test)
add_eye_test(eye_styles_test_bright_ball eyes_bright_ball eye_styles_test)
# A build with one style has its numbers as constants, and one with more has them as variables: both draw the same.
# A pack whose eyes have a second style with the numbers of the first shows the pictures and lives the life of the
# watch as it comes. And an eye of the pack with three styles is the eye of a pack whose only style is its own: the
# eyes at the places 0, 3, 6, ... of that pack are cold, those at 1, 4, 7, ... are the eyes of the watch as it comes,
# and those at 2, 5, 8, ... have the bright ball.
function(add_same_films name one other)
    add_test(NAME ${name}
             COMMAND ${CMAKE_COMMAND} -DONE=$<TARGET_FILE:${one}> -DOTHER=$<TARGET_FILE:${other}> "-DSAY=films;${ARGN}"
                     -P "${repo}/tests/same_output.cmake")
endfunction()
if(NOT eyes_chosen)
    add_same_films(eye_styles_same eye_styles_test eye_styles_test_same_styles)
    add_same_films(eye_styles_alike_watch eye_styles_test eye_styles_test_three_styles 1 3)
endif()
add_same_films(eye_styles_alike_cold eye_styles_test_cold eye_styles_test_three_styles 0 3)
add_same_films(eye_styles_alike_bright_ball eye_styles_test_bright_ball eye_styles_test_three_styles 2 3)
# The words of a pack that is taken from a file: who asks for which eye, and the films of all eyes.
foreach(words scrambled given_tags)
    add_executable(eye_styles_test_${words} "${repo}/tests/eye_styles_test.cpp")
    target_link_libraries(eye_styles_test_${words} PRIVATE eyes_${words})
    add_same_films(eye_taken_same_${words} eye_styles_test eye_styles_test_${words})
endforeach()
# The sizes of single eyes: for the eye as it is and for every pack, whose eyes are of one size, and for the pack of
# the tests whose eyes have three. That one must keep what every pack keeps.
add_eye_test(eye_sizes_test eyes eye_sizes_test)
foreach(pack ${packs})
    add_eye_test(eye_sizes_test_${pack} eyes_pack_${pack} eye_sizes_test)
endforeach()
foreach(library three_sizes small smallest)
    add_eye_test(eye_sizes_test_${library} eyes_${library} eye_sizes_test)
endforeach()
# Nothing is lit beyond the round screen while a smaller eye comes.
add_eye_test(eye_round_test eyes_smaller eye_round_test)
add_eye_test(eye_tables_test_crowded eyes_crowded eye_tables_test)
target_compile_definitions(eye_tables_test_crowded PRIVATE FIGURE_IN_FAST=false)
target_compile_definitions(eye_tables_test PRIVATE FIGURE_IN_FAST=true)
add_eye_test(eye_pack_test_three_sizes eyes_three_sizes eye_pack_test)
add_eye_test(eye_change_test_three_sizes eyes_three_sizes eye_change_test)
add_eye_test(effect_effects_test_three_sizes eyes_three_sizes effects/effects_test)
add_eye_test(eye_characters_test_three_sizes eyes_three_sizes eye_characters_test)
# An eye of that pack with a size of its own is the eye of a pack whose only style is its own, as near as a pattern
# that is drawn smaller on its ball is to one that was made for its size: the eyes at the places 1, 4, 7, ... of the
# pack are those of eyes_small, and those at 2, 5, 8, ... those of eyes_smallest.
function(add_alike_pictures name one other)
    add_test(NAME ${name}
             COMMAND ${CMAKE_COMMAND} -DONE=$<TARGET_FILE:${one}> -DOTHER=$<TARGET_FILE:${other}>
                     "-DFILE=${CMAKE_CURRENT_BINARY_DIR}/${name}.pictures" "-DSAY=${ARGN}"
                     -P "${repo}/tests/alike_pictures.cmake")
endfunction()
add_alike_pictures(eye_sizes_alike_small eye_sizes_test_small eye_sizes_test_three_sizes 1 3)
add_alike_pictures(eye_sizes_alike_smallest eye_sizes_test_smallest eye_sizes_test_three_sizes 2 3)
# And the eyes at the places 0, 3, 6, ..., which have the size of the pattern, are those of a pack whose only style is
# that of the pack, to the pixel and to the bit of their life: a build with sizes draws an eye without one as a build
# without sizes does. The films are those of eye_styles_test, which looks at the styles of both as at those of a pack.
foreach(library skinned three_sizes)
    add_eye_test(eye_styles_test_${library} eyes_${library} eye_styles_test)
endforeach()
add_same_films(eye_sizes_same_pattern eye_styles_test_skinned eye_styles_test_three_sizes 0 3)
# The same three sizes, given while the program runs: the films, and the posed pictures, which have the blood too.
add_eye_test(eye_styles_test_given_sizes eyes_given_sizes eye_styles_test)
add_same_films(eye_sizes_given eye_styles_test_three_sizes eye_styles_test_given_sizes)
add_executable(eye_sizes_given_pictures "${repo}/tests/eye_sizes_test.cpp")
target_link_libraries(eye_sizes_given_pictures PRIVATE eyes_given_sizes)
foreach(first 0 1 2)
    add_test(NAME eye_sizes_given_pictures_${first}
             COMMAND ${CMAKE_COMMAND} -DONE=$<TARGET_FILE:eye_sizes_test_three_sizes>
                     -DOTHER=$<TARGET_FILE:eye_sizes_given_pictures> "-DSAY=sums;${first};9"
                     -P "${repo}/tests/same_output.cmake")
endforeach()
# The same for a pattern that is larger than that of the watch, and for one that is smaller, in the same program: what
# is made for a size has room for each that a pack may have.
foreach(size large little)
    add_eye_test(eye_styles_test_given_${size} eyes_given_${size} eye_styles_test)
endforeach()
add_eye_test(eye_styles_test_style_kimetsu eyes_style_kimetsu eye_styles_test)
add_eye_test(eye_styles_test_style_gaara eyes_style_gaara eye_styles_test)
add_same_films(eye_sizes_given_large eye_styles_test_style_kimetsu eye_styles_test_given_large)
add_same_films(eye_sizes_given_little eye_styles_test_style_gaara eye_styles_test_given_little)
# And one pack after another in one program. It says by itself which style is given, so it has no file of a pack. The
# compiler watches the memory: the tables are only as long as the size asks for, and nobody may read or write behind them.
add_executable(eye_given_size_test "${repo}/tests/eye_given_size_test.cpp" ${eyes_engine}
               "${eyes}/packs/eye_designs.cpp")
target_compile_features(eye_given_size_test PRIVATE cxx_std_20)
target_compile_options(eye_given_size_test PRIVATE -Wall -Wextra ${eyes_engine_options} -fsanitize=address)
target_link_options(eye_given_size_test PRIVATE -fsanitize=address)
target_compile_definitions(eye_given_size_test PRIVATE EYES_STYLES_LIVE)
target_include_directories(eye_given_size_test PRIVATE "${repo}/main")
add_test(NAME eye_given_size_test COMMAND eye_given_size_test)
# The tall iris: for the eye as it is, which has none, for every pack, for the pack of the tests whose eyes have three
# heights, and for the watch whose one style is tall. What a pack with styles is tested for holds for that pack too,
# and its eyes with the round iris of the pack are those of a pack whose only style is the pack's, to the pixel and to
# the bit of their life.
add_eye_test(eye_tall_test eyes eye_tall_test)
foreach(pack ${packs})
    add_eye_test(eye_tall_test_${pack} eyes_pack_${pack} eye_tall_test)
endforeach()
foreach(library tall skinned_tall)
    add_eye_test(eye_tall_test_${library} eyes_${library} eye_tall_test)
endforeach()
add_eye_test(eye_style_test_skinned_tall eyes_skinned_tall eye_style_test)
add_eye_test(eye_pack_test_tall eyes_tall eye_pack_test)
add_eye_test(eye_change_test_tall eyes_tall eye_change_test)
add_eye_test(effect_effects_test_tall eyes_tall effects/effects_test)
add_eye_test(eye_styles_test_tall eyes_tall eye_styles_test)
add_same_films(eye_tall_same_pattern eye_styles_test_skinned eye_styles_test_tall 0 3)
add_eye_test(eye_styles_test_given_tall eyes_given_tall eye_styles_test)
add_same_films(eye_tall_given eye_styles_test_tall eye_styles_test_given_tall)
# The characters of single eyes: for the eye as it is, for every pack, and for the packs of the tests.
add_eye_test(eye_characters_test eyes eye_characters_test)
foreach(pack ${packs})
    add_eye_test(eye_characters_test_${pack} eyes_pack_${pack} eye_characters_test)
endforeach()
add_eye_test(eye_characters_test_same_characters eyes_same_characters eye_characters_test)
add_eye_test(eye_characters_test_three_characters eyes_three_characters eye_characters_test)
add_eye_test(eye_characters_test_own_lists eyes_own_lists eye_characters_test)
add_eye_test(eye_lists_test eyes_own_lists eye_lists_test)
add_eye_test(eye_lists_test_given_lists eyes_given_lists eye_lists_test)  # From the file of that pack.
add_eye_test(eye_characters_test_bare eyes_bare eye_characters_test)
# As many characters as a pack can name.
add_eye_test(eye_many_characters_test eyes_many_characters eye_many_characters_test)
add_eye_test(eye_pack_test_bare eyes_bare eye_pack_test)
add_eye_test(effect_effects_test_bare eyes_bare effects/effects_test)
add_eye_test(effect_effects_test_own_lists eyes_own_lists effects/effects_test)
add_eye_test(eye_characters_test_drawn_back eyes_drawn_back eye_characters_test)
add_eye_test(eye_characters_test_shaken eyes_shaken eye_characters_test)
# What an eye does while the watch is shaken, if that is not a fight.
add_eye_test(eye_shaken_test eyes_shaken eye_shaken_test)
# And what one does under a finger, if its pattern does not turn.
add_eye_test(eye_characters_test_fingers eyes_fingers eye_characters_test)
add_eye_test(eye_finger_test eyes_fingers eye_finger_test)
# The change that an eye names for itself, with the changes that the watch does not have.
target_compile_options(eyes_own_changes PUBLIC ${new_changes})
# The build that is given the file of that pack has its eyes and its changes, and no character that names one.
target_compile_definitions(eyes_given_changes PUBLIC EYES_STYLES_LIVE EYES_CHARACTERS_LIVE
                           EYES_CHANGES=Ripples,Tomoe,Awakening,Eternal,Kindle,Snap,Bloom,Rings
                           EYES_ORDER=one_tomoe,three_tomoe,itachi,sasuke,shisui,sasuke_eternal,nagato)
target_compile_options(eyes_given_changes PUBLIC ${new_changes})
add_eye_test(eye_own_change_test eyes_own_changes eye_own_change_test)
add_eye_test(eye_own_change_test_given_changes eyes_given_changes eye_own_change_test)  # From the file of that pack.
add_eye_test(eye_pack_test_own_changes eyes_own_changes eye_pack_test)
# Which eyes of the watch as it comes turn their pattern under a finger.
add_eye_test(eye_turns_test eyes eye_turns_test)
add_eye_test(eye_shaken_test_given_shaken eyes_given_shaken eye_shaken_test)  # From the file of that pack.
# As with the styles: numbers that are variables give the same eye as constants do, and an eye of the pack with three
# characters lives as in a pack whose only character is its own. The films are those of eye_styles_test.
foreach(library one_character same_characters three_characters curious_turning short_temper given_styles
        given_characters)
    add_eye_test(eye_styles_test_${library} eyes_${library} eye_styles_test)
endforeach()
add_eye_test(eye_styles_test_veteran eyes_character_veteran eye_styles_test)
add_same_films(eye_characters_same eye_styles_test_one_character eye_styles_test_same_characters)
add_same_films(eye_characters_alike_curious eye_styles_test_curious_turning eye_styles_test_three_characters 0 3)
add_same_films(eye_characters_alike_veteran eye_styles_test_veteran eye_styles_test_three_characters 1 3)
add_same_films(eye_characters_alike_short_temper eye_styles_test_short_temper eye_styles_test_three_characters 2 3)
# And what comes from a file while the program runs is as good as what the compiler had.
add_same_films(eye_styles_given eye_styles_test_three_styles eye_styles_test_given_styles)
add_same_films(eye_characters_given eye_styles_test_three_characters eye_styles_test_given_characters)
add_eye_test(eye_character_test_short_temper eyes_short_temper eye_character_test)
add_eye_test(eye_character_test_drooping eyes_drooping eye_character_test)
add_eye_test(eye_droop_test eyes_drooping eye_droop_test)
# What takes that lid up, and how far.
add_eye_test(eye_lift_test eyes_three_characters eye_lift_test)
add_eye_test(effect_effects_test_drooping eyes_drooping effects/effects_test)
# What every character of the eye must keep: for the one of the watch, and for every other one that there is.
add_eye_test(eye_character_test eyes_one_character eye_character_test)
# What is drawn is held within what the drawing can follow.
add_eye_test(eye_bounds_test eyes_beyond eye_bounds_test)
# The lids and the look in an effect.
add_eye_test(eye_leaning_test eyes_leaning eye_leaning_test)
# The light of an eye and its blood, by its style and its character: compiled, and from the file of that pack.
add_eye_test(eye_light_test eyes_light eye_light_test)
add_eye_test(eye_light_test_given_light eyes_given_light eye_light_test)
add_eye_test(eye_styles_test_light eyes_light eye_styles_test)
# An opening without corners, in the same two ways.
add_eye_test(eye_round_ends_test eyes_round_ends eye_round_ends_test)
add_eye_test(eye_round_ends_test_given eyes_given_round_ends eye_round_ends_test)
add_eye_test(eye_styles_test_round_ends eyes_round_ends eye_styles_test)
# The light of the iris in one.
add_eye_test(eye_dims_test eyes_dims eye_dims_test)
# The pupil in one.
add_eye_test(eye_pupils_test eyes_pupils eye_pupils_test)
add_eye_test(eye_pack_test_pupils eyes_pupils eye_pack_test)
# Shapes in a colour.
add_eye_test(eye_inks_test eyes_inks eye_inks_test)
add_eye_test(eye_pack_test_inks eyes_inks eye_pack_test)
add_eye_test(eye_change_test_inks eyes_inks eye_change_test)
# What an eye does by itself: the pack whose eyes have gestures.
add_eye_test(eye_gesture_test eyes_gestures eye_gesture_test)
add_eye_test(eye_gesture_test_given_gestures eyes_given_gestures eye_gesture_test)  # From the file of that pack.
# What every pack shows, as sums that are kept in tests/pictures/: played from its file, as on the watch, and compiled.
# Each is compared with what is kept and not with the other, so tools/test_shares.py can deal them out. A sine and the
# like are those of tests/same_math.cpp, so that every computer comes to the same sums.
add_library(same_math OBJECT "${repo}/tests/same_math.cpp")
target_compile_features(same_math PRIVATE cxx_std_20)
target_compile_options(same_math PRIVATE -Wall -Wextra ${eyes_engine_options} -fno-builtin)
add_executable(same_math_test "${repo}/tests/same_math_test.cpp" $<TARGET_OBJECTS:same_math>)
target_compile_features(same_math_test PRIVATE cxx_std_20)
target_compile_options(same_math_test PRIVATE -Wall -Wextra -fno-builtin)
add_test(NAME same_math_test COMMAND same_math_test)
add_executable(pictures_of_a_file "${repo}/tests/pictures.cpp" $<TARGET_OBJECTS:same_math>)
target_link_libraries(pictures_of_a_file PRIVATE eyes_of_a_file)
foreach(pack ${watch} ${packs})
    set(library eyes_pack_${pack})
    if(pack STREQUAL "${watch}")
        set(library eyes)
    endif()
    add_test(NAME pictures_of_${pack} COMMAND "${EYES_PYTHON}" "${repo}/tests/pictures.py" --same ${pack}
             $<TARGET_FILE:pictures_of_a_file> "${file_of_${pack}}")
    add_executable(pictures_compiled_${pack} "${repo}/tests/pictures.cpp" $<TARGET_OBJECTS:same_math>)
    target_link_libraries(pictures_compiled_${pack} PRIVATE ${library})
    add_test(NAME pictures_compiled_${pack} COMMAND "${EYES_PYTHON}" "${repo}/tests/pictures.py" --same ${pack}
             $<TARGET_FILE:pictures_compiled_${pack}>)
endforeach()
# And what the guide says to do with a file (packs/README.md): the pictures of an eye from the file of its pack, with its
# lids, a finger, shaking and keys, are those of the build of the pack.
add_test(NAME gaze_preview_file_test
         COMMAND ${CMAKE_COMMAND} -DONE=$<TARGET_FILE:gaze_preview_pack_espada> -DSAY=sums
                 -DOTHER=$<TARGET_FILE:gaze_preview_file> "-DSAY_OTHER=${file_of_espada};sums"
                 -P "${repo}/tests/same_output.cmake")
# What the films cannot see, and what a stranger may write: the watch as it comes is given effects and
# changes while it runs. The compiler watches the memory.
foreach(own own_effects_test own_changes_test)
    add_executable(${own} "${repo}/tests/${own}.cpp" ${eyes_engine} "${eyes}/packs/eye_designs.cpp")
    target_compile_features(${own} PRIVATE cxx_std_20)
    target_compile_options(${own} PRIVATE -Wall -Wextra ${eyes_engine_options} -fsanitize=address,undefined
                           -fno-sanitize-recover=undefined  # The last line: see tests/CMakeLists.txt.
                           "$<$<CXX_COMPILER_ID:GNU>:-fno-sanitize=null,nonnull-attribute,returns-nonnull-attribute>")
    target_link_options(${own} PRIVATE -fsanitize=address,undefined)
    target_compile_definitions(${own} PRIVATE EYES_STYLES_LIVE EYES_CHARACTERS_LIVE)
    target_include_directories(${own} PRIVATE "${repo}/main")
    add_test(NAME ${own} COMMAND ${own})
endforeach()
# What it does with a tap, and where its look rests.
add_eye_test(eye_tap_test eyes_taps eye_tap_test)
add_eye_test(eye_characters_test_taps eyes_taps eye_characters_test)
# When it blinks.
add_eye_test(eye_blinks_test eyes_blinks eye_blinks_test)
add_eye_test(eye_bored_test eyes_blinks eye_bored_test)
add_eye_test(eye_characters_test_blinks eyes_blinks eye_characters_test)
add_eye_test(eye_characters_test_gestures eyes_gestures eye_characters_test)
add_eye_test(effect_effects_test_leaning eyes_leaning effects/effects_test)
# And the faces of the lids in one.
add_eye_test(eye_faces_test eyes_faces eye_faces_test)
# And lids that slant without one: in a fight, dizzy or always. One eye makes a gesture after the fight.
add_eye_test(eye_slant_test eyes_slants eye_slant_test)
add_eye_test(eye_characters_test_slants eyes_slants eye_characters_test)
add_eye_test(eye_bounds_test_sizes eyes_beyond_sizes eye_bounds_test)
# Eyes that stand upright, and those that their power may not turn.
add_eye_test(eye_upright_test eyes_upright eye_upright_test)
add_eye_test(eye_pack_test_standing eyes_standing eye_pack_test)
add_eye_test(eye_character_test_never_stares eyes_never_stares eye_character_test)
foreach(character ${characters})
    add_eye_test(eye_character_test_${character} eyes_character_${character} eye_character_test)
endforeach()
# What every change from one eye to another must keep, and their list: that of the watch, the one with all changes, and
# for each change that waits the one in which it is asked first.
add_eye_test(eye_changes_test eyes eye_changes_test)
add_eye_test(eye_changes_test_all_changes eyes_all_changes eye_changes_test)
foreach(change ${waiting_changes})
    add_eye_test(eye_changes_test_${change} eyes_change_${change} eye_changes_test)
endforeach()
# One for each change that has something of its own to test, tests/changes/<name>_test.cpp: a new file there is found by
# itself, and is built with the change of its name asked first.
file(GLOB change_tests CONFIGURE_DEPENDS "${repo}/tests/changes/*_test.cpp")
foreach(source ${change_tests})
    get_filename_component(name "${source}" NAME_WE)
    string(REGEX REPLACE "_test$" "" change "${name}")
    set(library eyes_change_${change})
    if(NOT change IN_LIST waiting_changes)
        set(library eyes_all_changes)
    endif()
    add_eye_test(change_${name} ${library} changes/${name})
endforeach()
# The life, with the effects that its test counts: a new effect changes what the dice pick, and so every count there.
# The new effect has its own test, below.
add_eye_test(eye_life_test eyes_six_effects eye_life_test)
# One for each effect of the power, and one for their list: a new file there is found by itself. With the effects of the
# watch, and with all.
file(GLOB effect_tests CONFIGURE_DEPENDS "${repo}/tests/effects/*_test.cpp")
foreach(source ${effect_tests})
    get_filename_component(name "${source}" NAME_WE)
    add_eye_test(effect_${name} eyes_one_character effects/${name})
    add_eye_test(effect_${name}_all_effects eyes_all_effects effects/${name})
endforeach()
# What is picked from a list that is short: a pack may give any.
add_eye_test(effect_effects_test_few_effects eyes_few_effects effects/effects_test)
