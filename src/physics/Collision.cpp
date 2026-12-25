#include "physics/Collision.hpp"

namespace hockey {

std::optional<Contact> intersect(const Circle& a, const Circle& b) {
    const Vec2 delta = a.center - b.center;
    const float reach = a.radius + b.radius;
    const float distanceSquared = lengthSquared(delta);
    if (distanceSquared >= reach * reach) {
        return std::nullopt;  // Common case: no square root needed.
    }
    const float distance = std::sqrt(distanceSquared);
    // Concentric circles have no natural normal, so pick one rather than divide by zero.
    const Vec2 normal = distance > 0.0f ? delta * (1.0f / distance) : Vec2{1.0f, 0.0f};
    return Contact{normal, reach - distance};
}

Vec2 bounce(Vec2 velocity, Vec2 surfaceVelocity, Vec2 normal, float restitution) {
    const float approachSpeed = dot(velocity - surfaceVelocity, normal);
    if (approachSpeed >= 0.0f) {
        return velocity;
    }
    return velocity - normal * ((1.0f + restitution) * approachSpeed);
}

}  // namespace hockey
