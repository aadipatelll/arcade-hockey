#include "physics/PhysicsWorld.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <optional>
#include <random>

using namespace hockey;
using Catch::Matchers::WithinAbs;

namespace {
constexpr float kDt = 1.0f / 60.0f;
}

TEST_CASE("Paddles stay in their own half", "[world]") {
    PhysicsWorld world;
    for (int i = 0; i < 300; ++i) {
        world.step({.left = {9000, 9000}, .right = {-9000, -9000}}, kDt);
    }
    CHECK(world.leftPaddle().position() == Vec2{600 - Paddle::kRadius, 600 - Paddle::kRadius});
    CHECK(world.rightPaddle().position() == Vec2{600 + Paddle::kRadius, Paddle::kRadius});
    CHECK(world.leftPaddle().velocity() == Vec2{});  // Blocked, so it carries no momentum.
}

TEST_CASE("Paddle speed is limited in every direction", "[world]") {
    PhysicsWorld world;
    world.step({.left = {5000, 5000}, .right = {}}, kDt);
    CHECK_THAT(length(world.leftPaddle().velocity()), WithinAbs(Paddle::kMaxSpeed, 0.1));
}

TEST_CASE("Hitting the puck launches it away from the paddle", "[world]") {
    PhysicsWorld world;
    bool hit = false;
    for (int i = 0; i < 60 && !hit; ++i) {
        hit = world.step({.left = {Paddle::kMaxSpeed, 0}, .right = {}}, kDt).paddleHit.has_value();
    }
    REQUIRE(hit);
    CHECK(world.puck().velocity().x > 0.99f * Puck::kMaxSpeed);
    CHECK(length(world.puck().velocity()) <= Puck::kMaxSpeed + 0.01f);
}

TEST_CASE("One long push counts as one hit", "[world]") {
    PhysicsWorld world;
    world.faceOff({-250, 0});
    for (int i = 0; i < 45; ++i) {
        world.step({}, kDt);  // Let the puck drift well into the left half.
    }
    // The paddle outruns the puck, so it stays in contact for several steps.
    int hits = 0;
    for (int i = 0; i < 30; ++i) {
        hits += world.step({.left = {Paddle::kMaxSpeed, 0}, .right = {}}, kDt).paddleHit.has_value();
    }
    CHECK(hits == 1);
}

TEST_CASE("Contact tracker reports only the start of each contact", "[world]") {
    ContactTracker tracker;
    CHECK(tracker.update(true, kDt));
    CHECK_FALSE(tracker.update(true, kDt));
    CHECK_FALSE(tracker.update(false, kDt));  // A gap of one step is still the same contact.
    CHECK_FALSE(tracker.update(true, kDt));
    for (int i = 0; i < 10; ++i) {
        CHECK_FALSE(tracker.update(false, kDt));
    }
    CHECK(tracker.update(true, kDt));
}

TEST_CASE("A goal is reported and a face-off resets positions", "[world]") {
    PhysicsWorld world;
    world.faceOff({-1000, 0});
    std::optional<Side> goalBy;
    for (int i = 0; i < 120 && !goalBy; ++i) {
        // The left paddle leaves the goal open.
        goalBy = world.step({.left = {0, -Paddle::kMaxSpeed}, .right = {}}, kDt).goalBy;
    }
    CHECK(goalBy == Side::Right);

    world.faceOff();
    CHECK(world.puck().position() == world.rink().center());
    CHECK(world.puck().velocity() == Vec2{});
    CHECK(world.leftPaddle().position().y == world.rink().center().y);
}

TEST_CASE("Identical input gives identical results", "[world]") {
    PhysicsWorld a;
    PhysicsWorld b;
    a.faceOff({-700, 310});
    b.faceOff({-700, 310});
    for (int i = 0; i < 600; ++i) {
        a.step({.left = {200, -50}, .right = {-90, 30}}, kDt);
        b.step({.left = {200, -50}, .right = {-90, 30}}, kDt);
    }
    CHECK(a.puck().position() == b.puck().position());
}

TEST_CASE("Random play never breaks the simulation's limits", "[world]") {
    std::mt19937 rng(1234);  // Fixed seed keeps failures reproducible.
    std::uniform_real_distribution<float> speed(-Paddle::kMaxSpeed, Paddle::kMaxSpeed);
    PhysicsWorld world;
    PaddleCommands commands;
    int goals = 0;
    bool speedOk = true;
    bool positionOk = true;

    for (int i = 0; i < 200'000; ++i) {
        if (i % 20 == 0) {
            commands = {.left = {speed(rng), speed(rng)}, .right = {speed(rng), speed(rng)}};
        }
        const StepEvents events = world.step(commands, kDt);
        const Vec2 p = world.puck().position();
        const Rink& rink = world.rink();
        speedOk &= length(world.puck().velocity()) <= Puck::kMaxSpeed + 0.01f;
        positionOk &= p.y >= Puck::kRadius && p.y <= rink.height - Puck::kRadius;
        positionOk &= rink.inGoalMouth(p.y) || (p.x >= Puck::kRadius && p.x <= rink.width - Puck::kRadius);
        if (events.goalBy) {
            ++goals;
            world.faceOff({speed(rng), speed(rng)});
        }
    }
    CHECK(speedOk);
    CHECK(positionOk);
    CHECK(goals > 0);
}
