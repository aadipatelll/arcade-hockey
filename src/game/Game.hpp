#pragma once

#include "ai/AiController.hpp"
#include "game/Match.hpp"
#include "game/StateMachine.hpp"
#include "physics/PhysicsWorld.hpp"

#include <cstdint>
#include <optional>
#include <random>

namespace hockey {

// The whole game without any graphics, sound or input devices.
// The human plays on the left and the AI on the right.
class Game {
public:
    static constexpr double kCelebrationSeconds = 1.8;
    static constexpr float kServeSpeed = 250.0f;

    explicit Game(std::uint32_t seed, const MatchRules& rules = {});

    // Menu commands. Each is ignored in states where it makes no sense.
    void selectDifficulty(Difficulty difficulty);
    void startMatch();
    void togglePause();
    void returnToMenu();

    // Advances one fixed step and reports what happened in the physics.
    StepEvents step(Vec2 playerVelocity, float dt);

    [[nodiscard]] GameState state() const { return states_.state(); }
    [[nodiscard]] Difficulty difficulty() const { return difficulty_; }
    [[nodiscard]] const Match& match() const { return match_; }
    [[nodiscard]] std::optional<Side> lastScorer() const { return lastScorer_; }
    // How far through the goal celebration we are, from 0 to 1.
    [[nodiscard]] float celebrationProgress() const {
        return static_cast<float>(1.0 - celebration_.remainingSeconds() / kCelebrationSeconds);
    }

    // The two most recent physics states, for render interpolation.
    [[nodiscard]] const PhysicsWorld& world() const { return world_; }
    [[nodiscard]] const PhysicsWorld& previousWorld() const { return previousWorld_; }

private:
    StepEvents stepPlaying(Vec2 playerVelocity, float dt);
    void stepCelebration(float dt);
    void faceOff(Vec2 puckVelocity);

    MatchRules rules_;
    std::mt19937 rng_;
    StateMachine states_;
    Difficulty difficulty_ = Difficulty::Medium;
    Match match_;
    AiController ai_;
    PhysicsWorld world_;
    PhysicsWorld previousWorld_;
    GameClock celebration_{0.0};
    std::optional<Side> lastScorer_;
};

}  // namespace hockey
