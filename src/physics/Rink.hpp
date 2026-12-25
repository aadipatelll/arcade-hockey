#pragma once

#include "core/Vec2.hpp"

namespace hockey {

enum class Side { Left, Right };

// Playing surface with its origin at the top-left corner and a goal in each end wall.
struct Rink {
    float width = 1200.0f;
    float height = 600.0f;
    float goalWidth = 200.0f;

    [[nodiscard]] constexpr Vec2 center() const { return {width / 2.0f, height / 2.0f}; }
    [[nodiscard]] constexpr float goalTop() const { return (height - goalWidth) / 2.0f; }
    [[nodiscard]] constexpr float goalBottom() const { return (height + goalWidth) / 2.0f; }
    [[nodiscard]] constexpr bool inGoalMouth(float y) const { return y > goalTop() && y < goalBottom(); }
};

}  // namespace hockey
