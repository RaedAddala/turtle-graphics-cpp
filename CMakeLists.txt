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

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(turtle src/turtle/Turtle.cpp)
target_include_directories(turtle PUBLIC src/turtle)
target_compile_features(turtle PUBLIC cxx_std_20)

add_library(lsystem src/lsystem/LSystem.cpp)
target_include_directories(lsystem PUBLIC src/lsystem)
target_link_libraries(lsystem PUBLIC turtle)

add_library(player src/player/Painter.cpp src/player/Player.cpp src/player/Window.cpp)
target_include_directories(player PUBLIC src/player)
target_link_libraries(player PUBLIC turtle PRIVATE SDL3::SDL3-static)

if(PROJECT_IS_TOP_LEVEL)
    foreach(example Snowflake Koch Dragon Sierpinski Hilbert Plant Cantor)
        string(TOLOWER ${example} program)
        add_executable(${program} examples/${example}.cpp)
        target_link_libraries(${program} PRIVATE lsystem player)
        install(TARGETS ${program} DESTINATION .)
    endforeach()
    install(FILES LICENSE DESTINATION .)
    install(FILES ${sdl3_SOURCE_DIR}/LICENSE.txt DESTINATION . RENAME SDL3-LICENSE.txt)
endif()
