#include "physics/Puck.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <cmath>

using namespace hockey;
using Catch::Matchers::WithinAbs;

namespace {

constexpr float kDt = 1.0f / 60.0f;
constexpr Rink kRink{};

bool stepInRink(Puck& puck) {
    const Vec2 start = puck.position();
    puck.integrate(kDt);
    return puck.collideWithRink(kRink, start);
}

}  // namespace

TEST_CASE("Friction slows the puck without turning it", "[puck]") {
    Puck puck({0, 0}, {300, 400});
    for (int i = 0; i < 60; ++i) {
        puck.integrate(kDt);
    }
    CHECK_THAT(length(puck.velocity()), WithinAbs(500.0 * std::exp(-Puck::kFriction), 0.1));
    CHECK_THAT(puck.velocity().y / puck.velocity().x, WithinAbs(4.0 / 3.0, 1e-4));
}

TEST_CASE("Speed is capped and direction is kept", "[puck]") {
    const Puck puck({0, 0}, {-30000, 40000});
    CHECK_THAT(length(puck.velocity()), WithinAbs(Puck::kMaxSpeed, 0.01));
    CHECK(puck.velocity().x < 0.0f);
    CHECK(puck.velocity().y > 0.0f);
}

TEST_CASE("Puck bounces off the side boards", "[puck]") {
    Puck puck({600, Puck::kRadius + 1}, {100, -600});
    CHECK(stepInRink(puck));
    CHECK(puck.position().y == Puck::kRadius);
    CHECK(puck.velocity().y > 0.0f);
    CHECK(puck.velocity().x > 0.0f);
}

TEST_CASE("Puck bounces off the end wall outside the goal", "[puck]") {
    Puck puck({Puck::kRadius + 1, 60}, {-600, 0});
    CHECK(stepInRink(puck));
    CHECK(puck.position().x == Puck::kRadius);
    CHECK(puck.velocity().x > 0.0f);
    CHECK_FALSE(puck.scoringSide(kRink));
}

TEST_CASE("Puck shot through the goal mouth scores for the other side", "[puck]") {
    Puck left({100, 300}, {-900, 0});
    Puck right({1100, 300}, {900, 0});
    for (int i = 0; i < 15; ++i) {
        CHECK_FALSE(stepInRink(left));
        CHECK_FALSE(stepInRink(right));
    }
    CHECK(left.scoringSide(kRink) == Side::Right);
    CHECK(right.scoringSide(kRink) == Side::Left);
}

TEST_CASE("A goal needs the whole puck over the line", "[puck]") {
    CHECK_FALSE(Puck({-Puck::kRadius + 1, 300}).scoringSide(kRink));
    CHECK(Puck({-Puck::kRadius - 1, 300}).scoringSide(kRink) == Side::Right);
}

TEST_CASE("Puck rebounds off a goal post", "[puck]") {
    Puck puck({30, kRink.goalTop() + 5}, {-900, 0});
    CHECK(stepInRink(puck));
    CHECK(puck.velocity().x > 0.0f);
    CHECK(puck.velocity().y > 0.0f);  // Deflected towards the middle of the mouth.
}

TEST_CASE("Puck inside the net cannot leave through its sides", "[puck]") {
    Puck puck({-5, kRink.goalTop() + Puck::kRadius + 1}, {0, -900});
    CHECK(stepInRink(puck));
    CHECK(puck.position().y == kRink.goalTop() + Puck::kRadius);
}
