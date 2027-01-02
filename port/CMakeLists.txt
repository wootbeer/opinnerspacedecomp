cmake_minimum_required(VERSION 3.16)
project(inspace C)

# Optimised unless a build type is asked for: the game draws pixel by pixel.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Android (port/android/) builds SDL3 from its source along with the game,
# which is the shared library SDLActivity loads.
if(ANDROID)
    add_subdirectory(${INSPACE_SDL3_SOURCE} SDL3 EXCLUDE_FROM_ALL)
else()
    find_package(SDL3 REQUIRED CONFIG)
endif()

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

file(GLOB GAME_SOURCES src/game/*.c)
if(ANDROID)
    add_library(inspace SHARED)
else()
    # innerspace(.exe): the game's own program is INSPACE.EXE, and the port
    # may sit in the game's folder.
    add_executable(inspace)
    set_target_properties(inspace PROPERTIES OUTPUT_NAME innerspace)
endif()
target_sources(inspace PRIVATE
    src/main.c
    src/video.c
    src/scale2x.c
    src/platform/tone.c
    src/platform/platform_sdl.c
    src/platform/hostfs.c
    src/platform/platform_music.c
    src/platform/music_seq.c
    src/platform/music_tsf.c
    src/platform/platform_pad.c
    src/win/controls.c
    src/win/crt.c
    src/win/dgroup.c
    src/win/dialog.c
    src/win/dosfs.c
    src/win/draw.c
    src/win/edit.c
    src/win/install.c
    src/win/gdi.c
    src/win/handles.c
    src/win/help.c
    src/win/hlpfile.c
    src/win/winhelp.c
    src/win/icon.c
    src/win/input.c
    src/win/ispace.c
    src/win/ispace_collide.c
    src/win/ispace_cut.c
    src/win/ispace_dlg.c
    src/win/ispace_img.c
    src/win/ispace_joy.c
    src/win/ispace_options.c
    src/win/ispace_panel.c
    src/win/ispace_pal.c
    src/win/ispace_quick.c
    src/win/ispace_reg.c
    src/win/ispace_room.c
    src/win/ispace_shape.c
    src/win/ispace_smooth.c
    src/win/ispace_sound.c
    src/win/ispace_music.c
    src/win/ispace_sprite.c
    src/win/ispace_surface.c
    src/win/kernel.c
    src/win/listbox.c
    src/win/cheats.c
    src/win/look.c
    src/win/loudness.c
    src/win/places.c
    src/win/mci.c
    src/win/menu.c
    src/win/module.c
    src/win/msgbox.c
    src/win/ne.c
    src/win/pad.c
    src/win/profile.c
    src/win/reverb.c
    src/win/scrollbar.c
    src/win/seethrough.c
    src/win/settings.c
    src/win/startup.c
    src/win/text.c
    src/win/theme.c
    src/win/tween.c
    src/win/user.c
    src/win/wavemix.c
    ${GAME_SOURCES}
    third_party/tsf/tsf.c
)
target_include_directories(inspace PRIVATE src src/game src/win third_party)

# The commit the build was configured at, for the settings screen's About page.
find_package(Git QUIET)
if(GIT_FOUND)
    execute_process(COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
                    OUTPUT_VARIABLE INSPACE_COMMIT OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
endif()
if(INSPACE_COMMIT)
    set_source_files_properties(src/win/settings.c PROPERTIES COMPILE_DEFINITIONS "INSPACE_COMMIT=\"${INSPACE_COMMIT}\"")
endif()

# GPU effects (src/effects.c, README.md "Effects"): the shaders in
# src/shaders compiled to SPIR-V words by glslc, for SDL 3.4's GPU renderer.
# Without glslc or SDL 3.4, and on Android (OpenGL ES), effects_none.c: the
# display without effects.
find_program(GLSLC glslc)
if(NOT ANDROID AND GLSLC AND SDL3_VERSION VERSION_GREATER_EQUAL 3.4)
    file(MAKE_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/shaders)
    foreach(shader bright blur glow)
        set(out ${CMAKE_CURRENT_BINARY_DIR}/shaders/${shader}.frag.h)
        add_custom_command(OUTPUT ${out}
            COMMAND ${GLSLC} -fshader-stage=frag --target-env=vulkan1.0 -mfmt=num -o ${out}
                    ${CMAKE_CURRENT_SOURCE_DIR}/src/shaders/${shader}.frag
            DEPENDS src/shaders/${shader}.frag src/shaders/ui.glsl)
        target_sources(inspace PRIVATE ${out})
    endforeach()
    target_sources(inspace PRIVATE src/effects.c)
    target_include_directories(inspace PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/shaders)
    message(STATUS "GPU effects: SPIR-V by ${GLSLC}")
else()
    target_sources(inspace PRIVATE src/effects_none.c)
    message(STATUS "GPU effects: none (needs glslc and SDL 3.4)")
endif()
# TinyMidiLoader's message type is a C11 anonymous union: a system header.
target_include_directories(inspace SYSTEM PRIVATE third_party/tsf)
add_subdirectory(third_party/freetype)
target_link_libraries(inspace PRIVATE SDL3::SDL3 inspace_freetype)
if(WIN32)
    # The system's MIDI synthesizer (music_win.c); the program's icon.
    enable_language(RC)
    target_sources(inspace PRIVATE src/platform/music_win.c res/innerspace.rc)
    target_link_libraries(inspace PRIVATE winmm)
elseif(ANDROID)
    # Android's synthesizer through MediaPlayer (music_android.c); folders
    # the player grants as drives (hostfs_tree.c over tree_android.c).
    target_sources(inspace PRIVATE src/platform/music_android.c
        src/platform/hostfs_tree.c src/platform/tree_android.c)
    target_link_libraries(inspace PRIVATE m)
elseif(NOT MSVC)
    target_link_libraries(inspace PRIVATE m)
endif()
# The Linux package (README.md "Linux and Steam Deck") has libSDL3.so.0
# next to the program; it comes before the build's own SDL3.
if(UNIX AND NOT APPLE AND NOT ANDROID)
    set_target_properties(inspace PROPERTIES BUILD_RPATH "$ORIGIN")
endif()

# The game's arithmetic follows the 1994 compiler: 16-bit int arithmetic is
# made explicit with casts (tools/port_int16.py), and 32-bit (long)
# arithmetic may overflow and must wrap as it did then: -fwrapv.  MSVC has
# no such switch but wraps signed overflow in practice.  Globals are typed
# views of one DGROUP image (game.h): -fno-strict-aliasing.
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(inspace PRIVATE -Wall -Wextra -pedantic -fsigned-char -fwrapv -fno-strict-aliasing)
    # TinySoundFont is third-party code; the generated game code is
    # warning-clean (NOTES-port.md "Current state").
    set_source_files_properties(third_party/tsf/tsf.c
                                PROPERTIES COMPILE_OPTIONS "-w")
elseif(MSVC)
    target_compile_options(inspace PRIVATE /W4 /J-)
endif()

# The fonts that stand in for Windows' (port/README.md), with their
# licence, next to the executable (on Android in the app's assets,
# port/android/app/build.gradle), and the licences of what the program is
# built with in licenses/ (SDL's from its install, when it has one).
file(GLOB FONT_FILES third_party/liberation/*.ttf third_party/liberation/LICENSE)
set(LICENSES
    third_party/freetype/FTL.TXT FreeType-FTL.TXT
    third_party/liberation/LICENSE Liberation-OFL.txt
    third_party/tsf/LICENSE TinySoundFont-LICENSE.txt)
set(SDL3_LICENSE ${SDL3_DIR}/../../../share/licenses/SDL3/LICENSE.txt)
if(EXISTS ${SDL3_LICENSE})
    list(APPEND LICENSES ${SDL3_LICENSE} SDL3-LICENSE.txt)
else()
    message(STATUS "SDL3 licence: not in the SDL3 install; licenses/ goes without it")
endif()
if(NOT ANDROID)
    add_custom_command(TARGET inspace POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:inspace>/fonts
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${FONT_FILES} $<TARGET_FILE_DIR:inspace>/fonts
        COMMAND ${CMAKE_COMMAND} -E make_directory $<TARGET_FILE_DIR:inspace>/licenses)
    while(LICENSES)
        list(POP_FRONT LICENSES from to)
        get_filename_component(from ${from} ABSOLUTE)
        add_custom_command(TARGET inspace POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different ${from} $<TARGET_FILE_DIR:inspace>/licenses/${to})
    endwhile()
endif()
