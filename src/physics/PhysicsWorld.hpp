#pragma once

#include "physics/Paddle.hpp"
#include "physics/Puck.hpp"
#include "physics/Rink.hpp"

#include <optional>

namespace hockey {

struct PaddleCommands {
    Vec2 left;  // Desired velocities.
    Vec2 right;
};

// What happened during a step, for scoring, sound and effects to react to.
struct StepEvents {
    bool wallHit = false;
    std::optional<Vec2> paddleHit;  // Contact point.
    std::optional<Side> goalBy;
};

// Owns the moving bodies and advances them one fixed step at a time.
class PhysicsWorld {
public:
    explicit PhysicsWorld(const Rink& rink = {});

    StepEvents step(const PaddleCommands& commands, float dt);

    // Returns everything to its starting position and serves the puck.
    void faceOff(Vec2 puckVelocity = {});

    [[nodiscard]] const Rink& rink() const { return rink_; }
    [[nodiscard]] const Puck& puck() const { return puck_; }
    [[nodiscard]] const Paddle& leftPaddle() const { return left_; }
    [[nodiscard]] const Paddle& rightPaddle() const { return right_; }

private:
    void collidePuckWithPaddle(const Paddle& paddle, StepEvents& events);
    void separatePaddleFromPuck(Paddle& paddle) const;

    Rink rink_;
    Puck puck_;
    Paddle left_;
    Paddle right_;
};

}  // namespace hockey
