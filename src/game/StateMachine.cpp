#include "game/StateMachine.hpp"

#include <algorithm>
#include <array>

namespace hockey {
namespace {

struct Transition {
    GameState from;
    GameEvent event;
    GameState to;
};

constexpr std::array kTransitions{
    Transition{GameState::MainMenu, GameEvent::StartMatch, GameState::Playing},
    Transition{GameState::Playing, GameEvent::TogglePause, GameState::Paused},
    Transition{GameState::Playing, GameEvent::Goal, GameState::GoalScored},
    Transition{GameState::Playing, GameEvent::MatchEnded, GameState::GameOver},
    Transition{GameState::Paused, GameEvent::TogglePause, GameState::Playing},
    Transition{GameState::Paused, GameEvent::ReturnToMenu, GameState::MainMenu},
    Transition{GameState::GoalScored, GameEvent::CelebrationEnded, GameState::Playing},
    Transition{GameState::GoalScored, GameEvent::MatchEnded, GameState::GameOver},
    Transition{GameState::GameOver, GameEvent::StartMatch, GameState::Playing},
    Transition{GameState::GameOver, GameEvent::ReturnToMenu, GameState::MainMenu},
};

}  // namespace

bool StateMachine::handle(GameEvent event) {
    const auto match = std::ranges::find_if(
        kTransitions, [&](const Transition& t) { return t.from == state_ && t.event == event; });
    if (match == kTransitions.end()) {
        return false;
    }
    state_ = match->to;
    return true;
}

}  // namespace hockey
