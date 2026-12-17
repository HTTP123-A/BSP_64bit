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
// The exe's x87 numbers (as hot_pose.cpp): T = float at 24 bits, where every operation rounds to float, double at 53 bits, where a product or a sum is kept until
// the exe stores it. Every stored value is a float. All of one step runs on the same T, taken from the control word of the thread.
template <class T> float stored(T v) { return static_cast<float>(v); }
template <class T> Vec3 applyAs(const Turn& turn, Vec3 v) {              // 42D0D0: right * x + up * y, then + front * z, for each part
    const auto part = [&](float r, float u, float f) { return stored<T>(static_cast<T>(static_cast<T>(static_cast<T>(r) * v.x) + static_cast<T>(static_cast<T>(u) * v.y)) + static_cast<T>(static_cast<T>(f) * v.z)); };
    return {part(turn.right.x, turn.up.x, turn.front.x), part(turn.right.y, turn.up.y, turn.front.y), part(turn.right.z, turn.up.z, turn.front.z)};
}
template <class T> float squaresKept(Vec3 a) {                           // y and x first, then z; no square is stored on the way
    return stored<T>(static_cast<T>(static_cast<T>(static_cast<T>(a.y) * a.y) + static_cast<T>(static_cast<T>(a.x) * a.x)) + static_cast<T>(static_cast<T>(a.z) * a.z));
}
template <class T> float squaresStored(Vec3 a) {                         // 419440 and the unit vectors in 7D8x: every square is a float first
    const float yy = a.y * a.y, xx = a.x * a.x, zz = a.z * a.z;
    return stored<T>(static_cast<T>(static_cast<T>(yy) + static_cast<T>(xx)) + static_cast<T>(zz));
}
template <class T> Vec3 unitAsExe(Vec3 a) {                              // 419510: a * (1 / length), a * 0 without a length (so an infinite or NaN part gives NaN)
    const float length = static_cast<float>(std::sqrt(static_cast<double>(squaresStored<T>(a))));
    const float scale = length > 0.0f ? stored<T>(static_cast<T>(1) / static_cast<T>(length)) : 0.0f;
    return {a.x * scale, a.y * scale, a.z * scale};
}
// a brake never turns the movement round: it ends at 0. friction counts by its size, brake only where it works against the movement
template <class T> float braked(float v, float push, float brake, float friction, float seconds) {
    const float pushed = stored<T>(static_cast<T>(static_cast<T>(push) * seconds) + static_cast<T>(v));
    const float brakeSeconds = stored<T>(static_cast<T>(brake) * seconds);
    const float loss = stored<T>(static_cast<T>(friction > 0.0f ? friction : -0.0f - friction) * seconds);
    if (pushed >= 0.0f) {                                                 // a number that is no number goes the other way
        const float held = stored<T>(static_cast<T>(static_cast<T>(brakeSeconds > 0.0f ? 0.0f : brakeSeconds) + static_cast<T>(pushed)) - static_cast<T>(loss));
        return held < 0.0f ? 0.0f : held;
    }
    const float held = stored<T>(static_cast<T>(static_cast<T>(brakeSeconds < 0.0f ? 0.0f : brakeSeconds) + static_cast<T>(pushed)) + static_cast<T>(loss));
    return held > 0.0f ? 0.0f : held;
}
void startStep(Dynamics* d, const Vec3* worldVelocity, const Vec3* velocity) {
    d->worldVelocity = *worldVelocity;
    d->velocity = *velocity;
    d->brake = d->brakeInWorld = d->push = d->pushInWorld = d->friction = d->frictionInWorld = kNoVector;
    d->groundSeconds = 0.0f;
}
template <class T> void turnToHeldDirection(Dynamics* d, const Turn& toLocal) {
    const float square = squaresKept<T>(d->velocity);                    // the speed: 0 at or below the cutoff
    const float speed = square > 1e-10 ? static_cast<float>(std::sqrt(static_cast<double>(square))) : 0.0f;
    const Vec3 wanted = unitAsExe<T>(applyAs<T>(toLocal, d->heldDirection));
    const Vec3 now = unitAsExe<T>(d->velocity);                          // the exe leaves the unit vector in the velocity meanwhile
    d->velocity = now;
    const float share = d->heldSeconds, rest = 1.0f - share;
    const Vec3 mixed = now * rest + wanted * share;
    d->velocity = quiet(unitAsExe<T>(mixed) * speed, 0.01f);
}
template <class T> void moveStepAs(Dynamics* d, float seconds, const Matrix* world, const Matrix* inverse) {
    const Turn toWorld = world->turn(), toLocal = inverse->turn();
    constexpr float kNoPush = 0.001f, kNoSpeed = 0.01f;
    d->push = quiet(d->push + applyAs<T>(toLocal, d->pushInWorld), kNoPush);
    d->brake = quiet(d->brake + applyAs<T>(toLocal, d->brakeInWorld), kNoPush);
    d->friction = quiet(d->friction + applyAs<T>(toLocal, d->frictionInWorld), kNoPush);

    const Vec3 before = d->velocity;
    d->velocityBefore = before;
    d->velocity = {braked<T>(before.x, d->push.x, d->brake.x, d->friction.x, seconds), braked<T>(before.y, d->push.y, d->brake.y, d->friction.y, seconds),
                   braked<T>(before.z, d->push.z, d->brake.z, d->friction.z, seconds)};
    d->velocity = quiet(d->velocity + d->kick, kNoSpeed);
    if (d->catapultSeconds > 0.0f && d->catapultSpeed > d->velocity.z) d->velocity.z = d->catapultSpeed;
    const bool onGround = d->touchesGround != 0 || d->groundSeconds > 0.0f;
    if (onGround && std::fabs(d->velocity.z) < 1e-5) d->velocity.y = 0.0f;   // the exe compares with the double 1e-5
    d->velocityOnGround = applyAs<T>(toWorld, d->velocity);

    if (d->heldSeconds > 0.0f) turnToHeldDirection<T>(d, toLocal);
    d->worldVelocity = applyAs<T>(toWorld, d->velocity);
    if (d->slidesAlong && d->worldVelocity.y >= -0.001f) {                   // ? climbs no more, but keeps its speed (as the exe, 7D8CE9)
        const float square = squaresKept<T>(d->velocity);
        const float speed = square > 1e-10 ? static_cast<float>(std::sqrt(static_cast<double>(square))) : 0.0f;
        if (square > 1e-10 && speed > 3.0f) {
            d->velocity.y = stored<T>(static_cast<T>(d->velocity.y) - static_cast<T>(static_cast<T>(speed) * 0.1f));
            d->velocity = quiet(unitAsExe<T>(d->velocity) * speed, kNoSpeed);
            d->worldVelocity = applyAs<T>(toWorld, d->velocity);
        }
    }
    if (onGround && squaresKept<T>(d->worldVelocity) > 0.0f) {               // not into the ground
        const Vec3 up = d->groundUp, w = d->worldVelocity;
        const float into = stored<T>(static_cast<T>(static_cast<T>(static_cast<T>(up.y) * w.y) + static_cast<T>(static_cast<T>(w.x) * up.x)) + static_cast<T>(static_cast<T>(up.z) * w.z));
        if (into < 0.0f) d->worldVelocity = w - Vec3{stored<T>(static_cast<T>(up.x) * into), stored<T>(static_cast<T>(up.y) * into), stored<T>(static_cast<T>(up.z) * into)};
        d->velocity = applyAs<T>(toLocal, d->worldVelocity);
        d->touchesGround = 0;
    }
    const Vec3 change = d->velocity - before;                                // the exe divides by the seconds
    d->acceleration = {stored<T>(static_cast<T>(change.x) / static_cast<T>(seconds)), stored<T>(static_cast<T>(change.y) / static_cast<T>(seconds)), stored<T>(static_cast<T>(change.z) / static_cast<T>(seconds))};
    d->worldAcceleration = applyAs<T>(toWorld, d->acceleration);
    if (d->heldSeconds > 0.0f) d->heldSeconds = std::max(d->heldSeconds - seconds, 0.0f);
}
void moveStep(Dynamics* d, float seconds, const Matrix* world, const Matrix* inverse) {
    if ((cpu().cw & 0x300) == 0) moveStepAs<float>(d, seconds, world, inverse);
    else moveStepAs<double>(d, seconds, world, inverse);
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
// 7D94EA: the dive of the thrust stays in the register of the exe, the thrust is multiplied by it before anything is stored
template <class T> float thrustAt(const PlaneClass* c, float angle) {
    T dive = static_cast<T>(1);
    if (angle < 0.0f) {                                                      // nose down the engine gives more
        const float sine = std::sin(between(::game::exe::var::planes::diveFrom, 0.0f, ::game::exe::var::planes::diveTo, kQuarterTurn, -angle));
        dive = static_cast<T>(static_cast<T>(static_cast<T>(tuned(::game::exe::var::planes::diveThrust)) - static_cast<T>(1)) * static_cast<T>(sine)) + static_cast<T>(1);
    }
    return std::clamp(stored<T>(dive * static_cast<T>(c->thrust)), 0.0f, 100.0f);
}
template <class T> Vec3* trialFlightAs(Vec3* out, const PlaneClass* c, float angle, float speed, float seconds, s32 steps) {
    const float s = std::sin(-angle), cosine = std::cos(-angle);
    const Pose pose{{{1.0f, 0.0f, 0.0f}, {0.0f, cosine, s}, {0.0f, -s, cosine}}, kNoVector};
    const Matrix world = Matrix::of(pose), inverse = rigidInverseOf(world);   // 85DEA0 in the exe
    Vec3& velocity = *out;                                                   // the exe keeps the velocity in *out all along (7D93DC)
    velocity = {0.0f, 0.0f, speed};
    Vec3 worldVelocity = applyAs<T>(pose.turn, velocity);
    for (; steps > 0; --steps) {
        // as the exe (7D9408): the speed from the squares kept in the register (0 at or below the cutoff), the direction from the squares rounded to float,
        // v * 0 without a length: a huge velocity gives a speed of infinity, a direction of 0
        const Vec3& w = worldVelocity;
        const float square = squaresKept<T>(w);
        const float now = square > 1e-10 ? static_cast<float>(std::sqrt(static_cast<double>(square))) : 0.0f, share = now / c->stallSpeed;
        Dynamics d{};
        d.table = ::game::exe::vtable::PlanesDynamics;
        d.kick = kNoVector;                                                  // as the exe (7D9473): the rest stays as it was
        startStep(&d, &worldVelocity, &velocity);
        d.push.z += thrustAt<T>(c, angle);
        const float absoluteZ = velocity.z > 0.0f ? velocity.z : -0.0f - velocity.z;
        const float slip = !(1.0f > absoluteZ) ? stored<T>(static_cast<T>(-velocity.y) / static_cast<T>(velocity.z)) : 0.0f;   // a speed that is no number is not below 1
        const float ratio = share / tuned(::game::exe::var::planes::liftSpeed), bySpeed = ratio < 1.0f ? ratio : 1.0f;        // no number: 1
        const float squared = bySpeed * bySpeed;
        const float lift = std::clamp(stored<T>(static_cast<T>(static_cast<T>(1) + static_cast<T>(slip)) * static_cast<T>(squared)), -2.0f, 2.0f);
        const float weight = tuned(::game::exe::var::planes::weight);
        d.push.y = stored<T>(static_cast<T>(static_cast<T>(lift * weight) * static_cast<T>(kGravity)) + static_cast<T>(d.push.y));   // the weight is not rounded with gravity first
        d.pushInWorld.y = stored<T>(static_cast<T>(d.pushInWorld.y) - static_cast<T>(static_cast<T>(kGravity) * static_cast<T>(weight)));
        const float drag = dragOf(c, now, 1.0f, angle, 0.0f, 0.0f);
        const float size = static_cast<float>(std::sqrt(static_cast<double>(squaresStored<T>(w)))), toUnit = size > 0.0f ? stored<T>(static_cast<T>(1) / static_cast<T>(size)) : 0.0f;
        d.brakeInWorld += (w * toUnit) * drag;
        const float tail = response(share);
        const float aside = -velocity.x * c->yawWeathercock, along = -velocity.y * c->pitchWeathercock;
        d.brake.x = stored<T>(static_cast<T>(static_cast<T>(tail) * aside) + static_cast<T>(d.brake.x));
        d.brake.y = stored<T>(static_cast<T>(static_cast<T>(tail) * along) + static_cast<T>(d.brake.y));
        moveStep(&d, seconds, &world, &inverse);
        velocity = d.velocity;
        worldVelocity = d.worldVelocity;
    }
    return out;
}
Vec3* trialFlight(Vec3* out, const PlaneClass* c, float angle, float speed, float seconds, s32 steps) {
    return (cpu().cw & 0x300) == 0 ? trialFlightAs<float>(out, c, angle, speed, seconds, steps) : trialFlightAs<double>(out, c, angle, speed, seconds, steps);
}
float steepestClimb(const PlaneClass* c, float speed) {                      // radians; the angle at which this speed just holds
    float low = 0.0f, high = 1.3962635f;
    while (high - low > 0.00017453294f) {
        const float angle = (high + low) * 0.5f;
        Vec3 end;
        trialFlight(&end, c, angle, speed, 0.04f, 10);
        (end.z >= speed ? low : high) = angle;                              // comiss + jb: an unordered speed takes the jump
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
