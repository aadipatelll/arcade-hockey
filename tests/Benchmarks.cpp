// Hidden from normal test runs. Run with: hockey_tests "[!benchmark]"
#include "game/Game.hpp"
#include "game/ParticleSystem.hpp"

#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/catch_test_macros.hpp>

using namespace hockey;

TEST_CASE("Simulation cost", "[!benchmark]") {
    constexpr float dt = 1.0f / 60.0f;

    Game game(1, {.goalsToWin = 1'000'000'000, .durationSeconds = 1e12});
    game.startMatch();
    BENCHMARK("One game step (physics + AI)") {
        return game.step({}, dt);
    };

    ParticleSystem particles(1);
    for (int i = 0; i < 3; ++i) {
        particles.emitGoal(Side::Left, Rink{});
    }
    BENCHMARK("Update a full particle pool") {
        particles.update(0.0f);  // No time passes, so none expire.
        return particles.particles().size();
    };
}
