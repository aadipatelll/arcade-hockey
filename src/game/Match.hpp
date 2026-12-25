#pragma once

#include "game/GameClock.hpp"
#include "physics/Rink.hpp"

#include <optional>

namespace hockey {

struct MatchRules {
    int goalsToWin = 7;
    double durationSeconds = 180.0;
};

// Score and clock for one match, and the rules that decide when it is over.
class Match {
public:
    explicit Match(const MatchRules& rules = {});

    void tick(double dt) { clock_.tick(dt); }
    void recordGoal(Side side);

    [[nodiscard]] int goals(Side side) const { return side == Side::Left ? leftGoals_ : rightGoals_; }
    [[nodiscard]] const GameClock& clock() const { return clock_; }
    [[nodiscard]] bool isOver() const;
    // The side in front, or nothing if the scores are level.
    [[nodiscard]] std::optional<Side> leader() const;

private:
    int goalsToWin_;
    int leftGoals_ = 0;
    int rightGoals_ = 0;
    GameClock clock_;
};

}  // namespace hockey
