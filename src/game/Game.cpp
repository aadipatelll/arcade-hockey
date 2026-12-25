#include "game/Game.hpp"

namespace hockey {

Game::Game(std::uint32_t seed, const MatchRules& rules)
    : rules_(rules), rng_(seed), match_(rules), ai_(Side::Right, settingsFor(difficulty_), seed) {}

void Game::selectDifficulty(Difficulty difficulty) {
    if (state() == GameState::MainMenu) {
        difficulty_ = difficulty;
    }
}

void Game::startMatch() {
    if (states_.handle(GameEvent::StartMatch)) {
        match_ = Match(rules_);
        lastScorer_.reset();
        faceOff({});
    }
}

void Game::togglePause() {
    states_.handle(GameEvent::TogglePause);
}

void Game::returnToMenu() {
    if (states_.handle(GameEvent::ReturnToMenu)) {
        faceOff({});
    }
}

StepEvents Game::step(Vec2 playerVelocity, float dt) {
    // Also done when nothing moves, so a frozen scene is not drawn between two states.
    previousWorld_ = world_;

    if (state() == GameState::Playing) {
        return stepPlaying(playerVelocity, dt);
    }
    if (state() == GameState::GoalScored) {
        stepCelebration(dt);
    }
    return {};
}

StepEvents Game::stepPlaying(Vec2 playerVelocity, float dt) {
    const StepEvents events = world_.step({.left = playerVelocity, .right = ai_.decide(world_, dt)}, dt);
    match_.tick(dt);

    // A goal on the final tick still counts, so check it before the clock.
    if (events.goalBy) {
        match_.recordGoal(*events.goalBy);
        lastScorer_ = events.goalBy;
        celebration_ = GameClock(kCelebrationSeconds);
        states_.handle(GameEvent::Goal);
    } else if (match_.isOver()) {
        states_.handle(GameEvent::MatchEnded);
    }
    return events;
}

void Game::stepCelebration(float dt) {
    celebration_.tick(dt);
    if (!celebration_.expired()) {
        return;
    }
    if (match_.isOver()) {
        states_.handle(GameEvent::MatchEnded);
        return;
    }
    states_.handle(GameEvent::CelebrationEnded);
    // Serve towards the side that conceded.
    faceOff({lastScorer_ == Side::Left ? kServeSpeed : -kServeSpeed, 0.0f});
}

void Game::faceOff(Vec2 puckVelocity) {
    world_.faceOff(puckVelocity);
    previousWorld_ = world_;
    // A fresh controller forgets where the puck was before the reset.
    ai_ = AiController(Side::Right, settingsFor(difficulty_), static_cast<std::uint32_t>(rng_()));
}

}  // namespace hockey
