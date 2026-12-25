#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <numeric>

namespace hockey {

// Rolling statistics over the most recent frame times.
class FrameStats {
public:
    static constexpr std::size_t kWindow = 120;

    void add(float frameSeconds) {
        samples_[next_] = frameSeconds;
        next_ = (next_ + 1) % kWindow;
        count_ = std::min(count_ + 1, kWindow);
    }

    [[nodiscard]] float averageMs() const {
        if (count_ == 0) {
            return 0.0f;
        }
        return 1000.0f * std::accumulate(samples_.begin(), end(), 0.0f) / static_cast<float>(count_);
    }
    // The slowest frame is what a player feels as a stutter; averages hide it.
    [[nodiscard]] float worstMs() const {
        return count_ == 0 ? 0.0f : 1000.0f * *std::max_element(samples_.begin(), end());
    }
    [[nodiscard]] float fps() const {
        const float average = averageMs();
        return average > 0.0f ? 1000.0f / average : 0.0f;
    }

private:
    // Until the window fills, only the first count_ samples are valid.
    [[nodiscard]] auto end() const { return samples_.begin() + static_cast<std::ptrdiff_t>(count_); }

    std::array<float, kWindow> samples_{};
    std::size_t next_ = 0;
    std::size_t count_ = 0;
};

}  // namespace hockey
