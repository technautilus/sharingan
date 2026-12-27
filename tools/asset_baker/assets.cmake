function(stopwatch_bake_assets target python main_dir)
    set(tools "${CMAKE_CURRENT_FUNCTION_LIST_DIR}")
    set(output_dir "${CMAKE_CURRENT_BINARY_DIR}/generated/stopwatch_assets")
    set(images
        go_home_guide icon_bat_lightning icon_eyes icon_indicator_left icon_indicator_right icon_setup)

    target_include_directories(${target} PRIVATE "${output_dir}" "${main_dir}/assets/fonts")
    foreach(asset IN LISTS images)
        get_filename_component(name "${asset}" NAME)
        set(input "${main_dir}/assets/images/${asset}.pam")
        set(output "${output_dir}/${name}.h")
        add_custom_command(
            OUTPUT "${output}"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${output_dir}"
            COMMAND "${python}" "${tools}/bake_image.py" "${input}" "${output}" ${ARGN}
            DEPENDS "${input}" "${tools}/bake_image.py"
            VERBATIM
        )
        target_sources(${target} PRIVATE "${output}")
    endforeach()
endfunction()
