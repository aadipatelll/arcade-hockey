#include "core/FixedTimestep.hpp"
#include "game/Game.hpp"
#include "game/ParticleSystem.hpp"
#include "render/DebugOverlay.hpp"
#include "render/PlayerInput.hpp"
#include "render/Renderer.hpp"
#include "render/SoundBank.hpp"
#include "render/Window.hpp"

#include <raylib.h>

#include <algorithm>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <random>

namespace {

using namespace hockey;

constexpr double kStepSeconds = 1.0 / 60.0;

// Applies this frame's menu keys. Returns false when the player asks to quit.
bool handleMenuKeys(Game& game) {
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

// Turns what happened in the simulation into sound and particles.
void playEffects(const StepEvents& events, const Game& game, const SoundBank& sounds, ParticleSystem& particles) {
    const float loudness = std::clamp(length(game.world().puck().velocity()) / Puck::kMaxSpeed, 0.15f, 1.0f);
    if (events.paddleHit) {
        particles.emitSparks(*events.paddleHit);
        sounds.paddleHit.play(loudness);
    }
    if (events.wallHit) {
        sounds.wallHit.play(loudness);
    }
    if (events.goalBy) {
        particles.emitGoal(*events.goalBy, game.world().rink());
        sounds.goal.play();
    }
}

void run() {
    const Window window("Arcade Hockey");
    const SoundBank sounds(std::filesystem::path(GetApplicationDirectory()) / "assets");
    const Renderer renderer;
    DebugOverlay overlay;
    PlayerInput input;
    FixedTimestep timestep(kStepSeconds);
    std::random_device seed;
    Game game(seed());
    ParticleSystem particles(seed());

    while (!window.shouldClose() && handleMenuKeys(game)) {
        if (IsKeyPressed(KEY_F3)) {
            overlay.toggle();
        }
        input.poll();

        const double updateStart = GetTime();
        const int steps = timestep.advance(GetFrameTime());
        for (int i = 0; i < steps; ++i) {
            constexpr float dt = static_cast<float>(kStepSeconds);
            const GameState before = game.state();
            const StepEvents events = game.step(input.desiredVelocity(game.world().leftPaddle(), dt), dt);
            playEffects(events, game, sounds, particles);
            if (game.state() == GameState::GameOver && before != GameState::GameOver) {
                sounds.buzzer.play();
            }
            if (game.state() != GameState::Paused) {
                particles.update(dt);
            }
        }
        overlay.recordFrame(GetFrameTime(), static_cast<float>(GetTime() - updateStart));

        renderer.draw(game, particles, overlay, timestep.alpha());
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
