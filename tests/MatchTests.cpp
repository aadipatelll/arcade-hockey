#include "game/Match.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace hockey;

TEST_CASE("Clock counts down, rounds up for display and stops at zero", "[clock]") {
    GameClock clock(2.0);
    CHECK(clock.displaySeconds() == 2);
    clock.tick(0.5);
    CHECK(clock.displaySeconds() == 2);
    clock.tick(1.25);
    CHECK(clock.displaySeconds() == 1);
    CHECK_FALSE(clock.expired());
    clock.tick(10.0);
    CHECK(clock.displaySeconds() == 0);
    CHECK(clock.expired());
}

TEST_CASE("Goals are counted per side", "[match]") {
    Match match;
    CHECK_FALSE(match.leader());
    match.recordGoal(Side::Left);
    CHECK(match.leader() == Side::Left);
    match.recordGoal(Side::Right);
    CHECK_FALSE(match.leader());
    match.recordGoal(Side::Right);
    CHECK(match.leader() == Side::Right);
    CHECK(match.goals(Side::Left) == 1);
    CHECK(match.goals(Side::Right) == 2);
}

TEST_CASE("Seventh goal ends the match", "[match]") {
    Match match;
    for (int i = 0; i < 6; ++i) {
        match.recordGoal(Side::Right);
    }
    CHECK_FALSE(match.isOver());
    match.recordGoal(Side::Right);
    CHECK(match.isOver());
}

TEST_CASE("Match ends after three minutes", "[match]") {
    Match match;
    match.tick(179.0);
    CHECK_FALSE(match.isOver());
    match.tick(1.0);
    CHECK(match.isOver());
}
