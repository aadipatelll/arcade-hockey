#include "ai/AiController.hpp"

#include <algorithm>
#include <cmath>

namespace hockey {
namespace {

constexpr float kContactDistance = Paddle::kRadius + Puck::kRadius;
constexpr float kDefendFromEndWall = 110.0f;
constexpr float kIncomingShotSpeed = 450.0f;  // Faster than this, block instead of attacking.
constexpr float kWindUpDistance = kContactDistance + 20.0f;
constexpr float kAlignTolerance = 14.0f;
constexpr float kMaxLeadSeconds = 0.4f;

}  // namespace

AiSettings settingsFor(Difficulty difficulty) {
    switch (difficulty) {
        case Difficulty::Easy: return {.reactionSeconds = 0.35f, .aimError = 170.0f, .maxSpeed = 300.0f};
        case Difficulty::Medium: return {.reactionSeconds = 0.18f, .aimError = 100.0f, .maxSpeed = 480.0f};
        case Difficulty::Hard: break;
    }
    return {.reactionSeconds = 0.10f, .aimError = 60.0f, .maxSpeed = 620.0f};
}

float reflectedY(float y, float dy, const Rink& rink) {
    // Unfold the bounces: in mirrored copies of the rink the puck travels in a straight line.
    const float span = rink.height - 2.0f * Puck::kRadius;
    float unfolded = std::fmod(y - Puck::kRadius + dy, 2.0f * span);
    if (unfolded < 0.0f) {
        unfolded += 2.0f * span;
    }
    return Puck::kRadius + (unfolded <= span ? unfolded : 2.0f * span - unfolded);
}

AiController::AiController(Side side, const AiSettings& settings, std::uint32_t seed)
    : side_(side), settings_(settings), rng_(seed) {}

Vec2 AiController::decide(const PhysicsWorld& world, float dt) {
    const Rink& rink = world.rink();
    if (untilNextLook_ <= 0.0f) {
        observe(world);
        untilNextLook_ += settings_.reactionSeconds;
    } else {
        puckPosition_.x = std::clamp(puckPosition_.x + puckVelocity_.x * dt, 0.0f, rink.width);
        puckPosition_.y = std::clamp(puckPosition_.y + puckVelocity_.y * dt, 0.0f, rink.height);
    }
    untilNextLook_ -= dt;
    mode_ = chooseMode(rink);

    const Paddle& paddle = side_ == Side::Left ? world.leftPaddle() : world.rightPaddle();
    const Vec2 position = toAiFrame(paddle.position(), rink);
    const Vec2 target = mode_ == AiMode::Attack ? attackTarget(rink, position) : defendTarget(rink);

    Vec2 velocity = clampLength((target - position) * (1.0f / dt), settings_.maxSpeed);
    if (side_ == Side::Left) {
        velocity.x = -velocity.x;
    }
    return velocity;
}

Vec2 AiController::toAiFrame(Vec2 position, const Rink& rink) const {
    return side_ == Side::Right ? position : Vec2{rink.width - position.x, position.y};
}

void AiController::observe(const PhysicsWorld& world) {
    puckPosition_ = toAiFrame(world.puck().position(), world.rink());
    puckVelocity_ = world.puck().velocity();
    if (side_ == Side::Left) {
        puckVelocity_.x = -puckVelocity_.x;
    }
    // Re-aim only between attacks; changing target mid-swing would make the paddle shake.
    if (mode_ == AiMode::Defend) {
        aimOffset_ = std::uniform_real_distribution(-settings_.aimError, settings_.aimError)(rng_);
    }
}

AiMode AiController::chooseMode(const Rink& rink) const {
    // Paddles can reach a puck that is up to its radius over the centre line.
    const bool reachable = puckPosition_.x > rink.center().x - Puck::kRadius;
    const bool incomingShot = puckVelocity_.x > kIncomingShotSpeed;
    return reachable && !incomingShot ? AiMode::Attack : AiMode::Defend;
}

Vec2 AiController::defendTarget(const Rink& rink) const {
    const float guardX = rink.width - kDefendFromEndWall;
    float y = puckPosition_.y;
    if (puckVelocity_.x > 0.0f && puckPosition_.x < guardX) {
        const float secondsToArrive = (guardX - puckPosition_.x) / puckVelocity_.x;
        constexpr float kLookAheadSeconds = 1.5f;  // Slower pucks are too uncertain to predict.
        if (secondsToArrive < kLookAheadSeconds) {
            y = reflectedY(y, puckVelocity_.y * secondsToArrive, rink);
        }
    }
    // Misjudges where to stand by the same margin as it misjudges shots.
    y += aimOffset_;
    return {guardX, std::clamp(y, rink.goalTop(), rink.goalBottom())};
}

Vec2 AiController::attackTarget(const Rink& rink, Vec2 paddle) const {
    // Play the puck where it will be by the time the paddle gets there.
    const float leadSeconds = std::min(length(puckPosition_ - paddle) / settings_.maxSpeed, kMaxLeadSeconds);
    const Vec2 puck{puckPosition_.x + puckVelocity_.x * leadSeconds,
                    reflectedY(puckPosition_.y, puckVelocity_.y * leadSeconds, rink)};
    const float deepestX = rink.width - Paddle::kRadius;
    if (paddle.x <= std::min(std::max(puck.x, puckPosition_.x), deepestX - 5.0f)) {
        // On the wrong side: go around the puck rather than hitting it at our own goal.
        const float offset = paddle.y - puckPosition_.y;
        float direction = std::copysign(1.0f, offset);
        const float passingY = puck.y + direction * kWindUpDistance;
        if (passingY < Paddle::kRadius || passingY > rink.height - Paddle::kRadius) {
            direction = -direction;  // The boards are in the way on that side.
        }
        const bool clear = offset * direction >= kContactDistance;
        return {clear ? std::min(puck.x + kWindUpDistance, deepestX) : paddle.x,
                puck.y + direction * kWindUpDistance};
    }

    if (puck.x > rink.width - kContactDistance) {
        return puck;  // No room behind it, so knock it sideways along the end wall.
    }

    const Vec2 toGoal = Vec2{0.0f, rink.center().y + aimOffset_} - puck;
    // Next to the boards the ideal spot behind the puck is out of reach, so settle for the
    // nearest one that is not and swing along the line it gives.
    const Vec2 ideal = puck - toGoal * (kWindUpDistance / length(toGoal));
    const Vec2 windUp{std::min(ideal.x, rink.width - Paddle::kRadius),
                      std::clamp(ideal.y, Paddle::kRadius, rink.height - Paddle::kRadius)};
    const Vec2 swing = puck - windUp;
    const Vec2 aim = swing * (1.0f / length(swing));

    const Vec2 toPuck = puck - paddle;
    const float offLine = std::abs(toPuck.x * aim.y - toPuck.y * aim.x);
    if (offLine <= kAlignTolerance) {
        return puck + aim * kContactDistance;  // Lined up: swing through the puck.
    }
    return windUp;
}

}  // namespace hockey
