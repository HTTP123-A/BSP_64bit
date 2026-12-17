// memory.cpp - the pool of small blocks. Every string of the game takes its memory here, some 10,000 times a second.
#include "memory.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_calls.h"
#include "../exe/addresses.h"

namespace game {
using namespace calls;

void* allocate(u32 bytes) { return call<void*>(::game::exe::fn::crt::newMemory, 0, {bytes}); }
void release(void* block) { if (block) call(::game::exe::fn::crt::free, 0, {block}); }   // BF6989 = jmp BF65AC = jmp free BF9DC8: the entry the game's own code calls

void enter(Lock& lock) {
    call(global<u32>(::game::exe::var::imports::enterCriticalSection), 0, {&lock});
    ++lock.depth;
}
void leave(Lock& lock) {
    --lock.depth;
    call(global<u32>(::game::exe::var::imports::leaveCriticalSection), 0, {&lock});
}
Singletons& singletons() {
    if (auto* made = global<Ref<Singletons>>(::game::exe::var::shared::singletons).get()) return *made;
    call(::game::exe::fn::shared::getSingletons, 0);
    return *global<Ref<Singletons>>(::game::exe::var::shared::singletons).get();
}

namespace {
constexpr u32 kSizes = 150;                                               // blocks of 150 bytes and more come from the heap
constexpr u32 kPlaces = 0x80000, kPlaceMask = kPlaces - 1;

// The free blocks of all sizes share one ring of places. A size owns the places first .. last; when its part grows into the next one, that part moves
// up by one place (its first block goes to its end), and so on.
struct FreeRing {
    Ref<void> places[kPlaces];
    u32 first[kSizes], last[kSizes];                                      // last + 1 == first: none free
    s32 count, most;

    static u32 after(u32 place) { return (place + 1) & kPlaceMask; }
    bool isEmpty(u32 size) const { return after(last[size]) == first[size]; }
    void* take(u32 size) {
        --count;
        void* block = places[last[size]].get();
        last[size] = (last[size] - 1) & kPlaceMask;
        return block;
    }
    void put(void* block, u32 size) {
        u32 carried = addressOf(block), part = size;
        last[part] = after(last[part]);
        for (u32 next = (size + 1) % kSizes; next != size && last[part] == first[next]; next = (next + 1) % kSizes) {
            if (!isEmpty(next)) std::swap(carried, places[first[next]].address);
            first[next] = after(first[next]);
            last[next] = after(last[next]);
            part = next;
        }
        places[last[part]].address = carried;
        most = std::max(most, ++count);
    }
    void clear() {
        for (u32 size = 0; size < kSizes; ++size) {
            first[size] = size * (kPlaces / kSizes);
            last[size] = (first[size] - 1) & (size == 0 ? kPlaceMask : ~0u);
        }
        count = most = 0;
    }
};
AT(FreeRing, first, 0x200000); AT(FreeRing, last, 0x200258); AT(FreeRing, count, 0x2004B0);

struct Pool {
    u32 table, unknown04;
    u8 storage[0x6ACFC0];                                                 // new blocks are cut off here
    u32 used;
    FreeRing free;
    Lock lock;
};
AT(Pool, used, 0x6ACFC8); AT(Pool, free, 0x6ACFCC); AT(Pool, lock, 0x8AD484);
static_assert(sizeof(Pool) == 0x8AD4A0);

void* heapBlock(u32 bytes) { return call<void*>(::game::exe::fn::shared::malloc, 0, {bytes}); }
Pool* construct(Pool* pool) {
    pool->table = ::game::exe::vtable::SharedPool;
    pool->free.clear();
    call(global<u32>(::game::exe::var::scene::startLock), 0, {&pool->lock});
    pool->lock.depth = 0;
    pool->used = 0;
    return pool;
}
Pool* getPool() {
    Ref<Pool>& pool = global<Ref<Pool>>(::game::exe::var::shared::pool);
    if (pool) return pool.get();
    Guard guard(singletons().lock.get());
    if (!pool) {                                                          // another thread may have been faster
        if (void* memory = allocate(sizeof(Pool))) setRef(pool, construct(static_cast<Pool*>(memory)));
        call(::game::exe::fn::scene::endSingleton, &singletons(), {pool});
    }
    return pool.get();
}
void* take(Pool* pool, u32 bytes, u32) {
    if (bytes >= kSizes) return heapBlock(bytes);
    Guard guard(&pool->lock);
    if (!pool->free.isEmpty(bytes)) return pool->free.take(bytes);
    if (pool->used + bytes > sizeof pool->storage) return heapBlock(bytes);   // the game wrote past its 7 MB here. The block joins the ring later
    void* block = pool->storage + pool->used;
    pool->used += bytes;
    return block;
}
void put(Pool* pool, void* block, u32 bytes, u32) {
    if (bytes >= kSizes) call(::game::exe::fn::shared::free, 0, {block});
    else if (!global<u8>(::game::exe::var::shared::poolIsGone)) {                                  // strings of static objects die after the pool
        Guard guard(&pool->lock);
        pool->free.put(block, bytes);
    }
}
void putSmall(FreeRing* ring, Ref<void>* block, u32 bytes) { ring->put(block->get(), bytes); }
FreeRing* constructRing(FreeRing* ring) {
    ring->clear();
    return ring;
}
void destroy(Pool* pool) {
    pool->table = ::game::exe::vtable::SharedPool;
    global<u32>(::game::exe::var::shared::poolIsGone) = 1;
    while (pool->lock.depth > 0) leave(pool->lock);
    call(global<u32>(::game::exe::var::scene::endLock), 0, {&pool->lock});
    global<u32>(::game::exe::var::shared::pool) = 0;
    pool->table = ::game::exe::vtable::NoTable;
}
Pool* deleteObject(Pool* pool, u32 flags) {
    destroy(pool);
    if (flags & 1) call(::game::exe::fn::shared::free, 0, {pool});
    return pool;
}
Lock* createLock() {
    auto* lock = static_cast<Lock*>(allocate(sizeof(Lock)));
    if (!lock) return nullptr;
    call(global<u32>(::game::exe::var::scene::startLock), 0, {lock});
    lock->depth = 0;
    return lock;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_SizedStoragePool_GetSingleton), "shared_memory", "getPool", GAME_STDCALL(getPool)},
    {EXE_ROW(fn::other::BSP_SizedStoragePool_AllocateBlock), "shared_memory", "take", GAME_MEMBER(take)},
    {EXE_ROW(fn::other::BSP_SizedStoragePool_ReturnBlock), "shared_memory", "put", GAME_MEMBER(put)},
    {EXE_ROW(fn::shared_memory::putSmall), "shared_memory", "putSmall", GAME_MEMBER(putSmall)},
    {EXE_ROW(fn::shared_memory::constructRing), "shared_memory", "constructRing", GAME_MEMBER(constructRing)},
    {EXE_ROW(fn::other::BSP_NativeStringPool_Construct), "shared_memory", "construct", GAME_MEMBER(construct)},
    {EXE_ROW(fn::other::BSP_NativeStringPool_Destroy), "shared_memory", "destroy", GAME_MEMBER(destroy)},
    {EXE_ROW(fn::shared_memory::deleteObject), "shared_memory", "deleteObject", GAME_MEMBER(deleteObject)},
    {EXE_ROW(fn::effects::newLock), "shared_memory", "createLock", GAME_STDCALL(createLock)},
};
extern "C" const x32::Fn k3a_00BD1120 = GAME_MEMBER(take); extern "C" void k3_00BD1120(x32::Cpu& c) { k3a_00BD1120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1510 = GAME_MEMBER(put); extern "C" void k3_00BD1510(x32::Cpu& c) { k3a_00BD1510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1860 = GAME_STDCALL(createLock); extern "C" void k3_00BD1860(x32::Cpu& c) { k3a_00BD1860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace

void* poolAllocate(u32 bytes) { return take(getPool(), bytes, 1); }
void poolRelease(void* block, u32 bytes) { if (block) put(getPool(), block, bytes, 1); }
}  // namespace game
