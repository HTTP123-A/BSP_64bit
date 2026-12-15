// slot_pool.h - the memory of models and meshes: chunks of 32 places, each with a list of its free ones.
#pragma once
#include "mesh_types.h"

namespace anim {

constexpr int32_t kNoChunk = -1;

template <class Object> struct SlotChunk {
    Object slots[32];
    uint16_t freeSlots[32];   // the first freeCount are the numbers of free slots
    uint16_t freeCount, unknown;
};
template <class Object> struct SlotPool {
    uint8_t unknown00[0xC];
    CountedSection lock;
    Ptr32<Ptr32<SlotChunk<Object>>> chunks;
    uint32_t chunkCount, chunkCapacity;
    int32_t freeChunk;        // the first chunk with a free slot
};

template <class Object> inline void addChunk(SlotPool<Object>* pool, SlotChunk<Object>* chunk) {
    if (pool->chunkCount == pool->chunkCapacity) {
        pool->chunkCapacity = pool->chunkCapacity * 2 + 2;
        auto* const grown = static_cast<Ptr32<SlotChunk<Object>>*>(operatorNew(pool->chunkCapacity * 4));
        for (uint32_t i = 0; i < pool->chunkCount; ++i) grown[i] = pool->chunks[i];
        if (pool->chunks) freeArray(pool->chunks);
        pool->chunks = grown;
    }
    pool->chunks[pool->chunkCount] = chunk;
    ++pool->chunkCount;
}

// a free slot; a new chunk when every chunk is full, made by construct(memory, its number). No memory = nullptr
template <class Object, class Construct> inline Object* takeSlot(SlotPool<Object>* pool, Construct construct) {
    pool->lock.enter();
    if (pool->freeChunk == kNoChunk) {
        void* const memory = operatorNewItem(sizeof(SlotChunk<Object>));
        if (memory == nullptr) {
            pool->lock.leave();
            return nullptr;
        }
        const uint32_t number = pool->chunkCount;
        addChunk(pool, static_cast<SlotChunk<Object>*>(construct(memory, number)));
        pool->freeChunk = static_cast<int32_t>(number);
    }
    SlotChunk<Object>* const chunk = pool->chunks[pool->freeChunk];
    const uint16_t left = --chunk->freeCount;
    Object* const slot = &chunk->slots[chunk->freeSlots[left]];
    if (left == 0) {
        uint32_t next = static_cast<uint32_t>(pool->freeChunk) + 1;
        while (next < pool->chunkCount && pool->chunks[next]->freeCount == 0) ++next;
        pool->freeChunk = next < pool->chunkCount ? static_cast<int32_t>(next) : kNoChunk;
    }
    pool->lock.leave();
    return slot;
}

template <class Object> inline void giveSlotBack(SlotPool<Object>* pool, Object* slot) {
    pool->lock.enter();
    const uint32_t index = slot->poolChunk;
    SlotChunk<Object>* const chunk = pool->chunks[index];
    const int32_t number = static_cast<int32_t>(addressOf(slot) - addressOf(chunk)) / static_cast<int32_t>(sizeof(Object));
    chunk->freeSlots[chunk->freeCount] = static_cast<uint16_t>(number);
    ++chunk->freeCount;
    if (index < static_cast<uint32_t>(pool->freeChunk)) pool->freeChunk = static_cast<int32_t>(index);
    pool->lock.leave();
}

}  // namespace anim
