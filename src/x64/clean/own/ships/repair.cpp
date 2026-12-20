// repair.cpp - the crew against damage: hull, broken weapons, failures, fire and water; the points a player gives to each; the dock that fills the torpedo tubes.
#include "../shared/owners.h"
#include "ship_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
// what the crew does first goes at the speed of the settings
float repairSpeed(const Repair* r, float speed) { return speed * modifier(kRepairModifier, r->ship.get()); }

// ---- one step of every kind of work
void repairHull(Repair* r, float seconds) {
    Ship* const ship = r->ship.get();
    const float speed = repairSpeed(r, !r->hullIsRepaired ? 0.0f : r->first == kRepairHull ? settings().hullFirst : 1.0f);
    const float gain = r->hullRate * seconds * settings().hullRepair * ship->fullHealth * speed;
    thiscall<void, ::game::exe::fn::ship::applyDamage>(ship, -gain);
    if (ship->fullHealth < ship->health) thiscall<void, ::game::exe::fn::fort::setMasterHealth>(ship, ship->fullHealth);
}
void repairWeapons(Repair* r, float seconds) {
    const float speed = repairSpeed(r, r->first == kRepairWeapons ? settings().weaponsFirst : 1.0f);
    for (Unit *part = r->ship->firstPart.get(), *next; part; part = next) {
        next = part->nextPart.get();                                         // a part may leave while it is mended
        auto* const weapon = static_cast<Living*>(part);
        if (!part->is(Kind{4}) || part->is(Kind::Plane) || !weapon->repairs) continue;
        thiscall<void, ::game::exe::fn::ship::applyDamage>(weapon, -(settings().weaponRepair * seconds * weapon->fullHealth * speed));
        if (weapon->health < weapon->fullHealth) continue;
        thiscall<void, ::game::exe::fn::fort::setMasterHealth>(weapon, weapon->fullHealth);
        if (weapon->isDead) failureIsOver(weapon, game::OwnedString("destroyed"));
    }
}
void repairFailures(Repair* r, float seconds) {                        // as 93C520: 32-bit places, the library's checks, the game's own vector resize 93BA80
    const float speed = repairSpeed(r, !r->failuresAreRepaired ? 0.0f : r->first == kRepairFailures ? settings().failuresFirst : 1.0f);
    auto& list = r->failures;
    const auto count = [&] { return static_cast<u32>(static_cast<s32>(list.last.address - list.first.address) >> 4); };   // sar, then an unsigned compare
    u32 at = 0;                                                              // the byte offset of element i; it stays when an element is taken out
    for (u32 i = 0; list.first && i < count();) {
        Ref<Failure> place; place.address = list.first.address + at;
        Failure& failure = *place.get();
        failure.secondsLeft -= speed * seconds;
        if (!(failure.secondsLeft <= 0.0f)) { ++i; at += sizeof(Failure); continue; }
        struct Over : Note<s32> { s32 unknown24 = 0; u8 unknown28 = 0; using Note::Note; };
        failureIsOver(r->ship.get(), failure.name);
        const s32 kind = failure.kind;                                       // read after the call, as the exe
        send(r->ship.get(), Over(155, ::game::exe::vtable::RepairOverMessage, kind), kToAll);
        if (list.first.address > list.last.address) ::game::call<void>(::game::exe::fn::crt::invalidParameter, 0);
        const u32 lastAt = list.last.address - sizeof(Failure);
        if (lastAt > list.last.address || lastAt < list.first.address) ::game::call<void>(::game::exe::fn::crt::invalidParameter, 0);
        Ref<Failure> lastPlace; lastPlace.address = lastAt;
        Failure& last = *lastPlace.get();
        failure.kind = last.kind;
        if (&failure.name != &last.name) {
            thiscall<void, ::game::exe::fn::other::BSP_NativeString_Resize>(&failure.name, last.name.length, 1);
            if (last.name.length != 0) ::game::call<void>(::game::exe::fn::other::memcpy, 0, {failure.name.characters.address, last.name.characters.address, static_cast<u32>(failure.name.length)});
        }
        failure.secondsLeft = last.secondsLeft;
        const u32 size = list.first ? count() : 0;
        ::game::call<void>(::game::exe::fn::ships::function_93BA80, &list, {size - 1, 0u, 0u, 0u, 0u});   // resize(size - 1, an empty Failure)
    }
}
// fire and water cost health for a time; the crew makes every second of it cheaper, not shorter
void suffer(Repair* r, float seconds, float& left, float& sum, float rate, float speed) {
    const float before = left;
    left -= seconds;
    if (left < 0.0f) left = sum = 0.0f;
    if (const float passed = before - left; passed > 0.0f) damage(r->ship.get(), passed * rate / speed);
}
void burn(Repair* r, float seconds) { suffer(r, seconds, r->fire, r->fireSum, r->fireRate, repairSpeed(r, r->first == kRepairFire ? settings().fireFirst : 1.0f)); }
void flood(Repair* r, float seconds) { suffer(r, seconds, r->water, r->waterSum, r->waterRate, repairSpeed(r, r->first == kRepairWater ? settings().waterFirst : 1.0f)); }
void stepRepair(Repair* r, float seconds) {
    thiscall<void, ::game::exe::fn::ship::stepRepair>(r, seconds);
    thiscall<void, ::game::exe::fn::repairTask::repairSubObjects>(r, seconds);
    thiscall<void, ::game::exe::fn::repairTask::repairFailures>(r, seconds);
    thiscall<void, ::game::exe::fn::repairTask::applyWaterDamage>(r, seconds);
    thiscall<void, ::game::exe::fn::repairTask::applyFireDamage>(r, seconds);
    const bool fightsDanger = r->first == kRepairWater || r->first == kRepairFire;
    if (!fightsDanger || r->water != 0.0f || r->fire != 0.0f || r->isReported) return;
    r->isReported = 1;                                                       // the crew saved the ship: that counts
    countRepair(r->ship.get());
}
void stepRepairOfShip(Ship* ship, float seconds) {
    if (ship->shipClass->canRepair && isAlive(ship)) thiscall<void, ::game::exe::fn::repairTask::update>(&ship->repair, seconds);
}

// ---- dangers and orders
void setFire(Repair* r, float seconds) { r->fire = seconds; }
void setWater(Repair* r, float seconds) { r->water = seconds; }
void startDanger(Repair* r) {
    r->isReported = 0;
    Ship* const ship = r->ship.get();
    if (ship->health < r->water * r->waterRate + r->fire * r->fireRate) countDying(ship);
}
void addFire(Repair* r, float seconds) {
    reportFire(r->ship.get(), seconds);
    r->fire += seconds;
    r->fireSum += seconds;
    startDanger(r);
}
void addWater(Repair* r, float seconds) {
    if (seconds > 0.0f) reportWater(r->ship.get(), seconds);
    r->water += seconds;
    r->waterSum = r->water;
    startDanger(r);
}
void allowHullRepair(Repair* r, u8 isAllowed) { r->hullIsRepaired = isAllowed; }
void allowFailureRepair(Repair* r, u8 isAllowed) { r->failuresAreRepaired = isAllowed; }
void setFirst(Repair* r, s32 choice) {
    r->first = choice;
    reportRepairChoice(r->ship.get(), choice);
}
bool hasFailure(const Repair* r, s32 kind) {
    return std::any_of(r->failures.begin(), r->failures.end(), [kind](const Failure& f) { return f.kind == kind; });
}
// the chances of failures: a row of five words, the first is the kind
struct FailureRow { s32 kind; u32 unknown04[4]; };
struct FailureRules { union { FIELD(0x3E8, Ref<FailureRow>, rows); FIELD(0x3EC, Ref<FailureRow>, rowsEnd); }; };
FailureRow* failureRow(const FailureRules* rules, s32 kind) {
    for (FailureRow* row = rules->rows.get(); row != rules->rowsEnd.get(); ++row)
        if (row->kind == kind) return row;
    return nullptr;
}

// ---- life of the object
Repair* constructRepair(Repair* r, Ship* ship) {
    setRef(r->ship, ship);
    r->fires.address = r->firesEnd.address = r->firesLimit.address = 0;
    r->failures.construct();
    r->first = kRepairHull;
    r->hullRate = 1.0f;
    r->water = r->fire = r->fireSum = r->waterSum = 0.0f;
    r->waterRate = settings().waterDamage;
    r->fireRate = settings().fireDamage;
    r->hullIsRepaired = r->failuresAreRepaired = 1;
    auto* const effects = game::allocateArray<Counted<CountedObject>>(kFireEffects);
    std::memset(static_cast<void*>(effects), 0, kFireEffects * sizeof *effects);
    setRef(r->fires, effects);
    setRef(r->firesEnd, effects + kFireEffects);
    r->firesLimit = r->firesEnd;
    r->isReported = 0;
    return r;
}
void destructRepair(Repair* r) {
    for (auto* effect = r->fires.get(); effect != r->firesEnd.get(); ++effect) {
        if (!*effect) continue;
        stopEffect(effect->get());
        reinterpret_cast<u8*>(effect->get())[9] = 1;                         // it ends with its parts
        effect->set(nullptr);
    }
    r->failures.destroy();
    game::release(r->fires.get());
    r->fires.address = r->firesEnd.address = r->firesLimit.address = 0;
}

// ---- repair points of a player: level[0] are those without a task
struct PointsMessage : Message {
    u8 unknown1C[4];
    s32 levels[kRepairKinds];
    explicit PointsMessage(const Ship* ship) : Message(111, ::game::exe::vtable::RepairPointsMessage), unknown1C{} { std::memcpy(levels, ship->repairLevels, sizeof levels); }
};
static_assert(sizeof(PointsMessage) == 0x38);
PointsMessage* constructPointsMessage(PointsMessage* message, const Ship* ship) { return new (message) PointsMessage(ship); }
Ship* takePoints(const PointsMessage* message, Ship* ship) {                 // the game leaves the ship as the result
    std::memcpy(ship->repairLevels, message->levels, sizeof message->levels);
    return ship;
}
s32 pointsOf(const Ship* ship, s32 kind) { return ship->repairLevels[kind]; }
void removePoint(Ship* ship, s32 kind) {
    if (kind == 0) return;
    if (--ship->repairLevels[kind] < 0) { ship->repairLevels[kind] = 0; return; }
    ++ship->repairLevels[0];
    send(ship, PointsMessage(ship), kUsual);
}
void addPoint(Ship* ship, s32 kind) {
    const float most = settings().mostRepairPoints;
    s32* const levels = ship->repairLevels;
    if (static_cast<float>(++levels[kind]) > most) { levels[kind] = static_cast<s32>(most); return; }
    if (kind != 0 && levels[0] > 0) --levels[0];
    else for (s32 i = kRepairKinds - 1; i > 0; --i)                          // nobody is free: another task loses one
        if (i != kind && levels[i] > 0) { --levels[i]; break; }
    send(ship, PointsMessage(ship), kUsual);
}
void setPoints(Ship* ship, s32 kind, s32 count) {
    for (s32 before = -1; ship->repairLevels[kind] < count && ship->repairLevels[kind] != before;) {
        before = ship->repairLevels[kind];                                   // the most the settings allow: the game never came back
        thiscall<void, ::game::exe::fn::ship::setPoints>(ship, kind);
    }
    for (s32 before = -1; ship->repairLevels[kind] > count && ship->repairLevels[kind] != before;) {
        before = ship->repairLevels[kind];
        thiscall<void, ::game::exe::fn::unitInstance::lowerRepairLevel>(ship, kind);
    }
}
s32 repairKindOf(u32 length, Ref<char> characters) {                         // the string belongs to us
    struct Entry { const char* name; s32 kind; };
    static constexpr Entry kNames[] = {{"all", 0}, {"hull", 1}, {"firefighting", 2}, {"engine and steering", 3}, {"engine", 3}, {"steering", 3}, {"weapons", 4}, {"spec", 5},
                                       {"runway", 5}, {"airsupply", 5}};
    String name{static_cast<s32>(length), characters};
    s32 kind = 0;
    for (const Entry& entry : kNames)
        if (!name.isEmpty() && game::sameName(name, entry.name)) { kind = entry.kind; break; }
    name.destroy();
    return kind;
}

// ---- in the dock
void stepInDock(Ship* ship, float seconds) {
    stepDock(ship, seconds);
    setRef(ship->repairZone, dockAround(ship, ship->place()));
    if (owners::game<Ref<Game>>().get()->sessionMode == 2) return;
    if (!ship->repairZone) {
        ship->rearmSeconds = 0.0f;
        ship->dockFactor = 1.0f;
        return;
    }
    ship->dockFactor = settings().dockFactor;
    ship->rearmSeconds -= seconds;
    if (ship->rearmSeconds >= 0.0f) return;
    const s32 torpedoes = ship->spareTorpedoes < 0 ? ship->spareTorpedoes : ship->spareTorpedoes + loadedTubes(ship);
    if (torpedoes < ship->shipClass->torpedoStock) {
        setTorpedoStock(ship, torpedoes + 1);
        sendTorpedoStock(ship, torpedoes + 1);
    }
    ship->rearmSeconds += settings().dockRearmSeconds;
}

x32::Rep rows[] = {
    {0x939F90, "ship_repair", "setFire", GAME_MEMBER(setFire)},
    {0x93A470, "ship_repair", "addFire", GAME_MEMBER(addFire)},
    {0x939FA0, "ship_repair", "setWater", GAME_MEMBER(setWater)},
    {0x93A4F0, "ship_repair", "addWater", GAME_MEMBER(addWater)},
    {0x93C120, "ship_repair", "flood", GAME_MEMBER(flood)},
    {0x939FD0, "ship_repair", "allowHullRepair", GAME_MEMBER(allowHullRepair)},
    {0x939FE0, "ship_repair", "allowFailureRepair", GAME_MEMBER(allowFailureRepair)},
    {0x64A270, "ship_repair", "setFirst", GAME_MEMBER(setFirst)},
    {0x93A570, "ship_repair", "hasFailure", GAME_MEMBER(hasFailure)},
    {0x93AA00, "ship_repair", "failureRow", GAME_MEMBER(failureRow)},
    {0x93BCC0, "ship_repair", "constructRepair", GAME_MEMBER(constructRepair)},
    {0x93B920, "ship_repair", "destructRepair", GAME_MEMBER(destructRepair)},
    {0x93C770, "ship_repair", "repairHull", GAME_MEMBER(repairHull)},
    {0x93C860, "ship_repair", "repairWeapons", GAME_MEMBER(repairWeapons)},
    {0x93C520, "ship_repair", "repairFailures", GAME_MEMBER(repairFailures)},
    {0x93C210, "ship_repair", "burn", GAME_MEMBER(burn)},
    {0x93CA20, "ship_repair", "stepRepair", GAME_MEMBER(stepRepair)},
    {0x8160B0, "ship_repair", "stepRepairOfShip", GAME_MEMBER(stepRepairOfShip)},
    {0x80FEC0, "ship_repair", "constructPointsMessage", GAME_MEMBER(constructPointsMessage)},
    {0x80DC10, "ship_repair", "takePoints", GAME_MEMBER(takePoints)},
    {0x80E130, "ship_repair", "pointsOf", GAME_MEMBER(pointsOf)},
    {0x812A70, "ship_repair", "removePoint", GAME_MEMBER(removePoint)},
    {0x827960, "ship_repair", "addPoint", GAME_MEMBER(addPoint)},
    {0x827A40, "ship_repair", "setPoints", GAME_MEMBER(setPoints)},
    {0x81AD40, "ship_repair", "repairKindOf", GAME_STDCALL(repairKindOf)},
    {0x825450, "ship_repair", "stepInDock", GAME_MEMBER(stepInDock)},
};
extern "C" const x32::Fn k3a_00939FE0 = GAME_MEMBER(allowFailureRepair); extern "C" void k3_00939FE0(x32::Cpu& c) { k3a_00939FE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093C520 = GAME_MEMBER(repairFailures); extern "C" void k3_0093C520(x32::Cpu& c) { k3a_0093C520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00825450 = GAME_MEMBER(stepInDock); extern "C" void k3_00825450(x32::Cpu& c) { k3a_00825450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093AA00 = GAME_MEMBER(failureRow); extern "C" void k3_0093AA00(x32::Cpu& c) { k3a_0093AA00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093C120 = GAME_MEMBER(flood); extern "C" void k3_0093C120(x32::Cpu& c) { k3a_0093C120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093C210 = GAME_MEMBER(burn); extern "C" void k3_0093C210(x32::Cpu& c) { k3a_0093C210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093C770 = GAME_MEMBER(repairHull); extern "C" void k3_0093C770(x32::Cpu& c) { k3a_0093C770(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
