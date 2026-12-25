#include "game/StateMachine.hpp"

#include <catch2/catch_test_macros.hpp>

#include <initializer_list>

using namespace hockey;

namespace {

StateMachine after(std::initializer_list<GameEvent> events) {
    StateMachine machine;
    for (const GameEvent event : events) {
        REQUIRE(machine.handle(event));
    }
    return machine;
}

}  // namespace

TEST_CASE("Each sequence of events reaches the expected state", "[states]") {
    using enum GameEvent;
    CHECK(after({}).state() == GameState::MainMenu);
    CHECK(after({StartMatch}).state() == GameState::Playing);
    CHECK(after({StartMatch, TogglePause}).state() == GameState::Paused);
    CHECK(after({StartMatch, TogglePause, TogglePause}).state() == GameState::Playing);
    CHECK(after({StartMatch, TogglePause, ReturnToMenu}).state() == GameState::MainMenu);
    CHECK(after({StartMatch, Goal}).state() == GameState::GoalScored);
    CHECK(after({StartMatch, Goal, CelebrationEnded}).state() == GameState::Playing);
    CHECK(after({StartMatch, Goal, MatchEnded}).state() == GameState::GameOver);
    CHECK(after({StartMatch, MatchEnded}).state() == GameState::GameOver);
    CHECK(after({StartMatch, MatchEnded, StartMatch}).state() == GameState::Playing);
    CHECK(after({StartMatch, MatchEnded, ReturnToMenu}).state() == GameState::MainMenu);
}

TEST_CASE("Invalid events are rejected and leave the state alone", "[states]") {
    using enum GameEvent;
    StateMachine menu;
    for (const GameEvent event : {TogglePause, Goal, CelebrationEnded, MatchEnded, ReturnToMenu}) {
        CHECK_FALSE(menu.handle(event));
    }
    CHECK(menu.state() == GameState::MainMenu);

    StateMachine paused = after({StartMatch, TogglePause});
    CHECK_FALSE(paused.handle(Goal));
    CHECK(paused.state() == GameState::Paused);
}
