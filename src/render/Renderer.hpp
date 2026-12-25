#pragma once

#include "physics/PhysicsWorld.hpp"

namespace hockey {

// Where the rink's top-left corner sits in the window; the band above is for the HUD.
inline constexpr Vec2 kRinkOrigin{40.0f, 90.0f};

class Renderer {
public:
    // Draws a blend of the last two simulation states; alpha is the position between them.
    void draw(const PhysicsWorld& previous, const PhysicsWorld& current, float alpha) const;

private:
    void drawRink(const Rink& rink) const;
};

}  // namespace hockey
