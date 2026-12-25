#pragma once

#include "physics/Collision.hpp"
#include "physics/Rink.hpp"

#include <optional>

namespace hockey {

class Puck {
public:
    static constexpr float kRadius = 20.0f;
    static constexpr float kMaxSpeed = 1100.0f;
    static constexpr float kFriction = 0.35f;  // Exponential decay rate, per second.
    static constexpr float kWallRestitution = 0.9f;

    explicit Puck(Vec2 position, Vec2 velocity = {});

    // Applies friction and moves the puck. Collisions are resolved separately.
    void integrate(float dt);

    // Keeps the puck inside the rink, letting it pass through the goal mouths.
    // Returns true if the puck bounced.
    bool collideWithRink(const Rink& rink);

    // Pushes the puck out of a moving body along the contact and bounces it.
    void resolveContact(const Contact& contact, Vec2 surfaceVelocity, float restitution);

    // The side that scored, once the puck's centre is over a goal line. As on a real air
    // hockey table the puck drops into the slot there; a paddle could no longer reach it.
    [[nodiscard]] std::optional<Side> scoringSide(const Rink& rink) const;

    void setVelocity(Vec2 velocity) { velocity_ = clampLength(velocity, kMaxSpeed); }

    [[nodiscard]] Vec2 position() const { return position_; }
    [[nodiscard]] Vec2 velocity() const { return velocity_; }
    [[nodiscard]] Circle circle() const { return {position_, kRadius}; }

private:
    bool bounceOffWall(Vec2 normal);

    Vec2 position_;
    Vec2 velocity_;
};

}  // namespace hockey
