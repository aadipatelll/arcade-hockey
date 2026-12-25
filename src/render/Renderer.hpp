#pragma once

#include "game/Game.hpp"
#include "game/ParticleSystem.hpp"
#include "render/DebugOverlay.hpp"

namespace hockey {

// Where the rink's top-left corner sits in the window; the band above is for the HUD.
inline constexpr Vec2 kRinkOrigin{40.0f, 90.0f};

class Renderer {
public:
    // Draws the scene as a blend of the last two simulation states; alpha is the position between them.
    void draw(const Game& game, const ParticleSystem& particles, const DebugOverlay& overlay, float alpha) const;

private:
    void drawRink(const Rink& rink) const;
    void drawParticles(const ParticleSystem& particles) const;
};

}  // namespace hockey
