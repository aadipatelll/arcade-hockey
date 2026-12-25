cmake_minimum_required(VERSION 3.25)
project(arcade_hockey VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(HOCKEY_BUILD_GAME "Build the raylib game executable" ON)
option(HOCKEY_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)

include(FetchContent)

add_library(hockey_warnings INTERFACE)
if(MSVC)
  target_compile_options(hockey_warnings INTERFACE /W4 /permissive-
    $<$<BOOL:${HOCKEY_WARNINGS_AS_ERRORS}>:/WX>)
else()
  target_compile_options(hockey_warnings INTERFACE -Wall -Wextra -Wpedantic -Wconversion -Wshadow
    $<$<BOOL:${HOCKEY_WARNINGS_AS_ERRORS}>:-Werror>)
endif()

# Pure game logic. Must never link raylib, so it stays testable without a window.
add_library(hockey_logic STATIC
  src/ai/AiController.cpp
  src/core/FixedTimestep.cpp
  src/game/Game.cpp
  src/game/Match.cpp
  src/game/StateMachine.cpp
  src/physics/Collision.cpp
  src/physics/Paddle.cpp
  src/physics/PhysicsWorld.cpp
  src/physics/Puck.cpp)
target_include_directories(hockey_logic PUBLIC src)
target_link_libraries(hockey_logic PRIVATE hockey_warnings)

if(HOCKEY_BUILD_GAME)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 6.2
    GIT_SHALLOW TRUE
    SYSTEM)
  FetchContent_MakeAvailable(raylib)

  add_executable(arcade_hockey
    src/main.cpp
    src/render/Hud.cpp
    src/render/PlayerInput.cpp
    src/render/Renderer.cpp
    src/render/Window.cpp)
  target_link_libraries(arcade_hockey PRIVATE hockey_logic hockey_warnings raylib)
  if(WIN32)
    # No console window behind the game.
    set_target_properties(arcade_hockey PROPERTIES WIN32_EXECUTABLE ON)
    if(MSVC)
      target_link_options(arcade_hockey PRIVATE /ENTRY:mainCRTStartup)
    endif()
  endif()
endif()

include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
