#pragma once

#include <algorithm>
#include <cmath>

namespace hockey {

// Counts down to zero and stops there.
class GameClock {
public:
    explicit GameClock(double seconds) : remaining_(std::max(seconds, 0.0)) {}

    void tick(double dt) { remaining_ = std::max(remaining_ - dt, 0.0); }

    [[nodiscard]] bool expired() const { return remaining_ <= 0.0; }
    [[nodiscard]] double remainingSeconds() const { return remaining_; }
    // Rounded up, so the display only reads 0:00 once time is really up.
    [[nodiscard]] int displaySeconds() const { return static_cast<int>(std::ceil(remaining_)); }

private:
    double remaining_;
};

}  // namespace hockey
