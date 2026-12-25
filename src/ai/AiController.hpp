#pragma once

#include "physics/PhysicsWorld.hpp"

#include <cstdint>
#include <random>

namespace hockey {

enum class Difficulty { Easy, Medium, Hard };

struct AiSettings {
    float reactionSeconds;  // How often the AI gets a fresh look at the puck.
    float aimError;         // Largest miss, in rink units at the target goal.
    float maxSpeed;
};

[[nodiscard]] AiSettings settingsFor(Difficulty difficulty);

enum class AiMode { Defend, Attack };

// Steers one paddle. Between looks at the puck it extrapolates from the last one, so a
// slower reaction time makes it easier to fool with bounces and quick shots.
class AiController {
public:
    AiController(Side side, const AiSettings& settings, std::uint32_t seed);

    // Returns the velocity the paddle should move at. Call once per simulation step.
    [[nodiscard]] Vec2 decide(const PhysicsWorld& world, float dt);

    [[nodiscard]] AiMode mode() const { return mode_; }

private:
    // Decisions are made in a frame where the AI always defends the right-hand goal.
    [[nodiscard]] Vec2 toAiFrame(Vec2 position, const Rink& rink) const;

    void observe(const PhysicsWorld& world);
    [[nodiscard]] AiMode chooseMode(const Rink& rink) const;
    [[nodiscard]] Vec2 defendTarget(const Rink& rink) const;
    [[nodiscard]] Vec2 attackTarget(const Rink& rink, Vec2 paddle) const;

    Side side_;
    AiSettings settings_;
    std::mt19937 rng_;
    AiMode mode_ = AiMode::Defend;
    float untilNextLook_ = 0.0f;
    float aimOffset_ = 0.0f;
    Vec2 puckPosition_;  // Where the AI believes the puck is.
    Vec2 puckVelocity_;
};

// The y coordinate a puck reaches after travelling freely by dy, bouncing off the side boards.
[[nodiscard]] float reflectedY(float y, float dy, const Rink& rink);

}  // namespace hockey
