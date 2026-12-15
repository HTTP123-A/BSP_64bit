// weapon64.cpp - the clean weapon code (modules\weapon64) in the running game (claude_sub world_projectiles, stage 11 lane D, 14/12/2026). CHUA THU in game.
// [world_shots] weapon_turret, weapon_aim, weapon_shot:
//   weapon_flight: shells, bombs, torpedoes, the hit test (no compare possible, only own), flak shells
//   0  nothing is installed, the functions run as before (default)
//   1  compare: the old body runs and its result stands; ours is computed from the same input and compared word for word
//   2  own: the clean code gives the result
// In 1 and 2 real calculations are also written down for BSP.exe, which does them again in 64-bit (world_shots_link.h WeaponRing; every one, turret steps and
// questions about sectors every 16th). Log: "BSPCHECK weapon64". Known from the offline proof: at x87 53 bits the old C++ of the sector questions
// (modules\weapon\src\weapon_gun.h angles_in_window) rounds once too often; the clean code is like the exe. Such cases count as "old rounding", not as wrong.
#include "weapon64.h"
#include <stdio.h>
#include "ultra.h"
#include "weapon64_gunners.h"
#include "weapon64_flight.h"
#include "guns_fire.h"
#include "../weapons/weapon64/weapon64_hooks.h"

namespace ultra::weapon64 {
namespace {
using namespace ::weapon64;
namespace wx = ::weapon64::exe;
using u32 = unsigned int;
int g_turret, g_aim, g_shot, g_flight;
wshots::WeaponRing* volatile g_ring;
enum What { kStep, kSettle, kAllows, kOrder, kCanFire, kMeet, kLead, kGravity, kGunner, kScatter, kTube, kNaval, kDepth, kSpot, kTorpedo, kShell, kBomb, kSwim, kHit, kFlak, kWhats };
const char* const kName[kWhats] = {"turret_step", "settle", "sector", "order", "can_fire", "meeting", "lead", "gravity_arc", "gunner", "scatter", "tube", "naval_gunner", "depth_charges", "spot_gunner", "torpedo_gunner", "shell", "bomb", "torpedo", "hit_test", "flak"};
struct alignas(64) Count { u32 calls[kWhats], compared[kWhats], wrong[kWhats], oldRounding, raced, tick, pad; } g_n[32];   // one per thread (nearly), statistics only
volatile long g_logged;
Count& Mine() { return g_n[(GetCurrentThreadId() >> 2) & 31]; }

// a place to write the calculation down, or null (no BSP.exe, or not this one)
struct Note {
    Sample s; Sample* p;
    explicit Note(bool take) : p(take && g_ring ? &s : nullptr) { if (p) s.kind = static_cast<u32>(Kind::Count); }
    ~Note() {
        if (!p || s.kind >= static_cast<u32>(Kind::Count)) return;
        ::wshots::WeaponRing* const r = g_ring; if (!r) return;
        const u32 n = static_cast<u32>(_InterlockedIncrement(reinterpret_cast<volatile long*>(&r->head))) - 1;
        ::wshots::WeaponSample& to = r->s[n & (::wshots::kWeaponRing - 1)];
        static_assert(sizeof to == sizeof(Sample), "one sample");
        to.seq = 0; _ReadWriteBarrier();
        memcpy(to.w, &s.kind, sizeof to.w);
        ::wshots::StoreRelease(&to.seq, n + 1);
    }
    Note(const Note&) = delete; Note& operator=(const Note&) = delete;
};
bool Every16(Count& c) { return (c.tick++ & 15) == 0; }

void Compare(Count& c, What w, const void* old, const void* ours, u32 words, u32 object) {
    c.compared[w]++;
    const auto *a = static_cast<const u32*>(old), *b = static_cast<const u32*>(ours);
    for (u32 i = 0; i < words; i++) if (!same(a[i], b[i])) {
        c.wrong[w]++;
        if (_InterlockedIncrement(&g_logged) <= 40) {
            char t[220]; int n = 0; for (u32 k = 0; k < words && k < 8; k++) n += snprintf(t + n, sizeof t - n, " %08X/%08X", a[k], b[k]);
            Log("weapon64: WRONG %s object %08X x87 %s word %u, old/clean:%s", kName[w], object, wx::ThreadPrecision() == Precision::Double ? "53" : "24", i, t);
        }
        return;
    }
}
// is the old answer what the old C++'s extra rounding gives?
bool OldRounding(u32 mount, float yaw, float pitch, u32 what, bool oldAnswer) {
    return wx::ThreadPrecision() == Precision::Double && arc_allows<AngleSingle>(wx::ReadArcs(mount), yaw, pitch, what) == oldAnswer;
}

// the gunner's tick is compared by what its parts were asked for while it ran on this thread
struct Gunner { bool lead = false, order = false; Vec3 point{}; float distance = 0; PitchYaw aim{}; };
thread_local Gunner* t_gunner;

// ---- turrets
void __cdecl Step(u32 s, float dt, void(__fastcall* old)(u32, u32, float)) {
    Count& c = Mine(); c.calls[kStep]++;
    Note note(Every16(c)); TurretMotion m;
    const bool moves = wx::StepTurret(s, dt, m, note.p);
    if (g_turret == 2) { if (moves) wx::WriteStep(s, m); return; }
    old(s, 0, dt);
    if (!moves) return;
    const u32 is[4] = {wx::U(s + 0x170), wx::U(s + 0x174), wx::U(s + 0x184), wx::U(s + 0x188)}, we[4] = {bits(m.now.yaw), bits(m.now.pitch), bits(m.target.yaw), bits(m.target.pitch)};
    if (is[2] != we[2] || is[3] != we[3] || wx::U(s + 0x178) != bits(m.settled.yaw) || wx::U(s + 0x17C) != bits(m.settled.pitch)) { c.raced++; return; }   // new orders from another thread meanwhile
    Compare(c, kStep, is, we, 4, s);
}
void __cdecl Settle(u32 s, void(__fastcall* old)(u32, u32)) {
    Count& c = Mine(); c.calls[kSettle]++;
    const TurretAngles a = wx::SettledAngles(s);
    if (g_turret == 2) { wx::WriteSettled(s, a); return; }
    old(s, 0); Compare(c, kSettle, &wx::At<u32>(s + 0x178), &a, 2, s);
}
bool __cdecl Allows(u32 mount, float yaw, float pitch, u32 what, bool(__fastcall* old)(u32, u32, u32, u32)) {
    Count& c = Mine(); c.calls[kAllows]++;
    Note note(Every16(c)); const bool ok = wx::ArcAllows(mount, yaw, pitch, what, note.p);
    if (g_turret == 2) return ok;
    const bool is = old(mount, 0, bits(yaw), bits(pitch));
    if (is != ok && OldRounding(mount, yaw, pitch, what, is)) { c.oldRounding++; return is; }
    const u32 a = is, b = ok; Compare(c, kAllows, &a, &b, 1, mount); return is;
}
bool __cdecl Order(u32 gun, float yaw, float pitch, bool onlyAsk, bool(__fastcall* old)(u32, u32, u32, u32)) {
    Count& c = Mine();
    if (Gunner* const g = t_gunner; g && !onlyAsk && !g->order) { g->order = true; g->aim = {pitch, yaw}; }
    if (!g_turret) return old(gun, 0, bits(yaw), bits(pitch));
    c.calls[kOrder]++;
    Note note(Every16(c)); TurretAngles t; const bool ok = wx::OrderTurret(gun, yaw, pitch, onlyAsk, t, note.p);
    if (g_turret == 2) { if (!onlyAsk) wx::WriteOrder(gun, ok, t); return ok; }
    const bool is = old(gun, 0, bits(yaw), bits(pitch));
    if (is != ok && OldRounding(wx::MountOf(gun), t.yaw, t.pitch, kMayTurn, is)) { c.oldRounding++; return is; }
    const bool both = !onlyAsk && is && ok;
    const u32 a[3] = {is, both ? wx::U(gun + 0x494) : 0, both ? wx::U(gun + 0x498) : 0}, b[3] = {ok, both ? bits(t.yaw) : 0, both ? bits(t.pitch) : 0};
    Compare(c, kOrder, a, b, 3, gun); return is;
}
unsigned char __cdecl CanFire(u32 gun, u32 ask, unsigned char(__fastcall* old)(u32, u32, u32)) {
    Count& c = Mine(); c.calls[kCanFire]++;
    const bool free = !wx::B(gun + 0x490); Note note(free);
    const u32 mount = free ? wx::MountOf(gun) : 0; const float yaw = wx::F(gun + 0x480), pitch = wx::F(gun + 0x484);
    const bool window = free && wx::ArcAllows(mount, yaw, pitch, kMayFire, note.p);
    if (g_turret == 2) return window ? static_cast<unsigned char>(wx::Call(0x729A80, gun, 0, ask)) : 0;
    const unsigned char is = old(gun, 0, ask);                              // its other half (ammunition, reload ..) is not ours: only a "yes" outside of our window is wrong
    const u32 a = 1, b = !is || window; if (!b && OldRounding(mount, yaw, pitch, kMayFire, true)) c.oldRounding++; else Compare(c, kCanFire, &a, &b, 1, gun);
    return is;
}
// ---- aiming
bool __cdecl Meeting(u32 gun, u32 target, float speed, u32 velocity, u32 point, bool(__fastcall* old)(u32, u32, float, u32, u32)) {
    Count& c = Mine(); c.calls[kMeet]++;
    Vec3 p; bool ok;
    { Note note(true); ok = wx::MeetingPoint(gun, target, speed, velocity, p, note.p); }
    if (g_aim == 2) { if (ok) wx::WriteVec(point, p); return ok; }
    const bool is = old(gun, target, speed, velocity, point);
    u32 a[4] = {is}, b[4] = {ok}; if (is && ok) { memcpy(a + 1, &wx::At<u32>(point), 12); memcpy(b + 1, &p, 12); }
    Compare(c, kMeet, a, b, 4, target); return is;
}
void __cdecl LeadOn(u32 gun, u32 target, float speed, u32 ownVelocity, u32 point, u32 distance, void(__fastcall* old)(u32, u32, float, u32, u32, u32)) {
    Count& c = Mine(); c.calls[kLead]++;
    Lead l; { Note note(true); l = wx::LeadTarget(wx::ReadVec(gun), target, speed, wx::ReadVec(ownVelocity), note.p); }
    if (g_aim == 2) { wx::WriteVec(point, l.point); wx::At<float>(distance) = l.distance; return; }
    old(gun, target, speed, ownVelocity, point, distance);
    const Vec3 p = wx::ReadVec(point); const u32 a[4] = {bits(p.x), bits(p.y), bits(p.z), wx::U(distance)};
    if (Gunner* const g = t_gunner; g && !g->lead) { g->lead = true; g->point = p; g->distance = wx::F(distance); }
    Compare(c, kLead, a, &l, 4, target);
}
bool __cdecl Gravity(u32 pose, u32 target, u32 gun, float speed, u32 pitch, u32 yaw, bool(__fastcall* old)(u32, u32, u32, u32, u32, u32)) {
    Count& c = Mine(); c.calls[kGravity]++;
    PitchYaw t; bool ok; { Note note(true); ok = wx::GravityArc(pose, target, gun, speed, t, note.p); }
    if (g_aim == 2) { wx::At<float>(pitch) = t.pitch; wx::At<float>(yaw) = t.yaw; return ok; }
    const bool is = old(pose, target, gun, bits(speed), pitch, yaw);
    const u32 a[3] = {is, wx::U(pitch), wx::U(yaw)}, b[3] = {ok, bits(t.pitch), bits(t.yaw)}; Compare(c, kGravity, a, b, 3, pose); return is;
}
u32 __cdecl GunnerTick(u32 bot, float dt, u32(__fastcall* old)(u32, u32, float)) {
    Count& c = Mine(); c.calls[kGunner]++;
    if (g_aim == 2) { Note note(true); return wx::LeadAimTick(bot, dt, note.p); }
    Gunner g; Gunner* const outer = t_gunner; AimError e = wx::ReadError(bot);
    t_gunner = &g; const u32 r = old(bot, 0, dt); t_gunner = outer;
    e.timeLeft = e.timeLeft - dt;
    if (!g.lead || !g.order || !(e.timeLeft >= 0.0f)) return r;             // no target, or a new random error was drawn: that one cannot be repeated
    const PitchYaw wanted = wx::AnglesFromMuzzle(wx::U(bot + 0x5C), g.point); const AimError before = e;
    drift_error(e, dt, g.distance); const PitchYaw aim = with_error(wanted, e);
    { Note note(true); wx::RecordDrift(note.p, before, dt, g.distance, wanted, e, aim); }
    u32 a[7], b[7]; memcpy(a, &wx::At<u32>(bot + 0x60), 20); memcpy(a + 5, &g.aim, 8); memcpy(b, &e, 20); memcpy(b + 5, &aim, 8);
    Compare(c, kGunner, a, b, 7, bot); return r;
}
// The other four gunners: a new random number cannot be drawn twice, so the old tick runs and what does not depend on one is compared.
void __cdecl NavalTick(u32 bot, float dt, void(__fastcall* old)(u32, u32, float)) {
    Count& c = Mine(); c.calls[kNaval]++;
    if (g_aim == 2) { Note note(true); wx::NavalGunTick(bot, dt, note.p); return; }
    Gunner g; Gunner* const outer = t_gunner; const float yaw = wx::F(bot + 0x58), pitch = wx::F(bot + 0x5C);
    t_gunner = &g; old(bot, 0, dt); t_gunner = outer;
    if (!g.lead || !g.order) return;                                        // no target
    const u32 target = wx::TargetOf(bot); if (!target) return;
    const TurretAngles is{g.aim.yaw, g.aim.pitch}; TurretAngles t;
    { Note note(true); t = wx::NavalAngles(bot, g.point, yaw, pitch, target, note.p); }
    if (bits(t.pitch) != bits(is.pitch)) {                                  // the old C++ in modules\b8 computes this one with 53 bits on every thread
        const PitchYaw a = wx::AnglesFromMuzzle(wx::U(bot + 0x68), g.point);
        if (bits(naval_pitch<Double>(pitch + a.pitch, wx::IsKind(target, 0xF))) == bits(is.pitch)) { c.oldRounding++; return; }
    }
    Compare(c, kNaval, &is, &t, 2, bot);
}
void __cdecl DepthTick(u32 bot, float dt, void(__fastcall* old)(u32, u32, float)) {
    Count& c = Mine(); c.calls[kDepth]++;
    if (g_aim == 2) { Note note(true); wx::DepthChargeTick(bot, dt, note.p); return; }
    const float look = wx::F(bot + 0x5C) - dt, pause = wx::F(bot + 0x60); const bool pausing = pause > 0.0f; const float left = pausing ? pause - dt : pause;
    old(bot, 0, dt);
    const u32 gun = wx::U(bot + 0x58), target = gun ? wx::TargetOf(bot) : 0;
    if (!target || look > 0.0f || bits(wx::F(bot + 0x5C)) != bits(0.1f)) return;   // it did not look this time
    DepthChargeAim a; { Note note(true); a = wx::AimDepthCharge(bot, target, note.p); }
    // it dropped one if the pause after a drop has changed; dt > 0, so a drop always shows
    const u32 is = bits(wx::F(bot + 0x60)) != bits(left), we = !a.surfaced && a.close && !(left > 0.0f) && !wx::Locked(gun, 8);
    if (is != we && pausing && we && !(wx::F(wx::U(wx::kDepthChargeLevels) + wx::U(bot + 0x34) * 20 + 0x14) > left)) return;   // dropped without a new pause
    Compare(c, kDepth, &is, &we, 1, bot);
}
void __cdecl SpotTick(u32 bot, float dt, void(__fastcall* old)(u32, u32, float)) {
    Count& c = Mine(); c.calls[kSpot]++;
    if (g_aim == 2) { Note note(true); wx::SpotGunTick(bot, dt, note.p); return; }
    Gunner g; Gunner* const outer = t_gunner; FiringWish w = wx::ReadWish(bot);
    t_gunner = &g; old(bot, 0, dt); t_gunner = outer;
    const u32 target = g.order ? wx::TargetOf(bot) : 0;
    if (!target) return;
    { Note note(true); wish_to_fire(w, wx::WantsToFire(bot, w.firing, wx::SpotInWorld(bot, target), note.p), dt); }
    const FiringWish n = wx::ReadWish(bot); const u32 is[3] = {n.firing, n.wished, bits(n.wait)}, we[3] = {w.firing, w.wished, bits(w.wait)};
    Compare(c, kSpot, is, we, 3, bot);
}
void __cdecl TorpedoTick(u32 bot, float dt, void(__fastcall* old)(u32, u32, float)) {
    Count& c = Mine(); c.calls[kTorpedo]++;
    if (g_aim == 2) { Note note(true); wx::TorpedoTick(bot, dt, note.p); return; }
    Gunner g; Gunner* const outer = t_gunner;
    t_gunner = &g; old(bot, 0, dt); t_gunner = outer;
    const u32 target = g.order ? wx::TargetOf(bot) : 0;                     // the tube got an angle
    if (!target) return;
    wx::TorpedoPlan t; { Note note(true); t = wx::PlanTorpedo(bot, target, note.p); }
    const u32 is[2] = {wx::TorpedoPlan::Turn, wx::U(bot + 0x60)}, we[2] = {static_cast<u32>(t.what), bits(t.yaw)};
    Compare(c, kTorpedo, is, we, 2, bot);
}
// ---- the shot
void ShotSeen(bool scattered, ::guns::u32 M, float a, float b, ::guns::i32 tubes, ::guns::i32 index, ::guns::u32 result) {
    Count& c = Mine(); const What w = scattered ? kScatter : kTube; c.calls[w]++;
    Note note(true);
    if (scattered) { const Vec3 d = wx::ScatteredShot(M, a, b, note.p); if (g_shot == 2) wx::WriteVec(result, d); else Compare(c, w, &wx::At<u32>(result), &d, 3, M); }
    else { const float t = wx::TubeAngle(a, tubes, index, note.p); if (g_shot == 2) wx::At<float>(result) = t; else Compare(c, w, &wx::At<u32>(result), &t, 1, index); }
}

// ---- flight
enum Flying : u32 { Shell, Bomb, Swims };
struct Predicted { bool on = false, water = false; float time = 0, dt = 0; Vec3 v{}; Axes a{}; wx::Torpedo t{}; };
thread_local Predicted t_flight[3];                                        // between "before the old body" and "after it"; a bomb's step contains a torpedo's
void FlightBefore(u32 what, u32 e, float step, Predicted& w) {
    w = {};
    if (what == Swims) { w.on = true; w.dt = step; w.t = wx::ReadTorpedo(e); return; }
    const u32 shot = e + (what == Shell ? 0x170 : 0x310), cls = wx::U(shot + 4); w.dt = wx::F(cls + 0x5C) * step; w.water = wx::InWater(shot);
    if (what == Shell) {
        if (wx::U(wx::U(e) + (w.water ? 0x120 : 0x11C)) != (w.water ? wx::kShellBrakes : wx::kShellFalls)) return;
        Note note(true); w.on = true; w.time = wx::F(e + 0x1C4) + w.dt; w.v = wx::ShellVelocity(e, w.water, w.dt, note.p);
    } else if (!(0.0f > wx::F(e + 0x410)) && wx::B(e + 0x458) && wx::U(wx::U(e) + (w.water ? 0x1A0 : 0x19C)) == wx::kBombFlies) {
        Note note(true); w.on = true; w.time = wx::NetworkGuest() ? wx::F(e + 0x364) : w.dt + wx::F(e + 0x364); wx::BombFlies(e, w.dt, w.v, w.a, note.p);
    }
}
bool __cdecl Flight(u32 what, u32 e, float step, bool after) {
    const What k = what == Shell ? kShell : what == Bomb ? kBomb : kSwim; Count& c = Mine(); Predicted& w = t_flight[what];
    if (g_flight == 2) {
        if (after) return true;
        c.calls[k]++; Note note(true);
        if (what == Shell) wx::ShellTick(e, step, note.p); else if (what == Bomb) wx::BombTick(e, step, note.p); else wx::TorpedoSwims(e, step, note.p);
        return true;
    }
    if (!after) { c.calls[k]++; FlightBefore(what, e, step, w); return false; }
    if (!w.on) return false;
    w.on = false;
    if (what == Swims) {
        { Note note(true); wx::SwimTorpedo(w.t, e, w.dt, note.p); }
        const wx::Torpedo is = wx::ReadTorpedo(e); Compare(c, k, &is, &w.t, sizeof is / 4, e); return false;
    }
    if (wx::InWater(e + (what == Shell ? 0x170 : 0x310)) != w.water) { c.raced++; return false; }                  // it has just gone into the water or hit something
    struct { Vec3 v; float time; Axes a; } is{}, we{};
    is.v = wx::ReadVec(e + (what == Shell ? 0x178 : 0x318)); is.time = wx::F(e + (what == Shell ? 0x1C4 : 0x364)); we.v = w.v; we.time = w.time;
    if (what == Bomb) { is.a = wx::ReadAxes(e + 0x74); we.a = w.a; }
    Compare(c, k, &is, &we, sizeof is / 4, e); return false;
}
bool __cdecl Hit(u32 may, u32 show, const u32* a, u32* result) {            // random numbers and damage: cannot be done twice, so there is no compare, only own
    Count& c = Mine(); c.calls[kHit]++;
    if (g_flight != 2) return false;
    *result = wx::HitTest(may != 0, show != 0, wx::ReadVec(wx::A(a)), wx::ReadVec(wx::A(a + 3)), a[6], a[7], a[8], a[9]);
    return true;
}
void __cdecl FlakStepTick(u32 part, float dt, void(__fastcall* old)(u32, u32, float)) {
    Count& c = Mine(); c.calls[kFlak]++; const u32 e = part - 0x244;
    if (g_flight == 2) { wx::FlakTick(e, dt); return; }
    const bool armed = wx::B(e + 0x288) != 0; const float fuse = wx::F(e + 0x28C);
    old(part, 0, dt);
    // an armed shell that has not reached its place: the way that is left
    const u32 cls = wx::U(e + 0x174); const float age = wx::F(e + 0x1C4);
    if (!armed || age > wx::F(cls + 0x54) || !(age > wx::F(cls + 0xD8)) || !wx::B(e + 0x5C)) return;
    const FlakStep s = with_precision(wx::ThreadPrecision(), [&](auto r) { return flak_step<decltype(r)>(wx::ReadVec(e + 0x1DC), wx::EntityPlace(e)); });
    if (!(fuse > s.length)) return;
    const float left = fuse - s.length; if (!(left > 0.01f)) return;        // it has burst and was put at its place: no way left to compare
    Compare(c, kFlak, &wx::At<u32>(e + 0x28C), &left, 1, e);
}

Weapon64Hooks g_hooks;
void Report(const char* when) {
    Count t{};
    for (const Count& c : g_n) { for (int i = 0; i < kWhats; i++) { t.calls[i] += c.calls[i]; t.compared[i] += c.compared[i]; t.wrong[i] += c.wrong[i]; } t.oldRounding += c.oldRounding; t.raced += c.raced; }
    char m[2400]; int n = 0, split = 0; u32 wrong = 0;                      // the log cuts lines at 1,000 characters: two lines
    for (int i = 0; i < kWhats; i++) { if (i == kNaval) split = n; wrong += t.wrong[i]; if (t.calls[i]) n += snprintf(m + n, sizeof m - n, " %s=%u", kName[i], t.calls[i]); if (t.compared[i]) n += snprintf(m + n, sizeof m - n, "(compared %u WRONG %u)", t.compared[i], t.wrong[i]); }
    const ::wshots::WeaponRing* const r = g_ring;
    Log("%sweapon64 %s: weapon_turret=%d weapon_aim=%d weapon_shot=%d weapon_flight=%d WRONG=%u old_rounding=%u orders_meanwhile=%u | BSP.exe: checked=%u WRONG=%u lost=%u | calls:%.*s", *when ? "" : "BSPCHECK ", *when ? when : "at exit",
        g_turret, g_aim, g_shot, g_flight, wrong, t.oldRounding, t.raced, r ? r->checked : 0, r ? r->wrong : 0, r ? r->lost : 0, split ? split : 5, split ? m : " none");
    if (n > split) Log("weapon64 %s: more calls:%s", *when ? when : "at exit", m + split);
}
void Flush() { Report(""); }
int Switch(const char* key) { const int v = IniInt("world_shots", key, 0); return v == 1 || v == 2 ? v : 0; }
}  // namespace

void Install() {
    g_turret = Switch("weapon_turret"); g_aim = Switch("weapon_aim"); g_shot = Switch("weapon_shot"); g_flight = Switch("weapon_flight");
    if (!g_turret && !g_aim && !g_shot && !g_flight) return;
    if (g_turret) { g_hooks.step = &Step; g_hooks.settle = &Settle; g_hooks.allows = &Allows; g_hooks.canFire = &CanFire; }
    if (g_turret || g_aim == 1) g_hooks.order = &Order;                     // the gunner's compare looks at the orders, too
    if (g_aim) { g_hooks.meeting = &Meeting; g_hooks.lead = &LeadOn; g_hooks.gravity = &Gravity; g_hooks.gunner = &GunnerTick; g_hooks.naval = &NavalTick; g_hooks.depthCharge = &DepthTick; g_hooks.spot = &SpotTick; g_hooks.torpedo = &TorpedoTick; }
    if (g_shot) ::guns::gun_shot_cb() = &ShotSeen;
    if (g_flight) { g_hooks.flight = &Flight; g_hooks.hitTest = &Hit; g_hooks.flak = &FlakStepTick; }
    weapon64_gun_hooks = &g_hooks; weapon64_weapon_hooks = &g_hooks; weapon64_flight_hooks = &g_hooks;
    AddFlush(&Flush);
    Log("weapon64: clean weapon code: weapon_turret=%d weapon_aim=%d weapon_shot=%d weapon_flight=%d (1 = compare, 2 = own). Needs [guns] enabled=1 (%d), the [weapon] masks and, for weapon_flight, [ballistic] replace=1 (%d)", g_turret, g_aim, g_shot, g_flight, IniInt("guns", "enabled", 0), IniInt("ballistic", "replace", 0));
}
void Link(::wshots::Block* b) { g_ring = b ? &b->weapon : nullptr; }
void FrameEnd() {
    if (!g_turret && !g_aim && !g_shot && !g_flight) return;
    static DWORD last = GetTickCount();
    if (ReportMs() && GetTickCount() - last > ReportMs()) { last = GetTickCount(); Report("so far"); }
}

}  // namespace ultra::weapon64

#include "../weapons/register_weapon64.inc"
