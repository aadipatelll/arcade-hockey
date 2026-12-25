#pragma once

#include "physics/Collision.hpp"
#include "physics/Rink.hpp"

namespace hockey {

// A paddle that is confined to its own half of the rink.
class Paddle {
public:
    static constexpr float kRadius = 36.0f;
    static constexpr float kMaxSpeed = 1800.0f;
    static constexpr float kRestitution = 0.9f;

    Paddle(Side side, const Rink& rink);

    // Moves at desiredVelocity, limited to kMaxSpeed and to the paddle's half.
    void move(Vec2 desiredVelocity, float dt);

    // Shifts the paddle without changing its velocity, e.g. off a pinned puck.
    void nudge(Vec2 offset);

    [[nodiscard]] Vec2 position() const { return position_; }
    // Actual velocity over the last move, so a paddle held against a wall reads as still.
    [[nodiscard]] Vec2 velocity() const { return velocity_; }
    [[nodiscard]] Circle circle() const { return {position_, kRadius}; }

private:
    [[nodiscard]] Vec2 confine(Vec2 position) const;

    Vec2 min_;
    Vec2 max_;
    Vec2 position_;
    Vec2 velocity_;
};

}  // namespace hockey
