#include "physics/Paddle.hpp"

#include <algorithm>

namespace hockey {

Paddle::Paddle(Side side, const Rink& rink) {
    const float halfStart = side == Side::Left ? 0.0f : rink.width / 2.0f;
    min_ = {halfStart + kRadius, kRadius};
    max_ = {halfStart + rink.width / 2.0f - kRadius, rink.height - kRadius};

    constexpr float kStartFromEndWall = 150.0f;
    position_ = {side == Side::Left ? kStartFromEndWall : rink.width - kStartFromEndWall, rink.center().y};
}

void Paddle::move(Vec2 desiredVelocity, float dt) {
    const Vec2 start = position_;
    position_ = confine(start + clampLength(desiredVelocity, kMaxSpeed) * dt);
    velocity_ = (position_ - start) * (1.0f / dt);
}

void Paddle::nudge(Vec2 offset) {
    position_ = confine(position_ + offset);
}

Vec2 Paddle::confine(Vec2 position) const {
    return {std::clamp(position.x, min_.x, max_.x), std::clamp(position.y, min_.y, max_.y)};
}

}  // namespace hockey
