// library_objects.h - deleting objects, one-of-a-kind objects and pools of equal objects: again one body for what the exe holds in many copies.
#pragma once
#include "../shared/owners.h"
#include "containers.h"
#include "game_calls.h"
#include "../exe/addresses.h"
#include "../planes/pilot_turn.h"

namespace game::library {
// ---- "delete object": function 0 of most tables. flags 1 = free the memory, too
template <u32 DESTROY> void* deleteObject(void* object, u8 flags) {
    call(DESTROY, object);
    if (flags & 1) release(object);
    return object;
}
// the same for a pointer to a later base class of the object
template <int BEHIND, u32 DESTROY> void* deleteFromBase(u8* base, u8 flags) { return deleteObject<DESTROY>(base - BEHIND, flags); }
template <u32 PLACE> void* deleteSingleton(u32* object, u8 flags) {       // PLACE = the global that held it
    global<u32>(PLACE) = 0;
    *object = ::game::exe::vtable::NoTable;
    if (flags & 1) release(object);
    return object;
}

// ---- one-of-a-kind objects, made when first asked for
inline void registerSingleton(u32 object) { call(::game::exe::fn::scene::endSingleton, &singletons(), {object}); }
template <u32 PLACE, u32 BYTES, u32 CONSTRUCT> u32 getSingleton() {
    if constexpr (PLACE == owners::planeTuningPlace()) if (ceilings::turn.settings) return ceilings::turn.settings;   // a pilot at work: the heights of his plane's class
    u32& place = global<u32>(PLACE);
    if (place == 0) {
        Guard guard(singletons().lock.get());
        if (place == 0) {                                                 // another thread may have been faster
            void* memory = allocate(BYTES);
            place = memory ? call(CONSTRUCT, memory) : 0;
            registerSingleton(place);
        }
    }
    return place;
}
// an object that is nothing but two tables: its own and the one of its second base
template <u32 PLACE, u32 BYTES, u32 TABLE, u32 SECOND_TABLE> u32 getStateless() {
    u32& place = global<u32>(PLACE);
    if (place == 0) {
        Guard guard(singletons().lock.get());
        if (place == 0) {
            auto* object = static_cast<u32*>(allocate(BYTES));
            if (object) {
                object[0] = TABLE;
                object[1] = SECOND_TABLE;
            }
            place = addressOf(object);
            registerSingleton(place ? place + 4 : 0);
        }
    }
    return place;
}
template <u32 TABLE, u32 PLACE> u32* constructSingleton(u32* object) {
    *object = TABLE;
    Guard guard(singletons().lock.get());
    global<u32>(PLACE) = addressOf(object);
    registerSingleton(addressOf(object));
    return object;
}
template <u32 TABLE, u32 PLACE> void destroySingleton(u32* object) {
    *object = TABLE;
    {
        Guard guard(singletons().lock.get());
        call(::game::exe::fn::shared::forgetSingleton, &singletons(), {global<u32>(PLACE)});
        global<u32>(PLACE) = 0;
    }
    *object = ::game::exe::vtable::NoTable;
}

// ---- pools of equal objects, in blocks. A block: the objects (each ends with the number of its block), then a stack of free places and its height
struct ObjectPool {
    u32 table;
    Ref<ObjectPool> previous, next;                                       // all pools of the game, for trimming
    Lock lock;
    Array<Ref<u8>> blocks;
    u32 firstFree;                                                        // block with a free place, or kNone
};
AT(ObjectPool, lock, 0x0C); AT(ObjectPool, blocks, 0x28); AT(ObjectPool, firstFree, 0x34);
constexpr u32 kNone = ~0u;
template <int HEIGHT> u16& freeCount(u8* block) { return *reinterpret_cast<u16*>(block + HEIGHT); }

template <u32 TABLE, s32 CAPACITY> ObjectPool* constructPool(ObjectPool* pool) {
    auto& newest = owners::newestPoolPlace<Ref<ObjectPool>>();
    pool->previous.address = 0;
    pool->next = newest;
    if (newest) setRef(newest->previous, pool);
    setRef(newest, pool);
    pool->table = TABLE;
    call(global<u32>(::game::exe::var::scene::startLock), 0, {&pool->lock});
    pool->lock.depth = 0;
    pool->blocks = {};
    pool->firstFree = kNone;
    pool->blocks.reserve(CAPACITY);
    return pool;
}
template <u32 TABLE> void destroyPool(ObjectPool* pool) {
    pool->table = TABLE;
    for (Ref<u8> block : pool->blocks) release(block.get());
    release(pool->blocks.items.get());
    while (pool->lock.depth > 0) leave(pool->lock);
    call(global<u32>(::game::exe::var::scene::endLock), 0, {&pool->lock});
    pool->table = ::game::exe::var::scene::poolBase;
    (pool->previous ? pool->previous->next : owners::newestPoolPlace<Ref<ObjectPool>>()) = pool->next;
    if (pool->next) pool->next->previous = pool->previous;
}
template <int COUNT, int SIZE, int OWNER, int STACK, int HEIGHT> u8* constructBlock(u8* block, u32 number) {
    for (int i = 0; i < COUNT; ++i) {
        reinterpret_cast<u16*>(block + STACK)[i] = static_cast<u16>(COUNT - 1 - i);
        *reinterpret_cast<u32*>(block + i * SIZE + OWNER) = number;
    }
    freeCount<HEIGHT>(block) = COUNT;
    return block;
}
template <u32 BYTES, u32 CONSTRUCT, int SIZE, int STACK, int HEIGHT> u8* takeObject(ObjectPool* pool) {
    Guard guard(&pool->lock);
    if (pool->firstFree == kNone) {
        const u32 number = static_cast<u32>(pool->blocks.count);
        void* memory = allocate(BYTES);
        Ref<u8> block;
        setRef(block, memory ? call<u8*>(CONSTRUCT, memory, {number}) : nullptr);
        if (pool->blocks.count == pool->blocks.capacity) pool->blocks.reserve(2 * pool->blocks.capacity + 2);
        pool->blocks.append(block);
        pool->firstFree = number;
    }
    u8* block = pool->blocks[static_cast<s32>(pool->firstFree)].get();
    const u16 height = --freeCount<HEIGHT>(block);
    u8* object = block + SIZE * reinterpret_cast<u16*>(block + STACK)[height];
    if (height == 0) {
        u32 number = pool->firstFree + 1;
        while (number < static_cast<u32>(pool->blocks.count) && freeCount<HEIGHT>(pool->blocks[static_cast<s32>(number)].get()) == 0) ++number;
        pool->firstFree = number < static_cast<u32>(pool->blocks.count) ? number : kNone;
    }
    return object;
}
template <int SIZE, int OWNER, int STACK, int HEIGHT> void giveBack(ObjectPool* pool, u8* object) {
    Guard guard(&pool->lock);
    const u32 number = *reinterpret_cast<u32*>(object + OWNER);
    u8* block = pool->blocks[static_cast<s32>(number)].get();
    u16& height = freeCount<HEIGHT>(block);
    reinterpret_cast<u16*>(block + STACK)[height] = static_cast<u16>((object - block) / SIZE);
    ++height;
    pool->firstFree = std::min(pool->firstFree, number);
}
template <int COUNT, int SIZE, int OWNER, int HEIGHT> void freeEmptyBlocks(ObjectPool* pool) {
    Array<Ref<u8>>& blocks = pool->blocks;
    for (s32 i = 0; i < blocks.count;) {
        if (freeCount<HEIGHT>(blocks[i].get()) != COUNT) { ++i; continue; }
        release(blocks[i].get());
        blocks[i] = blocks[blocks.count - 1];                             // the last block takes the number
        if (--blocks.count > i)
            for (int k = 0; k < COUNT; ++k) *reinterpret_cast<s32*>(blocks[i].get() + k * SIZE + OWNER) = i;
    }
    pool->firstFree = kNone;
    for (s32 i = 0; i < blocks.count && pool->firstFree == kNone; ++i)
        if (freeCount<HEIGHT>(blocks[i].get()) != 0) pool->firstFree = static_cast<u32>(i);
}

// ---- objects made of strings
template <int FIRST, int SECOND> void destroyStrings(u8* object) {
    reinterpret_cast<String*>(object + SECOND)->destroy();
    reinterpret_cast<String*>(object + FIRST)->destroy();
}
}  // namespace game::library
