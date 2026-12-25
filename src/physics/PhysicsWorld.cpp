#include "physics/PhysicsWorld.hpp"

namespace hockey {

PhysicsWorld::PhysicsWorld(const Rink& rink)
    : rink_(rink), puck_(rink.center()), left_(Side::Left, rink), right_(Side::Right, rink) {}

StepEvents PhysicsWorld::step(const PaddleCommands& commands, float dt) {
    StepEvents events;
    left_.move(commands.left, dt);
    right_.move(commands.right, dt);
    puck_.integrate(dt);

    collidePuckWithPaddle(left_, leftContact_, dt, events);
    collidePuckWithPaddle(right_, rightContact_, dt, events);

    // Walls go last so a paddle can never push the puck out of the rink. If that leaves
    // the puck pinned between the two, the paddle gives way instead.
    events.wallHit = wallContact_.update(puck_.collideWithRink(rink_), dt);
    separatePaddleFromPuck(left_);
    separatePaddleFromPuck(right_);

    events.goalBy = puck_.scoringSide(rink_);
    return events;
}

void PhysicsWorld::faceOff(Vec2 puckVelocity) {
    puck_ = Puck(rink_.center(), puckVelocity);
    left_ = Paddle(Side::Left, rink_);
    right_ = Paddle(Side::Right, rink_);
    leftContact_ = {};
    rightContact_ = {};
    wallContact_ = {};
}

void PhysicsWorld::collidePuckWithPaddle(const Paddle& paddle, ContactTracker& tracker, float dt, StepEvents& events) {
    const auto contact = intersect(puck_.circle(), paddle.circle());
    const bool isNewHit = tracker.update(contact.has_value(), dt);
    if (contact) {
        puck_.resolveContact(*contact, paddle.velocity(), Paddle::kRestitution);
        if (isNewHit) {
            events.paddleHit = paddle.position() + contact->normal * Paddle::kRadius;
        }
    }
}

void PhysicsWorld::separatePaddleFromPuck(Paddle& paddle) const {
    if (const auto contact = intersect(paddle.circle(), puck_.circle())) {
        paddle.nudge(contact->normal * contact->depth);
    }
}

}  // namespace hockey
