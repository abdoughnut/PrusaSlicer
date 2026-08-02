#/|/ Copyright (c) Prusa Research 2026 — CLI thumbnail renderer
#/|/
#/|/ PrusaSlicer is released under the terms of the AGPLv3 or higher

set(LIBSLIC3R_CLI_THUMBNAILS_SOURCES
    OffscreenGLContext.hpp
    CLIThumbnailRenderer.hpp
    CLIThumbnailRenderer.cpp
)

if(APPLE)
    list(APPEND LIBSLIC3R_CLI_THUMBNAILS_SOURCES OffscreenGLContext_CGL.cpp)
elseif(WIN32)
    list(APPEND LIBSLIC3R_CLI_THUMBNAILS_SOURCES OffscreenGLContext_WGL.cpp)
elseif(UNIX)
    list(APPEND LIBSLIC3R_CLI_THUMBNAILS_SOURCES OffscreenGLContext_EGL.cpp)
else()
    list(APPEND LIBSLIC3R_CLI_THUMBNAILS_SOURCES OffscreenGLContext_Stub.cpp)
endif()

add_library(libslic3r_cli_thumbnails STATIC ${LIBSLIC3R_CLI_THUMBNAILS_SOURCES})

target_include_directories(libslic3r_cli_thumbnails PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# libslic3r gives us Model / TriangleMesh / BoundingBox / Color / Point plus
# the GCode/ThumbnailData and PrintConfig types we use. No wxWidgets pulled in.
target_link_libraries(libslic3r_cli_thumbnails PUBLIC libslic3r)

# Platform offscreen-context libs.
if(APPLE)
    # The bundled GLEW target may carry a Homebrew libGL dependency from the
    # machine that built it. Link the selected GLEW library directly and use
    # Apple's OpenGL framework so the CLI remains deployable.
    get_target_property(_glew_include_dirs GLEW::GLEW INTERFACE_INCLUDE_DIRECTORIES)
    get_target_property(_glew_compile_definitions GLEW::GLEW INTERFACE_COMPILE_DEFINITIONS)
    if(_glew_include_dirs)
        target_include_directories(libslic3r_cli_thumbnails PRIVATE ${_glew_include_dirs})
    endif()
    if(_glew_compile_definitions)
        target_compile_definitions(libslic3r_cli_thumbnails PRIVATE ${_glew_compile_definitions})
    endif()
    target_link_libraries(libslic3r_cli_thumbnails PUBLIC "$<TARGET_FILE:GLEW::GLEW>" "-framework OpenGL")
    target_compile_options(libslic3r_cli_thumbnails PRIVATE -Wno-deprecated-declarations)
elseif(WIN32)
    target_link_libraries(libslic3r_cli_thumbnails PUBLIC GLEW::GLEW OpenGL::GL)
    # opengl32.lib covers WGL symbols; OpenGL::GL brings it in. gdi32/user32
    # for window creation.
    target_link_libraries(libslic3r_cli_thumbnails PUBLIC gdi32 user32)
elseif(UNIX)
    target_link_libraries(libslic3r_cli_thumbnails PUBLIC GLEW::GLEW OpenGL::GL)
    # EGL is separate from the core OpenGL lib on Linux.
    find_package(OpenGL COMPONENTS EGL)
    if(TARGET OpenGL::EGL)
        target_link_libraries(libslic3r_cli_thumbnails PUBLIC OpenGL::EGL)
    else()
        # Older CMake / Mesa without the EGL component: fall back to plain -lEGL.
        target_link_libraries(libslic3r_cli_thumbnails PUBLIC EGL)
    endif()
else()
    target_link_libraries(libslic3r_cli_thumbnails PUBLIC GLEW::GLEW OpenGL::GL)
endif()

# source_group for IDE clarity
foreach(_source IN ITEMS ${LIBSLIC3R_CLI_THUMBNAILS_SOURCES})
    get_filename_component(_source_path "${_source}" PATH)
    string(REPLACE "/" "\\" _group_path "${_source_path}")
    source_group("${_group_path}" FILES "${_source}")
endforeach()
