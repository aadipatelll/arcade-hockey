#include "game/Game.hpp"

#include <catch2/catch_test_macros.hpp>

using namespace hockey;

namespace {

constexpr float kDt = 1.0f / 60.0f;
constexpr Vec2 kHideInCorner{-Paddle::kMaxSpeed, -Paddle::kMaxSpeed};

template <typename Predicate>
bool stepUntil(Game& game, Vec2 playerVelocity, int maxSteps, Predicate done) {
    for (int i = 0; i < maxSteps && !done(); ++i) {
        game.step(playerVelocity, kDt);
    }
    return done();
}

}  // namespace

TEST_CASE("Nothing moves in the menu", "[game]") {
    Game game(1);
    game.step({500, 0}, kDt);
    CHECK(game.state() == GameState::MainMenu);
    CHECK(game.world().leftPaddle().position() == PhysicsWorld().leftPaddle().position());
}

TEST_CASE("Pausing freezes the world and the clock", "[game]") {
    Game game(1, {.goalsToWin = 7, .durationSeconds = 10.0});
    game.startMatch();
    game.step({500, 0}, kDt);
    game.togglePause();
    const Vec2 position = game.world().leftPaddle().position();
    for (int i = 0; i < 1200; ++i) {
        game.step({500, 0}, kDt);
    }
    CHECK(game.state() == GameState::Paused);
    CHECK(game.world().leftPaddle().position() == position);
    CHECK(game.previousWorld().leftPaddle().position() == position);
    CHECK(game.match().clock().displaySeconds() == 10);
}

TEST_CASE("Difficulty can only change in the menu", "[game]") {
    Game game(1);
    game.selectDifficulty(Difficulty::Hard);
    game.startMatch();
    game.selectDifficulty(Difficulty::Easy);
    CHECK(game.difficulty() == Difficulty::Hard);
}

TEST_CASE("Match ends when the clock runs out", "[game]") {
    Game game(1, {.goalsToWin = 7, .durationSeconds = 0.25});
    game.startMatch();
    CHECK(stepUntil(game, {}, 20, [&] { return game.state() == GameState::GameOver; }));
    CHECK_FALSE(game.match().leader());
}

TEST_CASE("AI scores on an open net, play resumes, and the goal limit ends the match", "[game]") {
    Game game(7, {.goalsToWin = 2, .durationSeconds = 600.0});
    game.selectDifficulty(Difficulty::Hard);
    game.startMatch();

    REQUIRE(stepUntil(game, kHideInCorner, 20'000, [&] { return game.state() == GameState::GoalScored; }));
    CHECK(game.lastScorer() == Side::Right);
    CHECK(game.match().goals(Side::Right) == 1);

    REQUIRE(stepUntil(game, kHideInCorner, 200, [&] { return game.state() == GameState::Playing; }));
    CHECK(game.world().puck().velocity() == Vec2{-Game::kServeSpeed, 0});  // Served to the side that conceded.

    REQUIRE(stepUntil(game, kHideInCorner, 30'000, [&] { return game.state() == GameState::GameOver; }));
    CHECK(game.match().leader() == Side::Right);

    game.startMatch();
    CHECK(game.state() == GameState::Playing);
    CHECK(game.match().goals(Side::Right) == 0);
}
