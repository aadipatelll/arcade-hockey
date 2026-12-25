#pragma once

#include <cmath>

namespace hockey {

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    constexpr Vec2& operator+=(Vec2 other) { x += other.x; y += other.y; return *this; }
    constexpr Vec2& operator-=(Vec2 other) { x -= other.x; y -= other.y; return *this; }
    constexpr Vec2& operator*=(float s) { x *= s; y *= s; return *this; }

    friend constexpr Vec2 operator+(Vec2 a, Vec2 b) { return a += b; }
    friend constexpr Vec2 operator-(Vec2 a, Vec2 b) { return a -= b; }
    friend constexpr Vec2 operator*(Vec2 v, float s) { return v *= s; }
    friend constexpr bool operator==(const Vec2&, const Vec2&) = default;
};

[[nodiscard]] constexpr float dot(Vec2 a, Vec2 b) { return a.x * b.x + a.y * b.y; }
[[nodiscard]] constexpr float lengthSquared(Vec2 v) { return dot(v, v); }
[[nodiscard]] inline float length(Vec2 v) { return std::sqrt(lengthSquared(v)); }
[[nodiscard]] constexpr Vec2 lerp(Vec2 a, Vec2 b, float t) { return a + (b - a) * t; }

// Shortens v to maxLength if it is longer; otherwise returns it unchanged.
[[nodiscard]] inline Vec2 clampLength(Vec2 v, float maxLength) {
    const float squared = lengthSquared(v);
    return squared > maxLength * maxLength ? v * (maxLength / std::sqrt(squared)) : v;
}

}  // namespace hockey
