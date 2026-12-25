#include "core/FixedTimestep.hpp"
#include "physics/PhysicsWorld.hpp"
#include "render/PlayerInput.hpp"
#include "render/Renderer.hpp"
#include "render/Window.hpp"

#include <raylib.h>

#include <cstdlib>
#include <exception>

namespace {

constexpr double kStepSeconds = 1.0 / 60.0;
constexpr float kServeSpeed = 250.0f;

void run() {
    using namespace hockey;

    const Window window("Arcade Hockey");
    const Renderer renderer;
    PlayerInput input;
    FixedTimestep timestep(kStepSeconds);
    PhysicsWorld world;
    PhysicsWorld previous = world;

    while (!window.shouldClose()) {
        input.poll();

        const int steps = timestep.advance(GetFrameTime());
        for (int i = 0; i < steps; ++i) {
            constexpr float dt = static_cast<float>(kStepSeconds);
            previous = world;
            const StepEvents events = world.step({.left = input.desiredVelocity(world.leftPaddle(), dt), .right = {}}, dt);
            if (events.goalBy) {
                // Serve towards the side that conceded.
                world.faceOff({events.goalBy == Side::Left ? kServeSpeed : -kServeSpeed, 0.0f});
                previous = world;  // Do not interpolate across the reset.
            }
        }

        renderer.draw(previous, world, timestep.alpha());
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
