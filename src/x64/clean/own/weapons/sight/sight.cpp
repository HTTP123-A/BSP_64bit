// sight.cpp - what a gun crew sees and where it aims: free line of fire, aiming error, the mark of the player's guns, the permissions of the commander.
#include "own/ai/ranges.h"
#include "../own_functions.h"
#include "../../shared/owners.h"
#include "own/weapons/director/state/settings.h"
#include "../ranges.h"
#include "../random.h"
#include "../racks/racks_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/menu/hud_aim.h"
#include "own/ai/dd_shore.h"

namespace weapons::sight {
using namespace weapons::racks;
namespace calls {
using namespace weapons::racks::calls;
}  // namespace calls
namespace {
u32 worldOfGame() { return global<u32>(owners::game<u32>() + 0x19CC); }
struct SightSettings {                                                    // a function gives their place
    u8 unknown00[0x88];
    float leadSeconds, rememberLine, eyeHeight;
    u32 unknown94;
    float mastShare;
    u32 unknown9C;
    float rememberSeen, rememberHidden;
};
FIELD_AT(SightSettings, rememberHidden, 0xA4);
const SightSettings& settings() { return *call<const SightSettings*>(exe::fn::score::settings, 0); }
struct Hit {                                                              // what a line met first
    Ref<Entity> entity;
    u32 unknown04;
    Vec3 place;
    u8 unknown14[0x54 - 0x14] = {};
    ~Hit() { call(exe::fn::hit::letGo, this); }
};

// ---- where the player's gun or a rocket would hit
Vec3* rocketImpact(const Plane* plane, Vec3* out) {                       // straight on, below the plane by what the rocket loses until it burns
    constexpr float kFar = weapon_ranges::sightProjection;
    Entity* entity = const_cast<Plane*>(plane);
    Vec3 from = positionOf(entity);
    from.y -= own::rocketDropOf(plane);
    *out = from + worldOf(entity).forward * kFar;
    Hit hit{};
    constexpr u32 kGroundAndShips = 68;                                 // ?
    if (call<bool>(exe::fn::hit::firstInWorld, worldOfGame(), {kGroundAndShips, &from, out, &hit, 0})) *out = hit.place;
    if (from.y > 0.0f && out->y < 0.0f) {                                 // the sea is in between
        const float share = from.y / (from.y - out->y);
        *out = {from.x + (out->x - from.x) * share, 0.0f, from.z + (out->z - from.z) * share};
    }
    return out;
}
// Looking from `eye`: at a target the lead is worked out; else it is the first thing on the line, or the end of the gun's range on that line.
void aimPointOf(Unit* unit, Gun* gun, const Vec3& eye, float pitch, float yaw, Entity* target, Vec3* out) {
    const Shot* shot = gun->ammunition->shot.get();
    const Vec3& nowhere = global<Vec3>(exe::var::nowhere);
    *out = nowhere;
    if (target) {
        const Vec3 muzzle = positionOf(gun);
        Vec3 room;
        float seconds;
        const Vec3* velocity = unit->aaLeadsTarget ? callVirtual<const Vec3*>(unit, 13, {&room}) : &nowhere;
        callRegisters(exe::fn::crew::leadTarget, &muzzle, target, {shot->speed, velocity, out, &seconds});
        return;
    }
    constexpr float kFar = ::game::ai::ranges::approachMetres, kLeastShare = 1.0f / 9.0f;
    Vec3 direction;
    callRegisters(exe::fn::math::direction, &direction, 0, {yaw, pitch});
    if (eye.x != 0.0f || eye.z != 0.0f) {
        const Vec3 end = eye + direction * kFar;
        Hit hit{};
        if (call<bool>(exe::fn::hit::lineThroughTree, call(exe::fn::hit::space, 0), {&eye, &end, callVirtual(unit, 8), &hit, 0}) && hit.place.y > 0.0f) { *out = hit.place; return; }
    }
    const Vec3 muzzle = positionOf(gun);
    const Vec3 foot = eye + direction * dot(muzzle - eye, direction), gap = foot - muzzle;                                           // of the line, nearest to the gun
    const float range = shot->range * shot->range;
    *out = foot + direction * std::sqrt(std::max(range - dot(gap, gap), range * kLeastShare));
    if (eye.y > 0.0f && out->y < 0.0f) *out = eye + (*out - eye) * (eye.y / std::max(eye.y - out->y, 1.0f));                         // not below the sea
}

// ours: the distance of the player's mark for the range readout of the ship HUD (own/menu/hud_aim.h, hud_readouts.cpp)
void aimPoint(Unit* unit, Gun* gun, const Vec3& eye, float pitch, float yaw, Entity* target, Vec3* out) {
    aimPointOf(unit, gun, eye, pitch, yaw, target, out);
    if (!unit || unit != owners::playerObject<Ref<Unit>>().get()) return;
    const Vec3& nowhere = global<Vec3>(exe::var::nowhere);
    if (out->x == nowhere.x && out->y == nowhere.y && out->z == nowhere.z) return;
    const Vec3 from = positionOf(unit), gap = *out - from;
    hud_aim::publish(unit, std::sqrt(gap.x * gap.x + gap.z * gap.z), ::weapons::gameTime());
}

// ---- free line of fire: small guns do not shoot through a hill or a friend
struct LinePredicate { u32 table; Hit hit; u32 ownGroup; };
constexpr float kAbove = 5.0f;                                             // the line runs to 5 m above the target, and there from 5 m above the muzzle when it looks for friends
Vec3 endOfLine(Entity* target) {
    Vec3 to = positionOf(target);
    to.y = std::max(to.y + kAbove, kAbove);
    return to;
}
bool isFriendBetween(LinePredicate* p, const Vec3& from, const Vec3& to, Entity* shooter, Entity* target) {
    constexpr s32 kUnits = 5;
    if (!call<bool>(exe::fn::hit::nearestUnitOnLine, call(exe::fn::hit::space, 0), {&from, &to, shooter->collisionNode(), target->collisionNode(), &p->hit, kUnits})) return false;
    const auto partyOf = [](const Entity* e) { return global<u32>(addressOf(e) + 0x54); };
    const Entity* inTheWay = p->hit.entity.get();
    return inTheWay && partyOf(inTheWay) == partyOf(shooter);
}
bool isBlocked(LinePredicate* p, const Vec3* muzzle, Entity* shooter, Entity* target, float) {
    if (!target) return false;
    constexpr s32 kGround = 68;                                           // the kind of the landscape (4F1360)
    Vec3 to = endOfLine(target), from = *muzzle;
    from.y += kAbove;
    if (call<bool>(exe::fn::hit::lineThroughTree, call(exe::fn::hit::space, 0), {muzzle, &to, 0, &p->hit, kGround})) return true;
    return isFriendBetween(p, from, to, shooter, target);
}
struct Seen { Ref<Entity> target; u8 isFree, unknown05[3]; float seconds; };                                                         // an answer that is kept for a while
const Seen* findSeen(const Array<Seen>& memory, const Entity* target) {
    return memory.findWalking([target](const Seen& seen) { return seen.target.get() == target; });
}
bool remember(Array<Seen>& memory, Entity* target, bool isFree, float seconds, float previousY = 0.0f) {
    Seen seen{};
    // 864F1A replaces just the low byte of the adjusted height on the stack.
    std::memcpy(seen.unknown05, reinterpret_cast<const u8*>(&previousY) + 1, sizeof seen.unknown05);
    setRef(seen.target, target);
    seen.isFree = isFree;
    seen.seconds = seconds * randomBetween(0.8f, 1.2f);                   // not all at the same time
    memory.append(seen, Array<Seen>::Growth::kTwicePlusTwo);             // 72F784
    return isFree;
}
struct LineOfFire { u32 table; Ref<Gun> gun; Ref<void> predicate; Array<Seen> memory; };
// ours ([ddshore], own/ai/dd_shore.h): the straight line of a dual-purpose gun to a target on land meets ground; its shell flies higher. Free when the
// shell clears the ground and no friend is in between.
bool isShellWayFree(const LineOfFire* line, const Vec3& muzzle, Entity* target) {
    const Gun* gun = line->gun.get();
    if (!ddshore::settings().enabled || gun->cls->category != kDualPurpose || !ddshore::isOnLand([target](s32 kind) { return target->isKindOf(kind); })) return false;
    const u32 world = worldOfGame();
    if (world == 0) return false;
    constexpr double kGravity = 9.81;
    const auto ground = [world](double x, double z, double& height) {
        const Vec3 point{static_cast<float>(x), 0.0f, static_cast<float>(z)};
        float y = 0.0f;
        if (!call<bool>(exe::fn::planes::groundHeight, world, {&point, &y})) return false;
        height = y;
        return true;
    };
    const Vec3 at = positionOf(target);
    if (!ddshore::shellClears(ground, {muzzle.x, muzzle.y, muzzle.z}, {at.x, at.y, at.z}, gun->ammunition->shot->speed, kGravity)) return false;
    Vec3 from = muzzle;
    from.y += kAbove;
    if (isFriendBetween(static_cast<LinePredicate*>(line->predicate.get()), from, endOfLine(target), gun->unit.get(), target)) return false;
    ddshore::count(target, ddshore::kOverRidge);
    return true;
}
bool isLineFree(const LineOfFire* line, Entity* target) {
    Gun* gun = line->gun.get();
    const Vec3 muzzle = positionOf(gun);
    if (!callVirtual<bool>(line->predicate.get(), 1, {&muzzle, gun->unit.get(), target, gun->ammunition->shot->speed})) return true;
    return target && isShellWayFree(line, muzzle, target);
}
bool mayShootAt(LineOfFire* line, Entity* target) {
    if (!line->predicate) return true;
    if (const Seen* seen = findSeen(line->memory, target)) return seen->isFree;
    return remember(line->memory, target, isLineFree(line, target), settings().rememberLine);
}

// ---- what the crews of a unit see
struct Lookout { u32 table; Array<Seen> memory; float seconds; };
struct MastModel { u8 unknown00[0x2C]; float low; u8 unknown30[8]; float high; };
float heightOf(const Entity* target) {                                    // of the part that is seen first
    constexpr s32 kUnitKind = kinds::kUnit;
    const SightSettings& s = settings();
    const UnitClass* cls = target->isKindOf(kUnitKind) ? static_cast<const Unit*>(target)->cls.get() : nullptr;
    if (!cls) return s.eyeHeight;
    const auto* model = global<Ref<const MastModel>>(addressOf(cls) + 0x50).get();
    if (model && call<bool>(exe::fn::sight::hasPoints, model)) return model->high + std::max((model->high - model->low) * s.mastShare, s.eyeHeight);
    return global<float>(addressOf(cls) + 0xA8) + s.eyeHeight;
}
bool seesPlace(void* lookout, Vec3 place) { return call<bool>(exe::fn::hit::traceLine, lookout, {place.x, place.y, place.z}); }
bool sees(Lookout* lookout, Entity* target) {
    if (const Seen* seen = findSeen(lookout->memory, target)) return seen->isFree;
    Vec3 place = positionOf(target);
    place.y += heightOf(target);
    const bool isFree = seesPlace(lookout, place);
    return remember(lookout->memory, target, isFree, isFree ? settings().rememberSeen : settings().rememberHidden, place.y);
}
void forgetOld(Lookout* lookout, float seconds) {
    lookout->seconds -= seconds;
    Array<Seen>& memory = lookout->memory;
    for (u32 i = 0; i < static_cast<u32>(memory.count); ++i) {             // 862C4F: one pass; a forgotten one is closed up at once by moving the rest down
        Seen* const items = memory.begin();
        items[i].seconds -= seconds;
        if (!(0.0f > items[i].seconds)) continue;
        for (Seen* at = items + i; at != items + memory.count - 1; ++at) *at = at[1];
        --memory.count;
        --i;
    }
}

// ---- aiming error: the crews shoot at a place beside the target, the farther away the farther off, up to a limit; both by the skill of the crew
struct ErrorOfSkill { u8 unknown00[0xC]; float most, perMetre, spread; u8 unknown18[0x10]; };
static_assert(sizeof(ErrorOfSkill) == 0x28);
struct AimError {
    u32 table, unknown04[3];
    u8 unknown10, unknown11[3];
    s32 skill;
    Ref<Entity> shooter, target;                                          // the target: watched
    Matrix targetBefore;                                                  // where it was a moment ago
    Vec3 targetAhead;
    float angle, distance;
    Vec3 offset;
    float since80, since;
    u8 isRanged, unknown89[3];
};
FIELD_AT(AimError, targetBefore, 0x20); FIELD_AT(AimError, targetAhead, 0x60); FIELD_AT(AimError, offset, 0x74); FIELD_AT(AimError, isRanged, 0x88);
AimError* beginAim(AimError* e, Entity* shooter, Entity* target) {
    e->table = exe::vtable::AimErrorTable;
    e->unknown04[0] = e->unknown04[1] = e->unknown04[2] = 0;
    e->unknown10 = 0;
    setRef(e->shooter, shooter);
    setRef(e->target, target);
    e->skill = global<s32>(addressOf(shooter) + 0x390);
    callRegisters(exe::fn::entity::watch, target, e);
    e->since80 = e->since = gameTime();

    const ErrorOfSkill& error = global<ErrorOfSkill>(global<u32>(exe::var::skills::aimErrors) + static_cast<u32>(e->skill) * sizeof(ErrorOfSkill));
    // 864880 as the exe: the length in x87 precision with its "too short = 0", the offset turned about the up axis by the game's turnVector,
    // the lead asked of the target twice (once for where it was, once for where it goes), the settings asked once, first
    const float mostOfSkill = error.most;
    const Vec3& place = positionOf(target);
    const Vec3& from = positionOf(e->shooter.get());
    const float dx = from.x - place.x, dy = from.y - place.y, dz = from.z - place.z;
    const float square = static_cast<float>(static_cast<double>(dx) * dx + static_cast<double>(dy) * dy + static_cast<double>(dz) * dz);
    const float length = square > 1e-10 ? static_cast<float>(std::sqrt(static_cast<double>(square))) : 0.0f;
    const float scaled = static_cast<float>(static_cast<double>(error.perMetre) * length);
    const float most = mostOfSkill > scaled ? scaled : mostOfSkill;
    e->distance = randomBetween(static_cast<float>(static_cast<double>(most) * error.spread), most);
    e->angle = randomBetween(0.0f, kTwoPi);
    e->offset = {0.0f, 0.0f, e->distance};
    Vec3 up{0.0f, 1.0f, 0.0f};                                            // the exe hands this same place to the first lead below as room for its answer
    turnAround(&e->offset, &e->offset, &up, e->angle);

    const float leadSeconds = settings().leadSeconds;
    Entity* aimedAt = e->target.get();
    if (aimedAt->worldIsFresh == 0) call(exe::fn::entity::refreshWorld, aimedAt);
    call(exe::fn::other::BSP_Matrix_Copy4x4X87, &e->targetBefore, {&aimedAt->world});
    const auto leadOf = [&](Entity* t, Vec3* room) {
        const Vec3& velocity = *callVirtual<const Vec3*>(t, 13, {room});
        return Vec3{static_cast<float>(static_cast<double>(velocity.x) * leadSeconds), static_cast<float>(static_cast<double>(velocity.y) * leadSeconds),
                    static_cast<float>(static_cast<double>(velocity.z) * leadSeconds)};
    };
    const Vec3 behind = leadOf(e->target.get(), &up);
    e->targetBefore.place = e->targetBefore.place - behind;
    Vec3 room;
    const Vec3 ahead = leadOf(e->target.get(), &room);
    const Vec3& now = positionOf(e->target.get());
    e->targetAhead = {now.x + ahead.x, 0.0f, now.z + ahead.z};
    return e;
}
struct GunBot { u8 unknown00[0x84]; Vec3 aimOffset; };
struct AimedGun : Entity { u8 unknown150[0x398 - 0x150]; Ref<GunBot> bot; u8 unknown39C[0x474 - 0x39C]; float lastShot; };
FIELD_AT(AimedGun, lastShot, 0x474);
void useAimError(AimError* e, AimedGun* gun) {
    if (gun->bot) gun->bot->aimOffset = e->offset;
    if (!e->isRanged) e->isRanged = gun->lastShot > e->since;             // somebody has shot at it since
}

// ---- the commander's permissions go to the crews; all of them again every tenth time, in case somebody else has changed them
struct Crews {
    u32 unknown00;
    Ref<Entity> unit;
    u8 unknown08[0x48];
    Ref<Entity> owner;                                                    // ?
    u8 unknown54[0x1C];
    u8 mayFire[kNoCategory], isStill;                                     // by guns::Category, 0 .. 11
};
FIELD_AT(Crews, mayFire, 0x70);
struct Bridge { Ref<Crews> crews; Ref<void> director; s32 untilAll; u8 fireIsFree, torpedoes, artillery, antiAir, depthCharges; };
void passPermissions(Bridge* b, bool all) {
    constexpr s32 kPlaneKind = 15, kEveryTenth = 10;
    Crews* crews = b->crews.get();
    const auto& may = ::weapons::director::settingsOf(b->director.get());
    crews->isStill = may.mayMove;
    if (--b->untilAll <= 0 || all) { all = true; b->untilAll = kEveryTenth; }
    if (all || may.mayFire != b->fireIsFree) {
        b->fireIsFree = may.mayFire;
        for (s32 category = 0; category < 12; ++category) if (category != kTorpedoTube && category != 8) crews->mayFire[category] = b->fireIsFree != 0;
        if (!b->fireIsFree && crews->owner && crews->owner->isKindOf(kPlaneKind)) crews->mayFire[0] = crews->mayFire[kMachineGun] = 1;                           // gunners of planes always defend themselves
    }
    const auto pass = [crews](bool always, u8 now, u8& before, u32 allow) {
        if (!always && now == before) return;
        before = now;
        call(allow, crews, {now});
    };
    pass(all, may.torpedoes, b->torpedoes, exe::fn::commander::allowTorpedoes);
    pass(all, may.artillery, b->artillery, exe::fn::commander::allowArtillery);
    pass(all, may.antiAir, b->antiAir, exe::fn::commander::allowAntiAir);
    pass(false, may.depthCharges, b->depthCharges, exe::fn::commander::allowDepthCharges);
}
bool submarineMayFire(const Crews* crews, s32 category) {                 // by its depth
    if (category == kTorpedoTube) return call<bool>(exe::fn::submarine::tubesCanFire, crews->unit.get());
    return category >= kMachineGun && category <= kDualPurpose && own::canUseDeckGun(crews->unit.get());
}
void* orderedTarget(const Crews* crews) {                                 // of the unit, else of the ship that leads its formation
    constexpr s32 kShipKind = 6;
    const Entity* unit = crews->unit.get();
    if (!unit) return nullptr;
    if (void* target = callVirtual<void*>(unit, 11)) return target;
    const u32 formation = global<u32>(addressOf(unit) + 0x34);
    const auto* leader = formation ? call<const Entity*>(exe::fn::entity::leaderOf, formation) : nullptr;
    if (!leader || !leader->isKindOf(kShipKind)) return nullptr;
    return callVirtual<void*>(global<Ref<void>>(addressOf(leader) + 0x738).get(), 11);
}

x32::Rep rows[] = {
    {0x729670, "weapon_sight", "isLineFree", GAME_MEMBER(isLineFree)},
    {0x72CDD0, "weapon_sight", "isBlocked", GAME_MEMBER(isBlocked)},
    {0x72F6E0, "weapon_sight", "mayShootAt", GAME_MEMBER(mayShootAt)},
    {0x7C2450, "weapon_sight", "rocketImpact", GAME_MEMBER(rocketImpact)},
    {0x8624C0, "weapon_sight", "passPermissions", GAME_MEMBER(passPermissions)},
    {0x862660, "weapon_sight", "useAimError", GAME_MEMBER(useAimError)},
    {0x8627A0, "weapon_sight", "submarineMayFire", GAME_MEMBER(submarineMayFire)},
    {0x862C30, "weapon_sight", "forgetOld", GAME_MEMBER(forgetOld)},
    {0x863640, "weapon_sight", "orderedTarget", GAME_MEMBER(orderedTarget)},
    {0x864880, "weapon_sight", "beginAim", GAME_MEMBER(beginAim)},
    {0x864D90, "weapon_sight", "sees", GAME_MEMBER(sees)},
    {0x957BD0, "weapon_sight", "aimPoint", GAME_REGISTERS(aimPoint)},
};
extern "C" const x32::Fn k3a_00864880 = GAME_MEMBER(beginAim); extern "C" void k3_00864880(x32::Cpu& c) { k3a_00864880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C2450 = GAME_MEMBER(rocketImpact); extern "C" void k3_007C2450(x32::Cpu& c) { k3a_007C2450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008624C0 = GAME_MEMBER(passPermissions); extern "C" void k3_008624C0(x32::Cpu& c) { k3a_008624C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00864D90 = GAME_MEMBER(sees); extern "C" void k3_00864D90(x32::Cpu& c) { k3a_00864D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00957BD0 = GAME_REGISTERS(aimPoint); extern "C" void k3_00957BD0(x32::Cpu& c) { k3a_00957BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00862660 = GAME_MEMBER(useAimError); extern "C" void k3_00862660(x32::Cpu& c) { k3a_00862660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00862C30 = GAME_MEMBER(forgetOld); extern "C" void k3_00862C30(x32::Cpu& c) { k3a_00862C30(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::sight
namespace weapons::own {
bool mayShootAt(void* lineOfFire, void* target) { return sight::mayShootAt(static_cast<sight::LineOfFire*>(lineOfFire), static_cast<sight::Entity*>(target)); }
}  // namespace weapons::own
