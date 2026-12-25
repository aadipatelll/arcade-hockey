#include "render/DebugOverlay.hpp"

#include "game/ParticleSystem.hpp"

#include <raylib.h>

namespace hockey {

void DebugOverlay::recordFrame(float frameSeconds, float updateSeconds) {
    frames_.add(frameSeconds);
    updates_.add(updateSeconds);
}

void DebugOverlay::draw(std::size_t particleCount) const {
    if (!visible_) {
        return;
    }
    DrawRectangle(50, 100, 350, 118, Fade(BLACK, 0.75f));
    DrawText(TextFormat("FPS        %.0f", static_cast<double>(frames_.fps())), 62, 110, 20, GREEN);
    DrawText(TextFormat("Frame      %.2f ms (worst %.2f)", static_cast<double>(frames_.averageMs()),
                        static_cast<double>(frames_.worstMs())), 62, 135, 20, GREEN);
    DrawText(TextFormat("Update     %.3f ms (worst %.3f)", static_cast<double>(updates_.averageMs()),
                        static_cast<double>(updates_.worstMs())), 62, 160, 20, GREEN);
    DrawText(TextFormat("Particles  %d / %d", static_cast<int>(particleCount),
                        static_cast<int>(ParticleSystem::kCapacity)), 62, 185, 20, GREEN);
}

}  // namespace hockey
