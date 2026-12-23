// unit_guns.cpp - the guns of a unit as a whole: lists by category, how far and how hard it shoots, how many barrels and torpedoes it has.
#include "own/ai/ranges.h"
#include "guns_types.h"
#include "own/weapons/realism.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::guns {
// ---- lists of guns
void GunList::clear() {
    for (GunNode* node = first.get(); node;) {
        GunNode* next = node->next.get();
        game::release(node);
        node = next;
    }
    count = 0;
    first.address = last.address = 0;
}
void GunList::append(Gun* gun) {
    auto* node = static_cast<GunNode*>(game::allocate(sizeof(GunNode)));
    *node = {last, {0}, {addressOf(gun)}};
    if (last) setRef(last->next, node);
    else setRef(first, node);
    setRef(last, node);
    ++count;
}

// What a gun fires in the given category: a dual purpose gun has a second kind of ammunition for aircraft.
namespace {
const Shot* shotOf(const GunClass* cls, bool againstAircraft) {
    const s32 i = againstAircraft && cls->category == kDualPurpose ? 1 : 0;
    return i < cls->ammunitionCount ? cls->ammunition.get()[i].shot.get() : nullptr;
}
bool isArtillery(s32 category) { return category >= kLightArtillery && category <= kHeavyArtillery || category == kDualPurpose; }
bool isAntiAir(s32 category) { return category == kMachineGun || category == kFlak || category == kDualPurpose; }
}  // namespace

// Called when a gun is lost, repaired or switched: sorts the working guns again and sums up what they can do.
void rebuildGunLists(Unit* unit) {
    constexpr float kLeastRange = 10.0f;
    unit->hasTorpedoTubes = 0;
    unit->allGuns.clear();
    for (GunList& list : unit->guns) list.clear();
    forParts(unit, kGunKind, [unit](Gun& gun) {
        if (gun.isDead) return;
        const s32 category = gun.cls->category;
        if (category == kTorpedoTube) unit->hasTorpedoTubes = 1;          // lost ones count too
        if (!gun.isOperational() || category < 0 || category >= kNoCategory) return;
        unit->guns[category].append(&gun);
        unit->allGuns.append(&gun);
    });

    unit->artilleryRange = unit->longestRange = kLeastRange;
    for (s32 category = 0; category < kNoCategory; ++category) {
        float range = kLeastRange, damage = 0.0f;
        for (const GunNode* node = unit->guns[category].first.get(); node; node = node->next.get()) {
            const GunClass* cls = node->item->cls.get();
            const Shot *shell = shotOf(cls, false), *shot = shotOf(cls, category == kDualPurpose);
            const float reach = shell ? shell->range : 1.0f;
            const float tubeReach = shell && category == kTorpedoTube ? realism::torpedoReach(shell) : 0.0f;   // ours [realism] torpedo_settings: the long run
            range = std::max({range, reach, tubeReach, shot && category == kDualPurpose ? shot->range : 0.0f});
            if (shot) damage += (shot->damageMin + shot->damageMax) * 0.5f;
            if (isArtillery(category)) unit->artilleryRange = std::max(unit->artilleryRange, reach);
            unit->longestRange = std::max(unit->longestRange, reach);
        }
        unit->rangeOf[category] = range;
        unit->damageOf[category] = damage;
    }
}

namespace {
// What the unit can do against aircraft, for the computer's pilots.
void findAntiAirReach(Unit* unit) {
    float range = 0.0f;
    unit->aaShotSpeed = -1.0f;
    unit->aaLeadsTarget = 0;
    for (Entity* part = unit->firstChild.get(); part; part = part->next.get()) {
        const auto isGunOf = [part](auto test) { return part->isKindOf(kGunKind) && test(static_cast<Gun*>(part)->cls->category); };
        if (!isGunOf(isAntiAir) && !isGunOf([](s32 category) { return category == 0; })) continue;                    // 953BC4, 953BEE: the kind is asked again for the second test
        const GunClass* cls = static_cast<Gun*>(part)->cls.get();
        const Shot* shot = shotOf(cls, true);
        if (!shot) continue;
        range = std::max(range, shot->range);
        if (unit->aaShotSpeed < 0.0f) unit->aaShotSpeed = shot->speed;
        unit->aaLeadsTarget |= cls->leadsTarget;
    }
    unit->aaRangeSquared = range * range;
}
float antiAirRange(const Unit* unit) { return std::max({unit->rangeOf[kMachineGun], unit->rangeOf[kFlak], unit->rangeOf[kDualPurpose]}); }
const Shot* firstShotOf(const Unit* unit, s32 category) {
    const GunList& list = unit->guns[category];
    const Gun* gun = list.count > 0 ? list.first->item.get() : nullptr;
    const GunClass* cls = gun ? gun->cls354.get() : nullptr;
    return cls && cls->ammunition ? cls->ammunition->shot.get() : nullptr;
}

// Guns of a fire group shoot one after the other: every gun learns its place and the size of the group.
void setFireGroups(Unit* unit) {
    for (const Vector<s32>& group : unit->cls->fireGroups) {
        for (s32 i = 0; i < group.size(); ++i) {
            Gun* found = nullptr;
            forParts(unit, kGunKind, [&](Gun& gun) { if (!found && gun.mountIndex == group[i]) found = &gun; });
            if (!found) continue;
            found->groupSize = group.size();
            found->groupPlace = i;
        }
    }
}

// ---- walking through the guns of a list of categories, as the rest of the game does it
struct GunWalk { s32 category; Ref<GunNode> node; };                      // category: place in the list
void findNext(const Unit* unit, const s32* categories, GunWalk* walk) {
    for (; categories[walk->category] < kNoCategory; ++walk->category) {
        const GunList& list = unit->guns[categories[walk->category]];
        if (list.count == 0) continue;
        walk->node = list.first;
        return;
    }
}
void walkFirst(const Unit* unit, const s32* categories, GunWalk* walk) {
    *walk = {0, {0}};
    findNext(unit, categories, walk);
}
void walkNext(const Unit* unit, const s32* categories, GunWalk* walk) {
    if (!walk->node) return;
    walk->node = walk->node->next;
    if (walk->node) return;
    ++walk->category;
    findNext(unit, categories, walk);
}

// ---- barrels
float barrelsOf(const Unit* unit, u32 categories, bool onlyWorking) {
    float barrels = 0.0f;
    forGuns(unit, categories, [&](const Gun& gun) { if (!onlyWorking || !gun.isDestroyed) barrels += static_cast<float>(gun.barrelCount); });
    return barrels;
}
float artilleryBarrels(const Unit* unit) { return barrelsOf(unit, exe::var::categories::artillery, false); }
float antiAirBarrels(const Unit* unit) { return barrelsOf(unit, exe::var::categories::antiAir, false); }
float torpedoBarrels(const Unit* unit) { return barrelsOf(unit, exe::var::categories::torpedoes, false); }
float depthChargeBarrels(const Unit* unit) { return barrelsOf(unit, exe::var::categories::depthCharges, false); }
float workingArtilleryBarrels(const Unit* unit) { return barrelsOf(unit, exe::var::categories::artillery, true); }
float workingTorpedoBarrels(const Unit* unit) { return barrelsOf(unit, exe::var::categories::torpedoes, true); }
float workingDepthChargeBarrels(const Unit* unit) { return barrelsOf(unit, exe::var::categories::depthCharges, true); }
s32 allTorpedoTubes(const Unit* unit) {
    s32 tubes = 0;
    forParts(unit, kGunKind, [&](const Gun& gun) { if (gun.cls->category == kTorpedoTube) tubes += gun.barrelCount; });
    return tubes;
}
s32 readyTorpedoTubes(const Unit* unit) {
    s32 ready = 0;
    for (const GunNode* node = unit->guns[kTorpedoTube].first.get(); node; node = node->next.get()) {
        const Gun* gun = node->item.get();
        if (!gun || !gun->isOperational()) continue;
        for (s32 i = 0; i < gun->barrelCount; ++i) ready += gun->reloadLeft.get()[i] <= 0.0f;
    }
    return ready;
}

// ---- torpedoes on board
bool isEmpty(float reloadLeft) { return reloadLeft >= kNever; }
void emptyOneTube(Unit* ship) {                                           // any one that is loaded or loading
    std::vector<std::pair<Gun*, s32>> loaded;
    for (const GunNode* node = ship->guns[kTorpedoTube].first.get(); node; node = node->next.get())
        for (s32 i = 0; i < node->item->barrelCount; ++i) if (node->item->reloadLeft.get()[i] < kNever) loaded.emplace_back(node->item.get(), i);
    if (loaded.empty()) return;
    const s32 count = static_cast<s32>(loaded.size());
    const s32 chosen = static_cast<s32>(callFloat(exe::fn::random::between, 1, {0.0f, static_cast<float>(count)}));
    const auto [gun, barrel] = loaded[static_cast<size_t>(std::clamp(chosen, 0, count - 1))];
    call(exe::fn::gun::setReload, gun, {barrel, kNever, 0});
}
void setTorpedoStock(Unit* ship, s32 torpedoes) {                         // in the tubes first, the rest is spare
    const auto loadedTubes = [ship] { return call<s32>(exe::fn::unit::loadedTubes, ship); };
    s32 loaded = loadedTubes();
    ship->spareTorpedoes = std::max(torpedoes - loaded, 0);
    while (loaded > std::max(torpedoes, 0)) {
        emptyOneTube(ship);
        const s32 left = loadedTubes();
        if (left >= loaded) break;                                        // nothing left to empty: the game went round for ever
        loaded = left;
    }
    forParts(ship, kGunKind, [](Gun& gun) {
        if (gun.cls->category != kTorpedoTube) return;
        for (s32 i = 0; i < gun.barrelCount; ++i) if (isEmpty(gun.reloadLeft.get()[i])) call(exe::fn::gun::rearmBarrel, &gun, {i, true});
    });
}

// ---- estimates for the computer's captains
constexpr float kNoHits = 0.0f;
// How many of these torpedoes sink the unit when it has `spared` less to lose than its health
float torpedoHitsToSink(const Unit* unit, const Shot* shot, float spared) {
    const float health = unit->health - spared;
    if (unit->isDead || !shot || health <= 0.0f) return kNoHits;
    const bool isTorpedo = shot->kind == 10 || shot->kind == 11;          // ? they meet the belt below the water
    const float armour = isTorpedo ? callVirtualFloat(unit->cls.get(), 9) : unit->cls->armour;
    const float least = std::max(shot->damageMin, shot->armourMin), most = std::max(shot->damageMax, shot->armourMax);
    const float share = least == most ? 1.0f : std::clamp(1.0f + (armour - least) / (most - least) * -1.0f, 0.0f, 1.0f);             // of the hits that go through
    if (share <= 0.0f) return kNever;
    const float through = least > armour ? (least + most) * 0.5f - armour : (most - armour) * 0.5f;
    const auto* settings = reinterpret_cast<const u8*>(call<const void*>(exe::fn::settings::get, 0));
    const float splashFactor = *reinterpret_cast<const float*>(settings + 0x3B0);
    return health / ((shot->splash * splashFactor * 0.5f + through) * share);
}
struct DamageQuestion { float distance; u32 unknown04[4]; float angle; u32 unknown18[11]; Ref<float> results; u32 unknown48; };           // what is asked of ExpectedDamage, by value
static_assert(sizeof(DamageQuestion) == 0x4C);
// The game passes the question by value: 0x4C bytes on its stack, which the function may change. Taken by reference, it is those stack
// words under every compiler (a by-value struct of this size is a hidden pointer for MSVC x64 but a copy on the host stack for g++/SysV,
// where the old by-value version read garbage: the harness fault of 16/12). As in the game, the place of the results and "prefers far"
// are read once, and the distance grows by 50 m on what the question holds after each call.
void damageByDistance(Unit* unit, DamageQuestion& question) {
    constexpr s32 kSteps = ::game::ai::ranges::curveCells;
    constexpr float kStep = ::game::ai::ranges::cellMetres;
    float* const results = question.results.get();
    const bool prefersFar = (question.unknown48 & 0xFF) != 0;
    question.distance = kStep;
    question.angle = wrapped(question.angle);
    for (s32 i = 0; i < kSteps; ++i) {
        const float damage = callFloat(exe::fn::unit::expectedDamage, unit, {&question});
        results[i] = prefersFar ? damage - static_cast<float>(kSteps - i) : damage;
        question.distance += kStep;
    }
}

x32::Rep rows[] = {
    {0x7B5BE0, "weapon_unit_guns", "antiAirRange", GAME_MEMBER(antiAirRange)},
    {0x80DF40, "weapon_unit_guns", "readyTorpedoTubes", GAME_MEMBER(readyTorpedoTubes)},
    {0x812310, "weapon_unit_guns", "artilleryBarrels", GAME_MEMBER(artilleryBarrels)},
    {0x8123A0, "weapon_unit_guns", "antiAirBarrels", GAME_MEMBER(antiAirBarrels)},
    {0x812430, "weapon_unit_guns", "torpedoBarrels", GAME_MEMBER(torpedoBarrels)},
    {0x8124C0, "weapon_unit_guns", "depthChargeBarrels", GAME_MEMBER(depthChargeBarrels)},
    {0x812550, "weapon_unit_guns", "workingArtilleryBarrels", GAME_MEMBER(workingArtilleryBarrels)},
    {0x812680, "weapon_unit_guns", "workingTorpedoBarrels", GAME_MEMBER(workingTorpedoBarrels)},
    {0x812730, "weapon_unit_guns", "workingDepthChargeBarrels", GAME_MEMBER(workingDepthChargeBarrels)},
    {0x814350, "weapon_unit_guns", "firstShotOf", GAME_MEMBER(firstShotOf)},
    {0x818300, "weapon_unit_guns", "allTorpedoTubes", GAME_MEMBER(allTorpedoTubes)},
    {0x81DCB0, "weapon_unit_guns", "emptyOneTube", GAME_MEMBER(emptyOneTube)},
    {0x81F8B0, "weapon_unit_guns", "setTorpedoStock", GAME_MEMBER(setTorpedoStock)},
    {0x952080, "weapon_unit_guns", "walkFirst", GAME_MEMBER(walkFirst)},
    {0x9520E0, "weapon_unit_guns", "walkNext", GAME_MEMBER(walkNext)},
    {0x953B80, "weapon_unit_guns", "findAntiAirReach", GAME_MEMBER(findAntiAirReach)},
    {0x956C20, "weapon_unit_guns", "rebuildGunLists", GAME_MEMBER(rebuildGunLists)},
    {0x9575D0, "weapon_unit_guns", "setFireGroups", GAME_MEMBER(setFireGroups)},
    {0x95E9A0, "weapon_unit_guns", "torpedoHitsToSink", GAME_MEMBER(torpedoHitsToSink)},
    {0x95F080, "weapon_unit_guns", "damageByDistance", GAME_MEMBER(damageByDistance)},
};
extern "C" const x32::Fn k3a_0080DF40 = GAME_MEMBER(readyTorpedoTubes); extern "C" void k3_0080DF40(x32::Cpu& c) { k3a_0080DF40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00812310 = GAME_MEMBER(artilleryBarrels); extern "C" void k3_00812310(x32::Cpu& c) { k3a_00812310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008123A0 = GAME_MEMBER(antiAirBarrels); extern "C" void k3_008123A0(x32::Cpu& c) { k3a_008123A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00812430 = GAME_MEMBER(torpedoBarrels); extern "C" void k3_00812430(x32::Cpu& c) { k3a_00812430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008124C0 = GAME_MEMBER(depthChargeBarrels); extern "C" void k3_008124C0(x32::Cpu& c) { k3a_008124C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00818300 = GAME_MEMBER(allTorpedoTubes); extern "C" void k3_00818300(x32::Cpu& c) { k3a_00818300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081F8B0 = GAME_MEMBER(setTorpedoStock); extern "C" void k3_0081F8B0(x32::Cpu& c) { k3a_0081F8B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00953B80 = GAME_MEMBER(findAntiAirReach); extern "C" void k3_00953B80(x32::Cpu& c) { k3a_00953B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00956C20 = GAME_MEMBER(rebuildGunLists); extern "C" void k3_00956C20(x32::Cpu& c) { k3a_00956C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B5BE0 = GAME_MEMBER(antiAirRange); extern "C" void k3_007B5BE0(x32::Cpu& c) { k3a_007B5BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00952080 = GAME_MEMBER(walkFirst); extern "C" void k3_00952080(x32::Cpu& c) { k3a_00952080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009520E0 = GAME_MEMBER(walkNext); extern "C" void k3_009520E0(x32::Cpu& c) { k3a_009520E0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::guns
