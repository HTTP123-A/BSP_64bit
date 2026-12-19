// impact.cpp - what a shot meets on the way of one fixed step: a unit, the water, the ground, soldiers on a beach. And what happens there.
#include "shots_types.h"

namespace weapons::shots {
namespace calls {
constexpr u32 kSpawnEffect = 0x84B6F0;                                    // (description place, where; along)
constexpr u32 kHitMessage = 0x84B000, kRouteMessage = 0x77C2A0;
constexpr u32 kKill = 0x926D90, kQueueHit = 0x926E80, kExplode = 0x84BAD0;
constexpr u32 kEndHit = 0x4704B0, kSetShotOfHit = 0x470350;
constexpr u32 kSpatialIndex = 0x42E630, kSweep = 0x98B370, kWaterEntry = 0x84B380, kWaterExit = 0x84B4B0;
constexpr u32 kCrashEffect = 0x7BC4E0, kRandomWord = 0xBD2FC0;
constexpr u32 kSoldierStops = 0x480BF0, kSoldierPlays = 0x4B0F80, kTellGroup = 0x480C20;
}  // namespace calls
namespace {
enum Surface : s32 { kNothing = 0, kUnitHit = 1, kWater = 2, kPlatform = 3, kPlaneHit = 4 };
enum Kind : s32 { kPlaneKind = 0xF, kBombKind = 0x2A, kSoldierKind = 0x3A, kPlatformKind = 0x44 };
enum SessionMode : s32 { kAlone = 0, kHost = 1, kGuest = 2 };
s32 sessionMode() { const u32 game = global<u32>(calls::kGame); return game ? global<s32>(game + 0x1FE4) : kAlone; }

struct Hit {                                                              // starts with nothing in it; the sweep may give it a list, which kEndHit frees
    Ref<Entity> entity, shot;
    Vec3 place;
    u8 unknown14[0x54 - 0x14];
};
struct Impact {
    Ref<Flight> flight;
    Ref<Entity> shooter;
    Ref<const ShotClass> cls;
    u32 unknown0C;
    Vec3 direction;
    Hit hit;
};
FIELD_AT(Impact, hit, 0x1C);
static_assert(sizeof(Impact) == 0x70);
struct Segment { Vec3 from, to; };
struct Segments { Segment items[8]; s32 count; };                         // the way of one step, cut at the edges of the ground squares ?
FIELD_AT(Segments, count, 0xC0);
bool isKind(const Entity* e, s32 kind) { return e && e->isKindOf(kind); }

// ---- soldiers on a beach: one of them falls when a shot passes closer than two metres
bool passesNear(const Vec3* middle, const Vec3* from, float radius, const Vec3* to) {
    const Vec3 way = *to - *from, gap = *from - *middle;
    const float a = dot(way, way), b = 2.0f * dot(way, gap), c = dot(gap, gap) - radius * radius;
    if (a == 0.0f) return c <= 0.0f;                                      // no way at all; the game divided by zero and called it a hit
    const float inside = b * b - 4.0f * a * c;
    if (inside < 0.0f) return false;
    const float root = std::sqrt(inside);
    return (-b - root) / (2.0f * a) <= 1.0f && (-b + root) / (2.0f * a) >= 0.0f;
}
struct Animation { u32 unknown00, unknown04; };
struct SoldierClass { u8 unknown00[0x1C]; float fear; u8 unknown20[0x19]; u8 isAlone, unknown3A[0x22]; Vector<Animation> deaths; };                          // ? words
FIELD_AT(SoldierClass, deaths, 0x5C);
struct Soldier { Ref<SoldierClass> cls; Ref<Entity> entity; u8 unknown08[0x24]; s32 state; float stateSeconds; };
FIELD_AT(Soldier, state, 0x2C);
constexpr s32 kFallen = 3;
struct Landing { u8 unknown00[0x9C]; Vec3 low, high; List<Soldier> rows[3]; };
FIELD_AT(Landing, rows, 0xB4);
struct LandingOfId { u32 id; Ref<Landing> landing; };

void fell(Landing& landing, Soldier& soldier) {
    constexpr float kLiesFor = 20.0f;
    Entity* entity = soldier.entity.get();
    const SoldierClass* cls = soldier.cls.get();
    soldier.state = kFallen;
    soldier.stateSeconds = kLiesFor;
    call(calls::kSoldierStops, entity);
    if (const s32 deaths = cls->deaths.size()) call(calls::kSoldierPlays, entity, {&cls->deaths[static_cast<s32>(call(calls::kRandomWord, 0) % static_cast<u32>(deaths))], 0, 0});
    if (!cls->isAlone) call(calls::kTellGroup, &landing, {cls->fear});
}
void hitSoldiers(const Segments* way, float) {                            // the damage is not looked at
    constexpr float kRadius = 2.0f;
    auto& landings = global<game::Tree<LandingOfId>>(global<u32>(global<u32>(calls::kGame) + 0x21D0) + 0x28);
    if (landings.isEmpty() || way->count == 0) return;
    Vec3 low = way->items[0].from, high = low;
    for (s32 i = 0; i < way->count; ++i) for (const Vec3& p : {way->items[i].from, way->items[i].to}) {
        low = {std::min(low.x, p.x), std::min(low.y, p.y), std::min(low.z, p.z)};
        high = {std::max(high.x, p.x), std::max(high.y, p.y), std::max(high.z, p.z)};
    }
    for (LandingOfId& entry : landings) {
        Landing& landing = *entry.landing.get();
        if (landing.low.x > high.x || landing.low.y > high.y || landing.low.z > high.z || landing.high.x < low.x || landing.high.y < low.y || landing.high.z < low.z) continue;
        for (List<Soldier>& row : landing.rows) for (Soldier& soldier : row) {
            if (!isKind(soldier.entity.get(), kSoldierKind) || soldier.state == kFallen) continue;
            const Vec3 place = positionOf(soldier.entity.get());
            for (s32 i = 0; i < way->count; ++i) if (passesNear(&place, &way->items[i].from, kRadius, &way->items[i].to)) { fell(landing, soldier); return; }
        }
    }
}

// ---- the end of a shot
void tellOwners(Entity* hit, const void* news) {                          // from the part that was hit up to the unit, until one takes it
    for (Entity* e = hit; e; e = e->parent.get()) if (callVirtual<bool>(e, 62, {news})) return;
}
Entity* bombOf(Entity* shot) { return isKind(shot, kBombKind) ? shot : nullptr; }

// Which effect belongs to the surface; in a hit on a unit also to how the shot moves: in the air, under water, or else.
void showImpact(s32 surface, const ShotClass* cls, s32 movement, const Vec3* place, const Vec3* along) {
    u32 effect = 0;
    const u32 byMovement[] = {surface == kPlatform ? 0x38u : 0x28u, 0x30, 0x34};
    switch (surface) {
    case kUnitHit: case kPlatform: if (movement >= 0 && movement <= 2) effect = byMovement[movement]; break;
    case kWater: effect = 0x24; break;
    case kPlaneHit: effect = 0x3C; break;
    default: break;
    }
    if (effect) callRegisters(calls::kSpawnEffect, addressOf(cls) + effect, place, {along});
}
struct HitMessage { u32 words[0x10]; };
void tellGuests(Entity* bomb, s32 surface, const Vec3& place, const Vec3* along) {
    const auto* flight = reinterpret_cast<const Flight*>(reinterpret_cast<const u8*>(bomb) + 0x310);
    HitMessage message;
    const u32 ready = call(calls::kHitMessage, &message, {surface, callVirtual(flight, 11), &place, along});
    call(calls::kRouteMessage, bomb, {ready, 4, 0});
}
void explode(Impact* impact) {
    constexpr float kBack = 0.05f;                                        // a little before the wall, so that the wall does not cover it
    const ShotClass* cls = impact->cls.get();
    const auto field = [cls](u32 offset) { return *reinterpret_cast<const float*>(reinterpret_cast<const u8*>(cls) + offset); };
    const float strength = callFloat(guns::calls::kRandomBetween, 1, {field(0xB4), field(0xB8)});
    const Vec3 place = impact->hit.place - impact->direction * kBack;
    const bool isDepthCharge = cls->kind == 0x10;                         // ?
    callRegisters(calls::kExplode, &place, addressOf(cls) + 0x70, {&strength, isDepthCharge, impact->shooter, impact->hit.shot});
}
s32 finish(Flight*, bool damages, bool ends, Impact* impact, s32 surface, const Vec3* along) {
    if (surface == kUnitHit) surface = isKind(impact->hit.entity.get(), kPlatformKind) ? kPlatform : isKind(impact->hit.entity.get(), kPlaneKind) ? kPlaneHit : kUnitHit;
    Flight* flight = impact->flight.get();
    Entity* shot = flight->entity.get();
    const Vec3 place = impact->hit.place;
    shot->world.place = place;
    shot->worldIsFresh = 1;
    shot->inverseIsFresh = 0;
    if (sessionMode() == kHost) if (Entity* bomb = bombOf(shot)) tellGuests(bomb, surface, place, along);
    if (flight->unknown45[0]) showImpact(surface, impact->cls.get(), callVirtual<s32>(flight, 11), &place, along);
    if (ends) call(calls::kKill, shot, {1});
    if (!damages) return surface;
    if (impact->hit.entity) callRegisters(calls::kQueueHit, &impact->hit, &impact->direction);
    if (impact->cls->unknown6C[0]) explode(impact);
    return surface;
}

// ---- one step. A kamikaze is a plane and a shot at once: it must not hit its own squadron
template <class T> T& fieldOf(Entity* e, u32 offset) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(e) + offset); }
constexpr u32 kSquadron = 0x9D4, kTask = 0xBF4, kTaskSeconds = 0x908, kPatience = 0xC18, kSteering = 0x72C;                                                  // ? of a plane
bool isOwnGroup(Entity* plane, const Entity* hit, const ShotClass* cls) {
    return isKind(hit, kPlaneKind) && cls->kind == 0x11 && fieldOf<u32>(const_cast<Entity*>(hit), kSquadron) == fieldOf<u32>(plane, kSquadron);
}
// shortly after the start the plane passes through the ship it comes from ?
bool isItsTarget(Entity* plane, const Entity* hit) {
    const u32 task = fieldOf<u32>(plane, kTask);
    if (!(fieldOf<float>(plane, kTaskSeconds) < 2.0f) || !task || fieldOf<s32>(plane, kPatience) <= 0) return false;
    if (global<u32>(global<u32>(task + 4) + 0x7C) != addressOf(hit)) return false;
    fieldOf<s32>(plane, kPatience) = 5;
    return true;
}
bool hitsUnit(const Segments* way, Entity* shooter, Entity* plane, Impact& impact) {
    const u32 ignored = shooter ? callVirtual(shooter, 44) : 0;
    bool hit = call<bool>(calls::kSweep, call(calls::kSpatialIndex, 0), {way, ignored, &impact.hit});
    if (!plane) return hit;
    const Entity* entity = impact.hit.entity.get();
    if (fieldOf<u32>(plane, kSquadron) && hit && entity) return !isOwnGroup(plane, entity, impact.cls.get()) & !isItsTarget(plane, entity);
    if (fieldOf<s32>(plane, kPatience) > 0 && callVirtual<bool>(&fieldOf<u32>(plane, kSteering), 14)) --fieldOf<s32>(plane, kPatience);
    return hit;
}
struct WaterCrossing { Vec3 place; u8 found, unknown0D[3]; };
WaterCrossing crossingOf(const Segments* way, bool comesOut) {
    WaterCrossing room;
    return *callRegisters<const WaterCrossing*>(comesOut ? calls::kWaterExit : calls::kWaterEntry, &room, way);
}
struct HitNews { s32 kind; Ref<Entity> shot; u32 unknown08; };

s32 traceStep(bool damages, u32 ends, const Segments* way, Flight* flight, Entity* shooter, const ShotClass* cls, const Vec3* along, u32) {
    Entity* shot = flight ? flight->entity.get() : nullptr;
    Entity* plane = isKind(shot, kPlaneKind) ? shot : nullptr;
    const Vec3 path = way->items[0].to - way->items[0].from;
    if (!flight || dot(path, path) <= 1e-7f) return kNothing;             // the game read the flight part without asking

    Impact impact{};
    impact.flight.address = addressOf(flight);
    impact.shooter.address = addressOf(shooter);
    impact.cls.address = addressOf(cls);
    impact.direction = path * (1.0f / std::sqrt(dot(path, path)));
    call(calls::kSetShotOfHit, &impact.hit, {shot});

    const auto field = [cls](u32 offset) { return *reinterpret_cast<const float*>(reinterpret_cast<const u8*>(cls) + offset); };
    const bool staysInWater = reinterpret_cast<const u8*>(cls)[0x74] != 0;                                                           // ?
    const WaterCrossing water = crossingOf(way, flight->swims() && !staysInWater);
    hitSoldiers(way, 0.0f);
    const bool hit = hitsUnit(way, shooter, plane, impact);
    const bool hostDecides = sessionMode() == kGuest && bombOf(shot);     // a guest waits for the message

    s32 result = kNothing;
    if (hit && !hostDecides) {
        if (damages && impact.hit.entity) {
            const HitNews news{1, {addressOf(shot)}, 0};
            tellOwners(impact.hit.entity.get(), &news);
        }
        result = finish(flight, damages, (ends & 0xFF) != 0, &impact, kUnitHit, along);
    } else if (water.found) {
        if (plane && (plane->isDying || plane->isDead)) call(calls::kCrashEffect, plane);
        if (!flight->swims() && callVirtual<bool>(flight, 12)) {          // ends at the water
            impact.hit.place = water.place;
            if (plane) result = hostDecides ? kNothing : kWater;
            else if (!hostDecides) result = finish(flight, damages, (ends & 0xFF) != 0, &impact, kWater, along);
        } else callVirtual(flight, flight->swims() ? 9 : 10, {1});        // comes out, dives in
    }
    call(calls::kEndHit, &impact.hit);
    return result;
}

x32::Rep rows[] = {
    {0x428090, "weapon_impact", "passesNear", GAME_REGISTERS(passesNear)},
    {0x428420, "weapon_impact", "hitSoldiers", GAME_MEMBER(hitSoldiers)},
    {0x84AFD0, "weapon_impact", "tellOwners", GAME_MEMBER(tellOwners)},
    {0x84B650, "weapon_impact", "bombOf", GAME_MEMBER(bombOf)},
    {0x84B8C0, "weapon_impact", "showImpact", GAME_REGISTERS(showImpact)},
    {0x84BC60, "weapon_impact", "finish", GAME_REGISTERS(finish)},
    {0x84BF00, "weapon_impact", "traceStep", GAME_REGISTERS(traceStep)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::shots
