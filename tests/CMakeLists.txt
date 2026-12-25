FetchContent_Declare(Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.16.1
  GIT_SHALLOW TRUE
  SYSTEM)
FetchContent_MakeAvailable(Catch2)
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)

add_executable(hockey_tests
  CollisionTests.cpp
  FixedTimestepTests.cpp
  PhysicsWorldTests.cpp
  PuckTests.cpp)
target_link_libraries(hockey_tests PRIVATE hockey_logic hockey_warnings Catch2::Catch2WithMain)
catch_discover_tests(hockey_tests)
