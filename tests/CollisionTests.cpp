#include "physics/Collision.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using namespace hockey;
using Catch::Matchers::WithinAbs;

TEST_CASE("Separate and touching circles do not collide", "[collision]") {
    CHECK_FALSE(intersect({{0, 0}, 10}, {{30, 0}, 10}));
    CHECK_FALSE(intersect({{0, 0}, 10}, {{20, 0}, 10}));
}

TEST_CASE("Overlapping circles report normal and depth", "[collision]") {
    const auto contact = intersect({{3, 4}, 4}, {{0, 0}, 3});
    REQUIRE(contact);
    CHECK_THAT(contact->normal.x, WithinAbs(0.6, 1e-5));
    CHECK_THAT(contact->normal.y, WithinAbs(0.8, 1e-5));
    CHECK_THAT(contact->depth, WithinAbs(2.0, 1e-5));
}

TEST_CASE("Concentric circles still give a unit normal", "[collision]") {
    const auto contact = intersect({{5, 5}, 2}, {{5, 5}, 3});
    REQUIRE(contact);
    CHECK_THAT(length(contact->normal), WithinAbs(1.0, 1e-6));
    CHECK_THAT(contact->depth, WithinAbs(5.0, 1e-6));
}

TEST_CASE("Bounce reflects only the normal component", "[collision]") {
    const Vec2 result = bounce({-10, 5}, {}, {1, 0}, 0.5f);
    CHECK_THAT(result.x, WithinAbs(5.0, 1e-5));
    CHECK_THAT(result.y, WithinAbs(5.0, 1e-5));
}

TEST_CASE("Bounce ignores bodies that are already separating", "[collision]") {
    CHECK(bounce({10, 5}, {}, {1, 0}, 1.0f) == Vec2{10, 5});
}

TEST_CASE("A moving surface transfers its speed", "[collision]") {
    // A surface at 10 hitting a resting body elastically launches it at 20.
    CHECK_THAT(bounce({}, {10, 0}, {1, 0}, 1.0f).x, WithinAbs(20.0, 1e-5));
}
