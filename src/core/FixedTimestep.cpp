#include "core/FixedTimestep.hpp"

#include <algorithm>
#include <stdexcept>

namespace hockey {

FixedTimestep::FixedTimestep(double stepSeconds, double maxFrameSeconds)
    : step_(stepSeconds), maxFrame_(maxFrameSeconds) {
    if (stepSeconds <= 0.0 || maxFrameSeconds < stepSeconds) {
        throw std::invalid_argument("FixedTimestep: need 0 < step <= max frame");
    }
}

int FixedTimestep::advance(double frameSeconds) {
    accumulator_ += std::clamp(frameSeconds, 0.0, maxFrame_);
    int steps = 0;
    while (accumulator_ >= step_) {
        accumulator_ -= step_;
        ++steps;
    }
    return steps;
}

float FixedTimestep::alpha() const {
    return static_cast<float>(accumulator_ / step_);
}

}  // namespace hockey
