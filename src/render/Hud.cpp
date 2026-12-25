#include "render/Hud.hpp"

#include "render/Palette.hpp"
#include "render/Window.hpp"

#include <raylib.h>

#include <algorithm>
#include <array>

namespace hockey {
namespace {

constexpr int kCenterX = Window::kWidth / 2;

void drawCentered(const char* text, int centerX, int y, int size, Color color) {
    DrawText(text, centerX - MeasureText(text, size) / 2, y, size, color);
}

void dimScreen() {
    DrawRectangle(0, 0, Window::kWidth, Window::kHeight, Fade(palette::kBackground, 0.82f));
}

void drawScoreboard(const Match& match) {
    const int seconds = match.clock().displaySeconds();
    constexpr int kFinalSeconds = 10;
    drawCentered(TextFormat("%d:%02d", seconds / 60, seconds % 60), kCenterX, 22, 44,
                 seconds <= kFinalSeconds ? palette::kRedLine : RAYWHITE);
    drawCentered(TextFormat("%d", match.goals(Side::Left)), kCenterX - 150, 16, 56, palette::kLeftTeam);
    drawCentered(TextFormat("%d", match.goals(Side::Right)), kCenterX + 150, 16, 56, palette::kRightTeam);
    DrawText("YOU", 40, 30, 30, palette::kLeftTeam);
    DrawText("CPU", Window::kWidth - 40 - MeasureText("CPU", 30), 30, 30, palette::kRightTeam);
}

void drawMainMenu(Difficulty selected) {
    struct Option {
        Difficulty difficulty;
        const char* label;
    };
    constexpr std::array kOptions{Option{Difficulty::Easy, "1  Easy"}, Option{Difficulty::Medium, "2  Medium"},
                                  Option{Difficulty::Hard, "3  Hard"}};

    dimScreen();
    drawCentered("ARCADE HOCKEY", kCenterX, 130, 84, RAYWHITE);
    drawCentered("First to 7 goals, or most goals in 3 minutes", kCenterX, 230, 26, palette::kNet);
    int y = 320;
    for (const Option& option : kOptions) {
        const bool isSelected = option.difficulty == selected;
        drawCentered(option.label, kCenterX, y, 38, isSelected ? palette::kRightTeam : palette::kNet);
        y += 56;
    }
    drawCentered("ENTER or click to play", kCenterX, 530, 30, RAYWHITE);
    drawCentered("Move: mouse, WASD or arrows     Pause: P or Esc     Stats: F3", kCenterX, 620, 22, palette::kNet);
}

void drawGoalMessage(std::optional<Side> scorer, float progress) {
    const bool playerScored = scorer == Side::Left;
    const Color color = playerScored ? palette::kLeftTeam : palette::kRightTeam;
    // A quick flash, while the text pops in slightly too large and settles.
    const float intro = std::max(1.0f - progress * 5.0f, 0.0f);
    DrawRectangle(0, 0, Window::kWidth, Window::kHeight, Fade(color, 0.35f * intro));
    const int size = 100 + static_cast<int>(50.0f * intro);
    drawCentered(playerScored ? "GOAL!" : "CPU SCORES", kCenterX, 250 - size / 2, size, color);
}

void drawGameOver(const Match& match) {
    const auto winner = match.leader();
    const char* const headline = !winner ? "DRAW" : winner == Side::Left ? "YOU WIN!" : "CPU WINS";
    dimScreen();
    drawCentered(headline, kCenterX, 200, 96, RAYWHITE);
    drawCentered(TextFormat("%d - %d", match.goals(Side::Left), match.goals(Side::Right)), kCenterX, 320, 72,
                 RAYWHITE);
    drawCentered("ENTER to play again     M for menu", kCenterX, 460, 28, palette::kNet);
}

}  // namespace

void drawHud(const Game& game) {
    if (game.state() != GameState::MainMenu) {
        drawScoreboard(game.match());
    }
    switch (game.state()) {
        case GameState::MainMenu: drawMainMenu(game.difficulty()); break;
        case GameState::Playing: break;
        case GameState::Paused:
            dimScreen();
            drawCentered("PAUSED", kCenterX, 260, 90, RAYWHITE);
            drawCentered("P or Esc to resume     M for menu", kCenterX, 390, 28, palette::kNet);
            break;
        case GameState::GoalScored: drawGoalMessage(game.lastScorer(), game.celebrationProgress()); break;
        case GameState::GameOver: drawGameOver(game.match()); break;
    }
}

}  // namespace hockey
