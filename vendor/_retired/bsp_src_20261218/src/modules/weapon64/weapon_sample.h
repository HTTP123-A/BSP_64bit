// weapon_sample.h - one weapon calculation as plain words: what went in and what came out (stage 11 lane D). The worker (x86) writes down real
// calculations of the game, BSP.exe (x64) does them again with the same library and compares the bits. Also the file format of the offline proof.
#pragma once
#include <cstring>
#include "weapon_turret.h"
#include "weapon_spread.h"
#include "weapon_gunners.h"
#include "weapon_flight.h"

namespace weapon64 {

enum class Kind : uint32_t { Step, Order, Allows, Meeting, Lead, TurretAngles, GravityArc, Drift, NewError, WorthFiring, Shot, Tube, Angles, NavalAim, DepthCharge, SpotFire, TorpedoAim, TorpedoRun, ShellStep, BombStep, TorpedoStep, Count };
inline const char* kind_name(uint32_t k) {
    static const char* const n[] = {"turret step", "turret order", "arc allows", "meeting point", "lead", "turret angles", "gravity arc", "error drift", "new error", "worth firing", "scattered shot", "tube angle", "angles", "naval aim", "depth charge", "spot gunner", "torpedo aim", "torpedo run", "shell step", "bomb step", "torpedo step"};
    return k < static_cast<uint32_t>(Kind::Count) ? n[k] : "?";
}
constexpr uint32_t kSampleArcs = 10;                       // a mount with more sectors is not written down

struct Sample {                                            // 320 B
    volatile uint32_t seq;                                 // used by the ring
    uint32_t kind, precision, used;
    uint32_t in[64], out[12];
};
static_assert(sizeof(Sample) == 320, "Sample");

inline uint32_t bits(float f) { uint32_t b; std::memcpy(&b, &f, 4); return b; }
inline uint32_t bits(uint32_t v) { return v; }
inline uint32_t bits(int32_t v) { return static_cast<uint32_t>(v); }
inline uint32_t bits(bool v) { return v ? 1u : 0u; }
// the same bits, or both not a number (which NaN it is means nothing)
inline bool same(uint32_t a, uint32_t b) { return a == b || ((a & 0x7FFFFFFF) > 0x7F800000 && (b & 0x7FFFFFFF) > 0x7F800000); }

class Words {                                              // writes or reads a row of words in order
public:
    explicit Words(uint32_t* at) : at_(at), first_(at) {}
    uint32_t count() const { return static_cast<uint32_t>(at_ - first_); }
    template <class T> void put(T v) { *at_++ = bits(v); }
    void put(double v) { std::memcpy(at_, &v, 8); at_ += 2; }
    void put(const Vec3& v) { put(v.x); put(v.y); put(v.z); }
    void put(const TurretAngles& a) { put(a.yaw); put(a.pitch); }
    void put(const PitchYaw& a) { put(a.pitch); put(a.yaw); }
    void put(const Axes& a) { put(a.right); put(a.up); put(a.forward); }
    void put(const TurretArcs& a) { put(a.count); std::memcpy(at_, a.arc, sizeof(TurretArc) * a.count); at_ += 5 * a.count; }
    float f() { float v; std::memcpy(&v, at_++, 4); return v; }
    uint32_t u() { return *at_++; }
    double d() { double v; std::memcpy(&v, at_, 8); at_ += 2; return v; }
    Vec3 vec() { Vec3 v; v.x = f(); v.y = f(); v.z = f(); return v; }
    TurretAngles turret() { TurretAngles a; a.yaw = f(); a.pitch = f(); return a; }
    PitchYaw pitch_yaw() { PitchYaw a; a.pitch = f(); a.yaw = f(); return a; }
    Axes axes() { Axes a; a.right = vec(); a.up = vec(); a.forward = vec(); return a; }
    TurretArcs arcs() { TurretArcs a; a.count = u(); if (a.count > kSampleArcs) a.count = kSampleArcs; a.arc = reinterpret_cast<const TurretArc*>(at_); at_ += 5 * a.count; return a; }
private:
    uint32_t *at_, *first_;
};

namespace detail {
template <class Reg> inline void do_again(Kind kind, Words in, Words out) {
    switch (kind) {
    case Kind::Step: {
        TurretMotion m{}; m.settled = in.turret(); m.target = in.turret();
        const TurretSpeed speed{in.f(), in.f()}; const float dt = in.f(); const bool slows = in.u() != 0; const TurretArcs arcs = in.arcs();
        const TurretStep s = begin_turret_step(m, speed);
        if (!s.there) finish_turret_step<Reg>(m, s, speed, arcs, slows, dt);
        out.put(m.now); out.put(m.target); break;
    }
    case Kind::Order: {
        const TurretAngles wish = in.turret(); const TurretSpeed speed{in.f(), in.f()}; const TurretArcs arcs = in.arcs(); TurretAngles target;
        const bool ok = accepts_target<Reg>(arcs, speed, wish, target);
        out.put(ok); out.put(target); break;
    }
    case Kind::Allows: { const TurretAngles a = in.turret(); const uint32_t what = in.u(); out.put(arc_allows<Reg>(in.arcs(), a.yaw, a.pitch, what)); break; }
    case Kind::Meeting: {
        const Vec3 gun = in.vec(), target = in.vec(); const float speed = in.f(); const Vec3 v = in.vec(); Vec3 p{};
        out.put(meeting_point<Reg>(gun, target, speed, v, p)); out.put(p); break;
    }
    case Kind::Lead: {
        LeadRequest q; q.gun = in.vec(); q.target = in.vec(); q.targetVelocity = in.vec(); q.targetTurning = in.vec(); q.ownVelocity = in.vec();
        q.shellSpeed = in.f(); q.extraTime = in.f(); q.extraTimePerKm = in.f(); q.onWater = in.u() != 0;
        const Lead l = lead_target<Reg>(q); out.put(l.point); out.put(l.distance); break;
    }
    case Kind::TurretAngles: { const Vec3 p = in.vec(), gun = in.vec(); out.put(turret_angles_to<Reg>(p, gun, in.axes())); break; }
    case Kind::GravityArc: {
        const Vec3 t = in.vec(), gun = in.vec(); const float speed = in.f(); const bool local = in.u() != 0; const Axes a = in.axes(); PitchYaw r{};
        out.put(gravity_arc<Reg>(t, gun, speed, local ? &a : nullptr, r)); out.put(r); break;
    }
    case Kind::Drift: {
        AimError e{in.f(), in.f(), in.f(), in.f(), in.f()}; const float dt = in.f(), distance = in.f(); const PitchYaw wanted = in.pitch_yaw();
        drift_error(e, dt, distance);
        out.put(e.timeLeft); out.put(e.yaw); out.put(e.pitch); out.put(e.yawRate); out.put(e.pitchRate); out.put(with_error(wanted, e)); break;
    }
    case Kind::NewError: {
        const int32_t level = static_cast<int32_t>(in.u()); const float part = in.f(); const double r1 = in.d(), r2 = in.d(); AimError e{}; const float yaw = in.f(), pitch = in.f(); e.yaw = in.f(); e.pitch = in.f();
        e.timeLeft = next_error_after<Reg>(r1, level);
        out.put(e.timeLeft); out.put(error_size<Reg>(part, r2)); start_new_error(e, yaw, pitch); out.put(e.yawRate); out.put(e.pitchRate); break;
    }
    case Kind::WorthFiring: { const float range = in.f(), distance = in.f(); const PitchYaw turret = in.pitch_yaw(); out.put(worth_firing<Reg>(range, distance, turret, in.pitch_yaw())); break; }
    case Kind::Shot: { const Axes a = in.axes(); const float turn = in.f(); out.put(scattered_shot({a.right, a.up, a.forward}, {turn, in.f()})); break; }
    case Kind::Tube: { const float spread = in.f(); const uint32_t tubes = in.u(); out.put(tube_angle<Reg>(spread, static_cast<int32_t>(tubes), static_cast<int32_t>(in.u()))); break; }
    case Kind::Angles: {
        const float a = in.f(), b = in.f(); out.put(wrap_angle(a)); out.put(angle_difference(a, b)); out.put(angle_sum(a, b));
        const float x0 = in.f(), y0 = in.f(), x1 = in.f(), y1 = in.f(); out.put(ramp<Reg>(x0, y0, x1, y1, in.f())); break;
    }
    case Kind::NavalAim: {
        const PitchYaw a = in.pitch_yaw(); const float yaw = in.f(), pitch = in.f();
        out.put(yaw + a.yaw); out.put(naval_pitch<Reg>(pitch + a.pitch, in.u() != 0)); break;
    }
    case Kind::DepthCharge: {
        DepthChargeRequest q; q.ship = in.vec(); q.submarine = in.vec(); q.submarineVelocity = in.vec(); q.sinkSpeed = in.f(); q.radius = in.f();
        const DepthChargeAim a = depth_charge_aim<Reg>(q); out.put(a.surfaced); out.put(a.close); out.put(a.toMeeting2); break;
    }
    case Kind::SpotFire: {
        const bool firing = in.u() != 0; const Vec3 spot = in.vec(), muzzle = in.vec(); const float range = in.f(); const TurretAngles is = in.turret();
        out.put(keeps_firing<Reg>(firing, length_or_zero<Reg>(minus(spot, muzzle)), range, is, in.turret())); break;
    }
    case Kind::TorpedoAim: {
        const Vec3 tube = in.vec(), meeting = in.vec(), forward = in.vec(); const float ahead = in.f(), extra = in.f(), range = in.f(); const Axes toShip = in.axes(); const float search = in.f();
        TorpedoCourse c; torpedo_course<Reg>(tube, meeting, forward, ahead, extra, range, c); const float yaw = tube_yaw_for<Reg>(c.direction, toShip);
        out.put(c.aim.x); out.put(c.aim.z); out.put(yaw); out.put(nearest_firing_yaw<Reg>(in.arcs(), yaw, search)); break;
    }
    case Kind::TorpedoRun: {                               // out: yaw, end, crosses, crossing, dangerous
        const Vec3 tube = in.vec(), forward = in.vec(); const Point2 aim{in.f(), in.f()}; const float yaw = in.f(), wanted = in.f(), speed = in.f(); const OtherShip s{in.vec(), in.f(), in.f()}; const Vec3 v = in.vec();
        const TorpedoRun r = torpedo_run<Reg>(tube, forward, aim, yaw, wanted); Point2 at{0, 0}; const bool crosses = torpedo_crosses<Reg>(tube, r, s, at);
        out.put(r.yaw); out.put(r.end.x); out.put(r.end.z); out.put(crosses); out.put(at.x); out.put(at.z); out.put(crosses && too_close_to_fire<Reg>(tube, speed, s, v, at)); break;
    }
    case Kind::ShellStep: {
        Vec3 v = in.vec(); const bool water = in.u() != 0, falls = in.u() != 0; const float dt = in.f();
        if (water) water_brakes(v, dt); else if (falls) shell_falls<Reg>(v, dt);
        out.put(v); break;
    }
    case Kind::BombStep: {
        Vec3 v = in.vec(); Axes a = in.axes(); const Vec3 push = in.vec(); const bool falls = in.u() != 0;
        bomb_flies<Reg>(v, a, push, falls, in.f()); out.put(v); out.put(a); break;
    }
    case Kind::TorpedoStep: {
        Vec3 v = in.vec(); Axes a = in.axes(); const TorpedoLaw law{in.f(), in.f(), in.f(), in.f(), in.f(), in.f(), in.f()};
        const bool on = in.u() != 0, dives = in.u() != 0; const PitchYaw wanted = in.pitch_yaw(); const float pitchRate = in.f(), yawRate = in.f(); const PitchYaw is = in.pitch_yaw();
        const float fx = in.f(), fz = in.f(), heading = in.f(), y = in.f(), wave = in.f(), turnFactor = in.f(), pushFactor = in.f();
        torpedo_step<Reg>(v, a, law, {on, dives, wanted, pitchRate, yawRate}, is, arc_tangent(fx, fz), heading, y, wave, turnFactor, pushFactor, in.f()); out.put(v); out.put(a); break;
    }
    default: break;
    }
}
}
// does the calculation of `s` again. Returns the number of the first different word, 12 = all the same
inline uint32_t check_again(const Sample& s, uint32_t (&answer)[12]) {
    uint32_t in[64]; std::memcpy(in, s.in, sizeof in);
    std::memset(answer, 0, sizeof answer);
    if (s.kind >= static_cast<uint32_t>(Kind::Count)) return 0;
    const bool angles = s.kind == static_cast<uint32_t>(Kind::Step) || s.kind == static_cast<uint32_t>(Kind::Order) || s.kind == static_cast<uint32_t>(Kind::Allows);
    if (s.precision == static_cast<uint32_t>(Precision::Double)) detail::do_again<Double>(static_cast<Kind>(s.kind), Words(in), Words(answer));
    else if (angles) detail::do_again<AngleSingle>(static_cast<Kind>(s.kind), Words(in), Words(answer));
    else detail::do_again<Single>(static_cast<Kind>(s.kind), Words(in), Words(answer));
    for (uint32_t i = 0; i < 12; i++) if (!same(answer[i], s.out[i])) return i;
    return 12;
}

}  // namespace weapon64
