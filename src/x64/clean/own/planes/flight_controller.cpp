// flight_controller.cpp - the flight model of one plane: what the stick does at its speed, stall, wrecks that tumble, speeds against a carrier.
#include "../shared/owners.h"
#include "airframe.h"
#include "planes_types.h"
#include "flaps.h"
#include "flight_motion.h"
#include "own/native64/marshal_flight_motion.h"
#include "plane_storage.h"
#include "own/shared/removed.h"
#include "own/shared/exe_frame.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::planes {
namespace {
float tuned(u32 address);
void refreshLocal(FlightController* f);
void toWorldVelocity(FlightController* f);
using MotionMap = native64::FlightMotionMarshal;
Owners<FlightMotion>& motions() {
    static Owners<FlightMotion> all;
    return all;
}
const bool motionTwins = native64::registerTwin<FlightController, FlightMotion, MotionMap, motions>();

void readMotion(const FlightController& shell, FlightMotion& motion) {
    native64::Check check;
    if (!MotionMap::importFrom(shell, motion, check)) ownerStop(check.why, &shell);
}
FlightMotion& motionOf(const FlightController* f) {
    return *motions().adopt(native64::shellAddress(f), [f](FlightMotion& motion) { readMotion(*f, motion); });
}
// The unit velocity query and the flight law read the controller through its game layout.
void publish(FlightController* f) { MotionMap::exportTo(motionOf(f), *f); }
}

void acceptFlightLaw(void* controller) {
    auto* f = static_cast<FlightController*>(controller);
    readMotion(*f, motionOf(f));
}

namespace {
// A standalone law call has no controller caller to collect the result.
void collectLawResult(u32 self) {
    acceptFlightLaw(reinterpret_cast<void*>(uintptr_t(self)));
    native64::exportEverything();
}
native64::TwinExtension lawResult{::game::exe::fn::planes::coreLaw,
    [](FsTwinRow& row) { row.export_shell = collectLawResult; }};
const bool lawRegistered = (native64::extendTwinRow(&lawResult), true);

namespace flightData = ::game::exe::var;
FlightController* constructController(FlightController* f, Plane* plane) {
    const u32 entry = cpu().esp;
    ExeFrame frame(24);
    f->table = ::game::exe::vtable::PlanesController;
    f->turbo = f->brakes = 0;
    readMotion(*f, *motions().make(native64::shellAddress(f)));
    f->plane.address = native64::shellAddress(plane);
    f->cls = plane->cls;
    auto* d = planeStorage<Dynamics>();
    if (d) {
        d->table = ::game::exe::vtable::PlanesDynamics;
        d->touchesGround = d->slidesAlong = 0;
        d->heldSeconds = 0;
        d->kick = kNoVector;
        d->catapultSpeed = d->catapultSeconds = 0;
    }
    f->dynamics.address = d ? native64::shellAddress(d) : 0;
    f->unknown90 = 99.0f;
    f->isReset = 0;
    f->groundSeconds = f->wire = 0;
    f->unknown98 = f->unknown9C = 1;
    const float size = randomBetween(1, tuned(flightData::planes::tumbleLeast), tuned(flightData::planes::tumbleMost));
    auto& room = frameWord<Vec3>(entry, -12);
    f->tumble = *call<Vec3*>(::game::exe::fn::planes::randomDirection, &room) * size;
    f->mode = FlightMode::kInAir;
    return f;
}
void endController(FlightController* f) {
    f->table = ::game::exe::vtable::PlanesController;
    if (f->dynamics) callVirtual(f->dynamics.get(), 0, {1});
    motions().drop(native64::shellAddress(f));
}
FlightController* deleteController(FlightController* f, u32 flags) {
    endController(f);
    if (flags & 1) call(::game::exe::fn::ship::deleteSlot, 0, {f});
    return f;
}
void saveController(FlightController* f, void* archive) {
    publish(f);
    callVirtual(archive, 3, {0, flightData::rdata::rdata_D06864, 5, &f->velocity});
    callVirtual(archive, 3, {0, flightData::text::Om, 5, &f->spin});
    callVirtual(archive, 3, {0, flightData::text::Turbo, 3, motionOf(f).turbo});
}
void loadController(FlightController* f, void* archive) {
    ExeFrame frame(8);
    publish(f);
    callVirtual(archive, 4, {0, flightData::rdata::rdata_D06864, 5, &f->velocity});
    callVirtual(archive, 4, {0, flightData::text::Om, 5, &f->spin});
    callVirtual(archive, 4, {0, flightData::text::Turbo, 3, &f->turbo});
    acceptFlightLaw(f);
    refreshLocal(f);
    toWorldVelocity(f);
}

constexpr double kSpeedCutoff = 1e-10;                                     // below it the length is 0 (0xCE3820)
Vec3 intoWorld(const Turn& t, const Vec3& v) {                               // as the exe (42D0D0): sums in extended precision
    const auto one = [&](float Vec3::*c) { return static_cast<float>(static_cast<double>(v.x) * (t.right.*c) + static_cast<double>(v.y) * (t.up.*c) + static_cast<double>(v.z) * (t.front.*c)); };
    return {one(&Vec3::x), one(&Vec3::y), one(&Vec3::z)};
}
float tuned(u32 address) { return global<float>(address); }
float tuning(u32 offset) { return at<float>(flightSettings(), offset); }
float between(u32 x0, float y0, u32 x1, float y1, float x) { return interpolateClamped(tuned(x0), y0, tuned(x1), y1, x); }

// ---- speeds in the world and along the axes of the plane
void updateSpeed(FlightController* f) {
    // as the exe (7D8020): the square in extended precision kept as a float, no length below the cutoff; the shares are divisions,
    // so a speed of 0 gives infinities / NaN as in the exe
    const Vec3& v = motionOf(f).velocity;
    const float square = static_cast<float>(static_cast<double>(v.x) * v.x + static_cast<double>(v.y) * v.y + static_cast<double>(v.z) * v.z);
    f->speed = square > kSpeedCutoff ? static_cast<float>(std::sqrt(static_cast<double>(square))) : 0.0f;
    f->sideShare = static_cast<float>(static_cast<double>(f->localVelocity.x) / f->speed);
    f->upShare = static_cast<float>(static_cast<double>(f->localVelocity.y) / f->speed);
    f->rollRate = f->localSpin.z;
    f->pitchRate = f->localSpin.x;
    f->turnRate = -0.0f - f->localSpin.y;
}
void updateForward(FlightController* f, float seconds) {                     // 0: a new start
    const float before = f->forwardBefore;
    f->forwardBefore = f->localVelocity.z;
    if (seconds != 0.0f) { f->forwardAcceleration = (f->localVelocity.z - before) / seconds; return; }
    f->forwardAcceleration = 0.0f;
    f->acceleration = f->localAcceleration = kNoVector;   // read from the game, as the exe (7D810A)
}
void refreshLocal(FlightController* f) {
    f->toLocal = rigidInverseOf(localPose(f->plane.get()));   // 85DEA0 in the exe
    const Turn turn = f->toLocal.turn();
    f->localVelocity = intoWorld(turn, motionOf(f).velocity);
    f->localSpin = intoWorld(turn, motionOf(f).spin);
    updateSpeed(f);
}
void toWorldVelocity(FlightController* f) {
    const Turn turn = localPose(f->plane.get()).turn();
    motionOf(f).velocity = intoWorld(turn, f->localVelocity);
    motionOf(f).spin = intoWorld(turn, f->localSpin);
    publish(f);
    updateSpeed(f);
}
void setForwardSpeed(FlightController* f, float speed) {
    f->localVelocity = {0.0f, 0.0f, speed};
    f->localSpin = kNoVector;
    toWorldVelocity(f);
    f->velocityBefore = motionOf(f).velocity;
}
void setWorldVelocity(FlightController* f, const Vec3* velocity) {
    if (!f->cls) f->cls = f->plane->cls;
    motionOf(f).velocity = f->velocityBefore = *velocity;
    motionOf(f).spin = kNoVector;
    publish(f);
    refreshLocal(f);
    updateForward(f, 0.0f);
}
// 42D0D0: a direction through three rows; only the sum is stored
Vec3 rotated(const Turn& turn, const Vec3& v) {
    const WorkingPrecision kept;
    const auto along = [&](float right, float up, float front) {
        return float(kept(kept(kept(double(up) * v.y) + kept(double(right) * v.x)) + kept(double(front) * v.z)));
    };
    return {along(turn.right.x, turn.up.x, turn.front.x), along(turn.right.y, turn.up.y, turn.front.y), along(turn.right.z, turn.up.z, turn.front.z)};
}
// 7D9CE0: the exe's frame is 12 bytes of locals and the saved ebx, ebp, edi, esi; the parents' velocity (virtual slot 13) is asked into the
// local at entry - 12 and read through the pointer the call returns, as the exe does
constexpr u32 kChangeParentFrame = 28;
constexpr s32 kParentVelocity = -12;
void changeParent(FlightController* f, Unit* to) {                           // from the air onto a moving deck and back: the speed is against the parent
    const u32 entry = cpu().esp;
    ExeFrame frame(kChangeParentFrame);
    Vec3& room = frameWord<Vec3>(entry, kParentVelocity);
    Unit* from = parentOf(f->plane.get());
    if (from == to) return;
    if (from) {
        const Turn turn = worldPose(from).turn();
        motionOf(f).velocity = rotated(turn, motionOf(f).velocity);                                  // stored (7D9D30) before the parent is asked for its velocity
        publish(f);
        motionOf(f).velocity = motionOf(f).velocity + *callVirtual<const Vec3*>(from, 13, {&room});
        motionOf(f).spin = rotated(worldPose(from).turn(), motionOf(f).spin);                     // 7D9D64: the answer may have moved the parent
        publish(f);
    }
    if (to) {
        const Vec3 left = motionOf(f).velocity - *callVirtual<const Vec3*>(to, 13, {&room});
        const Turn turn = worldInverse(to).turn();
        motionOf(f).velocity = rotated(turn, left);
        motionOf(f).spin = rotated(turn, motionOf(f).spin);
        publish(f);
    }
    f->velocityBefore = motionOf(f).velocity;
}
float forwardSpeed(const FlightController* f) {                              // through the air: a deck that moves ahead helps a little
    const Plane* plane = f->plane.get();
    const float own = f->localVelocity.z;                                     // 7D99CA: read before the parent is asked
    const Unit* parent = parentOf(plane);
    if (!parent) return own;
    const Matrix& toPlane = worldInverse(plane);
    Vec3 room;
    const Vec3 parentVelocity = *callVirtual<const Vec3*>(parent, 13, {&room});   // 7D9A20: the exe reads the answer through the returned pointer
    const float wind = toPlane.turn().apply(parentVelocity).z;
    return own + wind * (wind >= 0.0f ? 0.1f : 0.8f);         // 7D9A31 comiss/jb: an unordered wind takes 0.8
}
void showAhead(const FlightController* f, float seconds) {                   // the picture between two steps
    if (seconds == 0.0f) return;
    Plane* plane = f->plane.get();
    Matrix pose = plane->pose;
    pose.place.v += (plane->drift + motionOf(f).velocity) * seconds;
    at<Matrix>(plane, 0x74) = pose;
}
void reset(FlightController* f) {
    if (!f->isReset) {
        f->localVelocity = f->localSpin = f->acceleration = f->localAcceleration = kNoVector;
        f->speed = f->forwardAcceleration = f->forwardBefore = 0.0f;
        f->fallsDown = 0;
        f->toLocal = Matrix{};
        f->wire = f->rollRate = f->pitchRate = 0.0f;
        toWorldVelocity(f);
        f->velocityBefore = motionOf(f).velocity;
        f->isReset = 1;
    }
    if (f->dynamics && f->plane && f->plane->cls) f->dynamics->catapultSpeed = callFloat(::game::exe::fn::planes::levelSpeed, f->plane->cls.get()) * 1.05f;
}

// ---- the record of a plane for another machine: network play was removed, no caller is left (B10.107)
FlightRecord* writeRecord(const FlightController* f, FlightRecord* r) {
    removedRow("7D8330 writeRecord");
}
void applyRecord(FlightController* f, const FlightRecord* r) {
    removedRow("7DB1F0 applyRecord");
}

// ---- small timers and switches
void tearDown(FlightController* f, u32 always) {                             // from now on it falls. A guest waits for the host
    if ((always & 0xFF) != 0 || (owners::game<Ref<ai::Game>>().get() && (owners::game<Ref<ai::Game>>().get()->sessionMode == 0 || owners::game<Ref<ai::Game>>().get()->sessionMode == 1))) f->fallsDown = 1;
}
void stepTimers(FlightController* f, float seconds) {
    Dynamics* d = f->dynamics.get();
    if (!d) return;
    if (owners::game<Ref<ai::Game>>().get()->sessionMode == 2) d->heldSeconds = 0.0f;
    if (d->catapultSeconds <= 0.0f) return;
    d->catapultSeconds -= seconds;
    if (!f->plane->isFlying()) d->catapultSeconds = -1.0f;
}
const float* setWire(FlightController* f, float pulledOut) {
    const auto& longest = at<float>(flightSettings(), 0x51C);
    f->wire = std::min(pulledOut, longest);
    return &longest;
}
float turnRateOfLeader(const FlightController* f) {                          // radians per second, from his stick and his roll
    const Plane* plane = f->plane.get();
    if (!plane) return 0.0f;
    const PlaneClass& c = *f->cls.get();
    const float sine = std::sin(attitudeOf(plane).roll), cosine = std::cos(attitudeOf(plane).roll), level = std::cos(attitudeOf(plane).pitch);
    const float pull = plane->input.pitch * c.pitchRate + c.yawRate * c.yawByRoll * cosine * level + level * c.turnByRoll;
    return plane->input.yaw * cosine * c.yawRate + pull * sine;
}

// ---- what the stick does
float authority(const FlightController* f) {                                 // 0 .. 1, by speed and load
    const Plane* plane = f->plane.get();
    const float least = interpolateClamped(3.0f, 0.0f, 6.0f, 0.25f, statusOf(plane).stateSeconds);
    const float bySpeed = between(::game::exe::var::planes::authorityFrom, 0.0f, ::game::exe::var::planes::authorityTo, 1.0f, forwardSpeed(f) / f->cls->stallSpeed);
    const float held = f->dynamics->heldSeconds * 0.6f + bySpeed;
    const float share = held < least ? least : std::min(held, 1.0f);
    return callFloat(::game::exe::fn::planes::bombLoad, plane) * share * share;
}
float taxiYaw(const FlightController* f) {                                   // the tail wheel: sharp turns only while it is slow
    constexpr float kTurnAtRest = 0.87266463f, kKmh = 3.6f;                  // radians per second
    const Plane* plane = f->plane.get();
    const float yawRate = f->cls->yawRate, power = plane->input.power;
    float atRest = std::max(kTurnAtRest / yawRate, yawRate * tuned(::game::exe::var::planes::taxiTurn));
    if (call<bool>(::game::exe::fn::planes::isParkBomber, plane) && statusOf(plane).isLanding) atRest *= 0.5f;
    const float bySpeed = between(::game::exe::var::planes::taxiFrom, atRest, ::game::exe::var::planes::taxiTo, 1.0f, f->speed);
    const float slow = interpolateClamped(0.001f, 6.0f, 0.1f, 1.0f, power) / kKmh, rolling = interpolateClamped(0.01f, 15.0f, 0.1f, 6.0f, power) / kKmh;
    return bySpeed * interpolateClamped(slow, 0.0f, rolling, 1.0f, f->speed);
}
float waterYaw(const FlightController* f) {                                  // ? a flying boat on the water steers badly in between
    if (f->speed >= tuned(::game::exe::var::planes::waterFast)) return 1.0f;
    const float slow = tuned(::game::exe::var::planes::waterSlow), worst = tuned(::game::exe::var::planes::waterYawShare);
    if (f->plane->input.power <= 0.0f) return interpolateClamped(0.0f, 0.0f, slow * 0.8f, 1.0f, f->speed);
    if (f->speed > slow) return interpolateClamped(slow * 1.25f, worst, tuned(::game::exe::var::planes::waterFast), 1.0f, f->speed);
    return interpolateClamped(0.0f, 0.0f, slow * 0.8f, worst, f->speed);
}
struct Factors { float pitchAndRoll, yaw; bool inAir; };
Factors factorsOf(const FlightController* f) {
    const float share = authority(f);
    switch (f->mode) {
    case FlightMode::kInAir: return {share, share, true};
    case FlightMode::kOnGround: return {share, f->speed < tuned(::game::exe::var::planes::taxiTo) ? taxiYaw(f) : 1.0f, false};
    case FlightMode::kOnWater: {
        const float upright = f->plane ? between(::game::exe::var::planes::waterUpFrom, 1.0f, ::game::exe::var::planes::waterUpTo, 0.0f, worldPose(f->plane.get()).up.v.y) : 1.0f;
        return {upright * share, (f->plane ? waterYaw(f) : 1.0f) * tuned(::game::exe::var::planes::waterYaw), false};
    }
    default: return {0.01f, 0.01f, false};
    }
}
void factorsEntry(const FlightController* f, float* pitchAndRoll, float* yaw, u8* inAir) {
    const Factors factors = factorsOf(f);
    *pitchAndRoll = factors.pitchAndRoll;
    *yaw = factors.yaw;
    *inAir = factors.inAir;
}

// the turn rate runs after the wanted one: fast for a large gap, never slower than atLeast
float approach(float now, float wanted, float gain, float atLeast, float seconds) {
    const float gap = std::fabs(wanted - now);
    const float speed = (gap * tuned(::game::exe::var::planes::gainLinear) + gap * gap * tuned(::game::exe::var::planes::gainSquare) + tuned(::game::exe::var::planes::gainConstant)) * std::fabs(gain);
    if (std::isnan(wanted)) return now;                                      // as the exe: no step towards no number
    return stepTowards(now, wanted, std::max(speed, atLeast) * seconds);
}
float wreckRoll(const FlightController* f, float roll) {                     // a wreck loses the stick and begins to spin to one side
    const Plane* plane = f->plane.get();
    roll *= interpolateClamped(0.0f, 1.0f, tuned(::game::exe::var::planes::wreckRollEnd), tuned(::game::exe::var::planes::wreckRollLeft), plane->deadSeconds);
    if (!plane->spinsDown) return roll;
    const float spin = std::min(plane->deadSeconds * 4.0f, 1.0f) * tuned(::game::exe::var::planes::wreckSpin) * std::max(0.35f, f->cls->rollRate);
    return plane->spinsRight ? roll + spin : roll - spin;
}
void recoverYaw(Plane* plane, float seconds) {
    if (seconds > 0.0f) plane->kept.yawShare = stepTowards(plane->kept.yawShare, 1.0f, seconds * 0.5f);
}
void steer(FlightController* f, float seconds) {                             // stick -> turn rates
    float pitchAndRoll, yawFactor;
    u8 inAir;
    factorsEntry(f, &pitchAndRoll, &yawFactor, &inAir);
    Plane* plane = f->plane.get();
    const PlaneClass& c = *f->cls.get();
    float roll = (plane->rollTrim + plane->kept.roll) * c.rollRate * pitchAndRoll;
    if (statusOf(plane).state == kUnderPlayer) roll *= interpolateClamped(0.0f, 1.0f, 0.10471976f, -0.1f, std::fabs(attitudeOf(plane).roll));
    if (plane->dead) roll = wreckRoll(f, roll);
    if (f->mode == FlightMode::kOnGround) roll = 0.0f;
    const float pitch = plane->kept.pitch * c.pitchRate * pitchAndRoll * (plane->kept.pitch < 0.0f ? c.pushShare : 1.0f);
    const float turn = plane->kept.yaw * c.yawRate * plane->kept.yawShare;
    float yaw = turn * yawFactor;
    recoverYaw(plane, seconds);
    if (inAir) {                                                             // rolled to one side it turns there, and the rudder rolls it
        yaw -= c.yawByRoll * c.yawRate * std::sin(attitudeOf(plane).roll) * std::cos(attitudeOf(plane).pitch);
        roll += c.rollByYaw * pitchAndRoll * turn;
    }
    const float stalled = between(::game::exe::var::planes::stallFrom, 1.0f, ::game::exe::var::planes::stallTo, 0.0f, forwardSpeed(f) / c.stallSpeed)
                        * between(::game::exe::var::planes::steepFrom, 1.0f, ::game::exe::var::planes::steepTo, 0.0f, attitudeOf(plane).pitch);
    constexpr float kLeastOnGround = 0.6f;
    const auto least = [&](float now, float wanted, float times) {           // in a stall a turn that shall end ends at once
        if (!inAir) return kLeastOnGround;
        const float gap = wanted - now;
        return (gap >= 0.0f && now <= 0.0f) || (gap <= 0.0f && now >= 0.0f) ? std::fabs(now) * times * stalled : 0.0f;
    };
    Vec3& spin = f->localSpin;
    spin.x = approach(spin.x, pitch, c.pitchGain * pitchAndRoll, least(spin.x, pitch, 1.5f), seconds);
    spin.y = approach(spin.y, -yaw, yawFactor * c.yawGain, least(spin.y, -yaw, 1.0f), seconds);
    spin.z = approach(spin.z, roll, pitchAndRoll * c.rollGain, inAir ? 0.0f : kLeastOnGround, seconds);
}

// ---- turning by a force: at = where it acts (from the middle of the plane, its own axes), force in the world; never faster than most * strength
void pushAt(FlightController* f, const Vec3* where, const Vec3* force, float strength, float seconds, float most) {
    const Plane* plane = f->plane.get();
    Vec3 axis = cross(*force, worldPose(plane).turn().apply(*where));
    const float square = static_cast<float>((static_cast<double>(axis.y) * axis.y + static_cast<double>(axis.x) * axis.x) + static_cast<double>(axis.z) * axis.z);
    const float axisLength = square > 1e-10 ? static_cast<float>(std::sqrt(static_cast<double>(square))) : 0.0f;
    if (axisLength < 0.001) axis = plane->pose.right.v;                    // too short to tell the way: turn about the plane's own right
    axis = dividedByLengthAsExe(axis) * strength;
    for (int i = 0; i < 3; ++i) {                                          // the products are compared and added in extended precision
        const float push = axisOf(axis, i);
        motionOf(f).push(i, push, seconds, most);
    }
    publish(f);
}
void pushNoseDown(FlightController* f, float strength, float seconds, float most) {
    Vec3 nose{0.0f, 0.0f, 1.0f}, down{0.0f, -1.0f, 0.0f};
    pushAt(f, &nose, &down, strength, seconds, most);
}
bool isSpinning(const Plane* p) { return p->spinsDown || p->spinsRight || p->spinsFlat; }
float stallOf(const Plane* plane, float speedShare) {
    const float stall = between(::game::exe::var::planes::stallFrom, 1.0f, ::game::exe::var::planes::stallTo, 0.0f, speedShare);
    if (!plane->dead) return stall;
    const float wreck = isSpinning(plane)
        ? interpolateClamped(0.0f, 0.0f, tuned(::game::exe::var::planes::wreckStallSecondsA), tuned(::game::exe::var::planes::wreckStallA), plane->deadSeconds)
        : interpolateClamped(0.0f, 0.0f, tuned(::game::exe::var::planes::wreckStallSecondsB), tuned(::game::exe::var::planes::wreckStallB), plane->deadSeconds);
    return stall > wreck ? stall : wreck;
}
float stallPitchFactor(const Plane* plane) {
    if (!plane->dead) return between(::game::exe::var::planes::steepTo, 1.0f, ::game::exe::var::planes::steepFrom, 0.0f, attitudeOf(plane).pitch);
    if (isSpinning(plane)) return between(::game::exe::var::planes::wreckSteepFromA, 1.0f, ::game::exe::var::planes::wreckSteepToA, 0.0f, attitudeOf(plane).pitch);
    return between(::game::exe::var::planes::wreckSteepFromB, 1.0f, ::game::exe::var::planes::wreckSteepToB, 0.0f, attitudeOf(plane).pitch);
}
void freeFlight(FlightController* f, float seconds) {
    const Plane* plane = f->plane.get();
    f->mode = FlightMode::kInAir;
    motionOf(f).turbo = plane->input.turbo;
    f->brakes = plane->input.brakes;
    publish(f);
    call(::game::exe::fn::planes::coreLaw, f, {seconds, 0, 0, 0});
    acceptFlightLaw(f);
    const float flapShare = flaps::share(f->plane.address);                // [realism] flap_flight: 0 without flaps out
    if (flapShare > 0.0f && !plane->dead) {                                  // their drag (flap_rules.h slowedSpeed), on the velocity the law left
        const float now = length(motionOf(f).velocity);
        const float slowed = plane_flaps::slowedSpeed(now, f->cls->dragPerSpeed, flapShare, seconds);
        if (now > 0.0f && slowed < now) {
            motionOf(f).velocity = motionOf(f).velocity * (slowed / now);
            publish(f);
            refreshLocal(f);
        }
    }
    const float share = forwardSpeed(f) / (f->cls->stallSpeed * plane_flaps::stallScale(flapShare));   // flaps lower the stall speed
    if (share < tuned(::game::exe::var::planes::stallTo) || plane->dead) {
        const float stall = stallOf(plane, share);
        if (stall > 0.0f) {
            const float pitch = stallPitchFactor(plane) * stall * std::clamp(statusOf(plane).stateSeconds - 1.0f, 0.0f, 1.0f);
            if (pitch > 0.0f) pushNoseDown(f, pitch * f->cls->stallTurn, seconds, 1.5f);
            if (plane->dead) { motionOf(f).spin += f->tumble * seconds; publish(f); }
        }
    }
    if (f->fallsDown) {                                                      // the faster and the more level, the harder the nose goes down
        Vec3 over = velocityOf(plane);
        over.y = 0.0f;
        const float level = std::max(1.0f - std::fabs(attitudeOf(plane).pitch), 0.0f), onWing = std::min(std::fabs(attitudeOf(plane).roll) * 0.8f + 0.6f, 1.0f);
        const float strength = onWing * level * interpolateClamped(0.0f, 4.0f, 69.444443f, 20.0f, length(over));
        pushNoseDown(f, strength, seconds, 1000.0f);
    }
    f->groundSeconds = 0.0f;
}
bool rollOnGround(FlightController* f, float seconds, u32 braked) {          // false: it was in the air
    const Plane* plane = f->plane.get();
    if (!plane->isOnSite && statusOf(plane).state != kBraking) {
        freeFlight(f, seconds);
        return false;
    }
    f->mode = FlightMode::kOnGround;
    motionOf(f).turbo = f->brakes = 0;
    publish(f);
    call(::game::exe::fn::planes::coreLaw, f, {seconds, (braked & 0xFF) != 0 ? 0.0f : 1.0f, 0, 0});
    acceptFlightLaw(f);
    const float pitch = f->cls->standingPitch;
    f->groundUp = {0.0f, std::cos(pitch), std::sin(pitch)};
    f->groundSeconds = tuned(::game::exe::var::planes::groundPush);
    return true;
}

extern "C" const x32::Fn k3a_007D7EA0 = GAME_MEMBER(constructController);
extern "C" void k3_007D7EA0(x32::Cpu& c) { k3a_007D7EA0(c); }
extern "C" const x32::Fn k3a_007D7A10 = GAME_MEMBER(endController);
extern "C" void k3_007D7A10(x32::Cpu& c) { k3a_007D7A10(c); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_PlaneFlightController_Construct), "planes_steering", "constructController", k3a_007D7EA0},
    {EXE_ROW(fn::other::BSP_OwnedPtrHolder_Destruct_00D06848), "planes_steering", "endController", k3a_007D7A10},
    {EXE_ROW(fn::planes::function_7D7FF0), "planes_steering", "deleteController", GAME_MEMBER(deleteController)},
    {EXE_ROW(fn::render::BSP_PlaneFlightController_SaveToArchive), "planes_steering", "saveController", GAME_MEMBER(saveController)},
    {EXE_ROW(fn::render::BSP_PlaneFlightController_LoadFromArchive), "planes_steering", "loadController", GAME_MEMBER(loadController)},
    {0x7D7DA0, "planes_steering", "turnRateOfLeader", k3a_007D7DA0},
    {0x7D8020, "planes_steering", "updateSpeed", GAME_MEMBER(updateSpeed)},
    {0x7D80C0, "planes_steering", "updateForward", GAME_MEMBER(updateForward)},
    {0x7D8180, "planes_steering", "tearDown", k3a_007D8180},
    {0x7D81B0, "planes_steering", "stepTimers", GAME_MEMBER(stepTimers)},
    {0x7D8230, "planes_steering", "showAhead", k3a_007D8230},
    {0x7D8330, "planes_steering", "writeRecord", k3a_007D8330},
    {0x7D99C0, "planes_steering", "forwardSpeed", k3a_007D99C0},
    {0x7D9A70, "planes_steering", "authority", GAME_MEMBER(authority)},
    {0x7D9C10, "planes_steering", "refreshLocal", k3a_007D9C10},
    {0x7D9C80, "planes_steering", "toWorldVelocity", k3a_007D9C80},
    {0x7D9CE0, "planes_steering", "changeParent", GAME_MEMBER(changeParent)},
    {0x7D9E80, "planes_steering", "setForwardSpeed", k3a_007D9E80},
    {0x7D9EE0, "planes_steering", "setWorldVelocity", k3a_007D9EE0},
    {0x7DA380, "planes_steering", "factors", GAME_MEMBER(factorsEntry)},
    {0x7DA710, "planes_steering", "steer", GAME_MEMBER(steer)},
    {0x7DAFD0, "planes_steering", "pushAt", k3a_007DAFD0},
    {0x7DB1F0, "planes_steering", "applyRecord", k3a_007DB1F0},
    {0x7DB2C0, "planes_steering", "reset", GAME_MEMBER(reset)},
    {0x7DB630, "planes_steering", "setWire", GAME_MEMBER(setWire)},
    {0x7DC830, "planes_steering", "freeFlight", GAME_MEMBER(freeFlight)},
    {0x7DCCF0, "planes_steering", "rollOnGround", k3a_007DCCF0},
};
extern "C" const x32::Fn k3a_007D8330 = GAME_MEMBER(writeRecord); extern "C" void k3_007D8330(x32::Cpu& c) { k3a_007D8330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DAFD0 = GAME_MEMBER(pushAt); extern "C" void k3_007DAFD0(x32::Cpu& c) { k3a_007DAFD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D8230 = GAME_MEMBER(showAhead); extern "C" void k3_007D8230(x32::Cpu& c) { k3a_007D8230(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D99C0 = GAME_MEMBER(forwardSpeed); extern "C" void k3_007D99C0(x32::Cpu& c) { k3a_007D99C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D9C10 = GAME_MEMBER(refreshLocal); extern "C" void k3_007D9C10(x32::Cpu& c) { k3a_007D9C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D9C80 = GAME_MEMBER(toWorldVelocity); extern "C" void k3_007D9C80(x32::Cpu& c) { k3a_007D9C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D9E80 = GAME_MEMBER(setForwardSpeed); extern "C" void k3_007D9E80(x32::Cpu& c) { k3a_007D9E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D9EE0 = GAME_MEMBER(setWorldVelocity); extern "C" void k3_007D9EE0(x32::Cpu& c) { k3a_007D9EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DB1F0 = GAME_MEMBER(applyRecord); extern "C" void k3_007DB1F0(x32::Cpu& c) { k3a_007DB1F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DCCF0 = GAME_MEMBER(rollOnGround); extern "C" void k3_007DCCF0(x32::Cpu& c) { k3a_007DCCF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D7DA0 = GAME_MEMBER(turnRateOfLeader); extern "C" void k3_007D7DA0(x32::Cpu& c) { k3a_007D7DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D8180 = GAME_MEMBER(tearDown); extern "C" void k3_007D8180(x32::Cpu& c) { k3a_007D8180(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace game::planes
