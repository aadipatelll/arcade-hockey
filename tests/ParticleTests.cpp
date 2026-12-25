#include "core/ObjectPool.hpp"
#include "game/ParticleSystem.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>

using namespace hockey;

TEST_CASE("Pool refuses objects when full and reuses freed slots", "[pool]") {
    ObjectPool<int, 3> pool;
    CHECK(pool.spawn(1));
    CHECK(pool.spawn(2));
    CHECK(pool.spawn(3));
    CHECK_FALSE(pool.spawn(4));
    const int* const storage = pool.active().data();

    pool.removeIf([](int value) { return value == 1; });
    CHECK(pool.active().size() == 2);
    CHECK(std::ranges::count(pool.active(), 1) == 0);
    CHECK(std::ranges::count(pool.active(), 3) == 1);

    CHECK(pool.spawn(5));
    CHECK(pool.active().data() == storage);  // Never reallocated.
}

TEST_CASE("Pool can remove every object, including the last", "[pool]") {
    ObjectPool<int, 4> pool;
    for (int i = 0; i < 4; ++i) {
        pool.spawn(i);
    }
    pool.removeIf([](int) { return true; });
    CHECK(pool.active().empty());
}

TEST_CASE("Sparks appear at the hit and expire", "[particles]") {
    ParticleSystem particles(1);
    particles.emitSparks({100, 200});
    REQUIRE(particles.particles().size() == ParticleSystem::kSparksPerHit);
    CHECK(particles.particles().front().position == Vec2{100, 200});
    for (int i = 0; i < 60; ++i) {
        particles.update(1.0f / 60.0f);
    }
    CHECK(particles.particles().empty());
}

TEST_CASE("Goal confetti flies out of the net it was scored in", "[particles]") {
    const Rink rink;
    ParticleSystem particles(1);
    particles.emitGoal(Side::Left, rink);
    CHECK(std::ranges::all_of(particles.particles(), [&](const Particle& p) {
        return p.position.x == rink.width && p.velocity.x < 0.0f && p.kind == ParticleKind::LeftConfetti;
    }));
}

TEST_CASE("Particle count never exceeds the pool", "[particles]") {
    ParticleSystem particles(1);
    for (int i = 0; i < 100; ++i) {
        particles.emitGoal(Side::Right, Rink{});
    }
    CHECK(particles.particles().size() == ParticleSystem::kCapacity);
}
