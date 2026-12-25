#pragma once

#include "core/FrameStats.hpp"

#include <cstddef>

namespace hockey {

// Performance read-out toggled with F3.
class DebugOverlay {
public:
    void toggle() { visible_ = !visible_; }

    // updateSeconds is the time spent simulating, which excludes waiting for vsync.
    void recordFrame(float frameSeconds, float updateSeconds);
    void draw(std::size_t particleCount) const;

private:
    bool visible_ = false;
    FrameStats frames_;
    FrameStats updates_;
};

}  // namespace hockey
