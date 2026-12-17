// flight_model.cpp - how a plane flies: thrust, drag, how fast the stick turns it, stall, rolling on the ground, and one step of its movement.
// The numbers come from the class of the plane and from the table PlaneGlobals of the Lua files (calls::k... read through tuned()).
#include "planes_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
constexpr float kGravity = 9.81f, kQuarterTurn = 1.5707964f;
float tuned(u32 address) { return global<float>(address); }
float tuning(u32 offset) { return at<float>(call<void*>(::game::exe::fn::settings::tuning, 0), offset); }                                                  // PlaneGlobals, second part
float between(u32 x0, float y0, u32 x1, float y1, float x) { return interpolateClamped(tuned(x0), y0, tuned(x1), y1, x); }
float signOf(float v) { return v > 0.0f ? 1.0f : v < 0.0f ? -1.0f : 0.0f; }

// ---- speeds of a class
float levelFlightSpeed(const PlaneClass* c) { return tuning(0x24C) * c->stallSpeed; }
float leastControlSpeed(const PlaneClass* c) { return tuning(0x28C) * c->stallSpeed; }
float stallRangeSpeed(const PlaneClass* c) { return tuning(0x230) * c->stallSpeed; }

// ---- forces, all as metres per second, per second
float diveThrust(float pitch) {                                              // nose down the engine gives more
    if (pitch >= 0.0f) return 1.0f;
    return std::sin(between(::game::exe::var::planes::diveFrom, 0.0f, ::game::exe::var::planes::diveTo, kQuarterTurn, -pitch)) * (tuned(::game::exe::var::planes::diveThrust) - 1.0f) + 1.0f;
}
float thrustOf(const PlaneClass* c, bool hurried, float pitch, float power, bool turbo) {                                                // hurried: ?
    float thrust = c->thrust * power * diveThrust(pitch);
    if (hurried) thrust *= tuned(::game::exe::var::planes::turboThrust);
    if (turbo) thrust *= c->turboThrust;
    return std::clamp(thrust, 0.0f, 100.0f);
}
float thrustEntry(const PlaneClass* c, u32 hurried, float pitch, float power, u32 turbo) { return thrustOf(c, (hurried & 0xFF) != 0, pitch, power, (turbo & 0xFF) != 0); }
float dragOf(const PlaneClass* c, float speed, float health, float pitch, float flaps, float turn) {                                     // against the speed
    const float hurt = std::clamp(1.0f - health, 0.0f, 1.0f);
    const float v = std::max(speed, interpolateClamped(0.0f, c->topSpeed * tuned(::game::exe::var::planes::dragFrom), tuned(::game::exe::var::planes::dragSpeed), c->topSpeed * tuned(::game::exe::var::planes::dragTo), pitch));
    return -signOf(v) * v * v * c->dragPerSpeed * (1.0f + hurt * hurt * c->dragByHealth + c->dragByTurn * std::fabs(turn)) * (1.0f + c->dragByFlaps * flaps);
}
float response(float speedShare) {                                           // 0 .. 1: how well the tail works at this speed
    const float share = between(::game::exe::var::planes::responseFrom, 0.0f, ::game::exe::var::planes::responseTo, 1.0f, speedShare);
    return share == 0.0f ? 0.0f : std::pow(std::fabs(share), tuned(::game::exe::var::planes::responsePower));
}

// ---- one step of the movement
Vec3 quiet(Vec3 v, float least) { return {std::fabs(v.x) < least ? 0.0f : v.x, std::fabs(v.y) < least ? 0.0f : v.y, std::fabs(v.z) < least ? 0.0f : v.z}; }
// a brake never turns the movement round: it ends at 0. friction counts by its size, brake only where it works against the movement
float braked(float v, float brake, float friction, float seconds) {
    const float loss = std::fabs(friction) * seconds;
    return v < 0.0f ? std::min(v + std::max(brake * seconds, 0.0f) + loss, 0.0f) : std::max(v + std::min(brake * seconds, 0.0f) - loss, 0.0f);
}
void startStep(Dynamics* d, const Vec3* worldVelocity, const Vec3* velocity) {
    d->worldVelocity = *worldVelocity;
    d->velocity = *velocity;
    d->brake = d->brakeInWorld = d->push = d->pushInWorld = d->friction = d->frictionInWorld = kNoVector;
    d->groundSeconds = 0.0f;
}
void turnToHeldDirection(Dynamics* d, const Turn& toLocal) {
    const float speed = length(d->velocity), share = d->heldSeconds;
    const Vec3 wanted = unit(toLocal.apply(d->heldDirection));
    d->velocity = quiet(unit(unit(d->velocity) * (1.0f - share) + wanted * share) * speed, 0.01f);
}
void moveStep(Dynamics* d, float seconds, const Matrix* world, const Matrix* inverse) {
    const Turn toWorld = world->turn(), toLocal = inverse->turn();
    constexpr float kNoPush = 0.001f, kNoSpeed = 0.01f;
    d->push = quiet(d->push + toLocal.apply(d->pushInWorld), kNoPush);
    d->brake = quiet(d->brake + toLocal.apply(d->brakeInWorld), kNoPush);
    d->friction = quiet(d->friction + toLocal.apply(d->frictionInWorld), kNoPush);

    const Vec3 before = d->velocity, pushed = before + d->push * seconds;
    d->velocityBefore = before;
    d->velocity = {braked(pushed.x, d->brake.x, d->friction.x, seconds), braked(pushed.y, d->brake.y, d->friction.y, seconds), braked(pushed.z, d->brake.z, d->friction.z, seconds)};
    d->velocity = quiet(d->velocity + d->kick, kNoSpeed);
    if (d->catapultSeconds > 0.0f) d->velocity.z = std::max(d->velocity.z, d->catapultSpeed);
    const bool onGround = d->touchesGround != 0 || d->groundSeconds > 0.0f;
    if (onGround && std::fabs(d->velocity.z) < 1e-5f) d->velocity.y = 0.0f;
    d->velocityOnGround = toWorld.apply(d->velocity);

    if (d->heldSeconds > 0.0f) turnToHeldDirection(d, toLocal);
    d->worldVelocity = toWorld.apply(d->velocity);
    if (d->slidesAlong && d->worldVelocity.y >= -0.001f) {                   // ? climbs no more, but keeps its speed (as the exe, 7D8CE9)
        const Vec3& v = d->velocity;
        const float square = static_cast<float>(static_cast<double>(v.x) * v.x + static_cast<double>(v.y) * v.y + static_cast<double>(v.z) * v.z);
        const float speed = square > 1e-10 ? static_cast<float>(std::sqrt(static_cast<double>(square))) : 0.0f;
        if (square > 1e-10 && speed > 3.0f) {
            d->velocity.y = static_cast<float>(d->velocity.y - speed * 0.1);
            d->velocity = quiet(normalizedAsExe(d->velocity) * speed, kNoSpeed);   // 419510: infinite parts become NaN, as in the exe
            d->worldVelocity = toWorld.apply(d->velocity);
        }
    }
    if (onGround && lengthSquared(d->worldVelocity) > 0.0f) {                // not into the ground
        const float into = dot(d->groundUp, d->worldVelocity);
        if (into < 0.0f) d->worldVelocity = d->worldVelocity - d->groundUp * into;
        d->velocity = toLocal.apply(d->worldVelocity);
        d->touchesGround = 0;
    }
    d->acceleration = (d->velocity - before) * (1.0f / seconds);
    d->worldAcceleration = toWorld.apply(d->acceleration);
    if (d->heldSeconds > 0.0f) d->heldSeconds = std::max(d->heldSeconds - seconds, 0.0f);
}
void holdDirection(FlightController* f, const Vec3* direction, float seconds) {
    f->dynamics->heldDirection = *direction;
    f->dynamics->heldSeconds = seconds;
}
void touchGround(Dynamics* d) {
    d->groundUp = {0.0f, 1.0f, 0.0f};
    d->touchesGround = 1;
}

// ---- how steep a class can climb without losing speed: some steps of flight at a fixed angle
Vec3* trialFlight(Vec3* out, const PlaneClass* c, float angle, float speed, float seconds, s32 steps) {
    const float s = std::sin(-angle), cosine = std::cos(-angle);
    const Pose pose{{{1.0f, 0.0f, 0.0f}, {0.0f, cosine, s}, {0.0f, -s, cosine}}, kNoVector};
    const Matrix world = Matrix::of(pose), inverse = rigidInverseOf(world);   // 85DEA0 in the exe
    Vec3& velocity = *out;                                                   // the exe keeps the velocity in *out all along (7D93DC)
    velocity = {0.0f, 0.0f, speed};
    Vec3 worldVelocity = pose.turn.apply(velocity);
    for (; steps > 0; --steps) {
        // as the exe (7D9408): the squares kept in extended precision; the speed from their sum (0 at or below the cutoff), the
        // direction from the squares rounded to float, v * 0 without a length: a huge velocity gives a speed of infinity, a direction of 0
        const Vec3& w = worldVelocity;
        const double xx = static_cast<double>(w.x) * w.x, yy = static_cast<double>(w.y) * w.y, zz = static_cast<double>(w.z) * w.z;
        const float square = static_cast<float>(yy + xx + zz);
        const float now = square > 1e-10 ? static_cast<float>(std::sqrt(static_cast<double>(square))) : 0.0f, share = now / c->stallSpeed;
        Dynamics d{};
        d.table = ::game::exe::vtable::PlanesDynamics;
        d.kick = kNoVector;                                                  // as the exe (7D9473): the rest stays as it was
        startStep(&d, &worldVelocity, &velocity);
        d.push.z += std::clamp(c->thrust * diveThrust(angle), 0.0f, 100.0f);
        const float slip = std::fabs(velocity.z) >= 1.0f ? -velocity.y / velocity.z : 0.0f;
        const float bySpeed = std::min(share / tuned(::game::exe::var::planes::liftSpeed), 1.0f);
        const float lift = std::clamp(bySpeed * bySpeed * (1.0f + slip), -2.0f, 2.0f), weight = tuned(::game::exe::var::planes::weight) * kGravity;
        d.push.y += weight * lift;
        d.pushInWorld.y -= weight;
        const float drag = dragOf(c, now, 1.0f, angle, 0.0f, 0.0f);
        const float rounded = static_cast<float>(static_cast<double>(static_cast<float>(xx)) + static_cast<float>(yy) + static_cast<float>(zz));
        const float size = static_cast<float>(std::sqrt(static_cast<double>(rounded))), toUnit = size > 0.0f ? 1.0f / size : 0.0f;
        d.brakeInWorld += (w * toUnit) * drag;
        const float tail = response(share);
        d.brake.x -= velocity.x * c->yawWeathercock * tail;
        d.brake.y -= velocity.y * c->pitchWeathercock * tail;
        moveStep(&d, seconds, &world, &inverse);
        velocity = d.velocity;
        worldVelocity = d.worldVelocity;
    }
    return out;
}
float steepestClimb(const PlaneClass* c, float speed) {                      // radians; the angle at which this speed just holds
    float low = 0.0f, high = 1.3962635f;
    while (high - low > 0.00017453294f) {
        const float angle = (high + low) * 0.5f;
        Vec3 end;
        trialFlight(&end, c, angle, speed, 0.04f, 10);
        (end.z < speed ? high : low) = angle;
    }
    return low;
}
float leaderTurnRadius(PlaneClass* c) {                                      // of a flight in formation; sets the roll and the turn rate that go with it, too
    const float sine = std::sin(c->steepestTurn), cosine = std::cos(c->steepestTurn), pitchRate = c->pitchRate;
    const float held = interpolateClamped(tuning(0x5B4), 1.0f, tuning(0x5B8), 0.0f, c->steepestTurn) * 0.2f;
    const float yaw = (sine * c->yawByRoll + held) * c->yawRate;
    constexpr float kMostPull = 0.6f;                                        // share of the stick the leader uses at most
    float pull = sine * yaw / (pitchRate * cosine);
    if (pull > kMostPull) {
        c->steepestTurn = std::atan(kMostPull * pitchRate / yaw);
        pull = kMostPull;
    }
    c->turnRate = pitchRate * pull * sine + c->turnByRoll * sine + yaw * cosine;
    return c->cruiseSpeed / c->turnRate;
}

x32::Rep rows[] = {
    {0x7C47F0, "planes_flight", "levelFlightSpeed", GAME_MEMBER(levelFlightSpeed)},
    {0x7C4810, "planes_flight", "leastControlSpeed", GAME_MEMBER(leastControlSpeed)},
    {0x7C4830, "planes_flight", "stallRangeSpeed", GAME_MEMBER(stallRangeSpeed)},
    {0x7D7C00, "planes_flight", "startStep", GAME_MEMBER(startStep)},
    {0x7D7D70, "planes_flight", "touchGround", GAME_MEMBER(touchGround)},
    {0x7D83D0, "planes_flight", "holdDirection", GAME_MEMBER(holdDirection)},
    {0x7D8470, "planes_flight", "moveStep", GAME_MEMBER(moveStep)},
    {0x7D9050, "planes_flight", "thrust", GAME_REGISTERS(thrustEntry)},
    {0x7D9140, "planes_flight", "drag", GAME_MEMBER(dragOf)},
    {0x7D92B0, "planes_flight", "response", GAME_STDCALL(response)},
    {0x7D9360, "planes_flight", "trialFlight", GAME_REGISTERS(trialFlight)},
    {0x7D98F0, "planes_flight", "steepestClimb", GAME_MEMBER(steepestClimb)},
    {0x7DB4D0, "planes_flight", "leaderTurnRadius", GAME_MEMBER(leaderTurnRadius)},
};
extern "C" const x32::Fn k3a_007C47F0 = GAME_MEMBER(levelFlightSpeed); extern "C" void k3_007C47F0(x32::Cpu& c) { k3a_007C47F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C4810 = GAME_MEMBER(leastControlSpeed); extern "C" void k3_007C4810(x32::Cpu& c) { k3a_007C4810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C4830 = GAME_MEMBER(stallRangeSpeed); extern "C" void k3_007C4830(x32::Cpu& c) { k3a_007C4830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D7D70 = GAME_MEMBER(touchGround); extern "C" void k3_007D7D70(x32::Cpu& c) { k3a_007D7D70(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
