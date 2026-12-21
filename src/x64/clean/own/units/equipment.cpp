// equipment.cpp - a new unit gets its guns, racks and boats; questions about what it carries.
#include "units.h"
#include "own/planes/airframe.h"
#include "own/shared/attack_trace.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace units {
namespace {
struct Device : Entity { u8 unknown178[0x214]; s32 place; };              // a gun, rack, boat: a part of the unit
AT(Device, place, 0x38C);
struct Order { s32 place, deviceClass; u32 unknown08; float unknown0C; }; // what the mission file or a message wants on a place. ? the last two: ammunition and its state
struct OrderNode { u32 unknown00; Ref<OrderNode> next; Ref<Order> order; };
struct YesNoList {                                                        // std::vector<bool>
    s32 count;
    Vector<u32> bits;
    bool at(s32 i) const { return i >= 0 && i < count && (bits[i / 32] >> (i % 32) & 1); }
};
constexpr int kCreate = 10, kAttach = 38, kSetWord = 111, kSetFloat = 112;       // functions in the tables of a device class and a device
const Matrix kOnItsPlace = Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, 0, 0}});

bool allows(const DevicePlace& place, s32 deviceClass) {
    for (const s32& allowed : place.allowed)
        if (allowed == deviceClass) return true;
    return false;
}
Device* makeDevice(s32 deviceClass) {
    auto* type = callRegisters<void*>(::game::exe::fn::gun::loadedClass, deviceClass, 0);
    return type ? callVirtual<Device*>(type, kCreate, {0}) : nullptr;
}
void setPlace(Device* device, const Unit* unit, s32 place) {
    device->nation = unit->nation;
    device->side = unit->side;
    device->place = place;
}
void attach(Device* device, Unit* unit) {
    const Matrix place = kOnItsPlace;
    callVirtual(device, kAttach, {unit, x32::m32(addressOf(unit) + 0x30), &place});
}
void mountOrdered(Unit* unit, const OrderNode* node) {                    // ends at the first order that does not fit
    for (; node; node = node->next.get()) {
        const Order& order = *node->order.get();
        auto& places = unit->type->places;
        const s32 index = order.place;
        if (index >= places.count)
            places.resize(static_cast<s32>(static_cast<u32>(index) + 1u));
        if (index < 0 || index >= places.count || !places[index]) return;
        if (order.deviceClass == 0) continue;
        if (!allows(*places[index].get(), order.deviceClass)) return;
        Device* device = makeDevice(order.deviceClass);
        if (!device) return;
        setPlace(device, unit, order.place);
        callVirtual(device, kSetWord, {order.unknown08});
        callVirtual(device, kSetFloat, {order.unknown0C});
        attach(device, unit);
    }
}
bool isTaken(const Unit* unit, s32 place) {
    for (const Entity* part = unit->firstPart.get(); part; part = part->nextPart.get())
        if (part->is(Kind::Device) && static_cast<const Device*>(part)->place == place) return true;
    return false;
}
void mountUsual(Unit* unit, const YesNoList* wanted) {                    // on all places that are still free; wanted: one yes or no per place, null = all
    const auto& places = unit->type->places;
    s32 counted = 0;
    for (s32 i = 0; i < places.count; ++i) {
        const DevicePlace* place = places[i].get();
        if (!place) continue;
        const bool isWanted = !wanted || wanted->at(counted);
        ++counted;
        if (isTaken(unit, place->number) || !isWanted || place->usual < 0) continue;
        if (Device* device = makeDevice(place->usual)) {
            // Both class queries precede the assignment of the default mount.
            constexpr Kind kDefaultMountQuery{31};
            device->is(kDefaultMountQuery);
            device->is(kDefaultMountQuery);
            setPlace(device, unit, place->number);
            attach(device, unit);
        }
    }
}
// node: in front of the first order
bool mountDevices(Unit* unit, const OrderNode* node, bool fillsUp, const YesNoList* wanted) {
    if (!unit->type) return true;
    if (node) mountOrdered(unit, node->next.get());
    if (fillsUp) mountUsual(unit, wanted);
    return true;
}
bool allowsClass(const List<s32>* allowed, const s32* deviceClass) {
    for (const s32& one : *allowed)
        if (one == *deviceClass) return true;
    return false;
}

// ---- bombs
struct ReleaseButton { u8 unknown00[0x11]; u8 wasUsed; u8 unknown12[0x4E]; u8 isConnected, isDown; u8 unknown62[2]; float value; u8 hasChanged; };   // ? a lever of the pilot
AT(ReleaseButton, isConnected, 0x60); AT(ReleaseButton, value, 0x64); AT(ReleaseButton, hasChanged, 0x68);
struct Bomber : Unit {
    u8 unknown53C[0x438];
    Ref<Entity> racks[8];
    s32 rackCount;
    u8 unknown998[0x2B];
    struct { u8 mayRelease, unknown1[7]; } halves[2];                     // ? one per half step
    u8 unknown9D3[0x24D];
    s32 releases;
    u8 unknownC24[0x1C8];
    Ref<ReleaseButton> button;
};
AT(Bomber, racks, 0x974); AT(Bomber, rackCount, 0x994); AT(Bomber, halves, 0x9C3); AT(Bomber, releases, 0xC20); AT(Bomber, button, 0xDEC);
constexpr int kCarries = 132;                                             // function in the table of a rack: (kind)

s32 roundsLeft(const Unit* unit) {
    s32 rounds = 0;
    for (const Entity* part = unit->firstPart.get(); part; part = part->nextPart.get())
        if (part->is(Kind::BombRack)) rounds += call<s32>(::game::exe::fn::planes::roundsIn, part);
    return rounds;
}
void askToRelease(Bomber* plane) {
    ReleaseButton* button = plane->button.get();
    const bool accepted = button && button->isConnected && button->value != 1.0f && ::game::planes::insideBay(plane, global<u16>(::game::exe::var::pictureParity));
    if (attack_trace::listener) {
        attack_trace::listener->event(reinterpret_cast<uintptr_t>(plane), "event=request");
        const char* reason = !button ? "missing_button" : !button->isConnected ? "disconnected" :
            button->value == 1.0f ? "already_down" : !accepted ? "mayRelease" : "set";
        attack_trace::listener->event(reinterpret_cast<uintptr_t>(plane), "event=pending result=%s", reason);
    }
    if (accepted) {
        button->value = 1.0f;
        button->isDown = button->hasChanged = button->wasUsed = 1;
    }
    ++::game::planes::bayOf(plane).queue.pending;
    ::game::planes::publishQueue(plane);
}
bool hasBombs(const Bomber* plane, u32 unknown) {
    if (plane->is(Kind::SuicidePlane)) return true;                       // it is the bomb
    const auto& bay = ::game::planes::bayOf(plane);
    for (int i = 0; i < bay.count; ++i)
        if (auto* rack = bay.rack<Entity>(i); rack && callVirtual<bool>(rack, kCarries, {Kind::Bomb, unknown})) return true;
    return false;
}
struct Loadout;                                                           // ? what can hang under a plane of a class
struct LoadoutNode { u32 unknown00; Ref<LoadoutNode> next; Ref<Loadout> loadout; };
struct Loadouts { s32 count; Ref<LoadoutNode> first; u32 unknown08; s32 usual; };      // in the class at +128
static_assert(offsetof(Loadouts, usual) == 0xC);
Loadout* loadoutOf(const UnitClass* type, s32 number) {                   // counted from 1; 0 = none, any other number = the usual one of the class
    const auto* all = reinterpret_cast<const Loadouts*>(reinterpret_cast<const u8*>(type) + 0x128);
    const bool isListed = number >= 1 && number <= all->count, hasUsual = number != 0 && all->usual >= 1 && all->usual <= all->count;
    if (!isListed && !hasUsual) return nullptr;
    const LoadoutNode* node = all->first.get();
    for (s32 i = isListed ? number : all->usual; i > 1 && node && node->next; --i) node = node->next.get();
    return node ? node->loadout.get() : nullptr;
}
}  // namespace

static x32::Rep rows[] = {
    {0x95A880, "units_equipment", "mount_devices", GAME_MEMBER(mountDevices)},
    {0x9596A0, "units_equipment", "allows_class", GAME_REGISTERS(allowsClass)},
    {0x7C1DB0, "units_equipment", "rounds_left", GAME_MEMBER(roundsLeft)},
    {0x7BBBA0, "units_equipment", "ask_to_release", GAME_MEMBER(askToRelease)},
    {0x7B9140, "units_equipment", "has_bombs", GAME_MEMBER(hasBombs)},
    {0x9552E0, "units_equipment", "loadout_of", GAME_MEMBER(loadoutOf)},
};
extern "C" const x32::Fn k3a_007B9140 = GAME_MEMBER(hasBombs); extern "C" void k3_007B9140(x32::Cpu& c) { k3a_007B9140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C1DB0 = GAME_MEMBER(roundsLeft); extern "C" void k3_007C1DB0(x32::Cpu& c) { k3a_007C1DB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009552E0 = GAME_MEMBER(loadoutOf); extern "C" void k3_009552E0(x32::Cpu& c) { k3a_009552E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095A880 = GAME_MEMBER(mountDevices); extern "C" void k3_0095A880(x32::Cpu& c) { k3a_0095A880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BBBA0 = GAME_MEMBER(askToRelease); extern "C" void k3_007BBBA0(x32::Cpu& c) { k3a_007BBBA0(c); }   // K3 direct target
static const bool registered = install(rows);
extern "C" int x64_keep_units_equipment() { return registered; }
}  // namespace units
