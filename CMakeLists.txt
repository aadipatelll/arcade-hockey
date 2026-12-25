cmake_minimum_required(VERSION 3.25)
project(arcade_hockey VERSION 1.0.0 LANGUAGES C CXX)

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
  src/game/ParticleSystem.cpp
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
  if(WIN32)
    # Some audio drivers reject raylib's default backend (WASAPI), and raylib does not try
    # another one, which leaves the game silent. DirectSound works on those machines too.
    target_compile_definitions(raylib PRIVATE MA_NO_WASAPI)
  endif()

  add_executable(arcade_hockey
    src/main.cpp
    src/render/DebugOverlay.cpp
    src/render/Hud.cpp
    src/render/PlayerInput.cpp
    src/render/Renderer.cpp
    src/render/Window.cpp)
  target_link_libraries(arcade_hockey PRIVATE hockey_logic hockey_warnings raylib)
  # The game looks for its assets next to the executable.
  add_custom_command(TARGET arcade_hockey POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:arcade_hockey>/assets)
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
