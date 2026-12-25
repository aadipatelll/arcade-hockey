#pragma once

#include "core/ObjectPool.hpp"
#include "core/Vec2.hpp"
#include "physics/Rink.hpp"

#include <cstddef>
#include <cstdint>
#include <random>
#include <span>

namespace hockey {

enum class ParticleKind { Spark, LeftConfetti, RightConfetti };

struct Particle {
    Vec2 position;
    Vec2 velocity;
    float age = 0.0f;
    float lifetime = 1.0f;
    float radius = 3.0f;
    ParticleKind kind = ParticleKind::Spark;
};

// Purely cosmetic: nothing here feeds back into the match.
class ParticleSystem {
public:
    static constexpr std::size_t kCapacity = 512;
    static constexpr int kSparksPerHit = 16;
    static constexpr int kConfettiPerGoal = 200;

    explicit ParticleSystem(std::uint32_t seed) : rng_(seed) {}

    // A small burst where the puck meets a paddle.
    void emitSparks(Vec2 position);
    // Confetti in the scorer's colour, thrown out of the goal it was scored in.
    void emitGoal(Side scorer, const Rink& rink);

    void update(float dt);
    void clear() { pool_.clear(); }

    [[nodiscard]] std::span<const Particle> particles() const { return pool_.active(); }

private:
    [[nodiscard]] float random(float low, float high);

    ObjectPool<Particle, kCapacity> pool_;
    std::mt19937 rng_;
};

}  // namespace hockey
