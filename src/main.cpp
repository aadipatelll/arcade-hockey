#include "core/FixedTimestep.hpp"
#include "game/Game.hpp"
#include "render/PlayerInput.hpp"
#include "render/Renderer.hpp"
#include "render/Window.hpp"

#include <raylib.h>

#include <cstdlib>
#include <exception>
#include <random>

namespace {

constexpr double kStepSeconds = 1.0 / 60.0;

// Applies this frame's menu keys. Returns false when the player asks to quit.
bool handleMenuKeys(hockey::Game& game) {
    using hockey::Difficulty;
    using hockey::GameState;

    const bool inMenu = game.state() == GameState::MainMenu;
    if (IsKeyPressed(KEY_ESCAPE) && inMenu) {
        return false;
    }
    if (IsKeyPressed(KEY_ONE)) game.selectDifficulty(Difficulty::Easy);
    if (IsKeyPressed(KEY_TWO)) game.selectDifficulty(Difficulty::Medium);
    if (IsKeyPressed(KEY_THREE)) game.selectDifficulty(Difficulty::Hard);
    if (IsKeyPressed(KEY_ENTER) || (inMenu && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))) game.startMatch();
    if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) game.togglePause();
    if (IsKeyPressed(KEY_M)) game.returnToMenu();
    return true;
}

void run() {
    using namespace hockey;

    const Window window("Arcade Hockey");
    const Renderer renderer;
    PlayerInput input;
    FixedTimestep timestep(kStepSeconds);
    Game game(std::random_device{}());

    while (!window.shouldClose() && handleMenuKeys(game)) {
        input.poll();

        const int steps = timestep.advance(GetFrameTime());
        for (int i = 0; i < steps; ++i) {
            constexpr float dt = static_cast<float>(kStepSeconds);
            game.step(input.desiredVelocity(game.world().leftPaddle(), dt), dt);
        }

        renderer.draw(game, timestep.alpha());
    }
}

}  // namespace

int main() {
    try {
        run();
        return EXIT_SUCCESS;
    } catch (const std::exception& error) {
        TraceLog(LOG_ERROR, "%s", error.what());
        return EXIT_FAILURE;
    }
}
