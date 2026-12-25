// buildings.cpp - forts (several can share one health), shipyards, zones in which ships are repaired, buoys.
#include "site_types.h"
#include <algorithm>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ships { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace ships {
namespace {
// ---- forts
constexpr s32 kFort = 27, kFortProp = 54;
constexpr Tables kFortTables{::game::exe::vtable::Fort, ::game::exe::vtable::Fort_at010, ::game::exe::vtable::Fort_at024, ::game::exe::vtable::Fort_at170, ::game::exe::vtable::Fort_at1E4, ::game::exe::vtable::Fort_at310, ::game::exe::vtable::Fort_at38C, ::game::exe::vtable::Fort_at72C};
Fort* masterOrSelf(Fort* fort) { return fort->master ? fort->master.get() : fort; }
s32 hasNoMaster(const Fort* fort) { return !fort->master; }
bool isMasterOf(const Fort* fort, Kind kind) { return fort->master && fort->master->is(kind); }
void setMaster(Fort* fort, Fort* master, s32 number) {                       // the master takes over health and, if it has none, the side
    constexpr s32 kNeutralSide = 2;
    setRef(fort->master, master);
    fort->numberInMaster = number;
    if (!master) return;
    if (fort->side >= kNeutralSide && master->side < kNeutralSide) setSideAndNation(fort, master->side, master->nation);
    master->fullHealth = fort->fullHealth;
    thiscall<void, ::game::exe::fn::fort::setMasterHealth>(master, fort->health);
}
bool knowsCommand(const Fort*, const char* command) { return isSameWord(command, "settarget") || isSameWord(command, "clearorders") || isSameWord(command, "cleartarget"); }
bool mayFollow(Fort* fort, const char* command, Unit* target) {
    if (!vcall<bool, exe::slot::unit::acceptsCommand>(fort, command)) return false;
    if (!target) return !vcall<bool, exe::slot::command::needsTarget>(fastcall<void*, ::game::exe::fn::commandRegistry::findByName>(command, 0));       // only commands without a target
    if (!target->is(Kind::WithHealth) && !target->is(Kind::Squadron) && !target->is(Kind::Group)) return false;
    if (target->isDead || relationOf(fort->side, target->side) == kFriend) return false;
    return !target->is(Kind::Submarine) || thiscall<bool, ::game::exe::fn::entity::isAtTorpedoDepth>(target);          // not while it is deep
}
struct FireNote { union { FIELD(0x10, u8, kind); FIELD(0x1C, s32, effect); FIELD(0x20, s32, unknown20); FIELD(0x24, float, seconds); FIELD(0x28, u8, isAlive); }; };
bool handleMessage(Fort* fort, const FireNote* note) {
    constexpr u8 kFireNote = 209, kRoleNote = 75;
    if (note->kind != kFireNote) return thiscall<bool, ::game::exe::fn::ship::handleMessage>(fort, note) || note->kind == kRoleNote;
    if (note->isAlive) vcall<void, exe::slot::unit::burn>(fort, note->effect, note->seconds);
    else vcall<void, exe::slot::unit::burnAsRuin>(fort, note->effect, note->unknown20);
    return true;
}
void setFortTables(Fort* fort) {
    const auto at = [fort](u32 offset) -> u32& { return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(fort) + offset); };
    const Tables& t = kFortTables;
    at(0) = t.at000; at(0x10) = t.at010; at(0x24) = t.at024; at(0x170) = t.at170; at(0x1E4) = t.at1E4; at(0x310) = t.at310; at(0x38C) = t.at38C; at(0x72C) = t.at72C;
}
Fort* constructFort(Fort* fort, void* description) {                         // the memory is empty
    constructBuilding(reinterpret_cast<Ship*>(fort), description);
    thiscall<void, ::game::exe::fn::ship::constructFort>(&fort->repairZone);
    setFortTables(fort);
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(fort) + 196) = kFort;
    fort->master.address = fort->fire.address = fort->deathFire.address = 0;
    fort->numberInMaster = 0;
    fort->firePause = 0.0f;
    return fort;
}
void destructFort(Fort* fort) {
    setFortTables(fort);
    if (CountedObject* const fire = fort->fire.get()) {
        stopEffect(fire);
        reinterpret_cast<u8*>(fire)[9] = 1;                                  // ? it goes when it has burnt down
    }
    releasePhysics(fort->physicsBody);
    fort->deathFire.set(nullptr);
    fort->fire.set(nullptr);
    thiscall<void, ::game::exe::fn::ship::destructFort>(&fort->repairZone);
    thiscall<void, ::game::exe::fn::unitGameObject::destruct>(fort);
}
void die(Fort* fort) {
    if (fort->isDead) return;
    if (fort->staysAsRuin) {
        const game::OwnedString failure("InferiorFailure");
        vcall<void, exe::slot::unit::failureStarts>(fort, &failure, 0);
        return;
    }
    if (!hasParts(fort)) return;
    for (const Unit* part = fort->firstPart.get(); part; part = part->nextPart.get())
        if (!part->isDead) return;                                           // a gun still stands
    showDamageLook(fort, lastDamageLook(fort));
    destroyUnit(fort, 1);
}
s32 lastLook(const Living* unit) {                                           // number of the look "destroyed" of its model
    const HullLooks* const model = unit->wholeBody.get();
    // 72AB10: no looks list = 0; else (end - begin) >> 4 on 32-bit addresses (the shift of a pointer difference); 0 of them = 0, else the last number
    const s32 count = model && model->looks.address != 0 ? static_cast<s32>(model->looksEnd.address - model->looks.address) >> 4 : 0;
    return count != 0 ? count - 1 : 0;
}
struct Prop { union { FIELD(0x184, Counted<CountedObject>, model); FIELD(0x1A8, Ref<void>, physicsBody); }; };      // a thing that only stands there
void destructProp(Prop* prop) {
    releasePhysics(prop->physicsBody);
    prop->model.set(nullptr);
    thiscall<void, ::game::exe::fn::ship::destructProp>(prop);
}
Prop* createProp(const void* propClass) {
    constexpr u32 kSize = 428;
    void* const memory = shipStorage(1, kSize);
    if (!memory) return nullptr;
    std::memset(memory, 0, kSize);
    auto* const prop = thiscall<Prop*, ::game::exe::fn::stationaryProp::construct>(memory);
    thiscall<void, ::game::exe::fn::ship::createProp>(prop, propClass);
    return prop;
}
struct Convoy {                                                              // trucks that share one health
    union {
        FIELD(0x364, float, health);
        FIELD(0x390, u8, isHitting);
        FIELD(0x398, Ref<Ref<Living>>, trucks);
        FIELD(0x39C, Ref<Ref<Living>>, trucksEnd);
        FIELD(0x3C0, float, damageSum);
        FIELD(0x3C4, float, hitTime);
    };
};
void hitConvoy(Convoy* convoy, float amount) {                               // the first truck takes it. With it all are gone
    // memreview: the places of lost trucks are empty (land.cpp vehicleLost, 742210): the game called through a null first truck
    const auto* place = std::find_if(convoy->trucks.get(), convoy->trucksEnd.get(), [](const auto& truck) { return bool(truck); });
    if (convoy->health > 0.0f && place != convoy->trucksEnd.get()) {
        convoy->isHitting = 1;
        damage(place->get(), amount);
        convoy->isHitting = 0;
        const Living* const first = place->get();
        if (first && first->health == 0.0f) thiscall<void, ::game::exe::fn::entityGroup::killMembersVector>(convoy, 0);
    }
    convoy->damageSum += amount;
    convoy->hitTime = gameTime();
}

// ---- shipyards
struct ShipStock { u32 unknown00; Ref<void> kind; s32 count; u32 unknown0C[5]; };
static_assert(sizeof(ShipStock) == 0x20);
struct YardPart { union { FIELD(0x48, Ref<ShipStock>, stock); FIELD(0x4C, Ref<ShipStock>, stockEnd); }; };       // the base class that the order screen knows
s32 kindsInStock(const YardPart* yard) { return static_cast<s32>(yard->stockEnd.get() - yard->stock.get()); }
void* kindInStock(const YardPart* yard, s32 i) { return yard->stock.get()[i].kind.get(); }
s32 countInStock(const YardPart* yard, s32 i) { return yard->stock.get()[i].count; }
struct Shipyard : Living { using Base = Living; union { MORE(0x538, Ref<BuildingClass>, yardClass); MORE(0x770, u8, stock); MORE(0x780, u8, hangars); MORE(0x790, u8, slots); }; };
const char* nameOf(const Shipyard* yard) {                                   // its own one or that of its class
    const auto& own = *reinterpret_cast<const String*>(reinterpret_cast<const u8*>(yard) + 0x15C);
    if (own.length) return own.text();
    return reinterpret_cast<const Ref<const char>*>(reinterpret_cast<const u8*>(yard->yardClass.get()) + 0x54)->get();
}
Vec3* launchPlace(Shipyard* yard, Vec3* out) {
    if (Unit* const hangar = thiscall<Unit*, ::game::exe::fn::shipyard::firstLiveHangarObject>(yard)) vcall<void, exe::slot::unit::launchPlace>(hangar, out);
    else *out = yard->place();
    return out;
}
void destructShipyard(Shipyard* yard) {
    thiscall<void, ::game::exe::fn::stl::vectorShipyardSlotsTidy>(&yard->slots);
    thiscall<void, ::game::exe::fn::stl::vectorShipyardHangarsTidy>(&yard->hangars);
    thiscall<void, ::game::exe::fn::stl::vectorShipyardStockTidy>(&yard->stock);
    thiscall<void, ::game::exe::fn::unitGameObject::destruct>(yard);
}
struct YardNote { union { FIELD(0x10, u8, kind); FIELD(0x14, s32, player); FIELD(0x20, s32, value); FIELD(0x24, u8, slot); }; };       // ? player
bool handleOrder(Shipyard* yard, const YardNote* note) {
    enum : u8 { kShipKind = 167, kEquipment = 168, kLaunch = 169, kNewShip = 170 };
    const auto slot = [note] { return u32(note->slot); };                    // only orders carry a slot: other notes are shorter (ASan sweep 24.12)
    switch (note->kind) {
    case kShipKind: thiscall<void, ::game::exe::fn::shipyard::changeSlotClass>(yard, note->player, note->value, slot()); return true;
    case kEquipment: thiscall<void, ::game::exe::fn::shipyard::changeSlotEquipment>(yard, note->player, note->value, slot()); return true;
    case kLaunch: thiscall<void, ::game::exe::fn::shipyard::launchSlot>(yard, note->player, note->value, slot()); return true;
    case kNewShip: thiscall<void, ::game::exe::fn::shipyard::applySpawnMessage>(yard, note); return true;
    default: return thiscall<bool, ::game::exe::fn::ship::handleMessage>(yard, note);
    }
}

// ---- zones for repair. A unit may own one
struct RepairZoneSlot { u32 vtable; Ref<Unit> unit; Ref<void> zone; };
RepairZoneSlot* constructSlot(RepairZoneSlot* slot) { *slot = {exe::vtable::Slot, {}, {}}; return slot; }
void destructSlot(RepairZoneSlot* slot) {
    slot->vtable = exe::vtable::Slot;
    deleteObject<0>(slot->zone);
}
RepairZoneSlot* deleteSlot(RepairZoneSlot* slot, u8 freeIt) {
    destructSlot(slot);
    if (freeIt & 1) cdecl_<void, ::game::exe::fn::ship::deleteSlot>(slot);
    return slot;
}
struct Property { u32 unknown00; s32 kind; Ref<void> value; };               // of a class: kind 1 = given here, 2 = the name of another object ?
void loadSlot(RepairZoneSlot* slot, Unit* unit, u32 name, const Property* property) {
    setRef(slot->unit, unit);
    bool isGiven = property->kind == 1;
    if (property->kind == 2) {
        const auto* const object = vcall<const u8*, exe::slot::propertyValue::object>(property->value.get());
        isGiven = object && object[4];
    }
    if (isGiven) slot->zone.address = fastcall<u32, ::game::exe::fn::ship::loadSlot>(unit, name, property);
}
void* zoneAround(void* unit, u32 side, const Vec3* place) {                  // unit may be null: any
    const auto* const zones = global<Ref<Ref<void>>>(::game::exe::var::ship::zoneAround).get();
    const s32 count = global<s32>(::game::exe::var::buoys::count);
    const auto* const found = std::find_if(zones, zones + count, [=](const Ref<void>& zone) { return thiscall<bool, ::game::exe::fn::repairZoneArea::contains>(zone.get(), unit, side, place); });
    return found == zones + count ? nullptr : found->get();
}

Unit* createBuoy(const void* buoyClass) {
    constexpr u32 kSize = 396, kBuoy = 60;
    void* const memory = shipStorage(1, kSize);
    if (!memory) return nullptr;
    std::memset(memory, 0, kSize);
    thiscall<void, ::game::exe::fn::ship::createBuoy>(memory);
    auto* const words = static_cast<u32*>(memory);
    words[0] = ::game::exe::vtable::Buoy; words[0x10 / 4] = ::game::exe::vtable::Buoy_at010; words[0x24 / 4] = ::game::exe::vtable::Buoy_at024;                      // its tables
    words[0xC4 / 4] = kBuoy;
    thiscall<void, ::game::exe::fn::classEntity::setClass>(memory, buoyClass);
    words[0x188 / 4] = game::addressOf(buoyClass);
    return static_cast<Unit*>(memory);
}

x32::Rep rows[] = {
    {0x6F57A0, "ship_buildings", "masterOrSelf", GAME_MEMBER(masterOrSelf)},
    {0x6F57C0, "ship_buildings", "hasNoMaster", GAME_MEMBER(hasNoMaster)},
    {0x6F57F0, "ship_buildings", "isMasterOf", GAME_MEMBER(isMasterOf)},
    {0x744A20, "ship_buildings", "setMaster", GAME_MEMBER(setMaster)},
    {0x743F50, "ship_buildings", "knowsCommand", GAME_MEMBER(knowsCommand)},
    {0x744B30, "ship_buildings", "mayFollow", GAME_MEMBER(mayFollow)},
    {0x744BE0, "ship_buildings", "handleMessage", GAME_MEMBER(handleMessage)},
    {0x745940, "ship_buildings", "constructFort", GAME_MEMBER(constructFort)},
    {0x745AA0, "ship_buildings", "destructFort", GAME_MEMBER(destructFort)},
    {0x747400, "ship_buildings", "die", GAME_MEMBER(die)},
    {0x72AB10, "ship_buildings", "lastLook", GAME_MEMBER(lastLook)},
    {0x748B70, "ship_buildings", "destructProp", GAME_MEMBER(destructProp)},
    {0x748C40, "ship_buildings", "createProp", GAME_MEMBER(createProp)},
    {0x742330, "ship_buildings", "hitConvoy", GAME_MEMBER(hitConvoy)},
    {0x846C40, "ship_buildings", "kindsInStock", GAME_MEMBER(kindsInStock)},
    {0x846C60, "ship_buildings", "kindInStock", GAME_MEMBER(kindInStock)},
    {0x846C90, "ship_buildings", "countInStock", GAME_MEMBER(countInStock)},
    {0x846CC0, "ship_buildings", "nameOf", GAME_MEMBER(nameOf)},
    {0x845870, "ship_buildings", "launchPlace", GAME_MEMBER(launchPlace)},
    {0x846A80, "ship_buildings", "destructShipyard", GAME_MEMBER(destructShipyard)},
    {0x847030, "ship_buildings", "handleOrder", GAME_MEMBER(handleOrder)},
    {0x809270, "ship_buildings", "constructSlot", GAME_MEMBER(constructSlot)},
    {0x809650, "ship_buildings", "destructSlot", GAME_MEMBER(destructSlot)},
    {0x809B80, "ship_buildings", "deleteSlot", GAME_MEMBER(deleteSlot)},
    {0x809BC0, "ship_buildings", "loadSlot", GAME_MEMBER(loadSlot)},
    {0x809C50, "ship_buildings", "zoneAround", GAME_REGISTERS(zoneAround)},
    {0x474160, "ship_buildings", "createBuoy", GAME_MEMBER(createBuoy)},
};
extern "C" const x32::Fn k3a_00742330 = GAME_MEMBER(hitConvoy); extern "C" void k3_00742330(x32::Cpu& c) { k3a_00742330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00744A20 = GAME_MEMBER(setMaster); extern "C" void k3_00744A20(x32::Cpu& c) { k3a_00744A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00744BE0 = GAME_MEMBER(handleMessage); extern "C" void k3_00744BE0(x32::Cpu& c) { k3a_00744BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00745940 = GAME_MEMBER(constructFort); extern "C" void k3_00745940(x32::Cpu& c) { k3a_00745940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00745AA0 = GAME_MEMBER(destructFort); extern "C" void k3_00745AA0(x32::Cpu& c) { k3a_00745AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00809BC0 = GAME_MEMBER(loadSlot); extern "C" void k3_00809BC0(x32::Cpu& c) { k3a_00809BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072AB10 = GAME_MEMBER(lastLook); extern "C" void k3_0072AB10(x32::Cpu& c) { k3a_0072AB10(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
