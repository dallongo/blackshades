cmake_minimum_required(VERSION 3.17)
project(blackshades CXX)

# Out-of-source builds only: cmake -S . -B build && cmake --build build.
# An in-source configure would drop CMakeCache.txt, CMakeFiles/, Makefile and
# cmake_install.cmake on top of the source tree.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR
        "In-source build detected. Configure into a separate directory:\n"
        "  cmake -S . -B build\n"
        "  cmake --build build")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

# Every dependency is discovered through pkg-config; no sdl-config, no hardcoded paths.
find_package(PkgConfig REQUIRED)
pkg_check_modules(DEPS REQUIRED
    sdl2
    SDL2_image
    openal
    vorbisfile
)

# GL/GLU are linked by plain name, like the Makefile's -lGL -lGLU; CMake's
# FindOpenGL misbehaves on this toolchain (searches GLU with empty names).

# Source file list mirrors the Makefile; all live under Source/.
set(SRCS
    Camera.cpp
    Decals.cpp
    Fog.cpp
    Frustum.cpp
    GameAudio.cpp
    GameDraw.cpp
    GameInitDispose.cpp
    GameLoop.cpp
    GameTick.cpp
    Globals.cpp
    Main.cpp
    Maths.cpp
    Models.cpp
    Person.cpp
    Quaternions.cpp
    Serialize.cpp
    Skeleton.cpp
    Sprites.cpp
    Support.cpp
    Text.cpp
    Timer.cpp
    Textures.cpp
)
list(TRANSFORM SRCS PREPEND "Source/")

add_executable(blackshades ${SRCS})

target_include_directories(blackshades PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Source
    ${DEPS_INCLUDE_DIRS}
)

# Support.h is force-included into every translation unit (the old Makefile did
# the same with -include); it pulls in SDL2 and OpenAL headers for all sources.
target_compile_options(blackshades PRIVATE
    -Wall
    -include ${CMAKE_CURRENT_SOURCE_DIR}/Source/Support.h
)

target_link_directories(blackshades PRIVATE ${DEPS_LINK_DIRECTORIES})
target_link_libraries(blackshades PRIVATE
    ${DEPS_LINK_LIBRARIES}
    GL
    GLU
)

# All build products stay in the build tree (default): ./build/blackshades.

# ---- Distributable staging directory ---------------------------------------
# The game opens its assets by relative path ("Data/Models/...", "config.txt") and
# writes back to files that are tracked in git: Data/Highscore after every run,
# config.txt whenever a setting changes, Data/customlevels.txt when a level is
# saved. Running with the source root as the working directory therefore dirtied
# those files, so `run` uses a staging copy inside the build tree instead -- the
# same layout the tarball ships.
set(DIST_DIR ${CMAKE_BINARY_DIR}/dist/blackshades)
set(DIST_TARBALL ${CMAKE_BINARY_DIR}/blackshades.tar.gz)

# Staged from scratch every time, so dist/ is an exact mirror of the tracked
# assets: whatever a play session wrote to Data/Highscore, config.txt or
# Data/customlevels.txt is reset back to its committed version by the next build.
# (cmake -E rm is why this project needs 3.17 rather than 3.16.)
add_custom_target(dist
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${DIST_DIR}
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/Data ${DIST_DIR}/Data
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_SOURCE_DIR}/config.txt ${DIST_DIR}/config.txt
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:blackshades> ${DIST_DIR}/blackshades
    DEPENDS blackshades
    COMMENT "Staging the runnable layout in ${DIST_DIR}"
)

# `cmake --build build --target tarball` packs the staging copy. Named tarball
# rather than package to leave that name free for CPack.
add_custom_target(tarball
    # No pre-clean: `tar czf` truncates its output file.
    COMMAND ${CMAKE_COMMAND} -E chdir ${CMAKE_BINARY_DIR}/dist
        ${CMAKE_COMMAND} -E tar czf ${DIST_TARBALL} blackshades
    DEPENDS dist
    COMMENT "Packing ${DIST_TARBALL}"
)

# Run from the staging copy: `cmake --build build --target run`. Mutable state
# (high scores, config, custom levels) accumulates in build/dist and never touches
# the source tree; it is overwritten with the tracked versions by the next build.
add_custom_target(run
    COMMAND ${DIST_DIR}/blackshades
    WORKING_DIRECTORY ${DIST_DIR}
    DEPENDS dist
    USES_TERMINAL
)