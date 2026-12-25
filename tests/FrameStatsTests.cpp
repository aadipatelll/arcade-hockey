#include "core/FrameStats.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using namespace hockey;
using Catch::Matchers::WithinAbs;

TEST_CASE("Frame stats start at zero", "[stats]") {
    const FrameStats stats;
    CHECK(stats.fps() == 0.0f);
    CHECK(stats.averageMs() == 0.0f);
    CHECK(stats.worstMs() == 0.0f);
}

TEST_CASE("Frame stats report average, worst and FPS", "[stats]") {
    FrameStats stats;
    stats.add(0.010f);
    stats.add(0.030f);
    CHECK_THAT(stats.averageMs(), WithinAbs(20.0, 1e-3));
    CHECK_THAT(stats.worstMs(), WithinAbs(30.0, 1e-3));
    CHECK_THAT(stats.fps(), WithinAbs(50.0, 1e-2));
}

TEST_CASE("Old frames drop out of the window", "[stats]") {
    FrameStats stats;
    stats.add(1.0f);
    for (std::size_t i = 0; i < FrameStats::kWindow; ++i) {
        stats.add(0.010f);
    }
    CHECK_THAT(stats.worstMs(), WithinAbs(10.0, 1e-3));
}
