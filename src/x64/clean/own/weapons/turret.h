// turret.h - how a turret follows its wanted angles, and how its parts of the model follow the turret.
#pragma once
#include "game_calls.h"
#include "sectors.h"

namespace weapon_cpp::turret {
constexpr float kThere = 0.000174532935f;                                   // 0.01 degrees as the exe has it (CFAA48; the product of two floats is one step lower): closer than this = it points where it should
constexpr float kSlowDown = 10.0f * kDegree;                                 // before the target it gets slower, down to half speed

// ---- angles, used all over the game
inline void __fastcall wrapInPlace(float* angle, Edx) { *angle = wrapped(*angle); }
inline float __stdcall angleDifference(float a, float b) { return wrappedByTurns(a - b); }
inline float __stdcall angleSum(float a, float b) { return wrappedByTurns(a + b); }
inline float __stdcall rampBetween(float x0, float y0, float x1, float y1, float x) { return ramp(x0, y0, x1, y1, x); }

inline bool __fastcall mayTurnTo(const Mount* mount, Edx, float yaw, float pitch) { return sectorsAllow(Sectors(mount), yaw, pitch, kMayTurn); }
inline bool __fastcall mayFireAt(const Mount* mount, Edx, float yaw, float pitch) { return sectorsAllow(Sectors(mount), yaw, pitch, kMayFire); }

// ---- orders
inline bool __fastcall canReach(Gun* gun, Edx, float yaw, float pitch) { return sectorsAllow(Sectors(mountOf(gun)), wrapped(yaw), wrapped(pitch), kMayTurn); }
inline bool __fastcall orderAngles(Gun* gun, Edx, float yaw, float pitch) {
    const Angles wish{wrapped(yaw), wrapped(pitch)};
    gun->value4A0 = -1.0f;
    if (!sectorsAllow(Sectors(mountOf(gun)), wish.yaw, wish.pitch, kMayTurn)) return false;
    if (gun->cls->pitchSpeed == 0.0f || gun->cls->yawSpeed == 0.0f) return false;
    gun->wanted = wish;
    return true;
}
inline bool __fastcall canFire(Gun* gun, Edx, bool now) {
    if (gun->blocked != 0 || !sectorsAllow(Sectors(mountOf(gun)), gun->now.yaw, gun->now.pitch, kMayFire)) return false;
    return baseCanFire(gun, now);
}

// ---- turning. `now` starts again from `settled` in every picture; the end of the fixed step settles it
inline Gun* gunOf(uint32_t* tickPart) { return reinterpret_cast<Gun*>(reinterpret_cast<uint8_t*>(tickPart) - offsetof(Gun, tickPart)); }
inline float limitTurn(float turn, float speed, float dt) { const float most = larger(speed, 0.0f) * dt; return held(turn, -most, most); }

inline void __fastcall step(uint32_t* tickPart, Edx, float dt) {
    Gun* const gun = gunOf(tickPart);
    if (gun->unit->dead != 0 || gun->destroyed != 0) return;
    const GunClass* const cls = gun->cls;
    Angles now = gun->settled;
    const Angles wanted{wrapped(gun->wanted.yaw), wrapped(gun->wanted.pitch)};
    if (cls->yawSpeed <= 0.0f) now.yaw = wanted.yaw;
    if (cls->pitchSpeed <= 0.0f) now.pitch = wanted.pitch;
    if (gun->wanted.yaw != wanted.yaw) gun->wanted.yaw = wanted.yaw;         // nearly always the same: other threads read this memory
    if (gun->wanted.pitch != wanted.pitch) gun->wanted.pitch = wanted.pitch;
    const float yawLeft = gapBetween(wanted.yaw, now.yaw), pitchLeft = gapBetween(wanted.pitch, now.pitch);
    if (yawLeft < kThere && pitchLeft < kThere) { gun->now = now; return; }

    const Sectors sectors(mountOf(gun));
    Angles turn = turnToMake(sectors, now, wanted);
    turn = {limitTurn(turn.yaw, cls->yawSpeed, dt), limitTurn(turn.pitch, cls->pitchSpeed, dt)};
    if (!isKind(gun, kRemoteGun)) {
        turn.yaw *= ramp(0.0f, 0.5f, kSlowDown, 1.0f, yawLeft);
        turn.pitch *= ramp(0.0f, 0.5f, kSlowDown, 1.0f, pitchLeft);
    }
    const Angles next{wrapped(now.yaw + turn.yaw), wrapped(now.pitch + turn.pitch)};
    gun->now = {sectorsAllow(sectors, next.yaw, next.pitch, kMayTurn) ? next.yaw : now.yaw, next.pitch};
}
inline void __fastcall settle(uint32_t* tickPart, Edx) {
    Gun* const gun = gunOf(tickPart);
    gun->settled = {wrapped(gun->now.yaw), wrapped(gun->now.pitch)};
}

// ---- the model
inline void __fastcall turnModel(Gun* gun, Edx) {
    Node* const yawNode = gun->yawNode;
    if (yawNode == nullptr) return;
    const Axes yaw = turnAroundY(-gun->now.yaw), pitch = turnAroundX(-gun->now.pitch);
    if (Node* const pitchNode = gun->pitchNode; pitchNode != nullptr) {
        const Matrix turret = matrixOf(yaw, yawNode->local.place), barrels = matrixOf(pitch, pitchNode->local.place);
        setLocal(yawNode, &turret);
        setLocal(pitchNode, &barrels);
    } else {                                                                 // one part turns both ways
        const Matrix both = matrixOf(turned(pitch, yaw), yawNode->local.place);
        setLocal(yawNode, &both);
    }
}
// once per picture: recoil, animation, and the barrels that slide back along the gun
inline void __fastcall update(Gun* gun, Edx, float dt) {
    updateRecoil(gun, dt);
    if (dt <= 0.0f) return;
    for (uint32_t i = 0; i < gun->barrels.size() && i < gun->cls->barrelPlaces.size(); ++i) {
        const Barrel& barrel = gun->barrels.first[i];
        if (barrel.moving == 0) continue;
        const Vec3 place = gun->cls->barrelPlaces.first[i] + barrel.node->local.forward * barrel.recoil;
        setPlace(barrel.node, &place);
    }
    applyAngles(gun);
}

// where the gun stands on its unit; a part of a moving platform keeps its height above the ground
inline Matrix* __fastcall mountFrame(Gun* gun, Edx, Matrix* out) {
    *out = mountOf(gun)->frame;
    Entity* const part = gun->parent;
    if (part == nullptr || !isKind(part, kPlatformPart)) return out;
    Entity* const platform = part->parent;
    if (platform == nullptr || !isKind(platform, kPlatform)) return out;
    refresh(part);
    Matrix inWorld = *out * part->world;
    inWorld.place.y = larger(0.0f, groundHeight(platform, inWorld.place.x, inWorld.place.z));
    *out = inWorld * inverseOf(part);
    return out;
}

// ---- what is saved and sent of a turret
struct Snapshot {
    uint8_t unknown00[0x20];
    Angles settled, wanted;
    uint32_t value30, unknown34;
    float value38, value3C;
    Ptr32<uint32_t> part;
};
AT(Snapshot, settled, 0x20); AT(Snapshot, value38, 0x38); AT(Snapshot, part, 0x40);
inline void __fastcall writeSnapshot(Gun* gun, Edx, Snapshot* out, const void* current) {
    const bool firing = gun->firing.size() > 0;
    out->part = &gun->snapshotPart;
    out->settled = {wrapped(gun->settled.yaw), wrapped(gun->settled.pitch)};
    out->wanted = {wrapped(gun->wanted.yaw), wrapped(gun->wanted.pitch)};
    out->value30 = gun->value49C;
    out->value38 = firing ? gun->value370 : -1.0f;
    out->value3C = firing ? 0.0f : -1.0f;
    readSnapshot(out, current);
}
}  // namespace weapon_cpp::turret
