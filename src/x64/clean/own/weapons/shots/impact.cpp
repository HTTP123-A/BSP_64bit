// impact.cpp - what happens where a shot ends: at a unit, the water, the ground, soldiers on a beach. The step itself (84BF00) is generated_weapons/xweapons84bf00y_01.cpp.
#include "../own_functions.h"
#include "../../shared/owners.h"
#include "shots_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::shots {
namespace calls {
}  // namespace calls
namespace {
enum Surface : s32 { kNothing = 0, kUnitHit = 1, kWater = 2, kPlatform = 3, kPlaneHit = 4 };
enum Kind : s32 { kPlaneKind = kinds::kPlane, kBombKind = kinds::kBomb, kSoldierKind = kinds::kSoldier, kPlatformKind = kinds::kPlatform };
enum SessionMode : s32 { kAlone = 0, kHost = 1, kGuest = 2 };
constexpr u32 kSessionModeAt = 0x1FE4;                                   // in the game object
s32 sessionMode() { const u32 game = owners::game<u32>(); return game ? global<s32>(game + kSessionModeAt) : kAlone; }
// functions of an entity's class table
enum EntitySlot { kTakesNews = 62 };

struct Hit {                                                              // starts with nothing in it; the sweep may give it a list, which exe::fn::hit::letGo frees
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
struct Segments { Segment items[game::limits::kFlightLinesPerTest]; s32 count; };                         // the way of one step, cut at the edges of the ground squares ?
FIELD_AT(Segments, count, 0xC0);
bool isKind(const Entity* e, s32 kind) { return e && e->isKindOf(kind); }

// ---- soldiers on a beach: one of them falls when a shot passes closer than two metres
bool passesNear(const Vec3* middle, const Vec3* from, float radius, const Vec3* to) {
    const Vec3 way = *to - *from, gap = *from - *middle;
    // The x87 spills each dot product, but keeps the products in the discriminant.
    const auto projection = [](const Vec3& v, const Vec3& w) {
        return static_cast<float>(double(v.x) * w.x + double(v.y) * w.y + double(v.z) * w.z);
    };
    const float a = projection(way, way), b = 2.0f * projection(way, gap);
    const float c = static_cast<float>(projection(gap, gap) - double(radius) * radius);
    if (a == 0.0f) return c <= 0.0f;                                      // no way at all; the game divided by zero and called it a hit
    const float inside = static_cast<float>(double(b) * b - 4.0 * a * c);
    if (inside < 0.0f) return false;
    const float root = std::sqrt(inside);
    const float first = static_cast<float>((-double(b) - root) / (2.0 * a));
    if (first > 1.0f) return false;
    if (!(first < 0.0f)) return true;
    return !(static_cast<float>((double(root) - b) / (2.0 * a)) < 0.0f);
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
    call(exe::fn::soldier::stops, entity);
    if (const s32 deaths = cls->deaths.exactSize()) call(exe::fn::soldier::plays, entity, {game::elementAt(cls->deaths.first, static_cast<s32>(call(exe::fn::random::bits, 0) % static_cast<u32>(deaths))), 0, 0});
    if (!cls->isAlone) call(exe::fn::soldier::tellGroup, &landing, {cls->fear});
}
void hitSoldiers(const Segments* way, float) {                            // the damage is not looked at
    constexpr float kRadius = 2.0f;
    constexpr u32 kSoldiersAt = 0x21D0, kLandingsAt = 0x28;               // game object -> its soldiers part -> the landings by id
    auto& landings = global<game::Tree<LandingOfId>>(global<u32>(owners::game<u32>() + kSoldiersAt) + kLandingsAt);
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
            for (u32 i = 0; i < static_cast<u32>(way->count); ++i) if (passesNear(&place, &way->items[i].from, kRadius, &way->items[i].to)) { fell(landing, soldier); return; }
        }
    }
}

// ---- the end of a shot
void tellOwners(Entity* hit, const void* news) {                          // from the part that was hit up to the unit, until one takes it
    for (Entity* e = hit; e; e = e->parent.get()) if (callVirtual<bool>(e, kTakesNews, {news})) return;
}
Entity* bombOf(Entity* shot) { return isKind(shot, kBombKind) ? shot : nullptr; }

// Which effect belongs to the surface; in a hit on a unit also to how the shot moves: in the air, under water, or else.
const Counted<Effect>* impactEffect(s32 surface, const ShotClass* cls, s32 moves) {
    switch (surface) {
    case kUnitHit: case kPlatform:
        switch (moves) {
        case Flight::kInAir: return surface == kPlatform ? &cls->platformImpactInAir : &cls->unitImpactInAir;
        case Flight::kUnderWater: return &cls->unitImpactUnderWater;
        case Flight::kOther: return &cls->unitImpactOther;
        default: return nullptr;
        }
    case kWater: return &cls->waterImpact;
    case kPlaneHit: return &cls->planeImpact;
    default: return nullptr;
    }
}
void showImpact(s32 surface, const ShotClass* cls, s32 moves, const Vec3* place, const Vec3* along) {
    if (const Counted<Effect>* effect = impactEffect(surface, cls, moves)) callRegisters(exe::fn::shot::endEffect, effect, place, {along});
}
struct HitMessage { u32 words[0x10]; };
void tellGuests(Entity* bomb, s32 surface, const Vec3& place, const Vec3* along) {
    constexpr u32 kFlightPartAt = 0x310;                                  // where a bomb keeps its Flight (parts/births.cpp newBomb)
    const auto* flight = reinterpret_cast<const Flight*>(reinterpret_cast<const u8*>(bomb) + kFlightPartAt);
    HitMessage message;
    const u32 ready = call(exe::fn::hit::message, &message, {surface, flight->moves(), &place, along});
    call(exe::fn::message::sendToHost, bomb, {ready, 4, 0});
}
void explode(Impact* impact) {
    constexpr float kBack = 0.05f;                                        // a little before the wall, so that the wall does not cover it
    const ShotClass* cls = impact->cls.get();
    const float strength = callFloat(exe::fn::random::between, 1, {cls->armourMin, cls->armourMax});
    const Vec3 place = impact->hit.place - impact->direction * kBack;
    const bool isFlak = cls->kind == kFlakShot;
    callRegisters(exe::fn::shot::burstDamage, &place, &cls->burst, {&strength, isFlak, impact->shooter, impact->hit.shot});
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
    if (flight->showsImpact) showImpact(surface, impact->cls.get(), flight->moves(), &place, along);
    if (ends) call(exe::fn::entity::remove, shot, {1});
    if (!damages) return surface;
    if (impact->hit.entity) callRegisters(exe::fn::entity::queueHit, &impact->hit, &impact->direction);
    if (impact->cls->bursts) explode(impact);
    return surface;
}

x32::Rep rows[] = {
    {0x428090, "weapon_impact", "passesNear", GAME_REGISTERS(passesNear)},
    {0x428420, "weapon_impact", "hitSoldiers", GAME_MEMBER(hitSoldiers)},
    {0x84AFD0, "weapon_impact", "tellOwners", GAME_MEMBER(tellOwners)},
    {0x84B650, "weapon_impact", "bombOf", GAME_MEMBER(bombOf)},
    {0x84B8C0, "weapon_impact", "showImpact", GAME_REGISTERS(showImpact)},
    {0x84BC60, "weapon_impact", "finish", GAME_REGISTERS(finish)},
};
extern "C" const x32::Fn k3a_00428420 = GAME_MEMBER(hitSoldiers); extern "C" void k3_00428420(x32::Cpu& c) { k3a_00428420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084AFD0 = GAME_MEMBER(tellOwners); extern "C" void k3_0084AFD0(x32::Cpu& c) { k3a_0084AFD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084BC60 = GAME_REGISTERS(finish); extern "C" void k3_0084BC60(x32::Cpu& c) { k3a_0084BC60(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::shots
namespace weapons::own {
void showImpact(s32 surface, const void* shotClass, s32 moves, const Vec3* place, const Vec3* along) { shots::showImpact(surface, static_cast<const shots::ShotClass*>(shotClass), moves, place, along); }
}  // namespace weapons::own
