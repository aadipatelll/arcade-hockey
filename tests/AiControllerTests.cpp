#include "ai/AiController.hpp"

#include <catch2/catch_message.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include <algorithm>
#include <cmath>

using namespace hockey;
using Catch::Matchers::WithinAbs;

namespace {

constexpr float kDt = 1.0f / 60.0f;

struct Score {
    int left = 0;
    int right = 0;
    int longestStallSeconds = 0;  // Longest time the puck stayed in one small area.
    int carelessOwnGoals = 0;     // Own goals from pucks that were not already heading in.
};

// Plays two AIs against each other without a clock.
Score playAiMatch(Difficulty left, Difficulty right, int minutes) {
    PhysicsWorld world;
    AiController leftAi(Side::Left, settingsFor(left), 11);
    AiController rightAi(Side::Right, settingsFor(right), 22);
    Score score;
    Vec2 stallStart;
    int stallSteps = 0;
    Side lastTouch = Side::Left;
    bool wasHeadingIn = false;
    for (int i = 0; i < minutes * 60 * 60; ++i) {
        const float puckSpeedX = world.puck().velocity().x;
        const auto events =
            world.step({.left = leftAi.decide(world, kDt), .right = rightAi.decide(world, kDt)}, kDt);
        if (events.paddleHit) {
            lastTouch = events.paddleHit->x < world.rink().center().x ? Side::Left : Side::Right;
            wasHeadingIn = lastTouch == Side::Left ? puckSpeedX < -100.0f : puckSpeedX > 100.0f;
        }
        if (length(world.puck().position() - stallStart) > 60.0f) {
            stallStart = world.puck().position();
            stallSteps = 0;
        }
        score.longestStallSeconds = std::max(score.longestStallSeconds, ++stallSteps / 60);
        if (events.goalBy) {
            const bool leftScored = *events.goalBy == Side::Left;
            score.carelessOwnGoals += *events.goalBy != lastTouch && !wasHeadingIn;
            ++(leftScored ? score.left : score.right);
            world.faceOff({leftScored ? 250.0f : -250.0f, 0.0f});
        }
    }
    return score;
}

}  // namespace

TEST_CASE("Bounce prediction folds the path at the boards", "[ai]") {
    const Rink rink;
    CHECK_THAT(reflectedY(300, 100, rink), WithinAbs(400, 1e-3));
    CHECK_THAT(reflectedY(100, -100, rink), WithinAbs(40, 1e-3));
    CHECK_THAT(reflectedY(500, 100, rink), WithinAbs(560, 1e-3));
    CHECK_THAT(reflectedY(300, 1120, rink), WithinAbs(300, 1e-3));  // One full there-and-back.
}

TEST_CASE("AI defends when the puck is on the other side", "[ai]") {
    PhysicsWorld world;
    world.faceOff({-600, 0});
    for (int i = 0; i < 10; ++i) {
        world.step({}, kDt);
    }
    AiController ai(Side::Right, settingsFor(Difficulty::Hard), 1);
    static_cast<void>(ai.decide(world, kDt));
    CHECK(ai.mode() == AiMode::Defend);
}

TEST_CASE("AI attacks a slow puck on its own side", "[ai]") {
    PhysicsWorld world;
    world.faceOff({200, 0});
    for (int i = 0; i < 30; ++i) {
        world.step({}, kDt);
    }
    AiController ai(Side::Right, settingsFor(Difficulty::Hard), 1);
    const Vec2 velocity = ai.decide(world, kDt);
    CHECK(ai.mode() == AiMode::Attack);
    CHECK(velocity.x < 0.0f);  // Charges out towards the puck.
}

TEST_CASE("AI blocks a fast shot instead of charging it", "[ai]") {
    PhysicsWorld world;
    world.faceOff({700, 300});
    AiController ai(Side::Right, settingsFor(Difficulty::Hard), 1);
    const Vec2 velocity = ai.decide(world, kDt);
    CHECK(ai.mode() == AiMode::Defend);
    CHECK(velocity.y > 0.0f);  // Heads for where the shot will arrive.
}

TEST_CASE("Mirrored AIs make mirrored decisions", "[ai]") {
    const PhysicsWorld world;
    AiController left(Side::Left, settingsFor(Difficulty::Medium), 5);
    AiController right(Side::Right, settingsFor(Difficulty::Medium), 5);
    const Vec2 leftVelocity = left.decide(world, kDt);
    const Vec2 rightVelocity = right.decide(world, kDt);
    CHECK_THAT(leftVelocity.x, WithinAbs(-rightVelocity.x, 1e-3));
    CHECK_THAT(leftVelocity.y, WithinAbs(rightVelocity.y, 1e-3));
}

TEST_CASE("AI only notices a change after its reaction time", "[ai]") {
    AiSettings settings = settingsFor(Difficulty::Hard);
    settings.reactionSeconds = 0.5f;
    AiController ai(Side::Right, settings, 1);

    PhysicsWorld world;
    static_cast<void>(ai.decide(world, kDt));  // Sees a still puck it can attack.
    REQUIRE(ai.mode() == AiMode::Attack);

    world.faceOff({900, 0});
    static_cast<void>(ai.decide(world, kDt));
    CHECK(ai.mode() == AiMode::Attack);  // Has not seen the shot yet.
    for (int i = 0; i < 30; ++i) {
        static_cast<void>(ai.decide(world, kDt));
    }
    CHECK(ai.mode() == AiMode::Defend);
}

TEST_CASE("Harder settings react faster, aim better and move faster", "[ai]") {
    const AiSettings easy = settingsFor(Difficulty::Easy);
    const AiSettings medium = settingsFor(Difficulty::Medium);
    const AiSettings hard = settingsFor(Difficulty::Hard);
    CHECK((easy.reactionSeconds > medium.reactionSeconds && medium.reactionSeconds > hard.reactionSeconds));
    CHECK((easy.aimError > medium.aimError && medium.aimError > hard.aimError));
    CHECK((easy.maxSpeed < medium.maxSpeed && medium.maxSpeed < hard.maxSpeed));
}

TEST_CASE("Each difficulty beats the one below it", "[ai]") {
    const Score mediumVsEasy = playAiMatch(Difficulty::Medium, Difficulty::Easy, 60);
    INFO("medium " << mediumVsEasy.left << " easy " << mediumVsEasy.right);
    CHECK(mediumVsEasy.left > mediumVsEasy.right);

    const Score hardVsMedium = playAiMatch(Difficulty::Hard, Difficulty::Medium, 60);
    INFO("hard " << hardVsMedium.left << " medium " << hardVsMedium.right);
    CHECK(hardVsMedium.left > hardVsMedium.right);
}

TEST_CASE("AI keeps the puck moving and rarely scores on itself", "[ai]") {
    for (const Difficulty difficulty : {Difficulty::Easy, Difficulty::Medium, Difficulty::Hard}) {
        const Score score = playAiMatch(difficulty, difficulty, 60);
        INFO("own goals " << score.carelessOwnGoals << " of " << score.left + score.right);
        CHECK(score.longestStallSeconds < 15);
        CHECK(score.carelessOwnGoals < 20);  // Chasing the puck without circling it gives 40+.
    }
}
