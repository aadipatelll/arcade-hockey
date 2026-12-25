#pragma once

#include "game/Game.hpp"

namespace hockey {

// Draws the scoreboard and whichever menu or message the current state needs.
void drawHud(const Game& game);

}  // namespace hockey
