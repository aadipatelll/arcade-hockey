#pragma once

namespace hockey {

// Converts variable frame times into a whole number of fixed simulation steps.
class FixedTimestep {
public:
    // maxFrameSeconds bounds the catch-up work after a stall, so a slow frame cannot
    // queue more steps than the next frame can process (the "spiral of death").
    explicit FixedTimestep(double stepSeconds, double maxFrameSeconds = 0.25);

    // Adds elapsed time and returns how many steps should be simulated now.
    [[nodiscard]] int advance(double frameSeconds);

    // Leftover time as a fraction of a step in [0, 1), for render interpolation.
    [[nodiscard]] float alpha() const;
    [[nodiscard]] double stepSeconds() const { return step_; }

private:
    double step_;
    double maxFrame_;
    double accumulator_ = 0.0;
};

}  // namespace hockey
