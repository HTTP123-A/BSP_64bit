// buildings.cpp - forts (several can share one health), shipyards, zones in which ships are repaired, buoys.
#include "site_types.h"

namespace ships {
namespace {
// ---- forts
constexpr s32 kFort = 0x1B, kFortProp = 0x36;
constexpr Tables kFortTables{0xCFF3F8, 0xCFF3E0, 0xCFF3D8, 0xCFF3D4, 0xCFF3CC, 0xCFF3B4, 0xCFF3B0, 0xCFF3AC};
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
    thiscall<void, 0x877B90>(master, fort->health);
}
bool knowsCommand(const Fort*, const char* command) { return isSameWord(command, "settarget") || isSameWord(command, "clearorders") || isSameWord(command, "cleartarget"); }
bool mayFollow(Fort* fort, const char* command, Unit* target) {
    if (!vcall<bool, 0x168>(fort, command)) return false;
    if (!target) return !vcall<bool, 8>(fastcall<void*, 0x467170>(command, 0));       // only commands without a target
    if (!target->is(Kind::WithHealth) && !target->is(Kind::Squadron) && !target->is(Kind::Group)) return false;
    if (target->isDead || relationOf(fort->side, target->side) == kFriend) return false;
    return !target->is(Kind::Submarine) || thiscall<bool, 0x852820>(target);          // not while it is deep
}
struct FireNote { union { FIELD(0x10, u8, kind); FIELD(0x1C, s32, effect); FIELD(0x20, s32, unknown20); FIELD(0x24, float, seconds); FIELD(0x28, u8, isAlive); }; };
bool handleMessage(Fort* fort, const FireNote* note) {
    constexpr u8 kFireNote = 0xD1, kRoleNote = 0x4B;
    constexpr u32 kBurn = 0x208, kBurnAsRuin = 0x20C;
    if (note->kind != kFireNote) return thiscall<bool, 0x95ABE0>(fort, note) || note->kind == kRoleNote;
    if (note->isAlive) vcall<void, kBurn>(fort, note->effect, note->seconds);
    else vcall<void, kBurnAsRuin>(fort, note->effect, note->unknown20);
    return true;
}
Fort* constructFort(Fort* fort, void* description) {                         // the memory is empty
    constructBuilding(reinterpret_cast<Ship*>(fort), description);
    thiscall<void, 0x809270>(&fort->repairZone);
    const auto at = [fort](u32 offset) -> u32& { return *reinterpret_cast<u32*>(reinterpret_cast<u8*>(fort) + offset); };
    const Tables& t = kFortTables;
    at(0) = t.at000; at(0x10) = t.at010; at(0x24) = t.at024; at(0x170) = t.at170; at(0x1E4) = t.at1E4; at(0x310) = t.at310; at(0x38C) = t.at38C; at(0x72C) = t.at72C;
    at(0xC4) = kFort;
    fort->master.address = fort->fire.address = fort->deathFire.address = 0;
    fort->numberInMaster = 0;
    fort->unknown750 = 0.0f;
    return fort;
}
void destructFort(Fort* fort) {
    if (CountedObject* const fire = fort->fire.get()) {
        startEffect(fire);
        reinterpret_cast<u8*>(fire)[9] = 1;                                  // ? it goes when it has burnt down
    }
    releasePhysics(fort->physicsBody);
    fort->deathFire.set(nullptr);
    fort->fire.set(nullptr);
    thiscall<void, 0x809650>(&fort->repairZone);
    thiscall<void, 0x959940>(fort);
}
void die(Fort* fort) {
    if (fort->isDead) return;
    if (fort->staysAsRuin) {
        const game::OwnedString failure("InferiorFailure");
        vcall<void, 0x194>(fort, &failure, 0);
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
    const auto count = model ? model->looksEnd.get() - model->looks.get() : 0;
    return count ? static_cast<s32>(count) - 1 : 0;
}
struct Prop { union { FIELD(0x184, Counted<CountedObject>, model); FIELD(0x1A8, Ref<void>, physicsBody); }; };      // a thing that only stands there
void destructProp(Prop* prop) {
    releasePhysics(prop->physicsBody);
    prop->model.set(nullptr);
    thiscall<void, 0x925780>(prop);
}
Prop* createProp(const void* propClass) {
    constexpr u32 kSize = 0x1AC;
    void* const memory = allocate(kSize);
    if (!memory) return nullptr;
    std::memset(memory, 0, kSize);
    auto* const prop = thiscall<Prop*, 0x748A40>(memory);
    thiscall<void, 0x84F7F0>(prop, propClass);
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
    if (convoy->health > 0.0f && convoy->trucks.get() != convoy->trucksEnd.get()) {
        convoy->isHitting = 1;
        damage(convoy->trucks.get()[0].get(), amount);
        convoy->isHitting = 0;
        const Living* const first = convoy->trucks.get()[0].get();
        if (first && first->health == 0.0f) thiscall<void, 0x742210>(convoy, 0);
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
    if (Unit* const hangar = thiscall<Unit*, 0x845750>(yard)) vcall<void, 0xC4>(hangar, out);
    else *out = yard->place();
    return out;
}
void destructShipyard(Shipyard* yard) {
    thiscall<void, 0x8468F0>(&yard->slots);
    thiscall<void, 0x8468A0>(&yard->hangars);
    thiscall<void, 0x846850>(&yard->stock);
    thiscall<void, 0x959940>(yard);
}
struct YardNote { union { FIELD(0x10, u8, kind); FIELD(0x14, s32, player); FIELD(0x20, s32, value); FIELD(0x24, u8, slot); }; };       // ? player
bool handleOrder(Shipyard* yard, const YardNote* note) {
    enum : u8 { kShipKind = 0xA7, kEquipment = 0xA8, kLaunch = 0xA9, kNewShip = 0xAA };
    const u32 slot = note->slot;
    switch (note->kind) {
    case kShipKind: thiscall<void, 0x844D60>(yard, note->player, note->value, slot); return true;
    case kEquipment: thiscall<void, 0x8436F0>(yard, note->player, note->value, slot); return true;
    case kLaunch: thiscall<void, 0x846D90>(yard, note->player, note->value, slot); return true;
    case kNewShip: thiscall<void, 0x8437D0>(yard, note); return true;
    default: return thiscall<bool, 0x95ABE0>(yard, note);
    }
}

// ---- zones for repair. A unit may own one
struct RepairZoneSlot { u32 vtable; Ref<Unit> unit; Ref<void> zone; };
constexpr u32 kSlotTable = 0xD09004;
RepairZoneSlot* constructSlot(RepairZoneSlot* slot) { *slot = {kSlotTable, {}, {}}; return slot; }
void destructSlot(RepairZoneSlot* slot) {
    slot->vtable = kSlotTable;
    deleteObject<0>(slot->zone);
}
RepairZoneSlot* deleteSlot(RepairZoneSlot* slot, u8 freeIt) {
    destructSlot(slot);
    if (freeIt & 1) cdecl_<void, 0xBF65AC>(slot);
    return slot;
}
struct Property { u32 unknown00; s32 kind; Ref<void> value; };               // of a class: kind 1 = given here, 2 = the name of another object ?
void loadSlot(RepairZoneSlot* slot, Unit* unit, u32 name, const Property* property) {
    setRef(slot->unit, unit);
    bool isGiven = property->kind == 1;
    if (property->kind == 2) {
        const auto* const object = vcall<const u8*, 0x18>(property->value.get());
        isGiven = object && object[4];
    }
    if (isGiven) slot->zone.address = fastcall<u32, 0x809880>(unit, name, property);
}
void* zoneAround(void* unit, u32 side, const Vec3* place) {                  // unit may be null: any
    const auto* const zones = global<Ref<Ref<void>>>(0xF874F0).get();
    const s32 count = global<s32>(0xF874F4);
    const auto* const found = std::find_if(zones, zones + count, [=](const Ref<void>& zone) { return thiscall<bool, 0x809A80>(zone.get(), unit, side, place); });
    return found == zones + count ? nullptr : found->get();
}

Unit* createBuoy(const void* buoyClass) {
    constexpr u32 kSize = 0x18C, kBuoy = 0x3C;
    void* const memory = allocate(kSize);
    if (!memory) return nullptr;
    std::memset(memory, 0, kSize);
    thiscall<void, 0x489F30>(memory);
    auto* const words = static_cast<u32*>(memory);
    words[0] = 0xCE5CF0; words[0x10 / 4] = 0xCE5CD8; words[0x24 / 4] = 0xCE5CD0;                      // its tables
    words[0xC4 / 4] = kBuoy;
    thiscall<void, 0x47B9E0>(memory, buoyClass);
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
const bool installed = game::install(rows);
}  // namespace
}  // namespace ships
