// weapon64_exe.h - between the game's memory and the clean weapon code in modules\weapon64 (claude_sub world_projectiles, stage 11 lane D, 14/12/2026).
// CHUA THU in game. Every function reads the exe's objects, calls the library, writes the same words as the exe's function. Offsets live only here.
// Sample* (may be null) gets the calculation written down, kind = Kind::Count means nothing was written.
#pragma once
#include <intrin.h>
#include "../../modules/weapon64/weapon_sample.h"

namespace weapon64::exe {
using u32 = uint32_t; using u8 = uint8_t;

template <class T> inline T& At(u32 a) { return *reinterpret_cast<T*>(a); }
inline float F(u32 a) { return At<const volatile float>(a); }
inline u32 U(u32 a) { return At<const volatile u32>(a); }
inline u8 B(u32 a) { return At<const volatile u8>(a); }
inline u32 A(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
template <class... T> inline u32 Call(u32 fn, u32 ecx, u32 edx, T... a) { return reinterpret_cast<u32(__fastcall*)(u32, u32, T...)>(fn)(ecx, edx, a...); }
template <class... T> inline double CallF(u32 fn, u32 ecx, u32 edx, T... a) { return reinterpret_cast<double(__fastcall*)(u32, u32, T...)>(fn)(ecx, edx, a...); }   // ST0 as it is
template <class... T> inline u32 Virtual(u32 obj, u32 slot, T... a) { return Call(U(U(obj) + slot), obj, 0, a...); }
inline bool IsKind(u32 obj, u32 kind) { return (Virtual(obj, 0x5C, kind) & 0xFF) != 0; }

// the precision of this thread's x87, like the exe's own code would have it
inline Precision ThreadPrecision() {
    unsigned short cw = 0;
    __asm fnstcw cw
    return cw & 0x300 ? Precision::Double : Precision::Single;
}

enum : u32 {
    kEntityPlaceRefresh = ::game::exe::fn::entity::refreshWorld, kNodeRefresh = ::game::exe::fn::node::refreshWorld, kGameSettings = ::game::exe::fn::settings::get, kGrowArray = ::game::exe::fn::mountArray::resize,
    kAffineInverse = ::game::exe::fn::math::invertAffine, kEntityInverse = ::game::exe::fn::entity::inverseOf, kEntityMatrix = ::game::exe::fn::other::BSP_EntityPose_GetWorldMatrix, kTransformInto = ::game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, kHandleTarget = ::game::exe::fn::crew::orderedTarget, kRoleIsComputer = ::game::exe::fn::entity::computerHolds, kSidesHostile = ::game::exe::fn::entity::areHostile,
    kRoleSlotIsComputer = ::game::exe::fn::entity::isComputerPlayer, kBotRestTimer = ::game::exe::fn::crew::rest, kRandom = ::game::exe::fn::random::between, kRandomBell = ::game::exe::fn::random::bell, kSetTarget = ::game::exe::fn::turningGun::orderAngles, kAimLevels = ::game::exe::var::skills::bullet, kZeroVector = ::game::exe::var::nowhere,
};

inline Vec3 ReadVec(u32 a) { return {F(a), F(a + 4), F(a + 8)}; }
inline void WriteVec(u32 a, const Vec3& v) { At<Vec3>(a) = v; }
inline Axes ReadAxes(u32 matrix) { return {ReadVec(matrix), ReadVec(matrix + 0x10), ReadVec(matrix + 0x20)}; }
inline Vec3 EntityPlace(u32 e) { if (!B(e + 0xC8)) Call(kEntityPlaceRefresh, e, 0); return ReadVec(e + 0xFC); }
inline Vec3 NodePlace(u32 n) { if (!(B(n + 0x5C) & 2)) Call(kNodeRefresh, n, 0); return ReadVec(n + 0x120); }

struct Record {                                            // writes into a Sample, if there is one
    Sample* s; Words in, out;
    Record(Sample* sample, Kind k, Precision p) : s(sample), in(sample ? sample->in : nullptr), out(sample ? sample->out : nullptr) {
        if (!s) return;
        std::memset(s->out, 0, sizeof s->out); s->kind = static_cast<u32>(k); s->precision = static_cast<u32>(p);
    }
    bool room(const TurretArcs& a, u32 most = kSampleArcs) { if (!s) return false; if (a.count <= most) return true; s->kind = static_cast<u32>(Kind::Count); s = nullptr; return false; }
    explicit operator bool() const { return s != nullptr; }
};

// ---------------------------------------------------------------------------------------------------------------- turrets
// the sectors of a mount: unit class + 94h = array of mounts, mount + 3Ch / 40h = sectors, number
inline TurretArcs ReadArcs(u32 mount) { return {&At<const TurretArc>(U(mount + 0x3C)), U(mount + 0x40)}; }
inline u32 MountOf(u32 gun) {
    const u32 list = U(U(gun + 0x3F0) + 0x538) + 0x94; const int32_t i = static_cast<int32_t>(U(gun + 0x38C));
    if (i >= static_cast<int32_t>(U(list + 4))) Call(kGrowArray, list, 0, static_cast<u32>(i + 1));
    return U(U(list) + 4 * i);
}

// 0x85AD80, s = gun + 310h. false = this turret does not move at all (unit or gun destroyed)
inline bool StepTurret(u32 s, float dt, TurretMotion& m, Sample* sample) {
    const u32 gun = s - 0x310;
    if (sample) sample->kind = static_cast<u32>(Kind::Count);
    if (B(U(s + 0xE0) + 0x5D) || B(s + 0xA8)) return false;
    m.settled = {F(s + 0x178), F(s + 0x17C)}; m.target = {F(s + 0x184), F(s + 0x188)};
    const TurretAngles wish = m.target;
    const u32 cls = U(s + 0xE4); const TurretSpeed speed{F(cls + 0x88), F(cls + 0x8C)};
    const TurretStep step = begin_turret_step(m, speed);
    if (step.there && !sample) return true;
    const Precision p = ThreadPrecision();
    TurretArcs arcs; bool slows = false;
    if (!step.there) {
        arcs = ReadArcs(MountOf(gun)); slows = !IsKind(gun, 0x23);
        with_angle_precision(p, [&](auto r) { finish_turret_step<decltype(r)>(m, step, speed, arcs, slows, dt); });
    }
    if (Record w(sample, Kind::Step, p); w.room(arcs)) {
        w.in.put(m.settled); w.in.put(wish); w.in.put(speed.yaw); w.in.put(speed.pitch); w.in.put(dt); w.in.put(slows); w.in.put(arcs); w.out.put(m.now); w.out.put(m.target);
    }
    return true;
}
inline void WriteStep(u32 s, const TurretMotion& m) {
    At<float>(s + 0x170) = m.now.yaw; At<float>(s + 0x174) = m.now.pitch;
    if (U(s + 0x184) != bits(m.target.yaw)) At<float>(s + 0x184) = m.target.yaw;         // nearly always wrapped already: leave the line alone
    if (U(s + 0x188) != bits(m.target.pitch)) At<float>(s + 0x188) = m.target.pitch;
}
// 0x859920, s = gun + 310h
inline TurretAngles SettledAngles(u32 s) { TurretMotion m{}; m.now = {F(s + 0x170), F(s + 0x174)}; settle_turret(m); return m.settled; }
inline void WriteSettled(u32 s, const TurretAngles& a) { At<TurretAngles>(s + 0x178) = a; }

// 0x7F5FC0 (may turn), 0x7F60A0 (may fire)
inline bool ArcAllows(u32 mount, float yaw, float pitch, u32 what, Sample* sample) {
    const Precision p = ThreadPrecision(); const TurretArcs arcs = ReadArcs(mount);
    const bool ok = with_angle_precision(p, [&](auto r) { return arc_allows<decltype(r)>(arcs, yaw, pitch, what); });
    if (Record w(sample, Kind::Allows, p); w.room(arcs)) { w.in.put(yaw); w.in.put(pitch); w.in.put(what); w.in.put(arcs); w.out.put(ok); }
    return ok;
}
// 0x85ABA0 (an order: needs a turret that turns) and 0x85A8B0 (only asks)
inline bool OrderTurret(u32 gun, float yaw, float pitch, bool onlyAsk, TurretAngles& target, Sample* sample) {
    const Precision p = ThreadPrecision(); const TurretArcs arcs = ReadArcs(MountOf(gun)); const u32 cls = U(gun + 0x3F4);
    const TurretSpeed speed = onlyAsk ? TurretSpeed{1.0f, 1.0f} : TurretSpeed{F(cls + 0x88), F(cls + 0x8C)};
    const bool ok = with_angle_precision(p, [&](auto r) { return accepts_target<decltype(r)>(arcs, speed, {yaw, pitch}, target); });
    if (Record w(sample, Kind::Order, p); w.room(arcs)) { w.in.put(yaw); w.in.put(pitch); w.in.put(speed.yaw); w.in.put(speed.pitch); w.in.put(arcs); w.out.put(ok); w.out.put(target); }
    return ok;
}
inline void WriteOrder(u32 gun, bool ok, const TurretAngles& target) {
    At<float>(gun + 0x4A0) = -1.0f;
    if (ok) { At<float>(gun + 0x494) = target.yaw; At<float>(gun + 0x498) = target.pitch; }
}

// ---------------------------------------------------------------------------------------------------------------- aiming
// 0x8FBB00
inline bool MeetingPoint(u32 gun, u32 target, float speed, u32 velocity, Vec3& point, Sample* sample) {
    const Precision p = ThreadPrecision(); const Vec3 g = ReadVec(gun), t = ReadVec(target), v = ReadVec(velocity); point = {};
    const bool ok = with_precision(p, [&](auto r) { return meeting_point<decltype(r)>(g, t, speed, v, point); });
    if (Record w(sample, Kind::Meeting, p); w) { w.in.put(g); w.in.put(t); w.in.put(speed); w.in.put(v); w.out.put(ok); w.out.put(point); }
    return ok;
}
// 0x901C20: gun = place, target = entity
inline Lead LeadTarget(const Vec3& gun, u32 target, float speed, const Vec3& ownVelocity, Sample* sample) {
    const Precision p = ThreadPrecision(); LeadRequest q{}; q.gun = gun; q.ownVelocity = ownVelocity; q.shellSpeed = speed;
    if (!(2.0f > speed)) {
        alignas(16) Vec3 now;
        Virtual(target, 0x34, A(&now));
        q.targetVelocity = now;
        if (IsKind(target, 0xF)) q.targetTurning = ReadVec(target + 0xAF8);
        q.onWater = IsKind(target, 6);
        const u32 settings = Call(kGameSettings, 0, 0); q.extraTime = F(settings + 0x758); q.extraTimePerKm = F(settings + 0x75C);
    }
    q.target = EntityPlace(target);
    const Lead l = with_precision(p, [&](auto r) { return lead_target<decltype(r)>(q); });
    if (Record w(sample, Kind::Lead, p); w) {
        w.in.put(q.gun); w.in.put(q.target); w.in.put(q.targetVelocity); w.in.put(q.targetTurning); w.in.put(q.ownVelocity); w.in.put(q.shellSpeed); w.in.put(q.extraTime); w.in.put(q.extraTimePerKm); w.in.put(q.onWater);
        w.out.put(l.point); w.out.put(l.distance);
    }
    return l;
}
// 0x8FDAF0: turret angles of `gun` (entity) to a point; place = of its muzzle node
inline PitchYaw TurretAnglesTo(const Vec3& point, const Vec3& place, u32 toShipMatrix, Sample* sample) {
    const Precision p = ThreadPrecision(); const Axes toShip = ReadAxes(toShipMatrix);
    const PitchYaw a = with_precision(p, [&](auto r) { return turret_angles_to<decltype(r)>(point, place, toShip); });
    if (Record w(sample, Kind::TurretAngles, p); w) { w.in.put(point); w.in.put(place); w.in.put(toShip); w.out.put(a); }
    return a;
}
// 0x955630: pose = entity whose axes the angles are for, 0 = the world
inline bool GravityArc(u32 pose, u32 target, u32 gun, float speed, PitchYaw& turret, Sample* sample) {
    const Precision p = ThreadPrecision(); const Vec3 t = ReadVec(target), g = ReadVec(gun); Axes toShip{};
    if (pose) {
        if (!B(pose + 0x10C)) { Call(kEntityPlaceRefresh, pose, 0); Call(kAffineInverse, pose + 0x110, pose + 0xCC); At<u8>(pose + 0x10C) = 1; }
        toShip = ReadAxes(pose + 0x110);
    }
    const bool ok = with_precision(p, [&](auto r) { return gravity_arc<decltype(r)>(t, g, speed, pose ? &toShip : nullptr, turret); });
    if (Record w(sample, Kind::GravityArc, p); w) { w.in.put(t); w.in.put(g); w.in.put(speed); w.in.put(pose != 0); w.in.put(toShip); w.out.put(ok); w.out.put(turret); }
    return ok;
}

inline AimError ReadError(u32 bot) { return {F(bot + 0x60), F(bot + 0x64), F(bot + 0x68), F(bot + 0x6C), F(bot + 0x70)}; }
inline void WriteError(u32 bot, const AimError& e) { At<AimError>(bot + 0x60) = e; }
inline void RecordDrift(Sample* sample, const AimError& before, float dt, float distance, const PitchYaw& wanted, const AimError& after, const PitchYaw& aim) {
    if (Record w(sample, Kind::Drift, ThreadPrecision()); w) {
        for (const AimError* e : {&before, &after}) { Words& to = e == &before ? w.in : w.out; to.put(e->timeLeft); to.put(e->yaw); to.put(e->pitch); to.put(e->yawRate); to.put(e->pitchRate); }
        w.in.put(dt); w.in.put(distance); w.in.put(wanted); w.out.put(aim);
    }
}

// where a gunner's gun points at (its aim without error) and how far that is
struct AimPoint { Vec3 point; float distance; PitchYaw turret; };
inline PitchYaw AnglesFromMuzzle(u32 gun, const Vec3& point) { const Vec3 place = NodePlace(U(gun + 0x3CC)); return TurretAnglesTo(point, place, Call(kEntityInverse, U(gun + 0x3F0), 0), nullptr); }

// 0x902920 GunBot_LeadAimTick: a gunner of a light gun follows its target. bot + 34h level, 38h target handle, 50h unit, 5Ch gun, 60h..70h AimError.
// The order of the calls (random numbers!) is the exe's.
inline u32 LeadAimTick(u32 bot, float dt, Sample* sample) {
    if (sample) sample->kind = static_cast<u32>(Kind::Count);
    const u32 handle = bot + 0x38;
    const auto target = [bot] { return Virtual(bot, 0x44); };
    {                                                      // still a target? it lives, we live, the sides are hostile
        const u32 t = Call(kHandleTarget, handle, 0), unit = U(bot + 0x50); bool keep = false;
        if (t && !B(t + 0x5D) && unit) {
            const u32 up = U(unit + 0x3C);
            keep = up && !B(up + 0x5D) && Call(kSidesHostile, U(unit + 0x54), U(t + 0x54)) != 0;
        }
        if (!keep) Virtual(bot, 0x38, 0u);
    }
    Call(kBotRestTimer, bot, 0, dt, U(bot + 0x5C));
    const u32 unit = U(bot + 0x50), role = U(unit + 0x1AC);
    if (role != 8 && !(Call(kRoleSlotIsComputer, unit, 0, role) & 0xFF)) return 0;
    if (!U(bot + 0x5C) || !target()) return 0;

    const u32 carrier = U(bot + 0x50) && IsKind(U(bot + 0x50), 5) ? U(bot + 0x50) : 0;
    u32 gun = U(bot + 0x5C); Lead lead;
    if (B(U(gun + 0x3F4) + 0x95) && carrier) {             // a gun on something that moves fast: its own speed goes with the shell
        const u32 shell = U(U(gun + 0x3F8) + 0x34); alignas(16) Vec3 own;
        const Vec3 velocity = ReadVec(Virtual(carrier, 0x34, A(&own)));
        const u32 t = target(); const float speed = F(shell + 0x50);
        lead = LeadTarget(EntityPlace(U(bot + 0x5C)), t, speed, velocity, nullptr);
    } else {
        const u32 shell = U(U(gun + 0x3F8) + 0x34);
        const Vec3 place = EntityPlace(gun);
        const u32 t = target();
        lead = LeadTarget(place, t, F(shell + 0x50), ReadVec(kZeroVector), nullptr);
    }
    const PitchYaw wanted = AnglesFromMuzzle(U(bot + 0x5C), lead.point);

    AimError error = ReadError(bot);
    error.timeLeft = error.timeLeft - dt;
    At<float>(bot + 0x60) = error.timeLeft;
    if (0.0f > error.timeLeft) {                           // time for a new error
        const Precision p = ThreadPrecision();
        const auto Level = [bot] { return U(kAimLevels) + (U(bot + 0x34) << 4); };          // + 0Ch: part of the target's size, + 14h: degrees
        const double wait = CallF(kRandom, 1, 0, 3.0f, 8.0f);
        error.timeLeft = with_precision(p, [&](auto r) { return next_error_after<decltype(r)>(wait, static_cast<int32_t>(U(bot + 0x34))); });
        At<float>(bot + 0x60) = error.timeLeft;
        float size = 0.0f;
        if (F(Level() + 0xC) > 0.0f) {                     // a point at the edge of the target: how far is it from where we aim
            alignas(16) Vec3 corner, box{0.8f, 0.5f, 0.8f}, zero{0, 0, 0}, edge = lead.point;
            Virtual(target(), 0x100, A(&corner), A(&box), A(&zero), -1.0f, 1.0f, 1.0f, 1.0f);
            const u32 matrix = Call(kEntityMatrix, target(), 0);
            Call(kTransformInto, A(&edge), A(&corner), matrix);
            edge.y = edge.y + 1.0f;
            const PitchYaw side = AnglesFromMuzzle(U(bot + 0x5C), edge);
            size = angle_sum(angle_difference(side.yaw, wanted.yaw), angle_difference(side.pitch, wanted.pitch)) * F(Level() + 0xC);
        }
        const double degrees = CallF(kRandom, 1, 0, 0.0f, F(Level() + 0x14));
        size = with_precision(p, [&](auto r) { return error_size<decltype(r)>(size, degrees); });
        if (Call(kHandleTarget, handle, 0) && IsKind(Call(kHandleTarget, handle, 0), 6)) {   // ships: better against a target of the computer / of a player
            const bool computer = (Call(kRoleIsComputer, Call(kHandleTarget, handle, 0), 0, 0u) & 0xFF) != 0;
            size = size / F(Call(kGameSettings, 0, 0) + (computer ? 0x750 : 0x754));
        }
        const float yaw = static_cast<float>(CallF(kRandomBell, 1, 0, 0.0f, size)), pitch = static_cast<float>(CallF(kRandomBell, 1, 0, 0.0f, size));
        start_new_error(error, yaw, pitch);
    }
    const AimError before = error;
    drift_error(error, dt, lead.distance);
    WriteError(bot, error);
    const PitchYaw aim = with_error(wanted, error);
    RecordDrift(sample, before, dt, lead.distance, wanted, error, aim);

    bool fire = false;
    gun = U(bot + 0x5C);
    const u32 ammo = U(gun + 0x3F8);
    if (ammo && U(ammo + 0x34) && (Call(kSetTarget, gun, 0, aim.yaw, aim.pitch) & 0xFF)) {
        gun = U(bot + 0x5C);
        const float range = F(U(U(gun + 0x3F8) + 0x34) + 0x60); const PitchYaw turret{F(gun + 0x484), F(gun + 0x480)};
        fire = with_precision(ThreadPrecision(), [&](auto r) { return worth_firing<decltype(r)>(range, lead.distance, turret, aim); });
        const u32 carries = U(gun + 0x3F0);
        if (carries && (B(carries + 0x634) & 1)) fire = false;
    }
    if (const u32 t = target()) Virtual(t, 0x5C, 2u);      // asked and not used by the exe, too
    // the exe leaves 25 / distance in the upper bytes of this argument; only the low byte means something
    return Virtual(U(bot + 0x5C), 0x1E8, (bits(25.0f / lead.distance) & 0xFFFFFF00u) | (fire ? 1u : 0u));
}

// ---------------------------------------------------------------------------------------------------------------- the shot itself (inside 0x730160)
inline Vec3 ScatteredShot(u32 muzzleMatrix, float turn, float out, Sample* sample) {
    const Axes a = ReadAxes(muzzleMatrix); const Vec3 d = scattered_shot({a.right, a.up, a.forward}, {turn, out});
    if (Record w(sample, Kind::Shot, ThreadPrecision()); w) { w.in.put(a); w.in.put(turn); w.in.put(out); w.out.put(d); }
    return d;
}
inline float TubeAngle(float spread, int32_t tubes, int32_t index, Sample* sample) {
    const Precision p = ThreadPrecision(); const float a = with_precision(p, [&](auto r) { return tube_angle<decltype(r)>(spread, tubes, index); });
    if (Record w(sample, Kind::Tube, p); w) { w.in.put(spread); w.in.put(tubes); w.in.put(index); w.out.put(a); }
    return a;
}

}  // namespace weapon64::exe
