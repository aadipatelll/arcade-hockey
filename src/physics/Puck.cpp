#include "physics/Puck.hpp"

#include <array>
#include <cmath>

namespace hockey {

Puck::Puck(Vec2 position, Vec2 velocity) : position_(position) {
    setVelocity(velocity);
}

void Puck::integrate(float dt) {
    velocity_ *= std::exp(-kFriction * dt);
    position_ += velocity_ * dt;
}

bool Puck::collideWithRink(const Rink& rink) {
    bool bounced = false;

    const std::array posts{Vec2{0.0f, rink.goalTop()}, Vec2{0.0f, rink.goalBottom()},
                           Vec2{rink.width, rink.goalTop()}, Vec2{rink.width, rink.goalBottom()}};
    for (const Vec2 post : posts) {
        if (const auto contact = intersect(circle(), Circle{post, 0.0f})) {
            position_ += contact->normal * contact->depth;
            bounced |= bounceOffWall(contact->normal);
        }
    }

    if (position_.y < kRadius) {
        position_.y = kRadius;
        bounced |= bounceOffWall({0.0f, 1.0f});
    } else if (position_.y > rink.height - kRadius) {
        position_.y = rink.height - kRadius;
        bounced |= bounceOffWall({0.0f, -1.0f});
    }

    if (!rink.inGoalMouth(position_.y)) {
        if (position_.x < kRadius) {
            position_.x = kRadius;
            bounced |= bounceOffWall({1.0f, 0.0f});
        } else if (position_.x > rink.width - kRadius) {
            position_.x = rink.width - kRadius;
            bounced |= bounceOffWall({-1.0f, 0.0f});
        }
    }
    return bounced;
}

void Puck::resolveContact(const Contact& contact, Vec2 surfaceVelocity, float restitution) {
    position_ += contact.normal * contact.depth;
    setVelocity(bounce(velocity_, surfaceVelocity, contact.normal, restitution));
}

std::optional<Side> Puck::scoringSide(const Rink& rink) const {
    if (position_.x < 0.0f) {
        return Side::Right;
    }
    if (position_.x > rink.width) {
        return Side::Left;
    }
    return std::nullopt;
}

bool Puck::bounceOffWall(Vec2 normal) {
    if (dot(velocity_, normal) >= 0.0f) {
        return false;
    }
    velocity_ = bounce(velocity_, {}, normal, kWallRestitution);
    return true;
}

}  // namespace hockey
