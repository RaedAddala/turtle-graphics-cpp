cmake_minimum_required(VERSION 3.28)
project(TurtleGraphics LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
if(PROJECT_IS_TOP_LEVEL)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

set(BUILD_SHARED_LIBS OFF)
foreach(unused TEST_LIBRARY AUDIO CAMERA DIALOG GPU HAPTIC HIDAPI JOYSTICK POWER SENSOR TRAY X11_XTEST)
    set(SDL_${unused} OFF)
endforeach()
include(FetchContent)
FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.22
    GIT_SHALLOW ON
    SYSTEM EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(SDL3)

FetchContent_Declare(lua
    GIT_REPOSITORY https://github.com/lua/lua.git
    GIT_TAG v5.5.1
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(lua)
add_library(turtle_lua STATIC EXCLUDE_FROM_ALL ${lua_SOURCE_DIR}/onelua.c)
set_source_files_properties(${lua_SOURCE_DIR}/onelua.c PROPERTIES LANGUAGE CXX) # so that errors are exceptions
target_compile_definitions(turtle_lua PRIVATE MAKE_LIB $<$<BOOL:${UNIX}>:LUA_USE_POSIX>)
target_include_directories(turtle_lua SYSTEM PUBLIC ${lua_SOURCE_DIR})

option(TURTLE_RECORDER "Build turtle::recorder, which downloads SDL_image" ${PROJECT_IS_TOP_LEVEL})
if(TURTLE_RECORDER)
    set(SDLIMAGE_VENDORED ON)
    set(SDLIMAGE_DEPS_SHARED OFF)
    set(FLAG_-mno-sse2 OFF) # libwebp would add it to universal builds, but the headers of macOS need SSE2
    foreach(unused ANI AVIF BMP JPG LBM PCX PNG PNM QOI SVG TGA TIF XCF XPM XV)
        set(SDLIMAGE_${unused} OFF)
    endforeach()
    FetchContent_Declare(SDL3_image
        GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
        GIT_TAG release-3.4.10
        GIT_SHALLOW ON
        GIT_SUBMODULES external/libwebp
        SYSTEM EXCLUDE_FROM_ALL)
    FetchContent_MakeAvailable(SDL3_image)
endif()

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(turtle_core src/turtle/Turtle.cpp)
add_library(turtle::core ALIAS turtle_core)
target_include_directories(turtle_core PUBLIC include)
target_compile_features(turtle_core PUBLIC cxx_std_20)

add_library(turtle_lsystem src/lsystem/LSystem.cpp)
add_library(turtle::lsystem ALIAS turtle_lsystem)
target_link_libraries(turtle_lsystem PUBLIC turtle_core)

add_library(turtle_script src/script/Script.cpp)
add_library(turtle::script ALIAS turtle_script)
target_link_libraries(turtle_script PUBLIC turtle_core PRIVATE turtle_lua)

add_library(turtle_player src/player/Painter.cpp src/player/Player.cpp src/player/Window.cpp)
add_library(turtle::player ALIAS turtle_player)
target_link_libraries(turtle_player PUBLIC turtle_core PRIVATE SDL3::SDL3)

add_library(turtle_explorer src/explorer/Explorer.cpp)
add_library(turtle::explorer ALIAS turtle_explorer)
target_link_libraries(turtle_explorer PUBLIC turtle_lsystem PRIVATE turtle_player)

if(TURTLE_RECORDER)
    add_library(turtle_recorder src/recorder/Recorder.cpp)
    add_library(turtle::recorder ALIAS turtle_recorder)
    target_link_libraries(turtle_recorder PUBLIC turtle_lsystem
        PRIVATE turtle_explorer turtle_player SDL3_image::SDL3_image SDL3::SDL3)
endif()

if(PROJECT_IS_TOP_LEVEL)
    foreach(example Snowflake Koch Dragon Sierpinski Hilbert Plant Cantor Tree Gosper Levy Lakes Explore)
        string(TOLOWER ${example} program)
        add_executable(${program} examples/${example}.cpp)
        target_link_libraries(${program} PRIVATE turtle::explorer turtle::player)
        install(TARGETS ${program} DESTINATION .)
    endforeach()
    if(TURTLE_RECORDER)
        add_executable(record examples/Record.cpp)
        target_link_libraries(record PRIVATE turtle::recorder)
    endif()
    install(FILES LICENSE DESTINATION .)
    install(FILES ${sdl3_SOURCE_DIR}/LICENSE.txt DESTINATION . RENAME SDL3-LICENSE.txt)
endif()
