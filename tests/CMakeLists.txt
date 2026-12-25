FetchContent_Declare(Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.16.1
  GIT_SHALLOW TRUE
  SYSTEM)
FetchContent_MakeAvailable(Catch2)
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)

add_executable(hockey_tests
  AiControllerTests.cpp
  Benchmarks.cpp
  CollisionTests.cpp
  FixedTimestepTests.cpp
  FrameStatsTests.cpp
  GameTests.cpp
  MatchTests.cpp
  ParticleTests.cpp
  PhysicsWorldTests.cpp
  PuckTests.cpp
  StateMachineTests.cpp)
target_link_libraries(hockey_tests PRIVATE hockey_logic hockey_warnings Catch2::Catch2WithMain)
catch_discover_tests(hockey_tests)
