#include "render/Renderer.hpp"

#include <raylib.h>

namespace hockey {
namespace {

constexpr Color kBackground{18, 24, 38, 255};
constexpr Color kIce{232, 241, 248, 255};
constexpr Color kBoards{70, 90, 120, 255};
constexpr Color kRedLine{205, 60, 70, 255};
constexpr Color kNet{150, 165, 185, 255};
constexpr Color kPuck{25, 28, 35, 255};
constexpr Color kLeftTeam{35, 110, 220, 255};
constexpr Color kRightTeam{225, 85, 45, 255};
constexpr float kNetDepth = 34.0f;
constexpr float kBoardThickness = 6.0f;

Vector2 toScreen(Vec2 rinkPosition) {
    const Vec2 screen = rinkPosition + kRinkOrigin;
    return {screen.x, screen.y};
}

void drawPaddle(Vec2 position, Color color) {
    DrawCircleV(toScreen(position), Paddle::kRadius, ColorBrightness(color, -0.3f));
    DrawCircleV(toScreen(position), Paddle::kRadius - 5.0f, color);
    DrawCircleV(toScreen(position), Paddle::kRadius * 0.4f, ColorBrightness(color, 0.35f));
}

}  // namespace

void Renderer::draw(const PhysicsWorld& previous, const PhysicsWorld& current, float alpha) const {
    BeginDrawing();
    ClearBackground(kBackground);
    drawRink(current.rink());
    DrawCircleV(toScreen(lerp(previous.puck().position(), current.puck().position(), alpha)), Puck::kRadius, kPuck);
    drawPaddle(lerp(previous.leftPaddle().position(), current.leftPaddle().position(), alpha), kLeftTeam);
    drawPaddle(lerp(previous.rightPaddle().position(), current.rightPaddle().position(), alpha), kRightTeam);
    EndDrawing();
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
