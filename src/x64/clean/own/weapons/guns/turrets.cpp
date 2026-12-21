#include "own/scene/world_state.h"
// turrets.cpp - the angles of a turret: at the start of a mission, at rest, towards a place, and as another computer reports them.
#include "../own_functions.h"
#include "guns_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::guns {
namespace {
bool orderAngles(Gun* gun, float yaw, float pitch) { return call<bool>(exe::fn::turningGun::orderAngles, gun, {yaw, pitch}); }
void turnModel(Gun* gun) { call(exe::fn::turningGun::turnModel, gun); }
void jumpTo(Gun* gun, const Angles& to) { gun->now = gun->settled = gun->wanted = to; }

// The yaw itself or one half a degree beside it, where the mount may turn. Angles come back from the network rounded.
float allowedYaw(const Mount* mount, float yaw) {
    if (!mount) return kNever;
    for (const float beside : {0.0f, kHalfDegree, -kHalfDegree}) {
        const float tried = wrapped(yaw + beside);
        for (const Sector& s : mount->sectors) if (s.holdsYaw(tried) && s.allows & kMayTurn) return tried;
    }
    return kNever;
}
}  // namespace
// The turret is elsewhere on another computer. A small difference is left to the next steps, a big one is corrected at once.
void setAngles(Gun* gun, float wantedYaw, float wantedPitch, float nowYaw, float nowPitch) {
    constexpr float kTooFar = 0.8f;
    gun->sentNow = {wrapped(nowYaw), wrapped(nowPitch)};
    gun->sentWanted = {wrapped(wantedYaw), wrapped(wantedPitch)};
    const Mount* mount = gun->mount();
    const float yaw = allowedYaw(mount, gun->sentWanted.yaw);
    if (yaw == kNever) return;
    if (gapBetween(gun->sentNow.yaw, gun->now.yaw) > kTooFar) {
        const float here = allowedYaw(mount, gun->sentNow.yaw);
        if (here == kNever) return;
        gun->now.yaw = gun->settled.yaw = here;
    }
    if (gapBetween(gun->sentNow.pitch, gun->now.pitch) > kTooFar) gun->now.pitch = gun->settled.pitch = gun->sentNow.pitch;
    gun->wanted = {yaw, gun->sentWanted.pitch};
    turnModel(gun);
}
namespace {
struct SentAngles {                                                       // part of a message about a gun
    u8 unknown00[0xC];
    s32 step;
    u8 unknown10[0xD];
    u8 isComplete, unknown1E[2];
    Angles now, wanted;
    u32 unknown30;
    u8 hasNowYaw, hasNowPitch, hasWantedYaw, hasWantedPitch;
};
FIELD_AT(SentAngles, isComplete, 0x1D); FIELD_AT(SentAngles, now, 0x20); FIELD_AT(SentAngles, hasNowYaw, 0x34);
void applySentAngles(Gun* gun, const SentAngles* sent) {
    if (gun->sentStep != -1 && sent->step < gun->sentStep) return;        // older than what we know
    gun->sentStep = sent->step;
    for (const s32 player : {0, 1}) if (call<bool>(exe::fn::unit::isLocalPlayersRole, gun, {player})) return;                                // he aims it himself
    if (!sent->isComplete) return;
    gun->unknown49C = sent->unknown30;
    const float nowYaw = sent->hasNowYaw ? sent->now.yaw : gun->sentNow.yaw, nowPitch = sent->hasNowPitch ? sent->now.pitch : gun->sentNow.pitch;
    const float wantedYaw = sent->hasWantedYaw ? sent->wanted.yaw : gun->sentWanted.yaw, wantedPitch = sent->hasWantedPitch ? sent->wanted.pitch : gun->sentWanted.pitch;
    setAngles(gun, wantedYaw, wantedPitch, nowYaw, nowPitch);
}

// ---- the start
Angles restingAngles(const Mount* mount) {
    if (!mount) return {0, 0};
    if (mount->restYaw != kNever) return {mount->restYaw, mount->restPitch};
    for (const Sector& s : mount->sectors) {
        if (!(s.allows & kMayTurn && s.allows & kMayFire)) continue;
        return {std::max(s.yawMin, std::min((s.yawMin + s.yawMax) * 0.5f, s.yawMax)), std::max(s.pitchMin, std::min((s.pitchMin + s.pitchMax) * 0.5f, s.pitchMax))};
    }
    return {0, 0};                                                        // may fire nowhere: the game used what lies behind the last sector
}
void setUp(Gun* gun) {
    call(exe::fn::gun::setUp, gun);
    Mount* mount = gun->mount();
    const bool hasOwnPlace = ::world::stateOf(gun->descriptor.get()).chainMode != 0;           // ?
    const bool knowsNoSector = mount && mount->sectors.count <= 1 && !(mount->sectors.count == 1 && mount->sectors[0].allows & kMayTurn);
    if (hasOwnPlace && gun->cls->unknown38 == 0 && knowsNoSector && gun->yawNode) {                                               // a fixed gun fires along its model
        const Vec3 forward = gun->yawNode->local.forward;
        const float yaw = std::atan2(-forward.x, forward.z), pitch = std::atan2(forward.y, forward.z);
        const Sector along{kMayTurn | kMayFire, {}, yaw, yaw, pitch, pitch};
        cutSector(mount, &along);
    }
    const auto* saved = reinterpret_cast<const Ref<SavedState>*>(&gun->unknown61[0xC0 - 0x61])->get();
    if (saved && saved->kind == 2) jumpTo(gun, *reinterpret_cast<const Angles*>(saved->data.get() + 0x118));
    else {
        const Angles rest = restingAngles(mount);
        jumpTo(gun, {wrapped(rest.yaw), wrapped(rest.pitch)});
    }
    turnModel(gun);
}

// ---- towards something
void aimToRest(Gun* gun) {
    const Mount* mount = gun->mount();
    if (mount && mount->restYaw != kNever) orderAngles(gun, mount->restYaw, mount->restPitch);
}
void aimAllToRest(Unit* unit) { forParts(unit, kTurretKind, [](Gun& gun) { aimToRest(&gun); }); }
void aimAlong(Gun* gun, const Vec3* direction) {                          // direction in the world
    const Angles a = anglesOf(unitOf(turned(*direction, inverseOf(gun->parent.get()))));
    orderAngles(gun, -a.yaw, a.pitch);
}
float firingYaw(const Gun* gun, float yaw, float most) {
    const Mount* mount = gun->mount();
    return mount ? nearestFiringYaw(mount, yaw, most) : kNever;
}
// Can it fire at the target without turning its unit? Also says the way to the target in the axes of the unit.
bool reaches(Gun* gun, Entity* target, Vec3* direction, float* yaw, float* pitch) {
    const Vec3 muzzle = positionOf(gun->muzzleNode.get());
    *direction = unitOf(turned(positionOf(target) - muzzle, inverseOf(gun->parent.get())));
    const Angles a = anglesOf(*direction);
    *yaw = a.yaw >= kPi ? a.yaw - kTwoPi : a.yaw;
    *pitch = a.pitch;
    const Mount* mount = gun->mount();
    return mount && mayFire(mount, -*yaw, *pitch);
}
// The angles from the muzzle to a place, in the axes of the gun itself
void anglesTo(Gun* gun, const Vec3* place, float* pitch, float* yaw) {
    const Vec3 delta = *place - positionOf(gun->muzzleNode.get());
    const float square = dot(delta, delta);
    const float divisor = square > 1e-10 ? std::sqrt(square) : kNoLength;
    const Vec3 way{delta.x / divisor, delta.y / divisor, delta.z / divisor};
    const Vec3 rotated = turned(way, inverseOf(gun));
    const float length = std::sqrt(dot(rotated, rotated));
    const Vec3 local = rotated * (length > 0.0f ? 1.0f / length : 0.0f);
    Angles a = anglesOf(local);
    if (local.y > 1.0f || local.y < -1.0f) a.yaw = 0.0f;                   // 9558EE: straight up or down (rounded past 1) has no heading
    *pitch = wrapped(a.pitch);
    *yaw = wrapped(-a.yaw);
}

}  // namespace
// the part of v across the axis goes around it; axis: length 1
void turnAround(Vec3* out, const Vec3* v, const Vec3* axis, float angle) {
    *out = turnedAround(*v, *axis, angle);
}
namespace {
// what a gun of a unit last aimed at: when, from where, along which way
struct AimRecord { u8 unknown000[0x4A0]; float time; Vec3 from, direction; };
void noteAim(AimRecord* unit, float x, float y, float z, float yaw, float pitch) {
    unit->time = global<float>(exe::var::clockA8);
    unit->from = {x, y, z};
    unit->direction = {std::sin(yaw) * std::cos(pitch), std::sin(pitch), std::cos(yaw) * std::cos(pitch)};
}

x32::Rep rows[] = {
    {0x80E290, "weapon_turrets", "aimAllToRest", GAME_MEMBER(aimAllToRest)},
    {0x859830, "weapon_turrets", "noteAim", GAME_MEMBER(noteAim)},
    {0x85A3D0, "weapon_turrets", "setUp", GAME_MEMBER(setUp)},
    {0x85A9A0, "weapon_turrets", "reaches", GAME_MEMBER(reaches)},
    {0x85AB50, "weapon_turrets", "firingYaw", GAME_MEMBER(firingYaw)},
    {0x85AD00, "weapon_turrets", "aimToRest", GAME_MEMBER(aimToRest)},
    {0x85B0F0, "weapon_turrets", "setAngles", GAME_MEMBER(setAngles)},
    {0x85B980, "weapon_turrets", "aimAlong", GAME_MEMBER(aimAlong)},
    {0x85BA30, "weapon_turrets", "applySentAngles", GAME_MEMBER(applySentAngles)},
    {0x85C3F0, "weapon_turrets", "turnAround", GAME_REGISTERS(turnAround)},
    {0x955830, "weapon_turrets", "anglesTo", GAME_REGISTERS(anglesTo)},
};
extern "C" const x32::Fn k3a_0080E290 = GAME_MEMBER(aimAllToRest); extern "C" void k3_0080E290(x32::Cpu& c) { k3a_0080E290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00859830 = GAME_MEMBER(noteAim); extern "C" void k3_00859830(x32::Cpu& c) { k3a_00859830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085A9A0 = GAME_MEMBER(reaches); extern "C" void k3_0085A9A0(x32::Cpu& c) { k3a_0085A9A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085AD00 = GAME_MEMBER(aimToRest); extern "C" void k3_0085AD00(x32::Cpu& c) { k3a_0085AD00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085B0F0 = GAME_MEMBER(setAngles); extern "C" void k3_0085B0F0(x32::Cpu& c) { k3a_0085B0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085C3F0 = GAME_REGISTERS(turnAround); extern "C" void k3_0085C3F0(x32::Cpu& c) { k3a_0085C3F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00955830 = GAME_REGISTERS(anglesTo); extern "C" void k3_00955830(x32::Cpu& c) { k3a_00955830(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::guns
