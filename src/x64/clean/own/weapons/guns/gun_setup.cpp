#include "own/planes/airframe.h"
// gun_setup.cpp - a gun before its first shot: its barrels, its first ammunition, the order in which guns of a group fire, what kinds of guns a plane has.
#include <vector>
#include "../own_functions.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "guns_types.h"

namespace weapons::guns {
namespace {
struct FireMode { u32 unknown00, unknown04; s32 barrels; Ref<u32> unknown0C, pattern; };                                             // one per ammunition
static_assert(sizeof(FireMode) == 0x14);
struct ModeGun : Gun {                                                    // fields of Gun under other names
    template <class T> T& field(u32 offset) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(this) + offset); }
    Array<FireMode>& modes() { return field<Array<FireMode>>(0x3A8); }
    Ref<FireMode>& mode() { return field<Ref<FireMode>>(0x3B4); }
    s32& modeIndex() { return field<s32>(0x3FC); }
};
s32 setGroup(Gun* gun, s32 size, s32 place) { gun->groupPlace = place; return gun->groupSize = size; }

}  // namespace
void selectMode(Gun* any, s32 index, bool isFirst) {                      // another ammunition: every barrel must be loaded anew
    auto* gun = static_cast<ModeGun*>(any);
    if (index < 0 || index >= gun->modes().count || gun->modeIndex() == index) return;   // memreview: a dual-purpose gun with one Bullet row has no second mode
    const GunClass* cls = gun->cls.get();
    gun->mode().address = gun->modes().items.address + static_cast<u32>(index) * sizeof(FireMode);         // 72D5F4: 32-bit address, wraps
    gun->modeIndex() = index;
    gun->ammunition.address = cls->ammunition.address + static_cast<u32>(index) * sizeof(Ammunition);                    // 72D60D: the same
    for (s32 barrel = 0; !isFirst && barrel < gun->barrelCount; ++barrel) {
        if (callVirtual<bool>(gun->unit.get(), 125, {cls})) callVirtual(gun->unit.get(), 126, {cls});                                // a round from the store of the unit ?
        else call(exe::fn::gun::setReload, gun, {barrel, kNever, 0});
    }
    constexpr s32 kModeMessage = 172;
    u32 message[16] = {};
    call(exe::fn::message::construct, message, {kModeMessage});
    message[0] = exe::vtable::GunModeMessage;
    message[1] = 1;
    message[6] = 0;
    message[7] = 0;
    message[8] = static_cast<u32>(index);
    call(exe::fn::unit::sendToOthers, gun, {message, 0});
}
void initGun(Gun* any) {
    auto* gun = static_cast<ModeGun*>(any);
    call(exe::fn::device::place, gun);
    if (const s32 modes = gun->cls->ammunitionCount; modes > 0) {
        call(exe::fn::gun::resizeModes, &gun->modes(), {modes});
        selectMode(gun, 0, true);
    }
    gun->unit.address = gun->parent.address;
}
namespace {

// Guns of a group share their targets and barrels: rows = guns, columns = all barrels of the group. 3 = the first barrel of each gun, 1 = this gun
// takes the turn, 0 = another one does. Every gun keeps its own row.
u32 bytesOfWords(u32 count) { return count > 0x3FFFFFFFu ? 0xFFFFFFFFu : count * 4u; }   // the exe's new u32[count]: a size past 4 GB asks for 0xFFFFFFFF (729D9F seto)
void makePatterns(ModeGun* gun) {
    const s32 guns = gun->groupSize, place = gun->groupPlace;
    if (place < 0) return;
    Array<FireMode>& modes = gun->modes();
    for (s32 m = 0; m < modes.count; ++m) {                               // an index loop over the modes, as the exe
        FireMode& mode = modes[m];
        const s32 own = mode.barrels, all = static_cast<s32>(static_cast<u32>(own) * static_cast<u32>(guns));
        // ON PURPOSE (MOD_CHANGES 00729D30): the row of this gun lies behind the table, the exe copies all * 4 bytes from there; this mode keeps what it had.
        // Only there: a gun outside its group with no columns (a group of 0, a mode without barrels) copies nothing, so it gets the exe's empty pattern.
        if (place >= guns && all > 0) continue;
        game::release(mode.unknown0C.get());
        mode.unknown0C.address = 0;
        setRef(mode.pattern, static_cast<u32*>(game::allocate(bytesOfWords(static_cast<u32>(all)))));   // first the pattern, then the table, from the game's heap as the exe;
        const u32 cells = static_cast<u32>(all) * static_cast<u32>(guns);                                  // what was there before is left alone, as in the game
        auto* table = static_cast<u32*>(game::allocate(bytesOfWords(cells)));
        std::memset(table, 0, cells * 4u);
        const auto at = [&](s32 row, s32 column) -> u32& { return global<u32>(addressOf(table) + 4u * (static_cast<u32>(row) * static_cast<u32>(all) + static_cast<u32>(column))); };
        for (s32 i = 0; i < guns && all > 0; ++i) at(i, i * own) = 3;     // (the exe writes it also into an empty table)
        for (s32 column = 0; column < all; ++column) {
            if (column % own == 0) continue;
            const s32 salvo = column / guns * guns;                       // the group of columns in which every gun has one turn
            for (s32 row = 0; row < guns; ++row) {
                bool taken = false;
                for (s32 k = 0; k < guns && !taken; ++k) taken = at(row, salvo + k) != 0;
                if (taken) continue;
                at(row, column) = 1;
                break;
            }
        }
        if (all > 0) std::memcpy(mode.pattern.get(), &at(place, 0), static_cast<u32>(all) * 4u);
        game::release(table);
    }
}

// ---- its class
bool loadClass(GunClass* cls) {
    if (cls->unknown38) call(exe::fn::gunClass::loadModel, cls, {0});
    return true;
}
void loadShots(GunClass* cls, u32 how) {                                  // the model and the classes of all its shots
    if (global<u8>(addressOf(cls) + 0x44)) return;                        // not wanted
    call(exe::fn::gunClass::needModel, cls, {how});
    for (s32 i = 0; i < cls->ammunitionCount; ++i) {
        const Shot* shot = cls->ammunition.get()[i].shot.get();
        if (!shot) continue;
        Counted<CountedObject> held{};
        callRegisters(exe::fn::shot::classOf, &held, global<u32>(addressOf(shot) + 0xC));
        held.set(nullptr);
    }
}
const Ammunition* firstAmmunition(const GunClass* cls) { return cls->ammunitionCount ? cls->ammunition.get() : nullptr; }
const Shot* firstShot(const GunClass* cls) { return cls->ammunitionCount ? cls->ammunition->shot.get() : nullptr; }
float rangeOf(const GunClass* cls) { return cls->ammunitionCount ? cls->ammunition->shot->range : 1.0f; }
float leastRangeAgainstPlanes(const Gun* gun) {                           // ? guns for two purposes have a second ammunition for it
    const Ammunition* ammunition = gun->cls->ammunition.get();
    if (gun->cls->category == kDualPurpose) ++ammunition;
    return global<float>(addressOf(ammunition->shot.get()) + 0x58);
}

// ---- small guns ask whether the line of fire is free (own/weapons/sight)
bool isSmall(const Gun* gun) { const s32 category = gun->cls->category; return category == kMachineGun || category == kFlak || category == kDualPurpose; }
struct LinePredicate { u32 table; u8 hit[0x54]; Ref<Entity> owner; };
static_assert(sizeof(LinePredicate) == 0x5C);
struct LineOfFire { u32 table; Ref<Gun> gun; Ref<LinePredicate> predicate; };
void installLineOfFire(LineOfFire* line) {
    if (!isSmall(line->gun.get())) return;
    auto* predicate = static_cast<LinePredicate*>(game::allocate(sizeof(LinePredicate)));
    std::memset(static_cast<void*>(predicate), 0, sizeof(LinePredicate));
    predicate->table = exe::vtable::LineOfFirePredicate;
    call(exe::fn::hit::reset, predicate->hit);
    predicate->owner = line->gun->parent;
    setRef(line->predicate, predicate);
}

// ---- planes
struct ArmedPlane : Unit { template <class T> T& field(u32 offset) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(this) + offset); } };
Gun* rackOf(ArmedPlane* plane, s32 i) { return game::planes::bayOf(plane).rack<Gun>(i); }
s32 rackCount(ArmedPlane* plane) { return game::planes::bayOf(plane).count; }
void* firstOrdnance(ArmedPlane* plane) { return rackCount(plane) > 0 ? callVirtual<void*>(rackOf(plane, 0), 136, {1}) : nullptr; }
bool hasEmptyRack(ArmedPlane* plane) {
    for (s32 i = 0; i < rackCount(plane); ++i) if (callVirtual<bool>(rackOf(plane, i), 131)) return true;
    return false;
}
enum OrdnanceKind : s32 {                                                 // ../object_kinds.h
    kTorpedo = kinds::kTorpedo, kDepthCharge = kinds::kDepthCharge, kPilotedBomb = kinds::kDummyKamikaze, kParatrooper = kinds::kParatrooper, kRocket = kinds::kRocket
};
template <s32 KIND> bool carries(const ArmedPlane* plane, u32 which) { return call<bool>(exe::fn::armedPlane::hasOrdnance, plane, {KIND, which}); }
s32 gunsAreBlocked(ArmedPlane* plane) { return plane->field<u8>(0xC3A) || plane->isDead; }
bool hasGunners(const ArmedPlane* plane) {
    for (const Entity* part = plane->firstChild.get(); part; part = part->next.get())
        if (part->isKindOf(kGunKind) && isSmall(static_cast<const Gun*>(part))) return true;
    return false;
}
// the sounds and lights that run with a gun: how strong
struct EffectMix { u8 unknown00[0xC]; Array<Ref<void>> first, second; };
void setMix(EffectMix* mix, float strength) {
    for (Array<Ref<void>>* list : {&mix->first, &mix->second}) for (const Ref<void>& effect : *list) if (effect) callVirtual(effect.get(), 8, {strength});
}

x32::Rep rows[] = {
    {0x727E10, "weapon_gun_setup", "setGroup", GAME_MEMBER(setGroup)},
    {0x729560, "weapon_gun_setup", "installLineOfFire", GAME_MEMBER(installLineOfFire)},
    {0x729B90, "weapon_gun_setup", "leastRangeAgainstPlanes", GAME_MEMBER(leastRangeAgainstPlanes)},
    {0x729D30, "weapon_gun_setup", "makePatterns", GAME_MEMBER(makePatterns)},
    {0x72AA10, "weapon_gun_setup", "setMix", GAME_MEMBER(setMix)},
    {0x72D5B0, "weapon_gun_setup", "selectMode", GAME_MEMBER(selectMode)},
    {0x72D7E0, "weapon_gun_setup", "initGun", GAME_MEMBER(initGun)},
    {0x730CB0, "weapon_gun_setup", "loadClass", GAME_MEMBER(loadClass)},
    {0x731020, "weapon_gun_setup", "rangeOf", GAME_MEMBER(rangeOf)},
    {0x731040, "weapon_gun_setup", "firstShot", GAME_MEMBER(firstShot)},
    {0x731050, "weapon_gun_setup", "firstAmmunition", GAME_MEMBER(firstAmmunition)},
    {0x731A50, "weapon_gun_setup", "loadShots", GAME_MEMBER(loadShots)},
    {0x7B9230, "weapon_gun_setup", "firstOrdnance", GAME_MEMBER(firstOrdnance)},
    {0x7B92E0, "weapon_gun_setup", "hasEmptyRack", GAME_MEMBER(hasEmptyRack)},
    {0x7B93E0, "weapon_gun_setup", "carriesPilotedBomb", GAME_MEMBER(carries<kPilotedBomb>)},
    {0x7B93F0, "weapon_gun_setup", "carriesTorpedo", GAME_MEMBER(carries<kTorpedo>)},
    {0x7B9400, "weapon_gun_setup", "carriesRocket", GAME_MEMBER(carries<kRocket>)},
    {0x7B94F0, "weapon_gun_setup", "carriesDepthCharge", GAME_MEMBER(carries<kDepthCharge>)},
    {0x7B9500, "weapon_gun_setup", "carriesMen", GAME_MEMBER(carries<kParatrooper>)},
    {0x7BA760, "weapon_gun_setup", "gunsAreBlocked", GAME_MEMBER(gunsAreBlocked)},
    {0x7BD1F0, "weapon_gun_setup", "hasGunners", GAME_MEMBER(hasGunners)},
};
extern "C" const x32::Fn k3a_00729560 = GAME_MEMBER(installLineOfFire); extern "C" void k3_00729560(x32::Cpu& c) { k3a_00729560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072AA10 = GAME_MEMBER(setMix); extern "C" void k3_0072AA10(x32::Cpu& c) { k3a_0072AA10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0072D5B0 = GAME_MEMBER(selectMode); extern "C" void k3_0072D5B0(x32::Cpu& c) { k3a_0072D5B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00729B90 = GAME_MEMBER(leastRangeAgainstPlanes); extern "C" void k3_00729B90(x32::Cpu& c) { k3a_00729B90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00731040 = GAME_MEMBER(firstShot); extern "C" void k3_00731040(x32::Cpu& c) { k3a_00731040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BA760 = GAME_MEMBER(gunsAreBlocked); extern "C" void k3_007BA760(x32::Cpu& c) { k3a_007BA760(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::guns
extern "C" const x32::Fn k3a_007B93E0 = &x32::FnT<decltype(&::weapons::guns::carries<47>)>::adapt<x32::CC_THISCALL, &::weapons::guns::carries<47>>; extern "C" void k3_007B93E0(x32::Cpu& c) { k3a_007B93E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007B93F0 = &x32::FnT<decltype(&::weapons::guns::carries<43>)>::adapt<x32::CC_THISCALL, &::weapons::guns::carries<43>>; extern "C" void k3_007B93F0(x32::Cpu& c) { k3a_007B93F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007B9400 = &x32::FnT<decltype(&::weapons::guns::carries<51>)>::adapt<x32::CC_THISCALL, &::weapons::guns::carries<51>>; extern "C" void k3_007B9400(x32::Cpu& c) { k3a_007B9400(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007B94F0 = &x32::FnT<decltype(&::weapons::guns::carries<44>)>::adapt<x32::CC_THISCALL, &::weapons::guns::carries<44>>; extern "C" void k3_007B94F0(x32::Cpu& c) { k3a_007B94F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_007B9500 = &x32::FnT<decltype(&::weapons::guns::carries<49>)>::adapt<x32::CC_THISCALL, &::weapons::guns::carries<49>>; extern "C" void k3_007B9500(x32::Cpu& c) { k3a_007B9500(c); }   // K3 direct target (batch 6: adapter of this module)
