// sight.cpp - what a gun crew sees and where it aims: free line of fire, aiming error, the mark of the player's guns, the permissions of the commander.
#include "../racks/racks_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::sight {
using namespace weapons::racks;
namespace calls {
using namespace weapons::racks::calls;
constexpr u32 kSpatialIndex = game::exe::fn::hit::space, kFirstOnLine = game::exe::fn::hit::lineThroughTree, kNearestUnitOnLine = game::exe::fn::hit::nearestUnitOnLine, kFirstInWorld = game::exe::fn::hit::firstInWorld, kEndHit = game::exe::fn::hit::letGo;
constexpr u32 kIntercept = game::exe::fn::crew::leadTarget, kDirection = game::exe::fn::math::direction, kTurnAbout = game::exe::fn::turningGun::turnVector, kSightSettings = game::exe::fn::score::settings, kSeesPlace = game::exe::fn::hit::traceLine, kHasPoints = game::exe::fn::sight::hasPoints;
constexpr u32 kRocketDrop = game::exe::fn::plane::rocketDrop, kDeckGunCanFire = game::exe::fn::submarine::deckGunCanFire, kTubesCanFire = game::exe::fn::submarine::tubesCanFire, kLeaderOf = game::exe::fn::entity::leaderOf;
constexpr u32 kAllowTorpedoes = game::exe::fn::commander::allowTorpedoes, kAllowArtillery = game::exe::fn::commander::allowArtillery, kAllowAntiAir = game::exe::fn::commander::allowAntiAir, kAllowDepthCharges = game::exe::fn::commander::allowDepthCharges;
constexpr u32 kAimErrorTable = game::exe::vtable::AimErrorTable, kAimErrors = game::exe::var::skills::aimErrors;
}  // namespace calls
namespace {
u32 worldOfGame() { return global<u32>(global<u32>(calls::kGame) + 0x19CC); }
float randomBetween(float low, float high) { return callFloat(calls::kRandomBetween, 1, {low, high}); }
struct SightSettings {                                                    // a function gives their place
    u8 unknown00[0x88];
    float leadSeconds, rememberLine, eyeHeight;
    u32 unknown94;
    float mastShare;
    u32 unknown9C;
    float rememberSeen, rememberHidden;
};
FIELD_AT(SightSettings, rememberHidden, 0xA4);
const SightSettings& settings() { return *call<const SightSettings*>(calls::kSightSettings, 0); }
struct Hit {                                                              // what a line met first
    Ref<Entity> entity;
    u32 unknown04;
    Vec3 place;
    u8 unknown14[0x54 - 0x14] = {};
    ~Hit() { call(calls::kEndHit, this); }
};

// ---- where the player's gun or a rocket would hit
Vec3* rocketImpact(const Plane* plane, Vec3* out) {                       // straight on, below the plane by what the rocket loses until it burns
    constexpr float kFar = 10000.0f;
    Entity* entity = const_cast<Plane*>(plane);
    Vec3 from = positionOf(entity);
    from.y -= callFloat(calls::kRocketDrop, plane);
    *out = from + worldOf(entity).forward * kFar;
    Hit hit{};
    constexpr u32 kGroundAndShips = 0x44;                                 // ?
    if (call<bool>(calls::kFirstInWorld, worldOfGame(), {kGroundAndShips, &from, out, &hit, 0})) *out = hit.place;
    if (from.y > 0.0f && out->y < 0.0f) {                                 // the sea is in between
        const float share = from.y / (from.y - out->y);
        *out = {from.x + (out->x - from.x) * share, 0.0f, from.z + (out->z - from.z) * share};
    }
    return out;
}
// Looking from `eye`: at a target the lead is worked out; else it is the first thing on the line, or the end of the gun's range on that line.
void aimPoint(Unit* unit, Gun* gun, const Vec3& eye, float pitch, float yaw, Entity* target, Vec3* out) {
    const Shot* shot = gun->ammunition->shot.get();
    const Vec3& nowhere = global<Vec3>(calls::kNowhere);
    *out = nowhere;
    if (target) {
        const Vec3 muzzle = positionOf(gun);
        Vec3 room;
        float seconds;
        const Vec3* velocity = unit->aaLeadsTarget ? callVirtual<const Vec3*>(unit, 13, {&room}) : &nowhere;
        callRegisters(calls::kIntercept, &muzzle, target, {shot->speed, velocity, out, &seconds});
        return;
    }
    constexpr float kFar = 1000.0f, kLeastShare = 1.0f / 9.0f;
    Vec3 direction;
    callRegisters(calls::kDirection, &direction, 0, {yaw, pitch});
    if (eye.x != 0.0f || eye.z != 0.0f) {
        const Vec3 end = eye + direction * kFar;
        Hit hit{};
        if (call<bool>(calls::kFirstOnLine, call(calls::kSpatialIndex, 0), {&eye, &end, callVirtual(unit, 8), &hit, 0}) && hit.place.y > 0.0f) { *out = hit.place; return; }
    }
    const Vec3 muzzle = positionOf(gun);
    const Vec3 foot = eye + direction * dot(muzzle - eye, direction), gap = foot - muzzle;                                           // of the line, nearest to the gun
    const float range = shot->range * shot->range;
    *out = foot + direction * std::sqrt(std::max(range - dot(gap, gap), range * kLeastShare));
    if (eye.y > 0.0f && out->y < 0.0f) *out = eye + (*out - eye) * (eye.y / std::max(eye.y - out->y, 1.0f));                         // not below the sea
}

// ---- free line of fire: small guns do not shoot through a hill or a friend
struct LinePredicate { u32 table; Hit hit; u32 ownGroup; };
bool isBlocked(LinePredicate* p, const Vec3* muzzle, Entity* shooter, Entity* target, float) {
    if (!target) return false;
    constexpr float kAbove = 5.0f;
    constexpr s32 kUnits = 5, kGround = 0x44;                             // ?
    const u32 index = call(calls::kSpatialIndex, 0);
    Vec3 to = positionOf(target), from = *muzzle;
    to.y = std::max(to.y + kAbove, kAbove);
    from.y += kAbove;
    if (call<bool>(calls::kFirstOnLine, index, {muzzle, &to, 0, &p->hit, kGround})) return true;
    if (!call<bool>(calls::kNearestUnitOnLine, index, {&from, &to, callVirtual(shooter, 44), callVirtual(target, 44), &p->hit, kUnits})) return false;
    const auto partyOf = [](const Entity* e) { return global<u32>(addressOf(e) + 0x54); };
    const Entity* inTheWay = p->hit.entity.get();
    return inTheWay && partyOf(inTheWay) == partyOf(shooter);
}
struct Seen { Ref<Entity> target; u8 isFree, unknown05[3]; float seconds; };                                                         // an answer that is kept for a while
const Seen* findSeen(const Array<Seen>& memory, const Entity* target) {
    for (const Seen& seen : memory) if (seen.target.get() == target) return &seen;
    return nullptr;
}
bool remember(Array<Seen>& memory, Entity* target, bool isFree, float seconds) {
    Seen seen{};
    setRef(seen.target, target);
    seen.isFree = isFree;
    seen.seconds = seconds * randomBetween(0.8f, 1.2f);                   // not all at the same time
    memory.append(seen);
    return isFree;
}
struct LineOfFire { u32 table; Ref<Gun> gun; Ref<void> predicate; Array<Seen> memory; };
bool isLineFree(const LineOfFire* line, Entity* target) {
    Gun* gun = line->gun.get();
    const Vec3 muzzle = positionOf(gun);
    return !callVirtual<bool>(line->predicate.get(), 1, {&muzzle, gun->unit.get(), target, gun->ammunition->shot->speed});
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
    if (model && call<bool>(calls::kHasPoints, model)) return model->high + std::max((model->high - model->low) * s.mastShare, s.eyeHeight);
    return global<float>(addressOf(cls) + 0xA8) + s.eyeHeight;
}
bool seesPlace(void* lookout, Vec3 place) { return call<bool>(calls::kSeesPlace, lookout, {place.x, place.y, place.z}); }
bool sees(Lookout* lookout, Entity* target) {
    if (const Seen* seen = findSeen(lookout->memory, target)) return seen->isFree;
    Vec3 place = positionOf(target);
    place.y += heightOf(target);
    const bool isFree = seesPlace(lookout, place);
    return remember(lookout->memory, target, isFree, isFree ? settings().rememberSeen : settings().rememberHidden);
}
void forgetOld(Lookout* lookout, float seconds) {
    lookout->seconds -= seconds;
    for (Seen& seen : lookout->memory) seen.seconds -= seconds;
    Array<Seen>& memory = lookout->memory;
    const auto* last = std::remove_if(memory.begin(), memory.end(), [](const Seen& seen) { return seen.seconds < 0.0f; });
    memory.count = static_cast<s32>(last - memory.begin());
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
    e->table = calls::kAimErrorTable;
    e->unknown04[0] = e->unknown04[1] = e->unknown04[2] = 0;
    e->unknown10 = 0;
    setRef(e->shooter, shooter);
    setRef(e->target, target);
    e->skill = global<s32>(addressOf(shooter) + 0x390);
    callRegisters(calls::kWatch, target, e);
    e->since80 = e->since = global<float>(calls::kSeconds);

    const ErrorOfSkill& error = global<ErrorOfSkill>(global<u32>(calls::kAimErrors) + static_cast<u32>(e->skill) * sizeof(ErrorOfSkill));
    const Vec3 place = positionOf(target);
    const float most = std::min(lengthOf(positionOf(shooter) - place) * error.perMetre, error.most);
    e->distance = randomBetween(most * error.spread, most);
    e->angle = randomBetween(0.0f, kTwoPi);
    e->offset = {std::sin(e->angle) * e->distance, 0.0f, std::cos(e->angle) * e->distance};

    Vec3 room;
    const Vec3 lead = *callVirtual<const Vec3*>(target, 13, {&room}) * settings().leadSeconds;
    e->targetBefore = worldOf(target);
    e->targetBefore.place = e->targetBefore.place - lead;
    e->targetAhead = place + lead;
    e->targetAhead.y = 0.0f;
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
struct Commander { u8 unknown00[0x3C]; u8 fireIsFree, isStill, unknown3E[0x220 - 0x3E]; u8 artillery, antiAir, torpedoes, depthCharges; };
FIELD_AT(Commander, depthCharges, 0x223);
struct Bridge { Ref<Crews> crews; Ref<Commander> commander; s32 untilAll; u8 fireIsFree, torpedoes, artillery, antiAir, depthCharges; };
void passPermissions(Bridge* b, bool all) {
    constexpr s32 kPlaneKind = 0xF, kEveryTenth = 10;
    Crews* crews = b->crews.get();
    const Commander* commander = b->commander.get();
    crews->isStill = commander->isStill;
    if (--b->untilAll <= 0 || all) { all = true; b->untilAll = kEveryTenth; }
    if (all || commander->fireIsFree != b->fireIsFree) {
        b->fireIsFree = commander->fireIsFree;
        for (s32 category = 0; category < 12; ++category) if (category != kTorpedoTube && category != 8) crews->mayFire[category] = b->fireIsFree != 0;
        if (!b->fireIsFree && crews->owner && crews->owner->isKindOf(kPlaneKind)) crews->mayFire[0] = crews->mayFire[kMachineGun] = 1;                           // gunners of planes always defend themselves
    }
    const auto pass = [crews](bool always, u8 now, u8& before, u32 allow) {
        if (!always && now == before) return;
        before = now;
        call(allow, crews, {now});
    };
    pass(all, commander->torpedoes, b->torpedoes, calls::kAllowTorpedoes);
    pass(all, commander->artillery, b->artillery, calls::kAllowArtillery);
    pass(all, commander->antiAir, b->antiAir, calls::kAllowAntiAir);
    pass(false, commander->depthCharges, b->depthCharges, calls::kAllowDepthCharges);
}
bool submarineMayFire(const Crews* crews, s32 category) {                 // by its depth
    if (category == kTorpedoTube) return call<bool>(calls::kTubesCanFire, crews->unit.get());
    return category >= kMachineGun && category <= kDualPurpose && call<bool>(calls::kDeckGunCanFire, crews->unit.get());
}
void* orderedTarget(const Crews* crews) {                                 // of the unit, else of the ship that leads its formation
    constexpr s32 kShipKind = 6;
    const Entity* unit = crews->unit.get();
    if (!unit) return nullptr;
    if (void* target = callVirtual<void*>(unit, 11)) return target;
    const u32 formation = global<u32>(addressOf(unit) + 0x34);
    const auto* leader = formation ? call<const Entity*>(calls::kLeaderOf, formation) : nullptr;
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
extern "C" const x32::Fn k3a_007C2450 = GAME_MEMBER(rocketImpact); extern "C" void k3_007C2450(x32::Cpu& c) { k3a_007C2450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008624C0 = GAME_MEMBER(passPermissions); extern "C" void k3_008624C0(x32::Cpu& c) { k3a_008624C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00864D90 = GAME_MEMBER(sees); extern "C" void k3_00864D90(x32::Cpu& c) { k3a_00864D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00957BD0 = GAME_REGISTERS(aimPoint); extern "C" void k3_00957BD0(x32::Cpu& c) { k3a_00957BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00862660 = GAME_MEMBER(useAimError); extern "C" void k3_00862660(x32::Cpu& c) { k3a_00862660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00862C30 = GAME_MEMBER(forgetOld); extern "C" void k3_00862C30(x32::Cpu& c) { k3a_00862C30(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::sight
