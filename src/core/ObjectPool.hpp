#pragma once

#include <array>
#include <cstddef>
#include <span>

namespace hockey {

// Fixed-capacity storage for short-lived objects. Nothing is allocated after construction,
// and live objects stay contiguous, so iterating over them is cache friendly.
template <typename T, std::size_t Capacity>
class ObjectPool {
public:
    // Stores a copy of item. Returns false, dropping it, if the pool is full.
    bool spawn(const T& item) {
        if (count_ == Capacity) {
            return false;
        }
        items_[count_++] = item;
        return true;
    }

    // Removes matching objects in O(n) by moving the last live one into each gap.
    // The order of the remaining objects is not preserved.
    template <typename Predicate>
    void removeIf(Predicate shouldRemove) {
        for (std::size_t i = 0; i < count_;) {
            if (shouldRemove(items_[i])) {
                items_[i] = items_[--count_];
            } else {
                ++i;
            }
        }
    }

    void clear() { count_ = 0; }

    [[nodiscard]] std::span<T> active() { return {items_.data(), count_}; }
    [[nodiscard]] std::span<const T> active() const { return {items_.data(), count_}; }
    [[nodiscard]] static constexpr std::size_t capacity() { return Capacity; }

private:
    std::array<T, Capacity> items_{};
    std::size_t count_ = 0;
};

}  // namespace hockey
