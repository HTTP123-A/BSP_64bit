// weak_owner.cpp - the owner end of a weak handle: it makes the slot that the weak users look at, and on its end tells that slot
// that the owner is gone. Both steps hold the owner's lock.
#include "own/shared/game.h"
#include "own/shared/weak_pool.h"
#include "own/shared/retired_watch.h"
#include "own/scene/pools.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace shared_weak_owner {
std::uint32_t weakPoolShell() { return game::exe::var::data::data_109CE94; }
namespace bridge {
using Block = game::PoolBlock<12, 128>;
static_assert(sizeof(Block) == WeakPool::kSlabBytes);
void* makeSlab() { return game::Pool<Block>::makeBlock(); }
void numberSlab(void* slab, std::uint32_t number) {
    for (auto& place : static_cast<Block*>(slab)->places) place.block = number;
}
std::uint32_t blockNumberOf(const void* place) { return static_cast<const Block::Place*>(place)->block; }
}  // namespace bridge
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct Lock { u8 unknown00[0x18]; s32 held; };                           // a critical section of Windows and a count of how often the game took it
static_assert(offsetof(Lock, held) == 0x18);
struct LockHolder { u32 table; Ref<Lock> lock; };
static_assert(offsetof(LockHolder, lock) == 4);
struct Slot { u32 table; u32 users; Ref<struct WeakOwner> owner; };      // what the weak users share; the owner is cleared when it goes
struct WeakOwner { u32 table; u32 users; Ref<Slot> slot; };
static_assert(offsetof(Slot, owner) == 8 && offsetof(WeakOwner, slot) == 8);

u32 windows(u32 import) { return x32::m32(import); }                       // a function of Windows, through the game's import table
// the owner's lock is entered for a block (nothing when the owner has none) and the count of takes goes up and down with it
class OwnerLock {
    Lock* lock_;
public:
    explicit OwnerLock(WeakOwner* owner)
        : lock_(call<LockHolder*>(exe::fn::other::BSP_WeakOwner_GetMutex, owner)->lock.get()) {
        if (lock_) {
            call(windows(exe::var::imports::enterCriticalSection), 0, {lock_});
            lock_->held += 1;
        }
    }
    ~OwnerLock() {
        if (lock_) {
            lock_->held -= 1;
            call(windows(exe::var::imports::leaveCriticalSection), 0, {lock_});
        }
    }
    OwnerLock(const OwnerLock&) = delete;
    OwnerLock& operator=(const OwnerLock&) = delete;
};

using GuestPool = Pool<bridge::Block>;
static_assert(sizeof(GuestPool) == 0x38 && sizeof(Slot) == 12);
const bool retired = retire(weakPoolShell(), sizeof(GuestPool), "shared::weakHandlePool");
s32 startWeakPool() { WeakHandleOwner::get(); return 0; }
Slot* takeWeakSlot() { return static_cast<Slot*>(WeakHandleOwner::get().pool.take()); }
void giveWeakSlot(Slot* slot) { WeakHandleOwner::get().pool.give(slot); }
Slot* deleteWeakSlot(Slot* slot, u32 flags) {
    call(exe::fn::counted::end, slot);
    if (flags & 1) giveWeakSlot(slot);
    return slot;
}

// 925490
// a new owner with one user; its slot comes from the pool of weak slots and points back to it
WeakOwner* construct(WeakOwner* self) {
    self->table = exe::vtable::EffectsCounted;
    self->users = 1;
    self->table = exe::var::rdata::rdata_D190F4;
    OwnerLock lock(self);
    Slot* slot = takeWeakSlot();
    if (slot) {
        slot->table = exe::vtable::EffectsCounted;
        slot->users = 1;
        slot->table = exe::var::rdata::rdata_D190B8;
    }
    self->slot.address = addressOf(slot);
    slot->owner.address = addressOf(self);
    return self;
}

// 925540
// the owner goes: its slot forgets it, and one user of the slot is let go (the last one deletes the slot); then the counted base
void destroy(WeakOwner* self) {
    self->table = exe::var::rdata::rdata_D190F4;
    {
        OwnerLock lock(self);
        Slot* slot = self->slot.get();
        slot->owner.address = 0;
        if (call<s32>(windows(exe::var::imports::interlockedDecrement), 0, {&slot->users}) == 0) callVirtual(slot, 0);
    }
    call(exe::fn::counted::end, self);
}

extern "C" const x32::Fn k3a_00925490 = GAME_MEMBER(construct); extern "C" void k3_00925490(x32::Cpu& c) { k3a_00925490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00925540 = GAME_MEMBER(destroy); extern "C" void k3_00925540(x32::Cpu& c) { k3a_00925540(c); }   // K3 direct target
x32::Rep rows[] = {
    {0x924D20, "shared_weak_owner", "takeWeakSlot", GAME_STDCALL(takeWeakSlot)},
    {0x924D30, "shared_weak_owner", "giveWeakSlot", GAME_MEMBER(giveWeakSlot)},
    {0x925470, "shared_weak_owner", "deleteWeakSlot", GAME_MEMBER(deleteWeakSlot)},
    {0xCD8A60, "shared_weak_owner", "startWeakPool", GAME_STDCALL(startWeakPool)},
    {0x925490, "shared_weak_owner", "construct", k3a_00925490},
    {0x925540, "shared_weak_owner", "destroy", k3a_00925540},
};
const bool installed = install(rows);
}  // namespace
}  // namespace shared_weak_owner
