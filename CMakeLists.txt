cmake_minimum_required(VERSION 3.28)
project(TurtleGraphics LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
set(SDL_SHARED OFF)
set(SDL_TEST OFF)
include(FetchContent)
FetchContent_Declare(SDL2
    URL https://github.com/libsdl-org/SDL/releases/download/release-2.32.10/SDL2-2.32.10.tar.gz
    URL_HASH SHA256=5f5993c530f084535c65a6879e9b26ad441169b3e25d789d83287040a9ca5165
    SYSTEM EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(SDL2)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_library(turtle src/turtle/Turtle.cpp)
target_include_directories(turtle PUBLIC src/turtle)

add_library(fractal src/fractal/Fractal.cpp)
target_include_directories(fractal PUBLIC src/fractal)
target_link_libraries(fractal PUBLIC turtle)

add_library(player src/player/Player.cpp src/player/Window.cpp)
target_include_directories(player PUBLIC src/player)
target_link_libraries(player PUBLIC turtle PRIVATE SDL2::SDL2-static)

add_executable(snowflake examples/Snowflake.cpp)
target_link_libraries(snowflake PRIVATE fractal player)

install(TARGETS snowflake DESTINATION .)
install(FILES LICENSE DESTINATION .)
install(FILES ${sdl2_SOURCE_DIR}/LICENSE.txt DESTINATION . RENAME SDL2-LICENSE.txt)
