#include "render/PlayerInput.hpp"

#include "render/Renderer.hpp"

#include <raylib.h>

namespace hockey {
namespace {

// Slower than the mouse limit: keys are all-or-nothing, so full speed would be hard to steer.
constexpr float kKeyboardSpeed = 850.0f;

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
    return clampLength(keyDirection_ * kKeyboardSpeed, kKeyboardSpeed);
}

}  // namespace hockey
