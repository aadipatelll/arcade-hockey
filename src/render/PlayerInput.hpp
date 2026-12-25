#pragma once

#include "physics/Paddle.hpp"

namespace hockey {

// Reads keyboard and mouse. Whichever device was used last controls the paddle.
class PlayerInput {
public:
    // Call once per rendered frame.
    void poll();

    // Velocity the player wants. The mouse asks to reach the cursor within one step.
    [[nodiscard]] Vec2 desiredVelocity(const Paddle& paddle, float dt) const;

private:
    bool usingMouse_ = false;
    Vec2 keyDirection_;
    Vec2 mouseTarget_;
};

}  // namespace hockey
