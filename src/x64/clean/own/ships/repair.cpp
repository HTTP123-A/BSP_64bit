// repair.cpp - the crew against damage: hull, broken weapons, failures, fire and water; the points a player gives to each; the dock that fills the torpedo tubes.
#include "../shared/owners.h"
#include "ship_calls.h"
#include "repair_orders.h"
#include "own/guest_field.h"
#include "own/native64/marshal_repair_orders.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships {
namespace {
struct FailureRow { Failure entry; u8 eligible, padding[3]; };
static_assert(sizeof(FailureRow) == 20);
struct FailureRules { union { FIELD(0x3E8, Ref<FailureRow>, rows); FIELD(0x3EC, Ref<FailureRow>, rowsEnd); }; };

using game::native64::shellAddress;
using game::native64::RepairOrdersMarshal;
using game::entryOf;

game::Owners<RepairOrders>& crews() {
    static game::Owners<RepairOrders> table;
    return table;
}
const bool twins = game::native64::registerTwin<Repair, RepairOrders, RepairOrdersMarshal, crews>();
RepairOrders& orders(const Repair* r) {
    return *crews().adopt(shellAddress(r), [=](RepairOrders& owner) {
        game::native64::Check check;
        if (!RepairOrdersMarshal::importFrom(*r, owner, check)) game::ownerStop(check.why, r);
    });
}

auto failureList(const Repair* r) {
    decltype(r->failures) list;
    orders(r).damage.write(list);
    return list;
}

u32 failureCount(const decltype(Repair::failures)& list) {
    return u32(s32(list.last.address - list.first.address) >> 4);
}
void clearAllFailures(Repair* r) {
    auto& crew = orders(r);
    crew.water = crew.fire = 0;
    auto list = failureList(r);
    for (u32 i = 0; list.first && i < failureCount(list); ++i) {
        game::checked::checkIndexShift<4>(&list, i);
        game::elementAt(list.first, i)->secondsLeft = 0;
    }
}

float engineJamSeconds(Repair* r) {
    auto list = failureList(r);
    float result = 0;
    for (u32 i = 0; list.first && i < failureCount(list); ++i) {
        game::checked::checkIndexShift<4>(&list, i);
        const auto& failure = *game::elementAt(list.first, i);
        if (failure.name.characters && !cdecl_<int, exe::fn::other::stricmp>(failure.name.characters.get(), "EngineJam"))
            result = failure.secondsLeft;
    }
    return result;
}

}  // namespace
}  // namespace ships
// fire teams ([crew] fire_teams, ships/deck_crew.cpp): the section fire effects of a ship and where they hang on its model. Without the
// module ship_deckcrew in the build nothing is noted (the empty stand-in below).
namespace fire_team {
void noteSection(std::uint32_t ship, std::uint32_t part, const float* place, bool on, std::uint32_t effect);
void noteSectionNone(std::uint32_t, std::uint32_t, const float*, bool, std::uint32_t) {}
}  // namespace fire_team
#pragma comment(linker, "/alternatename:?noteSection@fire_team@@YAXIIPEBM_NI@Z=?noteSectionNone@fire_team@@YAXIIPEBM_NI@Z")
namespace ships {
namespace {
void setSectionEffect(Repair* r, u32 part, s32 section, u8 enabled) {
    decltype(r->effects) effects;
    orders(r).effects.write(effects);
    auto* list = &effects;
    const auto slot = [&] {
        game::checked::checkIndex<4>(list, part);
        return game::elementAt(effects.first, part);
    };
    if (!enabled) {
        fire_team::noteSection(shellAddress(orders(r).ship), part, nullptr, false, 0);   // before the effect goes: deck_crew.cpp uses it only while noted. An empty slot too: the
        if (*slot()) {                                                                   // game makes no effect far from the camera, that fire was noted for ever
            auto* effect = slot()->get();
            stopEffect(effect);
            stateOf(effect).isOver = 1;
            thiscall<void, exe::fn::other::BSP_EffectReference_AdoptWithoutRetain>(slot(), 0);
        }
        return;
    }
    if (*slot()) return;
    auto* found = thiscall<Ref<DamageSection>*, exe::fn::failure::explosionNode>(orders(r).ship, part, section);
    if (!found || !*found || !(*found)->effect || !orders(r).ship->modelNode) return;
    auto* damage = found->get();
    const u32 node = orders(r).ship->modelNode.address;
    struct Description { u32 effect, place, relative, a, b; };
    Description args{UINT32_MAX, shellAddress(&damage->effectPlace[0]), 1, 0, 0};
    u32 temporary = shellAddress(&args);
    thiscall<void, exe::fn::shared::fn_440490>(&args, &damage->effect);
    auto* made = fastcall<void*, exe::fn::planes::effectOnPart>(&temporary, node, args.effect, args.place, args.relative, args.a, args.b);
    auto* target = thiscall<void*, exe::fn::effects::fn_80E620>(list, part);
    thiscall<void, exe::fn::effect::keepEffect>(target, made);
    thiscall<void, exe::fn::planes::releaseEffect>(&temporary);
    float place[3];                                                         // where the fire hangs on the model node (the model frame)
    std::memcpy(place, damage->effectPlace, sizeof place);
    fire_team::noteSection(shellAddress(orders(r).ship), part, place, made != nullptr, *slot() ? shellAddress(slot()->get()) : 0);
}

void recordFailure(Repair* r, Failure& failure) {
    appendRepairFailure(r, &failure);
    thiscall<void, exe::fn::other::BSP_WarningManager_FireFailure>(owners::missionEvents<Ref<void>>().get(),
        orders(r).ship, &failure.name, failure.secondsLeft);
}

void pickFailure(Repair* r) {
    const auto rules = [](const void* self) { return thiscall<FailureRules*, exe::fn::settings::get>(self); };
    const auto count = [](const FailureRules* table) {
        return table->rows ? s32(table->rowsEnd.address - table->rows.address) / 20 : 0;
    };
    const int size = count(rules(r));
    int remaining = s32(randomBits(1) % u32(size));
    const auto checkedRow = [&](u32 index) {
        auto* table = rules(nullptr);
        game::checked::checkIterator(table->rows && index < u32(count(table)));
        return game::elementAt(table->rows, index);
    };
    int index = 0;
    while (remaining > 0) {
        index = (index + 1) % size;
        if (checkedRow(index)->eligible) --remaining;
    }
    auto* row = checkedRow(index);
    if (!row) return;
    auto list = failureList(r);
    const auto checkedEnd = [&] {
        const u32 end = list.last.address;
        game::checked::checkIteratorRange(list.first.address, end);
        return end;
    };
    const u32 end = checkedEnd();
    const u32 last = checkedEnd();
    const u32 first = list.first.address;
    game::checked::checkIteratorRange(first, list.last.address);
    const u32 match = fastcall<u32, exe::fn::other::named_row_find_0093a8b0>(ptr<void>(first), last, &row->entry.name);
    game::checked::checkIterator(shellAddress(&list) != 0);
    if (match != end) return;
    Failure failure{-2, {}, row->entry.secondsLeft};
    failure.name.assign(row->entry.name);
    recordFailure(r, failure);
    vcall<void, 0x21C>(orders(r).ship, &row->entry.name, 0);
    failure.name.destroy();
}

void rollFailure(Repair* r, Hit* hit, float amount) {
    auto& gameState = owners::game<Ref<Game>>();
    const int mode = gameState->sessionMode;
    if ((mode != 0 && mode != 1) || hit->section == -1) return;
    auto* found = thiscall<Ref<DamageSection>*, exe::fn::failure::explosionNode>(orders(r).ship, hit->part, hit->section);
    if (!found) return;
    const auto& section = *found->get();
    float chance;
    if (section.factor < 0 || section.threshold < 0) {
        const Settings& first = settings();
        const Settings& second = settings();
        chance = RepairOrders::chance(first.failureFactor, amount, second.failureThreshold);
    } else chance = RepairOrders::chance(section.factor, amount, section.threshold);
    const float draw = fastcall<float, exe::fn::random::between>(ptr<void>(1), 0, 0.0f, 1.0f);
    if (draw > chance) return;
    const int kind = hit->part;
    auto* row = thiscall<FailureRow*, exe::fn::ships::BSP_ShipGlobals_FindFailureRowByKind>(&settings(), kind);
    if (!row) return;
    struct Iterator { u32 owner, point; };
    Iterator a{}, b{}, c{}, result{};
    auto records = failureList(r);
    auto* list = &records;
    auto* last = thiscall<Iterator*, exe::fn::ships::fn_93A940>(list, &a);
    auto* first = thiscall<Iterator*, exe::fn::ships::fn_93A910>(list, &b);
    auto* end = thiscall<Iterator*, exe::fn::ships::fn_93A940>(list, &c);
    auto* match = fastcall<Iterator*, exe::fn::other::named_row_find_iterator_0093a9e0>(&result,
        shellAddress(&row->entry.name), first->owner, first->point, last->owner, last->point);
    if (!thiscall<bool, exe::fn::ships::fn_93A5D0>(match, end)) return;
    Failure failure{hit->part, {}, row->entry.secondsLeft};
    thiscall<void, exe::fn::other::BSP_NativeString_AssignHeader>(&failure.name, &row->entry.name);
    u32 storage[11]{};
    auto* message = thiscall<Message*, exe::fn::network::BSP_SessionMessage9B_Construct>(storage, hit->part, hit->section, 1);
    send(orders(r).ship, *message, kToAll);
    storage[0] = exe::vtable::Message;
    recordFailure(r, failure);
    thiscall<void, exe::fn::script::BSP_MissionScoring_RecordComponentFailure>(gameState->scoring.get(), orders(r).ship, hit, failure.kind);
    vcall<void, 0x21C>(orders(r).ship, &row->entry.name, hit);
    orders(r).isReported = 0;
    thiscall<void, exe::fn::text::destroyTextAt4>(&failure);
}

// what the crew does first goes at the speed of the settings
float repairSpeed(const Repair* r, float speed) { return speed * modifier(kRepairModifier, orders(r).ship); }

// ---- one step of every kind of work
void repairHull(Repair* r, float seconds) {
    Ship* const ship = orders(r).ship;
    const float speed = repairSpeed(r, !orders(r).hull ? 0.0f : orders(r).first == kRepairHull ? settings().hullFirst : 1.0f);
    const float gain = orders(r).hullRate * seconds * settings().hullRepair * ship->fullHealth * speed;
    thiscall<void, ::game::exe::fn::ship::applyDamage>(ship, -gain);
    if (ship->fullHealth < ship->health) thiscall<void, ::game::exe::fn::fort::setMasterHealth>(ship, ship->fullHealth);
}
void repairWeapons(Repair* r, float seconds) {
    const float speed = repairSpeed(r, orders(r).first == kRepairWeapons ? settings().weaponsFirst : 1.0f);
    for (Unit *part = orders(r).ship->firstPart.get(), *next; part; part = next) {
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
    const float speed = repairSpeed(r, !orders(r).failures ? 0.0f : orders(r).first == kRepairFailures ? settings().failuresFirst : 1.0f);
    auto list = failureList(r);
    const auto count = [&] { return failureCount(list); };   // sar, then an unsigned compare
    for (u32 i = 0; list.first && i < count();) {
        Failure& failure = *game::elementAt(list.first, i);
        failure.secondsLeft -= speed * seconds;
        if (!(failure.secondsLeft <= 0.0f)) { ++i; continue; }
        struct Over : Note<s32> { s32 unknown24 = 0; u8 unknown28 = 0; using Note::Note; };
        failureIsOver(orders(r).ship, failure.name);
        const s32 kind = failure.kind;                                       // read after the call, as the exe
        send(orders(r).ship, Over(155, ::game::exe::vtable::RepairOverMessage, kind), kToAll);
        list = failureList(r);
        game::checked::checkIteratorRange(list.first.address, list.last.address);
        const u32 lastAt = list.last.address - sizeof(Failure);
        game::checked::checkIteratorPoint(&list, lastAt);
        Failure& last = *ptr<Failure>(lastAt);
        failure.kind = last.kind;
        if (&failure.name != &last.name) {
            thiscall<void, ::game::exe::fn::other::BSP_NativeString_Resize>(&failure.name, last.name.length, 1);
            if (last.name.length != 0) ::game::call<void>(::game::exe::fn::other::memcpy, 0, {failure.name.characters.address, last.name.characters.address, static_cast<u32>(failure.name.length)});
        }
        failure.secondsLeft = last.secondsLeft;
        const u32 size = list.first ? count() : 0;
        ::game::call<void>(::game::exe::fn::ships::function_93BA80, &list, {size - 1, 0u, 0u, 0u, 0u});   // resize(size - 1, an empty Failure)
        orders(r).damage.take(list);
    }
}
// fire and water cost health for a time; the crew makes every second of it cheaper, not shorter
void suffer(Repair* r, float seconds, float& left, float& sum, float rate, float speed) {
    const float before = left;
    left -= seconds;
    if (left < 0.0f) left = sum = 0.0f;
    if (const float passed = before - left; passed > 0.0f) damage(orders(r).ship, float(double(passed) * rate / speed));
}
void burn(Repair* r, float seconds) {
    auto& crew = orders(r);
    suffer(r, seconds, crew.fire, crew.fireSum, crew.fireRate, repairSpeed(r, crew.first == kRepairFire ? settings().fireFirst : 1.0f));
}
void flood(Repair* r, float seconds) {
    auto& crew = orders(r);
    suffer(r, seconds, crew.water, crew.waterSum, crew.waterRate, repairSpeed(r, crew.first == kRepairWater ? settings().waterFirst : 1.0f));
}
void stepRepair(Repair* r, float seconds) {
    thiscall<void, ::game::exe::fn::ship::stepRepair>(r, seconds);
    thiscall<void, ::game::exe::fn::repairTask::repairSubObjects>(r, seconds);
    thiscall<void, ::game::exe::fn::repairTask::repairFailures>(r, seconds);
    thiscall<void, ::game::exe::fn::repairTask::applyWaterDamage>(r, seconds);
    thiscall<void, ::game::exe::fn::repairTask::applyFireDamage>(r, seconds);
    auto& crew = orders(r);
    if (!RepairOrders::completed(crew.first, crew.water, crew.fire, crew.isReported)) return;
    auto* ship = orders(r).ship;
    const double stored = ship->health;
    const double current = health(ship);
    const auto name = vcall<u32, exe::slot::unit::name>(ship);
    const auto before = std::bit_cast<std::uint64_t>(stored);
    const auto after = std::bit_cast<std::uint64_t>(current);
    cdecl_<void, exe::fn::planes::complain>("Ship Repaired Fire && Leak %s Hp %6f %f", name,
        u32(before), u32(before >> 32), u32(after), u32(after >> 32));
    crew.isReported = 1;                                                       // the crew saved the ship: that counts
    countRepair(orders(r).ship);
}
void stepRepairOfShip(Ship* ship, float seconds) {
    if (ship->shipClass->canRepair && isAlive(ship)) {
        const Ref<Repair> task{hot::guestField(shellAddress(ship), offsetof(Ship, repair))};
        thiscall<void, ::game::exe::fn::repairTask::update>(task.get(), seconds);
    }
}

// ---- dangers and orders
void setFire(Repair* r, float seconds) { orders(r).fire = seconds; }
void setWater(Repair* r, float seconds) { orders(r).water = seconds; }
void addFire(Repair* r, float seconds) {
    reportFire(orders(r).ship, seconds);
    auto& crew = orders(r);
    crew.addFire(seconds);
    if (crew.fatal(crew.ship->health, game::WorkingPrecision{})) countDying(crew.ship);
}
void addWater(Repair* r, float seconds) {
    if (seconds > 0.0f) reportWater(orders(r).ship, seconds);
    auto& crew = orders(r);
    crew.addWater(seconds);
    if (crew.fatal(crew.ship->health, game::WorkingPrecision{})) countDying(crew.ship);
}
void allowHullRepair(Repair* r, u8 isAllowed) { orders(r).allowHull(isAllowed); }
void allowFailureRepair(Repair* r, u8 isAllowed) { orders(r).allowFailures(isAllowed); }
void setFirst(Repair* r, s32 choice) {
    orders(r).first = choice;
    reportRepairChoice(orders(r).ship, choice);
}
bool hasFailure(const Repair* r, s32 kind) {
    auto list = failureList(r);
    return std::any_of(list.begin(), list.end(), [kind](const Failure& f) { return f.kind == kind; });
}
// the chances of failures: a row of five words, the first is the kind
FailureRow* failureRow(const FailureRules* rules, s32 kind) {
    for (FailureRow* row = rules->rows.get(); row != rules->rowsEnd.get(); ++row)
        if (row->entry.kind == kind) return row;
    return nullptr;
}

// ---- life of the object
Repair* constructRepair(Repair* r, Ship* ship) {
    const auto magazine = r->magazine, engine = r->engine, rudder = r->rudder;   // not set here: what the storage holds stays
    auto& crew = *crews().make(shellAddress(r));
    crew.ship = ship;
    crew.effects = {nullptr, nullptr, nullptr, r->effects.allocator};
    crew.damage = {nullptr, nullptr, nullptr, r->failures.allocator};
    crew.first = kRepairHull;
    crew.hullRate = 1.0f;
    crew.water = crew.fire = crew.fireSum = crew.waterSum = 0.0f;
    crew.waterRate = settings().waterDamage;
    crew.fireRate = settings().fireDamage;
    crew.magazine = {magazine.place.x, magazine.place.y, magazine.place.z, magazine.isKnown};
    crew.engine = {engine.place.x, engine.place.y, engine.place.z, engine.isKnown};
    crew.rudder = {rudder.place.x, rudder.place.y, rudder.place.z, rudder.isKnown};
    crew.hull = crew.failures = 1;
    auto* const effects = game::allocateArray<Counted<CountedObject>>(kFireEffects);
    std::memset(static_cast<void*>(effects), 0, kFireEffects * sizeof *effects);
    crew.effects.first = effects;
    crew.effects.last = crew.effects.limit = effects + kFireEffects;
    crew.isReported = 0;
    return r;
}
void destructRepair(Repair* r) {
    auto& crew = orders(r);
    decltype(r->effects) effects;
    crew.effects.write(effects);
    for (auto* effect = effects.first.get(); effect != effects.last.get(); ++effect) {
        fire_team::noteSection(shellAddress(crew.ship), static_cast<u32>(effect - effects.first.get()), nullptr, false, 0);
        if (!*effect) continue;
        stopEffect(effect->get());
        reinterpret_cast<u8*>(effect->get())[9] = 1;                         // it ends with its parts
        effect->set(nullptr);
    }
    failureList(r).destroy();
    game::release(crew.effects.first);
    crews().drop(shellAddress(r));
    r->effects.construct();
    r->failures.construct();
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
    game::OwnedString name;
    name.length = static_cast<s32>(length);
    name.characters = characters;
    s32 kind = 0;
    for (const Entry& entry : kNames)
        if (!name.isEmpty() && game::sameName(name, entry.name)) { kind = entry.kind; break; }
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

float readFire(Repair* r) { return orders(r).fire; }

float readWater(Repair* r) { return orders(r).water; }

float readWaterRate(Repair* r) { return orders(r).waterRate; }

float readFireRate(Repair* r) { return orders(r).fireRate; }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::clearAllFailuresCall), "auto_script", "clearAllFailures", entryOf<x32::CC_THISCALL, &clearAllFailures>()},
    {EXE_ROW(fn::menu::fn_939FC0), "auto_menu", "readFireRate", entryOf<x32::CC_THISCALL, &readFireRate>()},
    {EXE_ROW(fn::menu::fn_939FB0), "auto_menu", "readWaterRate", entryOf<x32::CC_THISCALL, &readWaterRate>()},
    {EXE_ROW(fn::shared::fn_939F80), "auto_mixed", "readWater", entryOf<x32::CC_THISCALL, &readWater>()},
    {EXE_ROW(fn::shared::fn_939F70), "auto_mixed", "readFire", entryOf<x32::CC_THISCALL, &readFire>()},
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
    {EXE_ROW(fn::repairTask::update), "auto_ships", "stepRepair", GAME_MEMBER(stepRepair)},
    {EXE_ROW(fn::planes::BSP_RepairTask_EngineJamSeconds), "ship_repair", "engineJamSeconds", entryOf<x32::CC_THISCALL, &engineJamSeconds>()},
    {EXE_ROW(fn::shipSystems::rollComponentFailure), "ship_repair", "rollFailure", entryOf<x32::CC_THISCALL, &rollFailure>()},
    {EXE_ROW(fn::mission::ShipSystems_PickRandomFailure), "ship_repair", "pickFailure", entryOf<x32::CC_THISCALL, &pickFailure>()},
    {EXE_ROW(fn::effects::RepairTask_SetSectionFailureEffect), "ship_repair", "setSectionEffect", entryOf<x32::CC_THISCALL, &setSectionEffect>()},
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
extern "C" const x32::Fn k3a_00939F70 = entryOf<x32::CC_THISCALL, &readFire>(); extern "C" void k3_00939F70(x32::Cpu& c) { k3a_00939F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00939F80 = entryOf<x32::CC_THISCALL, &readWater>(); extern "C" void k3_00939F80(x32::Cpu& c) { k3a_00939F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00939FB0 = entryOf<x32::CC_THISCALL, &readWaterRate>(); extern "C" void k3_00939FB0(x32::Cpu& c) { k3a_00939FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00939FC0 = entryOf<x32::CC_THISCALL, &readFireRate>(); extern "C" void k3_00939FC0(x32::Cpu& c) { k3a_00939FC0(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace

void appendRepairFailure(void* shell, void* record) {
    auto* r = static_cast<Repair*>(shell);
    auto list = failureList(r);
    thiscall<void, exe::fn::other::fn_93BC30>(&list, static_cast<Failure*>(record));
    orders(r).damage.take(list);
}
void clearRepairSpots(const void* vehicle) {
    auto& crew = vehicleRepair(vehicle);
    crew.magazine.known = crew.engine.known = crew.rudder.known = 0;
}

RepairOrders& vehicleRepair(const void* vehicle) {
    return orders(ptr<Repair>(hot::guestField(shellAddress(vehicle), offsetof(Ship, repair))));
}

// [sinking] physics=1 (hydro.cpp): how fast the crew counter-floods and pumps. The crew the player puts on water first works at full speed, otherwise
// at half; a ship that cannot repair, or is dead, has nobody for it. The same crew as stepRepairOfShip (the Repair inside the ship)
float waterCrewSpeed(Ship* ship) {
    if (!ship->shipClass->canRepair || !isAlive(ship)) return 0.0f;
    const Ref<Repair> task{hot::guestField(shellAddress(ship), offsetof(Ship, repair))};
    if (!task) return 0.0f;
    return orders(task.get()).first == kRepairWater ? 1.0f : 0.5f;
}
}  // namespace ships
