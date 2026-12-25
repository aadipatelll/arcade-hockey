#pragma once

#include "core/Vec2.hpp"

#include <optional>

namespace hockey {

struct Circle {
    Vec2 center;
    float radius = 0.0f;
};

struct Contact {
    Vec2 normal;         // Unit vector pointing from the second circle to the first.
    float depth = 0.0f;  // How far the first circle must move along normal to separate.
};

// Circles that only touch are not reported as colliding.
[[nodiscard]] std::optional<Contact> intersect(const Circle& a, const Circle& b);

// Velocity after bouncing off a surface of infinite mass moving at surfaceVelocity.
// Unchanged if the body is already moving away from the surface.
[[nodiscard]] Vec2 bounce(Vec2 velocity, Vec2 surfaceVelocity, Vec2 normal, float restitution);

}  // namespace hockey
