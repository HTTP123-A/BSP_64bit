// weapon64_gunners.h - the computer's gunners in the exe's memory: naval guns, depth charges, torpedo tubes, gunners that aim at one spot of a ship
// (claude_sub world_projectiles, stage 11 lane D, group 2, 14/12/2026). CHUA THU in game. Same rules as weapon64_exe.h: read, ask the library, write.
// Every tick is cut into "what does the gunner want" (reads only, compare mode asks it, too) and "do it".
#pragma once
#include "weapon64_exe.h"
#include "../../modules/weapon64/weapon_gunners.h"

namespace weapon64::exe {

enum : u32 {
    kAvoidZones = ::game::exe::fn::zones::all, kAvoidZonesOf = ::game::exe::fn::zones::ofKind, kZonesLetPass = ::game::exe::fn::zones::lineIsFree, kIsAboveDepth = ::game::exe::fn::entity::isAtTorpedoDepth, kNewMemory = ::game::exe::fn::crt::newMemory, kSwimDepth = ::game::exe::fn::gun::torpedoDepthFor, kNewTorpedoOrder = ::game::exe::fn::shotOrder::torpedoOrder,
    kGiveShotOrder = ::game::exe::fn::gun::giveOrder, kNextSpread = ::game::exe::fn::crew::nextTorpedoSpread, kRandomBits = ::game::exe::fn::random::bits, kReconOfSide = ::game::exe::fn::entity::knowledgeOf, kNewNavalError = ::game::exe::fn::crew::newError,
    kDepthChargeLevels = ::game::exe::var::skills::depthCharge, kTorpedoLevels = ::game::exe::var::skills::torpedo, kSpotLevels = ::game::exe::var::skills::spot, kTubeSearch = ::game::exe::var::torpedoYawSearch,
};
// bot + 34h level, 38h handle of the ordered target, 50h the bot's unit; slots + 38h SetTarget, + 44h Target
inline u32 TargetOf(u32 bot) { return Virtual(bot, 0x44); }
inline u32 OrderedTarget(u32 bot) { return Call(kHandleTarget, bot + 0x38, 0); }
inline void ForgetTarget(u32 bot) { Virtual(bot, 0x38, 0u); }
// the target must live, the bot's unit must live, the sides must be hostile
inline void ForgetBadTarget(u32 bot) {
    const u32 t = OrderedTarget(bot), unit = U(bot + 0x50);
    if (t && !B(t + 0x5D) && unit) {
        const u32 up = U(unit + 0x3C);
        if (up && !B(up + 0x5D) && Call(kSidesHostile, U(unit + 0x54), U(t + 0x54))) return;
    }
    ForgetTarget(bot);
}
inline bool ComputerAims(u32 bot) { const u32 unit = U(bot + 0x50), role = U(unit + 0x1AC); return role == 8 || (Call(kRoleSlotIsComputer, unit, 0, role) & 0xFF); }
inline u32 ShellOf(u32 gun) { return U(U(gun + 0x3F8) + 0x34); }                  // the class of what it shoots
inline TurretAngles TurretOf(u32 gun) { return {F(gun + 0x480), F(gun + 0x484)}; }
inline bool Locked(u32 gun, u32 group) { const u32 ship = U(gun + 0x3F0); return ship && (U(ship + 0x634) & group); }   // the captain forbids this group of weapons
// the trigger takes a word whose low byte is the answer; the exe leaves rest of a number in the upper bytes
inline void Trigger(u32 gun, bool fire, u32 rest = 0) { Virtual(gun, 0x1E8, (rest & 0xFFFFFF00u) | (fire ? 1u : 0u)); }

// ---------------------------------------------------------------------------------------------------------------- 0x9030C0: naval guns
// bot + 58h / 5Ch error yaw / pitch, 64h when to make a new one, 68h gun
inline TurretAngles NavalAngles(u32 bot, const Vec3& point, float errorYaw, float errorPitch, u32 target, Sample* sample) {
    const PitchYaw a = AnglesFromMuzzle(U(bot + 0x68), point); const bool plane = IsKind(target, 0xF); const Precision p = ThreadPrecision();
    const TurretAngles t{errorYaw + a.yaw, with_precision(p, [&](auto r) { return naval_pitch<decltype(r)>(errorPitch + a.pitch, plane); })};
    if (Record w(sample, Kind::NavalAim, p); w) { w.in.put(a); w.in.put(errorYaw); w.in.put(errorPitch); w.in.put(plane); w.out.put(t); }
    return t;
}
inline void NavalGunTick(u32 bot, float dt, Sample* sample) {
    ForgetBadTarget(bot);
    Call(kBotRestTimer, bot, 0, dt, U(bot + 0x68));
    const u32 gun = U(bot + 0x68);
    if (!ComputerAims(bot) || !gun) return;
    const u32 target = TargetOf(bot);
    if (!target) return;
    const u32 unit = U(bot + 0x50), shell = ShellOf(gun);
    alignas(16) Vec3 own{}; Vec3 velocity{};
    if (B(U(gun + 0x3F4) + 0x95) && unit && IsKind(unit, 5)) velocity = ReadVec(Virtual(unit, 0x34, A(&own)));   // the shell keeps the ship's speed
    else velocity = ReadVec(kZeroVector);
    const Lead lead = LeadTarget(EntityPlace(gun), target, F(shell + 0x50), velocity, nullptr);
    const TurretAngles wanted = NavalAngles(bot, lead.point, F(bot + 0x58), F(bot + 0x5C), target, sample);
    Call(kSetTarget, gun, 0, wanted.yaw, wanted.pitch);
    if (F(gun + 0x474) > F(bot + 0x64)) Call(kNewNavalError, bot, 0);
    const TurretAngles is = TurretOf(gun);
    u32 rest = bits(lead.distance); bool fire = false;
    if (inside({F(shell + 0x58), F(shell + 0x60)}, lead.distance)) {
        const float offYaw = off_by(is.yaw, wanted.yaw);
        rest = bits(kOneDegree > offYaw ? off_by(is.pitch, wanted.pitch) : offYaw);
        fire = points_at(is, wanted) && !Locked(gun, 1);
    }
    Trigger(gun, fire, rest);
}

// ---------------------------------------------------------------------------------------------------------------- 0x8FC080: depth charges
// bot + 58h thrower, 5Ch time to the next look, 60h pause after a drop
inline DepthChargeAim AimDepthCharge(u32 bot, u32 target, Sample* sample) {
    const u32 gun = U(bot + 0x58), level = U(kDepthChargeLevels) + U(bot + 0x34) * 20; alignas(16) Vec3 v{};
    DepthChargeRequest q; q.sinkSpeed = F(ShellOf(gun) + 0xDC); q.ship = EntityPlace(U(bot + 0x50)); q.submarine = EntityPlace(target); q.radius = F(level + 0xC);
    q.submarineVelocity = ReadVec(Virtual(target, 0x34, A(&v)));
    const Precision p = ThreadPrecision(); const DepthChargeAim a = with_precision(p, [&](auto r) { return depth_charge_aim<decltype(r)>(q); });
    if (Record w(sample, Kind::DepthCharge, p); w) {
        w.in.put(q.ship); w.in.put(q.submarine); w.in.put(q.submarineVelocity); w.in.put(q.sinkSpeed); w.in.put(q.radius); w.out.put(a.surfaced); w.out.put(a.close); w.out.put(a.toMeeting2);
    }
    return a;
}
inline void DepthChargeTick(u32 bot, float dt, Sample* sample) {
    ForgetBadTarget(bot);
    const u32 gun = U(bot + 0x58);
    Call(kBotRestTimer, bot, 0, dt, gun);
    const bool pausing = F(bot + 0x60) > 0.0f;
    if (pausing) At<float>(bot + 0x60) = F(bot + 0x60) - dt;
    if (!ComputerAims(bot) || !gun) return;
    const u32 target = TargetOf(bot);
    if (!target) return;
    const float look = F(bot + 0x5C) - dt;
    At<float>(bot + 0x5C) = look;
    if (look > 0.0f) return;
    At<float>(bot + 0x5C) = 0.1f;
    const DepthChargeAim a = AimDepthCharge(bot, target, sample);
    if (a.surfaced) { Virtual(gun, 0x1E8, 0u); return; }
    const bool fire = a.close && !(F(bot + 0x60) > 0.0f) && !Locked(gun, 8);
    Trigger(gun, fire, bits(a.toMeeting2));
    if (!fire) return;
    if (!pausing) At<float>(bot + 0x60) = F(bot + 0x60) - dt;
    const u32 level = U(kDepthChargeLevels) + U(bot + 0x34) * 20;
    if (F(level + 0x14) > F(bot + 0x60)) At<float>(bot + 0x60) = static_cast<float>(CallF(kRandom, 1, 0, F(level + 0x18), F(level + 0x1C)));
}

// ---------------------------------------------------------------------------------------------------------------- 0x8FFA20: a gunner that aims at one spot of a ship
// bot + 58h fires, 59h wants to fire, 5Ch how long still; 68h gun, 6Ch time to the next spot, 70h / 74h angles, 78h spot in the target's axes,
// 84h error in degrees, 88h / 8Ch time between two spots, 90h range
inline Vec3 SpotInWorld(u32 bot, u32 target) {
    const Vec3 origin = EntityPlace(target), spot = ReadVec(bot + 0x78); const Axes a = ReadAxes(target + 0xCC);
    return with_precision(ThreadPrecision(), [&](auto r) { return placed<decltype(r)>(spot, a, origin); });
}
inline FiringWish ReadWish(u32 bot) { return {B(bot + 0x58) != 0, B(bot + 0x59) != 0, F(bot + 0x5C)}; }
// does it want to fire? spot = in the world
inline bool WantsToFire(u32 bot, bool firing, const Vec3& spot, Sample* sample) {
    const u32 gun = U(bot + 0x68); const Vec3 muzzle = NodePlace(U(gun + 0x3CC)); const TurretAngles is = TurretOf(gun), wanted{F(bot + 0x70), F(bot + 0x74)};
    const float range = F(bot + 0x90); const Precision p = ThreadPrecision();
    const bool yes = with_precision(p, [&](auto r) { return keeps_firing<decltype(r)>(firing, length_or_zero<decltype(r)>(minus(spot, muzzle)), range, is, wanted); });
    if (Record w(sample, Kind::SpotFire, p); w) { w.in.put(firing); w.in.put(spot); w.in.put(muzzle); w.in.put(range); w.in.put(is); w.in.put(wanted); w.out.put(yes); }
    return yes;
}
inline void SpotGunTick(u32 bot, float dt, Sample* sample) {
    ForgetBadTarget(bot);
    const u32 gun = U(bot + 0x68);
    Call(kBotRestTimer, bot, 0, dt, gun);
    if (!ComputerAims(bot)) return;
    if (OrderedTarget(bot) && gun && U(gun + 0x3F0)) {
        const u32 guard = Virtual(U(gun + 0x3F0), 0x114);
        if (guard && !B(guard + 0x221)) ForgetTarget(bot);
    }
    if (!gun) return;
    const u32 target = TargetOf(bot);
    if (!target) return;
    Vec3 spot = SpotInWorld(bot, target);
    const float left = F(bot + 0x6C) - dt;
    At<float>(bot + 0x6C) = left;
    if (0.0f > left) {                                     // another spot
        const u32 level = U(kSpotLevels) + U(bot + 0x34) * 36;
        alignas(16) Vec3 found, box{0.6f, 0.6f, 0.6f};
        WriteVec(bot + 0x78, ReadVec(Virtual(target, 0x100, A(&found), A(&box), u32{kZeroVector}, F(level + 0x20), F(level + 0x24), F(level + 0x28), F(level + 0x2C))));
        spot = SpotInWorld(bot, target);
        const PitchYaw a = AnglesFromMuzzle(gun, spot); const Precision p = ThreadPrecision();
        const auto Wrong = [&](float angle) { const double degrees = CallF(kRandom, 1, 0, 0.0f, F(bot + 0x84)); return with_precision(p, [&](auto r) { return with_degrees<decltype(r)>(angle, degrees); }); };
        At<float>(bot + 0x70) = Wrong(a.yaw);
        At<float>(bot + 0x74) = Wrong(a.pitch);
        At<float>(bot + 0x6C) = static_cast<float>(CallF(kRandom, 1, 0, F(bot + 0x88), F(bot + 0x8C)));
    }
    Call(kSetTarget, gun, 0, F(bot + 0x70), F(bot + 0x74));
    FiringWish w = ReadWish(bot);
    const bool wish = WantsToFire(bot, w.firing, spot, sample);
    wish_to_fire(w, wish, dt);                             // 0x8FEF40
    At<u8>(bot + 0x58) = w.firing; At<u8>(bot + 0x59) = w.wished; At<float>(bot + 0x5C) = w.wait;
    Virtual(gun, 0x1E8, static_cast<u32>(w.firing));
}

// ---------------------------------------------------------------------------------------------------------------- 0x8FFF20: torpedo tubes
// bot + 58h tube, 5Ch time to the next look, 60h yaw, 64h its submarine or 0, 68h extra range
struct TorpedoPlan { enum What { TooFar, NoMeeting, NoYaw, Turn } what; Vec3 tube; TorpedoCourse course; float wantedYaw, yaw, speed; };
inline TorpedoPlan PlanTorpedo(u32 bot, u32 target, Sample* sample) {
    TorpedoPlan t{}; const u32 gun = U(bot + 0x58), ship = U(gun + 0x3C); const Precision p = ThreadPrecision();
    t.tube = EntityPlace(gun); t.speed = F(ShellOf(gun) + 0xE4);
    const Vec3 place = EntityPlace(target); const float extra = F(bot + 0x68), range = F(ship + 0x44C);
    if (!with_precision(p, [&](auto r) { return torpedo_target_near<decltype(r)>(t.tube, place, extra, range); })) return t;
    alignas(16) Vec3 v{}; Vec3 velocity = ReadVec(Virtual(target, 0x34, A(&v))), meeting; velocity.y = 0.0f;
    t.what = TorpedoPlan::NoMeeting;
    if (!MeetingPoint(A(&t.tube), A(&place), t.speed, A(&velocity), meeting, nullptr)) return t;
    const Vec3 forward = ReadVec(target + 0xEC); const float ahead = F(ship + 0x6D4);
    const Axes toShip = ReadAxes(Call(kEntityInverse, ship, 0)); const TurretArcs arcs = ReadArcs(MountOf(gun)); const float search = F(kTubeSearch);
    t.what = with_precision(p, [&](auto r) {
        using Reg = decltype(r);
        if (!torpedo_course<Reg>(t.tube, meeting, forward, ahead, extra, range, t.course)) return TorpedoPlan::TooFar;
        t.wantedYaw = tube_yaw_for<Reg>(t.course.direction, toShip);
        t.yaw = nearest_firing_yaw<Reg>(arcs, t.wantedYaw, search);
        return t.yaw == kNoYaw ? TorpedoPlan::NoYaw : TorpedoPlan::Turn;
    });
    if (Record w(sample, Kind::TorpedoAim, p); t.what != TorpedoPlan::TooFar && w.room(arcs, 8)) {
        w.in.put(t.tube); w.in.put(meeting); w.in.put(forward); w.in.put(ahead); w.in.put(extra); w.in.put(range); w.in.put(toShip); w.in.put(search); w.in.put(arcs);
        w.out.put(t.course.aim.x); w.out.put(t.course.aim.z); w.out.put(t.wantedYaw); w.out.put(t.yaw);
    } else if (sample) sample->kind = static_cast<u32>(Kind::Count);
    return t;
}
// does another ship that the side knows of swim into the torpedo's way?
inline bool ShipInTheWay(u32 ownShip, const TorpedoPlan& t, const TorpedoRun& run) {
    const Precision p = ThreadPrecision();
    for (u32 n = U(Call(kReconOfSide, U(ownShip + 0x54), 0) + 0xDDC); n; n = U(n + 4)) {
        const u32 other = U(U(n + 8) + 4);
        if (!IsKind(other, 6) || other == ownShip) continue;
        const OtherShip s{EntityPlace(other), F(other + 0x94), F(other + 0x9C)}; Point2 at;
        if (!with_precision(p, [&](auto r) { return torpedo_crosses<decltype(r)>(t.tube, run, s, at); })) continue;
        alignas(16) Vec3 v{}; const Vec3 velocity = ReadVec(Virtual(other, 0x34, A(&v)));
        if (with_precision(p, [&](auto r) { return too_close_to_fire<decltype(r)>(t.tube, t.speed, s, velocity, at); })) return true;
    }
    return false;
}
inline u32 ShipOf(u32 unit) { while (unit && !IsKind(unit, 5)) unit = U(unit + 0x3C); return unit; }
inline void TorpedoTick(u32 bot, float dt, Sample* sample) {
    ForgetBadTarget(bot);
    const u32 gun = U(bot + 0x58), carrier = ShipOf(U(bot + 0x50));
    Call(kBotRestTimer, bot, 0, dt, gun);
    if (const u32 t = OrderedTarget(bot); t && IsKind(t, 8) && carrier && !IsKind(carrier, 8) && !(Call(kIsAboveDepth, t, 0) & 0xFF)) ForgetTarget(bot);   // a submarine too deep for a ship's torpedo
    if (!ComputerAims(bot) || !carrier || B(carrier + 0x184) || !gun) return;
    const u32 target = TargetOf(bot);
    if (!target) return;
    const float look = F(bot + 0x5C) - dt;
    At<float>(bot + 0x5C) = look;
    if (look > 0.0f) return;
    At<float>(bot + 0x5C) = 0.2f;
    if (const u32 sub = U(bot + 0x64); sub && !(EntityPlace(sub).y > static_cast<float>(static_cast<double>(F(sub + 0x1204)) - 3.0))) return;          // our submarine is too deep to fire

    const TorpedoPlan t = PlanTorpedo(bot, target, sample);
    const u32 ship = U(gun + 0x3C);
    if (t.what == TorpedoPlan::NoYaw || t.what == TorpedoPlan::Turn) At<float>(bot + 0x60) = t.yaw;
    if (t.what != TorpedoPlan::Turn) { Trigger(gun, false); return; }
    Call(kSetTarget, gun, 0, t.yaw, 0.0f);
    if (!(kOneDegree > off_by(t.yaw, F(gun + 0x480))) || !(Virtual(gun, 0x1D0, 1u) & 0xFF)) { Trigger(gun, false); return; }

    const u32 node = U(gun + 0x3CC); NodePlace(node);
    const Precision p = ThreadPrecision();
    const TorpedoRun run = with_precision(p, [&](auto r) { return torpedo_run<decltype(r)>(t.tube, ReadVec(node + 0x110), t.course.aim, t.yaw, t.wantedYaw); });
    if (ShipInTheWay(ship, t, run)) { Trigger(gun, false); return; }
    const u32 level = U(kTorpedoLevels) + U(bot + 0x34) * 20;                     // + 0Ch .. 10h: error in degrees
    const double degrees = CallF(kRandom, 1, 0, F(level + 0xC), F(level + 0x10)), side = Call(kRandomBits, 1, 0) & 1 ? 1.0 : -1.0;
    const float yaw = with_precision(p, [&](auto r) { return with_degrees<decltype(r)>(run.yaw, side, degrees); });
    if (Locked(gun, 4)) { Trigger(gun, false); return; }
    if (const u32 zones = Call(kAvoidZonesOf, Call(kAvoidZones, 0, 0), 0, 5u)) {
        const Point2 from{t.tube.x, t.tube.z}, to = t.course.aim;
        if (!(Call(kZonesLetPass, zones, 0, A(&from), A(&to)) & 0xFF)) { Trigger(gun, false); return; }
    }
    u32 order = reinterpret_cast<u32(__cdecl*)(u32)>(kNewMemory)(0x24u);
    if (order) { const float depth = static_cast<float>(CallF(kSwimDepth, gun, 0)); order = Call(kNewTorpedoOrder, order, 0, yaw, depth, ship); }
    Call(kGiveShotOrder, gun, 0, order);
    Virtual(gun, 0x1F0);
    Call(kNextSpread, ship, 0);
}

}  // namespace weapon64::exe
