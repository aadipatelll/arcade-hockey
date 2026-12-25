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

// What happened during a step, for scoring, sound and effects to react to. A push that
// lasts many steps is reported as a hit only when it starts.
struct StepEvents {
    bool wallHit = false;
    std::optional<Vec2> paddleHit;  // Contact point.
    std::optional<Side> goalBy;
};

// Tells a new hit apart from contact that is still going on.
class ContactTracker {
public:
    // Call once per step. Returns true only when a new contact begins.
    bool update(bool touching, float dt) {
        const bool isNew = touching && secondsApart_ >= kMinSecondsApart;
        secondsApart_ = touching ? 0.0f : secondsApart_ + dt;
        return isNew;
    }

private:
    // A pushed puck can lose touch for a few steps, so brief gaps do not end a contact.
    static constexpr float kMinSecondsApart = 0.1f;
    float secondsApart_ = kMinSecondsApart;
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
    void collidePuckWithPaddle(const Paddle& paddle, ContactTracker& tracker, float dt, StepEvents& events);
    void separatePaddleFromPuck(Paddle& paddle) const;

    Rink rink_;
    Puck puck_;
    Paddle left_;
    Paddle right_;
    ContactTracker leftContact_;
    ContactTracker rightContact_;
    ContactTracker wallContact_;
};

}  // namespace hockey
