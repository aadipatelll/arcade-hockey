#include "core/FixedTimestep.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <stdexcept>

using namespace hockey;
using Catch::Matchers::WithinAbs;

// Steps are powers of two so the sums below are exact in floating point.
constexpr double kStep = 1.0 / 64.0;

TEST_CASE("One second gives the same number of steps at any frame rate", "[timestep]") {
    const int framesPerSecond = GENERATE(16, 32, 64, 128, 256);
    FixedTimestep timestep(kStep);
    int steps = 0;
    for (int i = 0; i < framesPerSecond; ++i) {
        steps += timestep.advance(1.0 / framesPerSecond);
    }
    CHECK(steps == 64);
}

TEST_CASE("Leftover time carries over and is exposed as alpha", "[timestep]") {
    FixedTimestep timestep(kStep);
    CHECK(timestep.advance(kStep * 0.75) == 0);
    CHECK_THAT(timestep.alpha(), WithinAbs(0.75, 1e-6));
    CHECK(timestep.advance(kStep * 0.5) == 1);
    CHECK_THAT(timestep.alpha(), WithinAbs(0.25, 1e-6));
}

TEST_CASE("A long stall is capped", "[timestep]") {
    FixedTimestep timestep(kStep, 0.25);
    CHECK(timestep.advance(10.0) == 16);
}

TEST_CASE("Negative time is ignored and invalid steps are rejected", "[timestep]") {
    FixedTimestep timestep(kStep);
    CHECK(timestep.advance(-1.0) == 0);
    CHECK(timestep.alpha() == 0.0f);
    CHECK_THROWS_AS(FixedTimestep(0.0), std::invalid_argument);
}
