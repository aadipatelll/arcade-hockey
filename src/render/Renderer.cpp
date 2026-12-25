#include "render/Renderer.hpp"

#include "render/Hud.hpp"
#include "render/Palette.hpp"

#include <raylib.h>

namespace hockey {
namespace {

using namespace palette;

constexpr float kNetDepth = 34.0f;
constexpr float kBoardThickness = 6.0f;

Vector2 toScreen(Vec2 rinkPosition) {
    const Vec2 screen = rinkPosition + kRinkOrigin;
    return {screen.x, screen.y};
}

Color particleColor(ParticleKind kind) {
    switch (kind) {
        case ParticleKind::LeftConfetti: return kLeftTeam;
        case ParticleKind::RightConfetti: return kRightTeam;
        case ParticleKind::Spark: break;
    }
    return kSpark;
}

void drawPaddle(Vec2 position, Color color) {
    DrawCircleV(toScreen(position), Paddle::kRadius, ColorBrightness(color, -0.3f));
    DrawCircleV(toScreen(position), Paddle::kRadius - 5.0f, color);
    DrawCircleV(toScreen(position), Paddle::kRadius * 0.4f, ColorBrightness(color, 0.35f));
}

}  // namespace

void Renderer::draw(const Game& game, const ParticleSystem& particles, const DebugOverlay& overlay,
                    float alpha) const {
    const PhysicsWorld& previous = game.previousWorld();
    const PhysicsWorld& current = game.world();

    BeginDrawing();
    ClearBackground(kBackground);
    drawRink(current.rink());
    if (game.state() != GameState::MainMenu) {  // It would sit behind the menu text.
        DrawCircleV(toScreen(lerp(previous.puck().position(), current.puck().position(), alpha)), Puck::kRadius, kPuck);
    }
    drawPaddle(lerp(previous.leftPaddle().position(), current.leftPaddle().position(), alpha), kLeftTeam);
    drawPaddle(lerp(previous.rightPaddle().position(), current.rightPaddle().position(), alpha), kRightTeam);
    drawParticles(particles);
    drawHud(game);
    overlay.draw(particles.particles().size());
    EndDrawing();
}

void Renderer::drawParticles(const ParticleSystem& particles) const {
    for (const Particle& particle : particles.particles()) {
        const float life = 1.0f - particle.age / particle.lifetime;
        DrawCircleV(toScreen(particle.position), particle.radius * life, Fade(particleColor(particle.kind), life));
    }
}

void Renderer::drawRink(const Rink& rink) const {
    const Vector2 origin = toScreen({});
    const Vector2 center = toScreen(rink.center());

    DrawRectangleLinesEx({origin.x - kBoardThickness, origin.y - kBoardThickness,
                          rink.width + 2 * kBoardThickness, rink.height + 2 * kBoardThickness},
                         kBoardThickness, kBoards);
    DrawRectangleV(origin, {rink.width, rink.height}, kIce);
    DrawRectangleV(toScreen({-kNetDepth, rink.goalTop()}), {kNetDepth, rink.goalWidth}, kNet);
    DrawRectangleV(toScreen({rink.width, rink.goalTop()}), {kNetDepth, rink.goalWidth}, kNet);

    DrawLineEx({center.x, origin.y}, {center.x, origin.y + rink.height}, 5.0f, kRedLine);
    DrawRing(center, 85.0f, 89.0f, 0.0f, 360.0f, 64, kRedLine);
    DrawLineEx(toScreen({0.0f, rink.goalTop()}), toScreen({0.0f, rink.goalBottom()}), 4.0f, kRedLine);
    DrawLineEx(toScreen({rink.width, rink.goalTop()}), toScreen({rink.width, rink.goalBottom()}), 4.0f, kRedLine);
}

}  // namespace hockey
