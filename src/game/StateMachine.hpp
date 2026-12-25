#pragma once

namespace hockey {

enum class GameState { MainMenu, Playing, Paused, GoalScored, GameOver };

enum class GameEvent { StartMatch, TogglePause, Goal, CelebrationEnded, MatchEnded, ReturnToMenu };

// Holds the current state and allows only the transitions listed in handle().
class StateMachine {
public:
    // Returns true if the event was valid and changed the state.
    bool handle(GameEvent event);

    [[nodiscard]] GameState state() const { return state_; }

private:
    GameState state_ = GameState::MainMenu;
};

}  // namespace hockey
