// game_allocator.cpp - the allocator of the scripts (Lua): the heap, and in front of it a pool of small blocks like that of the strings (memory.cpp).
// The installed exe sends every block of 1 byte and more to the heap (its patch LUA_MALLOC; the game as sold: 129 bytes and more), so only the empty block
// still comes from the pool.
#include "own/shared/owners.h"
#include "own/shared/memory.h"
#include "own/shared/block_ring.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/exe/addresses.h"

namespace game::shared_game_allocator {
namespace {
constexpr u32 kSizes = 129;                                               // the ring has a part for each size of 0 .. 128 bytes
constexpr u32 kHeapBytes = 1;                                             // blocks from this size on come from the heap
constexpr u32 kStorageBytes = 10'000'000;
using FreeRing = BlockRing<kSizes>;
AT(FreeRing, first, 0x200000); AT(FreeRing, last, 0x200204); AT(FreeRing, count, 0x200408); AT(FreeRing, most, 0x20040C);

struct GameAllocator {
    u32 table;
    FreeRing free;
    u8 storage[kStorageBytes];                                            // new blocks are cut off here
    u32 used;
    Lock lock;
};
AT(GameAllocator, free, 0x4); AT(GameAllocator, storage, 0x200414); AT(GameAllocator, used, 0x200414 + kStorageBytes); AT(GameAllocator, lock, 0x200418 + kStorageBytes);
static_assert(sizeof(GameAllocator) == 12'098'228);

Ref<GameAllocator>& allocatorPlace() { return owners::slot<Ref<GameAllocator>>(owners::storageClientPlace()); }
u32& poolIsGone() { return global<u32>(::game::exe::var::shared::poolIsGone); }          // set for good when this pool or that of the strings ends

// BD11F0
void* take(GameAllocator* self, u32 bytes) {
    if (bytes >= kHeapBytes) return call<void*>(::game::exe::fn::shared::malloc, 0, {bytes});
    Guard guard(&self->lock);
    if (!self->free.isEmpty(bytes)) return self->free.take(bytes);
    void* block = self->storage + self->used;
    self->used += (bytes + 3) & ~3u;                                      // sic: nobody looks whether the storage is used up
    return block;
}

// BD13A0
void putSmall(FreeRing* ring, Ref<void>* block, u32 bytes) { ring->put(block->get(), bytes); }

// BD1620
void put(GameAllocator* self, void* block, u32 bytes) {
    if (bytes >= kHeapBytes) {
        call(::game::exe::fn::shared::free, 0, {block});
    } else if (!poolIsGone()) {
        Guard guard(&self->lock);
        self->free.put(block, bytes);
    }
}

// BD1570
GameAllocator* construct(GameAllocator* self) {
    self->table = ::game::exe::var::rdata::rdata_D68204;
    self->free.clear();
    call(global<u32>(::game::exe::var::scene::startLock), 0, {&self->lock});
    self->lock.depth = 0;
    self->used = 0;
    return self;
}

// BD15D0
void destroy(GameAllocator* self) {
    self->table = ::game::exe::var::rdata::rdata_D68204;
    poolIsGone() = 1;
    while (self->lock.depth > 0) leave(self->lock);
    call(global<u32>(::game::exe::var::scene::endLock), 0, {&self->lock});
    allocatorPlace().address = 0;
    self->table = ::game::exe::vtable::NoTable;
}

// BD1680
// the one allocator, made when first asked for
GameAllocator* getAllocator() {
    Ref<GameAllocator>& place = allocatorPlace();
    if (place) return place.get();
    Guard guard(singletons().lock.get());
    if (!place) {                                                         // another thread may have been faster
        void* memory = allocate(sizeof(GameAllocator));
        setRef(place, memory ? construct(static_cast<GameAllocator*>(memory)) : nullptr);
        call(::game::exe::fn::scene::endSingleton, &singletons(), {place});
    }
    return place.get();
}

// BD1780, BD17A0
// what the scripts call
void* allocateForScripts(u32 bytes) { return take(getAllocator(), bytes); }
void releaseOfScripts(void* block, u32 bytes) { put(getAllocator(), block, bytes); }

extern "C" const x32::Fn k3a_00BD11F0 = GAME_MEMBER(take); extern "C" void k3_00BD11F0(x32::Cpu& c) { k3a_00BD11F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD13A0 = GAME_MEMBER(putSmall); extern "C" void k3_00BD13A0(x32::Cpu& c) { k3a_00BD13A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1570 = GAME_MEMBER(construct); extern "C" void k3_00BD1570(x32::Cpu& c) { k3a_00BD1570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1620 = GAME_MEMBER(put); extern "C" void k3_00BD1620(x32::Cpu& c) { k3a_00BD1620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1680 = GAME_STDCALL(getAllocator); extern "C" void k3_00BD1680(x32::Cpu& c) { k3a_00BD1680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1780 = GAME_CDECL(allocateForScripts); extern "C" void k3_00BD1780(x32::Cpu& c) { k3a_00BD1780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD17A0 = GAME_CDECL(releaseOfScripts); extern "C" void k3_00BD17A0(x32::Cpu& c) { k3a_00BD17A0(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_GameAllocator_AllocateBlock), "shared_game_allocator", "take", k3a_00BD11F0},
    {EXE_ROW(fn::other::BSP_GameAllocator_PushFreeBlock), "shared_game_allocator", "putSmall", k3a_00BD13A0},
    {EXE_ROW(fn::other::BSP_GameAllocator_Construct), "shared_game_allocator", "construct", k3a_00BD1570},
    {EXE_ROW(fn::mixed::GameAllocator_Destroy), "shared_game_allocator", "destroy", GAME_MEMBER(destroy)},
    {EXE_ROW(fn::other::BSP_GameAllocator_ReturnBlock), "shared_game_allocator", "put", k3a_00BD1620},
    {EXE_ROW(fn::app::BSP_GameAllocator_GetSingleton), "shared_game_allocator", "getAllocator", k3a_00BD1680},
    {EXE_ROW(fn::other::BSP_GameAllocator_Allocate), "shared_game_allocator", "allocateForScripts", k3a_00BD1780},
    {EXE_ROW(fn::other::BSP_GameAllocator_Release), "shared_game_allocator", "releaseOfScripts", k3a_00BD17A0},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::shared_game_allocator
