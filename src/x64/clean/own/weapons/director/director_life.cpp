// director_life.cpp - how a director comes to be, takes over the orders of another one, and ends: the part that ships, forts and plane squadrons share, and squadrons.
#include "director_types.h"
#include "remove_order.h"
#include "../class_tables.h"
#include "own/shared/k3_direct.h"

namespace weapons {
namespace {

template <class T> void destroy(Ref<T>& owned) { if (owned) callVirtual(owned.get(), 0, {1}); owned.address = 0; }
void emptySlot(OrderSlot& slot) { slot = {{0}, OrderTarget::none()}; }

struct NewPath {                                                          // a UserPath as its constructor leaves it
    u32 table;
    Ref<BaseDirector> director;
    FollowMode mode;
    u32 cursorTable, unknown14[2];
    s32 unknown1C;
    u8 unknown20, unknown21[3];
    Ref<BaseDirector> cursorDirector;
    u8 restart, unknown29[3];
    s32 unknown2C;
    Vec3 unknown30;
    float unknown3C;
    u32 unknown40, points[3];
};
static_assert(sizeof(NewPath) == 0x50);
UserPath* newPath(BaseDirector* d) {
    auto* path = call<NewPath*>(exe::fn::crt::newMemory, 0, {static_cast<u32>(sizeof(NewPath))});
    if (!path) return nullptr;
    path->table = tables::rdata_CFDB24;
    setRef(path->director, d);
    path->mode = {1, 5};
    path->cursorTable = tables::rdata_CFDB10;
    path->unknown14[0] = path->unknown14[1] = 0;
    path->unknown1C = 1;
    path->unknown20 = 1;
    setRef(path->cursorDirector, d);
    path->restart = 0;
    path->unknown2C = -1;
    path->unknown3C = -1.0f;
    for (u32& word : path->points) word = 0;
    return reinterpret_cast<UserPath*>(path);
}

}  // namespace
BaseDirector* constructBase(BaseDirector* d, StepOwner* owner) {
    d->table = tables::rdata_CFD99C;
    d->stepList.address = 0;
    d->unknown08 = d->unknown0C = 0;
    d->unknown10 = 0;
    d->unknown11 = 1;
    d->unknown14 = 0;
    d->stepGroup = 2;
    call(exe::fn::step::move, owner, {d});
    d->watcher.table = exe::vtable::Observer;
    for (int i = 0; i < 3; ++i) d->watcher.unknown04[i] = 0;
    reinterpret_cast<u8&>(d->watcher.unknown04[3]) = 0;
    d->table = tables::rdata_CFDA40;
    d->watcher.table = tables::rdata_CFDA28;
    director::beginProgress(d);
    d->unit = owner->entity;
    d->autoTarget.address = 0;
    director::beginOrders(d);
    director::beginSettings(d);
    d->stepGroup = 1;
    if (d->stepList) call(exe::fn::mission::TickSubnode_Requeue, d->stepList, {d});
    for (auto& path : d->orders().paths) setRef(path, newPath(d));
    return d;
}
void destructBase(BaseDirector* d) {
    d->table = tables::rdata_CFDA40;
    d->watcher.table = tables::rdata_CFDA28;
    for (auto& path : d->orders().paths) destroy(path);
    destroy(d->autoTarget);
    call(exe::fn::observer::end, &d->watcher);
    call(exe::fn::other::BSP_TickSubnode_BaseCleanup, d);
    director::endDirector(d);
}
namespace {

// ---- the orders of another director: a unit that leaves its group goes on with what the group did
void observe(u32 what, BaseDirector* d, const OrderTarget& target) {
    if (Entity* entity = target.resolve()) callRegisters(what, entity, &d->watcher);
}
}  // namespace
void copyOrders(BaseDirector* d, const BaseDirector* from) {
    auto& to = director::settingsOf(d);
    const auto& given = director::settingsOf(from);
    to.mayFire = given.mayFire;
    to.mayMove = given.mayMove;
    auto& orders = d->orders();
    const auto& givenOrders = from->orders();
    orders.slots[kSlots] = copiedOrder(givenOrders.slots[kSlots]);
    auto& progress = director::progressOf(d);
    progress.active = director::progressOf(from).active;
    clearOverride(static_cast<Director*>(d));
    for (int i = 0; i < kSlots; ++i) {
        OrderSlot& slot = orders.slots[i];
        observe(exe::fn::entity::watchEnds, d, slot.target);
        slot = copiedOrder(givenOrders.slots[i]);
        if (isKind(d->unit.get(), kShip) && slot.order.get() == orderOf(Order::land)) {                             // a ship goes for the nearest unit there
            const Vec3 place = slot.target.position();
            setRef(slot.order, orderOf(Order::attackMove));
            slot.target = OrderTarget::of(nearestPartyUnit(&place));
        }
        observe(exe::fn::entity::watch, d, slot.target);
        call(exe::fn::scene::DirectorPathObject_CopyFrom, orders.paths[i], {givenOrders.paths[i]});
    }
    emptySlot(orders.override);
    progress.restart();
}
namespace {

// ---- plane squadrons
SquadronDirector* constructOfSquadron(SquadronDirector* d, Squadron* squadron) {
    constexpr int kindThatHoldsPlace = 19;                                // ?
    constructBase(d, squadron ? &squadron->stepOwner : nullptr);
    d->table = tables::rdata_D0BD98;
    d->watcher.table = tables::rdata_D0BD7C;
    setRef(d->squadron, squadron);
    director::beginSquadron(d);
    const bool holdsPlace = callVirtual<bool>(squadron->leader.get(), 6, {kindThatHoldsPlace});
    auto& may = director::settingsOf(d);
    const bool takesBoth = d->squadron->unknown364 == 0;
    may.mayFire = takesBoth || holdsPlace;
    may.mayMove = takesBoth || !holdsPlace;
    constexpr u32 autoTargetBytes = 64;
    const u32 autoTarget = call(exe::fn::crt::newMemory, 0, {autoTargetBytes});
    d->autoTarget.address = autoTarget ? call(exe::fn::ai::BSP_SquadronAutoTarget_Construct, autoTarget, {d, squadron}) : 0;
    return d;
}

extern "C" const x32::Fn k3a_00720180 = GAME_MEMBER(constructBase); extern "C" void k3_00720180(x32::Cpu& c) { k3a_00720180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0071D480 = GAME_MEMBER(destructBase); extern "C" void k3_0071D480(x32::Cpu& c) { k3a_0071D480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084D810 = GAME_MEMBER(constructOfSquadron); extern "C" void k3_0084D810(x32::Cpu& c) { k3a_0084D810(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x720180, "weapon_director_life", "constructBase", k3a_00720180},
    {0x71D480, "weapon_director_life", "destructBase", k3a_0071D480},
    {0x720450, "weapon_director_life", "copyOrders", GAME_MEMBER(copyOrders)},
    {0x84D810, "weapon_director_life", "constructOfSquadron", k3a_0084D810},
};
const bool installed = install(rows);
}  // namespace
}  // namespace weapons
