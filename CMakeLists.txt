cmake_minimum_required(VERSION 3.28)
project(TurtleGraphics LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
if(PROJECT_IS_TOP_LEVEL)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

if(EMSCRIPTEN)
    add_compile_options(-fexceptions) # for errors in Lua
    add_link_options(-fexceptions)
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
FetchContent_Declare(lua
    GIT_REPOSITORY https://github.com/lua/lua.git
    GIT_TAG v5.5.1
    GIT_SHALLOW ON)
FetchContent_Declare(msf_gif
    GIT_REPOSITORY https://github.com/notnullnotvoid/msf_gif.git
    GIT_TAG v2.4
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(SDL3 lua msf_gif)

add_library(turtle_lua STATIC EXCLUDE_FROM_ALL ${lua_SOURCE_DIR}/onelua.c)
set_source_files_properties(${lua_SOURCE_DIR}/onelua.c PROPERTIES LANGUAGE CXX) # so that errors are exceptions
target_compile_definitions(turtle_lua PRIVATE MAKE_LIB $<$<BOOL:${UNIX}>:LUA_USE_POSIX>)
target_compile_options(turtle_lua PRIVATE -w)
target_include_directories(turtle_lua SYSTEM PUBLIC ${lua_SOURCE_DIR})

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
target_link_libraries(turtle_script PUBLIC turtle_core PRIVATE turtle_lsystem turtle_lua)

add_library(turtle_player
    src/player/Painter.cpp src/player/Player.cpp src/player/Save.cpp src/player/Window.cpp src/player/msf_gif.c)
add_library(turtle::player ALIAS turtle_player)
set_source_files_properties(src/player/msf_gif.c PROPERTIES LANGUAGE CXX) # version 2.4 is not valid C
target_include_directories(turtle_player SYSTEM PRIVATE ${msf_gif_SOURCE_DIR})
target_link_libraries(turtle_player PUBLIC turtle_core PRIVATE SDL3::SDL3)

add_library(turtle_explorer src/explorer/Explorer.cpp)
add_library(turtle::explorer ALIAS turtle_explorer)
target_link_libraries(turtle_explorer PUBLIC turtle_lsystem PRIVATE turtle_player)

if(PROJECT_IS_TOP_LEVEL AND EMSCRIPTEN)
    add_executable(web web/Main.cpp)
    target_link_libraries(web PRIVATE turtle_script turtle_player SDL3::SDL3)
    target_link_options(web PRIVATE
        -sASYNCIFY -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=1MB -sEXPORTED_RUNTIME_METHODS=ccall,FS)
    install(TARGETS web DESTINATION .)
    install(FILES ${CMAKE_BINARY_DIR}/web.wasm web/index.html DESTINATION .)
elseif(PROJECT_IS_TOP_LEVEL)
    FetchContent_Declare(isocline
        GIT_REPOSITORY https://github.com/daanx/isocline.git
        GIT_TAG v1.1.0
        GIT_SHALLOW ON
        SOURCE_SUBDIR include) # without its CMakeLists.txt, which fails with Ninja and Visual C++
    FetchContent_MakeAvailable(isocline)
    add_executable(turtle app/Main.cpp app/isocline.c)
    set_source_files_properties(app/isocline.c PROPERTIES COMPILE_OPTIONS -w)
    target_include_directories(turtle SYSTEM PRIVATE ${isocline_SOURCE_DIR}/include ${isocline_SOURCE_DIR}/src)
    target_link_libraries(turtle PRIVATE turtle_script turtle_player turtle_lua SDL3::SDL3)
    install(TARGETS turtle DESTINATION .)
    install(FILES ${isocline_SOURCE_DIR}/LICENSE DESTINATION . RENAME isocline-LICENSE.txt)

    foreach(example Snowflake Explore Record)
        string(TOLOWER ${example} program)
        add_executable(${program} examples/${example}.cpp)
        target_link_libraries(${program} PRIVATE turtle::explorer turtle::player)
    endforeach()
endif()

if(PROJECT_IS_TOP_LEVEL)
    install(DIRECTORY examples DESTINATION . FILES_MATCHING PATTERN "*.lua")
    install(FILES LICENSE LANGUAGE.md DESTINATION .)
    install(FILES ${sdl3_SOURCE_DIR}/LICENSE.txt DESTINATION . RENAME SDL3-LICENSE.txt)
    install(FILES ${lua_SOURCE_DIR}/lua.h DESTINATION . RENAME Lua-LICENSE.txt) # it is at the end of this file
endif()
