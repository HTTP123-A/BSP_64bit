// integrate.cpp - the two integrators of one physics step, over every body that is awake:
//   moveSpeeds 0xC41550 (esi = world, step): forces, gravity and damping change the speeds; the inertia in world axes for the solver
//   movePlaces 0xC5B1B0 (ebx = world, step): the speeds move and turn the body; damping, top speeds, and falling asleep
// The exe computes in x87 registers: at 24 bits (as the game runs) every + - * / rounds to 24 bits but keeps a wide exponent, at 53 bits to
// double. Here each operation is done in double and rounded the same way (`Fpu`), and a value the exe stores as a float is stored as a float,
// so both precisions give the exe's own bits. Same arithmetic as the kernel of world_motion (entry_x64/common/motion_kernel.h), on the types
// of the engine instead of copied records. Rounding other than to nearest: the translation runs.
// Proof: tests on Linux (linux/bsp_linux_sim.cpp, group "integrate") and every ship run there goes through both.
#include "physics.h"
#include "../exe/addresses.h"
#include <cfloat>
#include <cmath>

namespace game::physics {
namespace {
constexpr u32 kNoGravity = 4;                                             // body flag the engine reads here only
constexpr double kAngleScale = 100.0;                                     // the exe scales the spin before its length is taken  [D7A220]
constexpr float kNoTurn = 1.0e-5f;                                        // below this (scaled) spin the body does not turn  [D7A310]
constexpr double kSleepDamp = static_cast<double>(0.9f);                  // speeds of a body falling asleep, each step  [D7A390]

struct Fpu {
    bool bits24;
    double r(double x) const {                                            // one x87 operation's result
        if (!bits24) return x;
        const double d = static_cast<double>(static_cast<float>(x)), m = std::fabs(d);
        if ((m >= FLT_MIN && m <= FLT_MAX) || x == 0.0 || !std::isfinite(x)) return m >= FLT_MIN && m <= FLT_MAX ? d : x;
        u64 u; std::memcpy(&u, &x, 8);                                    // outside float's range: 24 bits, the exponent of a double
        const u64 low = u & 0x1FFFFFFFull, half = 0x10000000ull;
        u &= ~0x1FFFFFFFull;
        if (low > half || (low == half && (u & 0x20000000ull))) u += 0x20000000ull;
        std::memcpy(&x, &u, 8);
        return x;
    }
    double add(double a, double b) const { return r(a + b); }
    double sub(double a, double b) const { return r(a - b); }
    double mul(double a, double b) const { return r(a * b); }
    double div(double a, double b) const { return r(a / b); }
    float lengthSquared(const float* v) const { return static_cast<float>(add(add(mul(v[0], v[0]), mul(v[1], v[1])), mul(v[2], v[2]))); }
    float kept(float damping, float step) const { const float k = static_cast<float>(sub(1.0, mul(damping, step))); return k > 0.0f ? k : 0.0f; }   // never below 0
};
inline float* xyz(Vec3& v) { return &v.x; }
inline float* rowsOf(Turn& t) { return reinterpret_cast<float*>(&t); }

// speeds: v += force/m * step (+ gravity * step), times what damping keeps; spin from the torque through the inertia in world axes
void moveSpeedsOf(const Fpu& f, const World& world, Body& body, float step) {
    Motion& m = *body.motion.get();
    const float* r = reinterpret_cast<const float*>(&body.pose);          // rows of the turn: the body's axes in the world
    float* v = xyz(m.speed);
    const float* force = xyz(m.force);
    const float perMass = static_cast<float>(f.mul(m.inverseMass, step));
    for (int k = 0; k < 3; ++k) v[k] = static_cast<float>(f.add(v[k], static_cast<float>(f.mul(force[k], perMass))));
    const float* gravity = &world.gravity.x;
    if (!(body.flags & kNoGravity)) for (int k = 0; k < 3; ++k) v[k] = static_cast<float>(f.add(v[k], static_cast<float>(f.mul(gravity[k], step))));
    const float keepSpeed = f.kept(m.speedDamping, step);
    for (int k = 0; k < 3; ++k) v[k] = static_cast<float>(f.mul(v[k], keepSpeed));

    const float* inverse = xyz(m.inverseInertia);
    float scaled[9];                                                      // each row of the turn over the inertia about that axis
    double middle[9];
    for (int a = 0; a < 3; ++a) for (int j = 0; j < 3; ++j) scaled[3 * a + j] = static_cast<float>(f.mul(r[3 * a + j], inverse[a]));
    float* t = rowsOf(m.inverseInertiaWorld);                             // R^T diag(1/I) R, summed in the exe's order: middle row first
    for (int k = 0; k < 3; ++k) for (int j = 0; j < 3; ++j) {
        middle[3 * k + j] = f.mul(scaled[3 + j], r[3 + k]);
        t[3 * k + j] = static_cast<float>(f.add(f.add(middle[3 * k + j], f.mul(scaled[j], r[k])), f.mul(scaled[6 + j], r[6 + k])));
    }
    const float* torque = xyz(m.torque);
    float* w = xyz(m.spin);
    const float keepSpin = f.kept(m.spinDamping, step);
    for (int j = 0; j < 3; ++j) {
        const float turnRate = static_cast<float>(f.add(f.add(f.mul(t[3 + j], torque[1]), f.mul(t[j], torque[0])), f.mul(t[6 + j], torque[2])));
        w[j] = static_cast<float>(f.mul(keepSpin, static_cast<float>(f.add(w[j], static_cast<float>(f.mul(turnRate, step))))));
    }
    if (m.hasNoSpin)                                                      // only the middle row counts (the exe adds the other two times 0)
        for (int k = 0; k < 3; ++k) for (int j = 0; j < 3; ++j)
            t[3 * k + j] = static_cast<float>(f.add(f.add(middle[3 * k + j], f.mul(r[k], 0.0)), f.mul(r[6 + k], 0.0)));
}

void turnRow(const Fpu& f, float* row, const float* axis, float sine, float cosine) {   // row turned by the angle round the unit axis
    const float along = static_cast<float>(f.add(f.add(f.mul(row[0], axis[0]), f.mul(row[1], axis[1])), f.mul(row[2], axis[2])));
    float part[3], across[3], side[3];
    for (int k = 0; k < 3; ++k) { part[k] = static_cast<float>(f.mul(along, axis[k])); across[k] = static_cast<float>(f.sub(row[k], part[k])); }
    side[0] = static_cast<float>(f.sub(f.mul(across[2], axis[1]), f.mul(across[1], axis[2])));
    side[1] = static_cast<float>(f.sub(f.mul(axis[2], across[0]), f.mul(across[2], axis[0])));
    side[2] = static_cast<float>(f.sub(f.mul(axis[0], across[1]), f.mul(across[0], axis[1])));
    for (int k = 0; k < 3; ++k)
        row[k] = static_cast<float>(f.add(static_cast<float>(f.add(static_cast<float>(f.mul(cosine, across[k])), static_cast<float>(f.mul(side[k], sine)))), part[k]));
}
void cross(const Fpu& f, const float* a, const float* b, float* out) {
    const float x = static_cast<float>(f.sub(f.mul(a[1], b[2]), f.mul(a[2], b[1])));
    const float y = static_cast<float>(f.sub(f.mul(b[0], a[2]), f.mul(b[2], a[0])));
    const float z = static_cast<float>(f.sub(f.mul(a[0], b[1]), f.mul(a[1], b[0])));
    out[0] = x; out[1] = y; out[2] = z;
}
void normalise(const Fpu& f, float* v) {
    const float length = std::sqrt(f.lengthSquared(v));
    for (int k = 0; k < 3; ++k) v[k] = static_cast<float>(f.div(v[k], length));
}

// places: move by (speed + push) * step, turn by (spin + push spin) * step, rebuild the axes square; damp, cap, and count towards sleep
void movePlaceOf(const Fpu& f, const World& world, Body& body, float step) {
    Motion& m = *body.motion.get();
    float* rows = reinterpret_cast<float*>(&body.pose);                   // 3 axes, then the place
    float *side = rows, *up = rows + 3, *ahead = rows + 6, *place = rows + 9;                     // right, up, front, place
    float* v = xyz(m.speed);
    float* w = xyz(m.spin);
    const float *push = xyz(m.push), *pushSpin = xyz(m.pushSpin);
    for (int k = 0; k < 3; ++k) place[k] = static_cast<float>(f.add(place[k], static_cast<float>(f.mul(static_cast<float>(f.add(v[k], push[k])), step))));
    float axis[3];
    for (int k = 0; k < 3; ++k) axis[k] = static_cast<float>(f.mul(static_cast<float>(f.add(pushSpin[k], w[k])), kAngleScale));
    const float length = std::sqrt(f.lengthSquared(axis));
    if (length > kNoTurn) {
        for (int k = 0; k < 3; ++k) axis[k] = static_cast<float>(f.div(axis[k], length));
        const float angle = static_cast<float>(f.div(f.mul(length, step), kAngleScale));
        const float sine = static_cast<float>(std::sin(static_cast<double>(angle))), cosine = static_cast<float>(std::cos(static_cast<double>(angle)));   // fsin / fcos
        turnRow(f, ahead, axis, sine, cosine);
        turnRow(f, up, axis, sine, cosine);
        normalise(f, ahead);
        cross(f, up, ahead, side);
        normalise(f, side);
        cross(f, ahead, side, up);
    }
    const float keepSpin = f.kept(m.spinDamping, step), keepSpeed = f.kept(m.speedDamping, step);
    for (int k = 0; k < 3; ++k) { w[k] = static_cast<float>(f.mul(keepSpin, w[k])); v[k] = static_cast<float>(f.mul(v[k], keepSpeed)); }
    const float spin2 = f.lengthSquared(w), speed2 = f.lengthSquared(v);
    if (speed2 > f.mul(m.topSpeed, m.topSpeed)) { const float l = std::sqrt(speed2); for (int k = 0; k < 3; ++k) v[k] = static_cast<float>(f.mul(static_cast<float>(f.div(v[k], l)), m.topSpeed)); }
    if (spin2 > f.mul(m.topSpin, m.topSpin)) { const float l = std::sqrt(spin2); for (int k = 0; k < 3; ++k) w[k] = static_cast<float>(f.mul(m.topSpin, static_cast<float>(f.div(w[k], l)))); }
    if (f.lengthSquared(w) > f.mul(world.sleepSpin, world.sleepSpin) || f.lengthSquared(v) > f.mul(world.sleepSpeed, world.sleepSpeed)) {
        body.flags &= ~(kResting | kAsleep);
        body.stepsToSleep = world.stepsToSleep;
    } else if (--body.stepsToSleep < 0) {                                 // slow for long enough: slower still, and resting
        for (int k = 0; k < 3; ++k) { v[k] = static_cast<float>(f.mul(v[k], kSleepDamp)); w[k] = static_cast<float>(f.mul(w[k], kSleepDamp)); }
        body.flags |= kResting;
    }
    m.push = {};
    m.pushSpin = {};
    m.force = {};
    m.torque = {};
}

// esi / ebx = world, [esp+4] = step; pops the step. The precision of the caller's x87 decides the rounding.
template <bool kSpeeds> void integrate(Cpu& c) {
    const u32 pc = (c.cw >> 8) & 3u;
    if ((c.cw & 0xC00) || pc == 1) { x32::core_fn(kSpeeds ? game::exe::fn::physics::moveSpeeds : game::exe::fn::physics::movePlaces)(c); return; }   // rounding not to nearest: as translated
    const Fpu f{pc == 0};
    World& world = *x32::gp<World>(kSpeeds ? c.esi : c.ebx);
    const float step = x32::mf(c.esp + 4);
    if (kSpeeds || world.movable.count != 0)
        for (Body& body : world.movable)
            if (!body.is(kAsleep)) { if (kSpeeds) moveSpeedsOf(f, world, body, step); else movePlaceOf(f, world, body, step); }
    c.esp += 8;
}

x32::Rep rows[] = {
    {0xC41550, "motion_bodies", "bodies_speeds", &integrate<true>},
    {0xC5B1B0, "motion_bodies", "bodies_positions", &integrate<false>},
};
const bool installed = [] { for (x32::Rep& r : rows) x32::rep_own(&r); return true; }();
}  // namespace
}  // namespace game::physics
extern "C" int x64_keep_physics_integrate() { return game::physics::installed; }
