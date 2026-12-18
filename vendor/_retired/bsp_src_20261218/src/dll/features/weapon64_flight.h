// weapon64_flight.h - shells, bombs, torpedoes, the hit test and flak shells in the exe's memory (claude_sub world_projectiles, stage 11 lane D, group 2,
// 14/12/2026). CHUA THU in game. Same rules as weapon64_exe.h: read, ask the library, write the words the exe's function writes, call what it calls.
#pragma once
#include "weapon64_exe.h"
#include "../../modules/weapon64/weapon_flight.h"

namespace weapon64::exe {

enum : u32 {
    kWaveHeight = ::game::exe::fn::sea::waveHeight, kWaveMeets = ::game::exe::fn::sea::meetWave, kDifficulty = ::game::exe::fn::sea::modifierProduct, kWeakRefDrop = ::game::exe::fn::entity::watchEnds, kWeakRefTake = ::game::exe::fn::entity::watch, kOwnDepthIsShallow = ::game::exe::fn::entity::isAtTorpedoDepth, kSideRecon = ::game::exe::fn::entity::knowledgeOf,
    kLandMeets = ::game::exe::fn::hit::meetSeaFloor, kGrowLine = ::game::exe::fn::hit::widen, kWorldGrid = ::game::exe::fn::hit::space, kGridMeets = ::game::exe::fn::hit::meetsObject, kTellHit = ::game::exe::fn::hit::tellHit, kShotHits = ::game::exe::fn::hit::shotHits, kPlaneInWater = ::game::exe::fn::hit::planeHitsWater, kFreeHit = ::game::exe::fn::hit::letGo,
    kPrepareHit = ::game::exe::fn::hit::setShot, kHitTest = ::game::exe::fn::hit::testHit, kSetActive = ::game::exe::fn::entity::runsOut, kKill = ::game::exe::fn::entity::remove, kEffectAt = ::game::exe::fn::shot::endEffect, kFlakBursts = ::game::exe::fn::shot::flakBursts, kPlaneLead = ::game::exe::fn::crew::leadTarget, kWaterTouched = ::game::exe::fn::shot::touchWater, kWaterSplash = ::game::exe::fn::shot::splash,
    kShellTick = ::game::exe::fn::shot::shellStep, kGame = ::game::exe::var::theGame, kRulesOn = ::game::exe::var::modifiersOn, kRules = ::game::exe::var::modifiers,
};
inline bool NetworkGuest() { return U(U(kGame) + 0x1FE4) == 2; }                                          // a client: the host decides about hits
inline float WaveHeight(float x, float z) { return static_cast<float>(CallF(kWaveHeight, U(U(kGame) + 0x19F0), 0, x, z)); }
inline float Difficulty(u32 list, u32 kind, u32 unit) { return B(kRulesOn) && U(U(kRules) + list) ? static_cast<float>(CallF(kDifficulty, U(kRules), 0, kind, unit)) : 1.0f; }
inline void Refresh(u32 entity) { if (!B(entity + 0xC8)) Call(kEntityPlaceRefresh, entity, 0); }
inline bool InWater(u32 shot) { return Virtual(shot, 0x2C) != 0; }

inline void WriteAxes(u32 matrix, const Axes& a) { WriteVec(matrix, a.right); WriteVec(matrix + 0x10, a.up); WriteVec(matrix + 0x20, a.forward); }

// ---------------------------------------------------------------------------------------------------------------- 0x84C430 / 0x84BF00: does the way of one step hit something?
struct ShotLine { Vec3 from, to; u32 more[42], count; };   // the exe's list of up to 8 lines
static_assert(sizeof(ShotLine) == 0xC4, "lines");
struct HitReport {                                         // what 0x84BC60 gets
    u32 shot, owner, shell, pad; Vec3 direction;
    u32 entity, source; Vec3 point; float sourceValue;     // source: the unit itself when a plane is tested as a shot
    u32 found[15];                                         // filled in by the grid
};
static_assert(sizeof(HitReport) == 0x70, "report");
struct WaterHit { Vec3 point; u8 hit, pad[3]; };
inline WaterHit MeetsWater(const ShotLine& l) {            // 0x84B380. The exe asks for the wave at (x, y) instead of (x, z); kept
    WaterHit w{};
    if (l.to.y <= WaveHeight(l.to.x, l.to.y)) { w.hit = 1; Call(kWaveMeets, U(U(kGame) + 0x19F0), 0, A(&w.point), l.from.x, l.from.y, l.from.z, l.to.x, l.to.y, l.to.z); }
    return w;
}
enum : u32 { kHitsTarget = 1, kHitsWater = 2 };
// may: this computer decides about damage; show: it shows effects. Returns what 0x84BC60 returned, 2 = a plane went into the water, 0 = nothing
inline u32 HitTest(bool may, bool show, const Vec3& from, const Vec3& to, u32 shot, u32 owner, u32 shell, u32 last) {
    const FlightLine way = with_precision(ThreadPrecision(), [&](auto r) { return flight_line<decltype(r)>(from, to); });
    ShotLine line{}; line.from = from; line.to = to; line.count = 1;
    HitReport hit{}; hit.shot = shot; hit.owner = owner; hit.shell = shell; hit.direction = way.direction;
    const u32 body = U(shot + 0xCC), plane = body && IsKind(body, 0xF) ? body : 0, squadron = plane ? U(plane + 0x9D4) : 0;
    hit.source = body; if (body) hit.sourceValue = static_cast<float>(CallF(U(U(body) + 0x54), body, 0));              // 0x470350
    u32 result = 0;
    if (way.moves) {
        WaterHit water{};
        if (InWater(shot) && !B(shell + 0x74)) Call(kLandMeets, A(&water), A(&line)); else water = MeetsWater(line);   // in the water: the sea floor
        const float wider = static_cast<float>(CallF(kRandom, 1, 0, F(shell + 0xAC), F(shell + 0xB0)));
        Call(kGrowLine, A(&line), 0, wider);
        const u32 notThese = owner ? Virtual(owner, 0xB0) : 0;
        bool solid = (Call(kGridMeets, Call(kWorldGrid, 0, 0), 0, A(&line), notThese, A(&hit.entity)) & 0xFF) != 0;
        if (squadron && solid && hit.entity) {             // planes of one squadron do not collide, nor a plane with the ship it has just left
            if (IsKind(hit.entity, 0xF) && U(shell + 8) == 0x11 && U(hit.entity + 0x9D4) == squadron) solid = false;
            const u32 base = U(plane + 0xBF4);
            if (2.0f > F(plane + 0x908) && base && static_cast<int32_t>(U(plane + 0xC18)) > 0 && U(U(base + 4) + 0x7C) == hit.entity) { solid = false; At<u32>(plane + 0xC18) = 5; }
        } else if (plane && static_cast<int32_t>(U(plane + 0xC18)) > 0 && (Virtual(plane + 0x72C, 0x38) & 0xFF)) At<u32>(plane + 0xC18) = U(plane + 0xC18) - 1;
        const bool silent = U(kGame) && NetworkGuest() && body && IsKind(body, 0x2A);
        if (solid && !silent) {
            if (may && hit.entity) { const u32 who[2] = {1, U(shot + 0xCC)}; Call(kTellHit, hit.entity, 0, A(who)); }
            result = Call(kShotHits, shot, u32{may}, u32{show}, A(&hit), u32{kHitsTarget}, last);
        } else if (water.hit) {
            if (plane && (B(plane + 0x60) || B(plane + 0x5D))) Call(kPlaneInWater, plane, 0);
            if (!InWater(shot) && (Virtual(shot, 0x30) & 0xFF)) {
                hit.point = water.point;
                if (!silent) result = plane ? 2 : Call(kShotHits, shot, u32{may}, u32{show}, A(&hit), u32{kHitsWater}, last);
            } else Virtual(shot, InWater(shot) ? 0x24 : 0x28, 1u);                                                      // comes out of the water / goes into it
        }
    }
    if (hit.found[9]) Call(kFreeHit, A(&hit.entity), 0);
    return result;
}
inline void TestStep(bool may, bool show, u32 from, u32 entity, u32 shot, u32 owner, u32 shell, u32 last) {       // goes through the exe's entry: others may have replaced it
    Refresh(entity);
    const Vec3 a = ReadVec(from), b = ReadVec(entity + 0xFC);
    Call(kHitTest, u32{may}, u32{show}, a, b, shot, owner, shell, u32{kZeroVector}, last);
}

// ---------------------------------------------------------------------------------------------------------------- 0x6E6490: a shell, e = its entity, part = e + 244h
// + 170h shot, 174h class, 178h velocity, 1C4h flight time, 1DCh last place, 238h owner, 23Ch the entity with its place
inline Vec3 ShellVelocity(u32 e, bool water, float dt, Sample* sample) {
    const Vec3 before = ReadVec(e + 0x178); Vec3 v = before; const bool falls = !B(U(e + 0x174) + 0x20); const Precision p = ThreadPrecision();
    if (water) water_brakes(v, dt); else if (falls) with_precision(p, [&](auto r) { shell_falls<decltype(r)>(v, dt); });
    if (Record w(sample, Kind::ShellStep, p); w) { w.in.put(before); w.in.put(water); w.in.put(falls); w.in.put(dt); w.out.put(v); }
    return v;
}
enum : u32 { kShellFalls = ::game::exe::fn::other::BSP_Projectile_ApplyGravityToVelocity, kShellBrakes = ::game::exe::fn::other::BSP_Projectile_ApplyDragToVelocity };
inline void Dies(u32 e) { Call(kSetActive, e, 0, 0u); Call(kKill, e, 0, 2u); }
inline void ShellTick(u32 e, float step, Sample* sample) {
    const u32 shell = U(e + 0x174), shot = e + 0x170; const float dt = F(shell + 0x5C) * step;
    At<float>(e + 0x1C4) = F(e + 0x1C4) + dt;
    const bool water = InWater(shot); const u32 slot = water ? 0x120 : 0x11C;
    if (U(U(e) + slot) == (water ? kShellBrakes : kShellFalls)) WriteVec(e + 0x178, ShellVelocity(e, water, dt, sample)); else Virtual(e, slot, dt);
    const u32 body = U(e + 0x23C);
    if (B(body + 0x5C)) TestStep(!NetworkGuest(), true, e + 0x1DC, body, shot, U(e + 0x238), shell, e + 0x1C8);
    if (F(e + 0x1C4) > F(shell + 0x54)) Dies(body);
}

// ---------------------------------------------------------------------------------------------------------------- 0x857480 + 0x856BB0: a torpedo in the water
// + 74h its axes, 318h velocity, 3BCh its unit, 46Ch heading, 470h.. law, 488h time in the water, 4FCh link to the target, 510h target, 514h / 518h time between two searches / left
inline TorpedoLaw ReadLaw(u32 e) { return {F(e + 0x470), F(e + 0x474), F(e + 0x478), F(e + 0x47C), F(e + 0x480), F(e + 0x484), F(U(e + 0x314) + 0xE8)}; }
inline PitchYaw PointsTo(u32 e, Precision p) { Refresh(e); const Vec3 f = ReadVec(e + 0xEC); return with_precision(p, [&](auto r) { return angles_of<decltype(r)>(f); }); }
inline void SearchSubmarine(u32 e, Precision p) {          // the nearest submarine that the torpedo's side knows of
    const auto Drop = [e] { if (const u32 t = U(e + 0x510)) { Call(kWeakRefDrop, t, e + 0x4FC); At<u32>(e + 0x510) = 0; } };
    if (!U(e + 0x3BC)) return;
    Drop();
    for (u32 n = U(Call(kSideRecon, U(U(e + 0x3BC) + 0x54), 0) + 0xDE8); n; n = U(n + 4)) {
        const u32 other = U(U(n + 8) + 4);
        if (!IsKind(other, 8)) continue;
        if (const u32 best = U(e + 0x510)) {
            const Vec3 b = EntityPlace(best), here = EntityPlace(e), o = EntityPlace(other);
            if (!with_precision(p, [&](auto r) { return distance2<decltype(r)>(b, here) > distance2<decltype(r)>(o, here); })) continue;
        }
        if (U(e + 0x510) == other) continue;
        Drop(); At<u32>(e + 0x510) = other; Call(kWeakRefTake, other, e + 0x4FC);
    }
}
// everything a torpedo does in one step. Split, so that compare mode can ask for the result without writing it
struct Torpedo { Vec3 velocity; Axes axes; float heading; };
struct Homing { bool on, dives; PitchYaw wanted; };
inline Homing HomesOn(u32 e, Precision p) {
    const u32 target = U(e + 0x510), cls = U(e + 0x314);
    if (!(F(cls + 0xF0) > 0.0f) || !target) return {};
    const Vec3 here = EntityPlace(e), there = EntityPlace(target);
    const PitchYaw wanted = with_precision(p, [&](auto r) { return angles_of<decltype(r)>(unit<decltype(r)>(minus(there, here))); });
    return {true, F(cls + 0xF4) > 0.0f && IsKind(target, 8) && !(Call(kOwnDepthIsShallow, target, 0) & 0xFF), wanted};
}
inline void SwimTorpedo(Torpedo& t, u32 e, float dt, Sample* sample) {
    const Precision p = ThreadPrecision(); const TorpedoLaw law = ReadLaw(e); const u32 cls = U(e + 0x314); const Homing home = HomesOn(e, p); const PitchYaw is = PointsTo(e, p);
    const Vec3 place = EntityPlace(e), forward = ReadVec(e + 0xEC); const Torpedo before = t; const float homeYaw = F(cls + 0xF0), homePitch = F(cls + 0xF4);
    float wave = 0, turnFactor = 1, pushFactor = 1;
    if (t.heading == kNoHeading) t.heading = is.yaw;
    if (home.on) t.heading = home.wanted.yaw;
    if (!home.dives) { wave = WaveHeight(place.x, place.z); turnFactor = Difficulty(0x13C, 0xF, e); }
    pushFactor = Difficulty(0x130, 0xE, e);
    with_precision(p, [&](auto r) { using Reg = decltype(r); torpedo_step<Reg>(t.velocity, t.axes, law, {home.on, home.dives, home.wanted, homePitch, homeYaw}, is, arc_tangent(forward.x, forward.z), t.heading, place.y, wave, turnFactor, pushFactor, dt); });
    if (Record w(sample, Kind::TorpedoStep, p); w) {
        w.in.put(before.velocity); w.in.put(before.axes); for (float f : {law.thrust, law.brakeAlong, law.brakeAcross, law.runDepth, law.depthGain, law.waveGain, law.turnRate}) w.in.put(f);
        w.in.put(home.on); w.in.put(home.dives); w.in.put(home.wanted); w.in.put(homePitch); w.in.put(homeYaw); w.in.put(is); w.in.put(forward.x); w.in.put(forward.z); w.in.put(t.heading);
        w.in.put(place.y); w.in.put(wave); w.in.put(turnFactor); w.in.put(pushFactor); w.in.put(dt); w.out.put(t.velocity); w.out.put(t.axes);
    }
}
inline Torpedo ReadTorpedo(u32 e) { return {ReadVec(e + 0x318), ReadAxes(e + 0x74), F(e + 0x46C)}; }
inline void TorpedoSwims(u32 e, float dt, Sample* sample) {
    At<float>(e + 0x488) = dt + F(e + 0x488);
    if (F(U(e + 0x314) + 0xF0) > 0.0f) {                   // it homes
        const float left = F(e + 0x518);
        if (left > dt) At<float>(e + 0x518) = left - dt;
        else { const Precision p = ThreadPrecision(); At<float>(e + 0x518) = with_precision(p, [&](auto r) { using Reg = decltype(r); return store(load<Reg>(left) + (load<Reg>(F(e + 0x514)) - load<Reg>(dt))); }); SearchSubmarine(e, p); }
    }
    Torpedo t = ReadTorpedo(e); SwimTorpedo(t, e, dt, sample);
    WriteVec(e + 0x318, t.velocity); WriteAxes(e + 0x74, t.axes); At<float>(e + 0x46C) = t.heading;
}

// ---------------------------------------------------------------------------------------------------------------- 0x6E1300: bombs, rockets, depth charges, torpedoes; e = entity, part = e + 3E4h
// + 310h shot, 314h class, 318h velocity, 348h acceleration, 364h flight time, 37Ch last place, 3D8h owner, 410h time until it is let go, 458h moves, 45Ch time until it can hit
inline void BombFlies(u32 e, float dt, Vec3& v, Axes& a, Sample* sample) {   // 0x6E1510, writes nothing
    const Vec3 before = ReadVec(e + 0x318), push = ReadVec(e + 0x348); v = before; const Axes was = ReadAxes(e + 0x74); a = was; const bool falls = !B(U(e + 0x314) + 0x20); const Precision p = ThreadPrecision();
    with_precision(p, [&](auto r) { bomb_flies<decltype(r)>(v, a, push, falls, dt); });
    if (Record w(sample, Kind::BombStep, p); w) { w.in.put(before); w.in.put(was); w.in.put(push); w.in.put(falls); w.in.put(dt); w.out.put(v); w.out.put(a); }
}
enum : u32 { kBombFlies = ::game::exe::fn::units::fallOn, kBombRests = ::game::exe::fn::ships::function_6E27F0 };
inline void BombTick(u32 e, float step, Sample* sample) {  // the caller has checked that slot 1A4h is the exe's 0x6E2800
    const float wait = F(e + 0x410);
    if (0.0f > wait) { At<float>(e + 0x410) = wait + step; return; }
    if (!B(e + 0x458)) return;
    const u32 cls = U(e + 0x314), shot = e + 0x310; const float dt = F(cls + 0x5C) * step;
    const u32 slot = InWater(shot) ? 0x1A0 : 0x19C, what = U(U(e) + slot);
    if (what == kBombFlies) { Vec3 v; Axes a; BombFlies(e, dt, v, a, sample); WriteVec(e + 0x318, v); WriteAxes(e + 0x74, a); } else if (what != kBombRests) Virtual(e, slot, dt);
    const bool guest = NetworkGuest();
    if (B(e + 0x5C)) {
        if (const float safe = F(e + 0x45C); safe >= 0.0f) At<float>(e + 0x45C) = safe - dt;
        else TestStep(!guest, !guest, e + 0x37C, e, shot, U(e + 0x3D8), cls, e + 0x368);
    }
    if (!guest) {
        At<float>(e + 0x364) = dt + F(e + 0x364);
        if (F(e + 0x364) > F(cls + 0x54)) {
            if (U(cls + 0xD4)) { Refresh(e); Call(kEffectAt, cls + 0xD4, e + 0xFC, e + 0xEC); }
            Dies(e); return;
        }
    }
    const float own = F(shot + 0x94) - dt;                 // as long as it runs, the shot does not hit who fired it (0x6E6900)
    At<float>(shot + 0x94) = own;
    if (0.0f > own) if (const u32 who = U(shot + 0xC8)) { Call(kWeakRefDrop, who, shot + 0xB4); At<u32>(shot + 0xC8) = 0; }
}

// ---------------------------------------------------------------------------------------------------------------- 0x70C370: a flak shell, e = entity, part = e + 244h
// + 284h nearest so far (squared), 288h armed, 28Ch way to the burst, 290h extra way, 294h its plane; 54h owner's side; 198h trace on the water
inline bool FlakArms(u32 e, const FlakStep& s, const Vec3& last, float& nearest, Precision p) {     // looks for the nearest plane; arming sets the fuse
    const u32 cls = U(e + 0x174); bool armed = false; float best = 3.40282347e+38f;
    const float reach2 = with_precision(p, [&](auto r) { return flak_reach2<decltype(r)>(s.length, F(cls + 0x70)); });
    for (u32 n = U(Call(kSideRecon, U(e + 0x54), 0) + 0xDE8); n; n = U(n + 4)) {
        const u32 other = U(U(n + 8) + 4);
        if (!other || !IsKind(other, 5) || !(IsKind(other, 0xF) || IsKind(other, 0xE) || IsKind(other, 0xC))) continue;
        const Vec3 place = EntityPlace(other);
        const float gap2 = with_precision(p, [&](auto r) { return flak_gap2<decltype(r)>(place, s.middle); });
        if (!(reach2 > gap2) || !(best > gap2)) continue;
        best = gap2; armed = true;
        At<u8>(e + 0x288) = 1; At<u32>(e + 0x294) = other;
        const Vec3 here = EntityPlace(e); Vec3 meeting; float distance;
        Call(kPlaneLead, A(&here), other, F(U(e + 0x174) + 0x50), u32{kZeroVector}, A(&meeting), A(&distance));
        At<float>(e + 0x28C) = with_precision(p, [&](auto r) { return flak_fuse<decltype(r)>(s, last, meeting, F(e + 0x290)); });
    }
    nearest = best; return armed;
}
inline void FlakTick(u32 e, float step) {
    Call(kShellTick, e + 0x244, 0, step);                   // it flies like any shell
    const u32 cls = U(e + 0x174); const float dt = F(cls + 0x5C) * step, age = F(e + 0x1C4);
    if (age > F(cls + 0x54)) { At<u32>(e + 0x294) = 0; Call(kFlakBursts, e, 0, 0u); return; }
    if (age > F(cls + 0xD8) && dt != 0.0f) {
        const Precision p = ThreadPrecision(); const Vec3 last = ReadVec(e + 0x1DC), now = EntityPlace(e);
        const FlakStep s = with_precision(p, [&](auto r) { return flak_step<decltype(r)>(last, now); });
        float nearest = 3.40282347e+38f;
        if (!B(e + 0x288)) FlakArms(e, s, last, nearest, p);
        if (B(e + 0x288)) {
            const float fuse = F(e + 0x28C);
            if (!(s.length >= fuse)) At<float>(e + 0x28C) = fuse - s.length;
            else {                                         // bursts within this step, at that place
                At<u8>(e + 0xC8) = 1; At<u8>(e + 0x10C) = 0;
                WriteVec(e + 0xFC, {last.x + fuse * s.direction.x, last.y + s.direction.y * fuse, last.z + fuse * s.direction.z});
                Call(kFlakBursts, e, 0, 1u); return;
            }
        }
        if (90000.0f > nearest) {
            if (F(e + 0x284) >= nearest) At<float>(e + 0x284) = nearest;                                    // still coming nearer
            else if (nearest > 2500.0f && 10.0 > CallF(kRandom, 1, 0, 0.0f, 100.0f)) { Call(kFlakBursts, e, 0, 1u); return; }
        }
    }
    TestStep(!NetworkGuest(), true, e + 0x1DC, e, e + 0x170, U(e + 0x238), U(e + 0x174), e + 0x1C8);
    const u32 trace = U(e + 0x198);
    if (!trace) return;
    const Vec3 mark = NodePlace(U(trace + 0x110)), way = minus(EntityPlace(e), mark);
    if (!(std::fabs(way.x) > 0.001f) && !(std::fabs(way.z) > 0.001f)) return;
    Call(kWaterTouched, trace, 0, e + 0xFC);
    const Precision p = ThreadPrecision();
    if (!(with_precision(p, [&](auto r) { return store(dot_yxz<decltype(r)>(way, way)); }) > 1e-4f)) return;
    Axes a{{1, 0, 0}, {0, 1, 0}, way};
    with_precision(p, [&](auto r) { square_to_forward<decltype(r)>(a); });
    const Vec3 here = EntityPlace(e); alignas(16) float m[16] = {};
    WriteAxes(A(m), a); WriteVec(A(m + 12), here); m[15] = 1.0f;
    Call(kWaterSplash, trace, 0, A(m));
}

}  // namespace weapon64::exe
