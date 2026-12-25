#include "game/ParticleSystem.hpp"

#include <cmath>
#include <numbers>

namespace hockey {
namespace {

constexpr float kDrag = 2.5f;  // Exponential decay rate, per second.
constexpr float kPi = std::numbers::pi_v<float>;

Vec2 fromAngle(float radians, float magnitude) {
    return {std::cos(radians) * magnitude, std::sin(radians) * magnitude};
}

}  // namespace

void ParticleSystem::emitSparks(Vec2 position) {
    for (int i = 0; i < kSparksPerHit; ++i) {
        pool_.spawn({.position = position,
                     .velocity = fromAngle(random(-kPi, kPi), random(150.0f, 560.0f)),
                     .lifetime = random(0.2f, 0.45f),
                     .radius = random(3.0f, 6.0f),
                     .kind = ParticleKind::Spark});
    }
}

void ParticleSystem::emitGoal(Side scorer, const Rink& rink) {
    const bool intoRightGoal = scorer == Side::Left;
    const float goalX = intoRightGoal ? rink.width : 0.0f;
    const float intoRink = intoRightGoal ? kPi : 0.0f;
    for (int i = 0; i < kConfettiPerGoal; ++i) {
        pool_.spawn({.position = {goalX, random(rink.goalTop(), rink.goalBottom())},
                     .velocity = fromAngle(intoRink + random(-1.1f, 1.1f), random(200.0f, 1500.0f)),
                     .lifetime = random(0.8f, 1.7f),
                     .radius = random(3.0f, 7.0f),
                     .kind = intoRightGoal ? ParticleKind::LeftConfetti : ParticleKind::RightConfetti});
    }
}

void ParticleSystem::update(float dt) {
    const float damping = std::exp(-kDrag * dt);
    for (Particle& particle : pool_.active()) {
        particle.velocity *= damping;
        particle.position += particle.velocity * dt;
        particle.age += dt;
    }
    pool_.removeIf([](const Particle& particle) { return particle.age >= particle.lifetime; });
}

float ParticleSystem::random(float low, float high) {
    return std::uniform_real_distribution(low, high)(rng_);
}

}  // namespace hockey
