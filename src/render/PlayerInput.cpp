#include "render/PlayerInput.hpp"

#include "render/Renderer.hpp"

#include <raylib.h>

namespace hockey {
namespace {

float axis(bool negative, bool positive) {
    return static_cast<float>(positive) - static_cast<float>(negative);
}

}  // namespace

void PlayerInput::poll() {
    keyDirection_ = {axis(IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT), IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)),
                     axis(IsKeyDown(KEY_W) || IsKeyDown(KEY_UP), IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))};

    const Vector2 mouse = GetMousePosition();
    mouseTarget_ = Vec2{mouse.x, mouse.y} - kRinkOrigin;

    const Vector2 mouseDelta = GetMouseDelta();
    if (keyDirection_ != Vec2{}) {
        usingMouse_ = false;
    } else if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f) {
        usingMouse_ = true;
    }
}

Vec2 PlayerInput::desiredVelocity(const Paddle& paddle, float dt) const {
    if (usingMouse_) {
        return (mouseTarget_ - paddle.position()) * (1.0f / dt);
    }
    // Paddle::move caps the speed, so diagonals are no faster than straight lines.
    return keyDirection_ * Paddle::kMaxSpeed;
}

}  // namespace hockey
