#include "game/Match.hpp"

namespace hockey {

Match::Match(const MatchRules& rules) : goalsToWin_(rules.goalsToWin), clock_(rules.durationSeconds) {}

void Match::recordGoal(Side side) {
    ++(side == Side::Left ? leftGoals_ : rightGoals_);
}

bool Match::isOver() const {
    return clock_.expired() || std::max(leftGoals_, rightGoals_) >= goalsToWin_;
}

std::optional<Side> Match::leader() const {
    if (leftGoals_ == rightGoals_) {
        return std::nullopt;
    }
    return leftGoals_ > rightGoals_ ? Side::Left : Side::Right;
}

}  // namespace hockey
