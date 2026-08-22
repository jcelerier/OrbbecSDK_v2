cmake_minimum_required(VERSION 3.10)

# A host project may already provide spdlog -- ossia score does, through
# libossia -- and CMake target names are global, so building the vendored copy
# here fails outright with "cannot create target spdlog because an imported
# target with the same name already exists". Use whatever is already there.
if(NOT TARGET spdlog)
    add_subdirectory(src)
    ob_source_group(spdlog::spdlog)
    set_target_properties(spdlog PROPERTIES FOLDER "dependencies")

    get_target_property(compile_options spdlog COMPILE_OPTIONS)
    list(REMOVE_ITEM compile_options "-Werror" "/WX")
    set_target_properties(spdlog PROPERTIES COMPILE_OPTIONS "${compile_options}")
endif()
