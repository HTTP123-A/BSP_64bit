// pools.h - memory pools of widgets
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::text_curve_layout {

// ---- memory pools of widgets: blocks of Count places; a place ends with the number of its block
template <uint32_t PlaceSize, uint32_t Count> struct PoolBlock {
    uint8_t places[Count][PlaceSize];
    uint16_t freePlaces[Count];                             // stack of free places
    uint16_t freeCount;
    uint16_t unused;
    uint32_t& blockOf(uint32_t place) { return *reinterpret_cast<uint32_t*>(places[place] + PlaceSize - 4); }
};
using SectionBlock = PoolBlock<0x130, 8>;
using LineBlock = PoolBlock<0x108, 32>;
using CurveBlock = PoolBlock<0x144, 64>;
using LayerBlock = PoolBlock<0x128, 32>;
using GroupBlock = PoolBlock<0xF0, 32>;
using ScrollbarBlock = PoolBlock<0x100, 16>;
static_assert(offsetof(SectionBlock, freeCount) == 0x990 && offsetof(LineBlock, freeCount) == 0x2140 && offsetof(CurveBlock, freeCount) == 0x5180);
static_assert(offsetof(LayerBlock, freeCount) == 0x2540 && offsetof(GroupBlock, freeCount) == 0x1E40 && offsetof(ScrollbarBlock, freeCount) == 0x1020);
static_assert(sizeof(SectionBlock) == 0x994 && sizeof(LayerBlock) == 0x2544);

constexpr uint32_t kNoBlock = 0xFFFFFFFF;

template <class Block> struct Pool {
    uint32_t vtable;
    Ptr32<Pool> previous, next;                             // list of all pools
    uint8_t lock[0x18];                                     // +0C: CRITICAL_SECTION
    int32_t lockDepth;                                      // +24
    Ptr32<Ptr32<Block>> blocks;                             // +28
    uint32_t count, capacity;
    uint32_t firstFree;                                     // +34: first block with a free place

    // element i of the list, by address: the game tests it for 0 (only without memory)
    static Ptr32<Block>* entry(const Ptr32<Block>* list, uint32_t i) { return ptr<Ptr32<Block>>(addressOf(list) + i * 4); }
};
static_assert(sizeof(Pool<LineBlock>) == 0x38 && offsetof(Pool<LineBlock>, lockDepth) == 0x24 && offsetof(Pool<LineBlock>, firstFree) == 0x34);

template <class Block> inline Block* initBlock(Block* block, uint32_t number) {
    constexpr uint32_t places = sizeof(block->freePlaces) / sizeof(uint16_t);
    block->freeCount = static_cast<uint16_t>(places);
    for (uint32_t i = 0; i < places; ++i) {
        block->freePlaces[i] = static_cast<uint16_t>(places - 1 - i);
        block->blockOf(i) = number;
    }
    return block;
}

// gives the pool a longer list of blocks
template <class Block> inline void growPool(Pool<Block>* pool, uint32_t capacity) {
    pool->capacity = capacity;
    Ptr32<Block>* const grown = static_cast<Ptr32<Block>*>(newArray(capacity * 4));
    for (uint32_t i = 0; i < pool->count; ++i) {
        Ptr32<Block>* const to = pool->entry(grown, i);
        if (to != nullptr) *to = pool->blocks[i];
    }
    if (pool->blocks != nullptr) freeArray(static_cast<Ptr32<Block>*>(pool->blocks));
    pool->blocks = grown;
}

// remembers the first block from 'from' on that has a free place
template <class Block> inline void findFreeBlock(Pool<Block>* pool, uint32_t from) {
    pool->firstFree = kNoBlock;
    for (uint32_t i = from; i < pool->count; ++i) {
        if (pool->blocks[i]->freeCount != 0) {
            pool->firstFree = i;
            return;
        }
    }
}

// takes a free place, with a new block when all are full
template <uint32_t InitBlock, class Block> inline void* takePlace(Pool<Block>* pool) {
    enterLock(pool->lock);
    pool->lockDepth += 1;
    if (pool->firstFree == kNoBlock) {
        pool->firstFree = pool->count;
        Block* added = static_cast<Block*>(newMemory(sizeof(Block)));
        if (added != nullptr) added = thiscall<Block*, InitBlock>(added, pool->firstFree);
        if (pool->count == pool->capacity) growPool(pool, pool->capacity * 2 + 2);
        Ptr32<Block>* const end = pool->entry(pool->blocks, pool->count);
        if (end != nullptr) *end = added;
        pool->count += 1;
    }
    Block* const block = pool->blocks[pool->firstFree];
    block->freeCount -= 1;
    void* const place = block->places[block->freePlaces[block->freeCount]];
    if (block->freeCount == 0) findFreeBlock(pool, pool->firstFree + 1);
    pool->lockDepth -= 1;
    leaveLock(pool->lock);
    return place;
}

// a new block of 8 free sections
inline SectionBlock* __fastcall initSectionBlock(SectionBlock* self, int /*edx*/, uint32_t number) { return initBlock(self, number); }

// a new block of 32 free lines
inline LineBlock* __fastcall initLineBlock(LineBlock* self, int /*edx*/, uint32_t number) { return initBlock(self, number); }

// a new block of 32 free places of 128h bytes (layers, from their size)
inline LayerBlock* __fastcall initLayerBlock(LayerBlock* self, int /*edx*/, uint32_t number) { return initBlock(self, number); }

// a new block of 32 free groups
inline GroupBlock* __fastcall initGroupBlock(GroupBlock* self, int /*edx*/, uint32_t number) { return initBlock(self, number); }

// a new block of 16 free scroll bars
inline ScrollbarBlock* __fastcall initScrollbarBlock(ScrollbarBlock* self, int /*edx*/, uint32_t number) { return initBlock(self, number); }

// memory for one section
inline void* __fastcall allocateSection(Pool<SectionBlock>* self, int /*edx*/) { return takePlace<game::kAllocateSection>(self); }

// memory for one object of 128h bytes (a layer)
inline void* __fastcall allocateLayer(Pool<LayerBlock>* self, int /*edx*/) { return takePlace<game::kAllocateLayer>(self); }

// gives the place of a line back
inline void __fastcall freeLine(Pool<LineBlock>* self, int /*edx*/, GuiLine* line) {
    enterLock(self->lock);
    self->lockDepth += 1;
    const uint32_t number = line->poolBlock;
    LineBlock* const block = self->blocks[number];
    const int32_t place = static_cast<int32_t>(addressOf(line) - addressOf(block)) / static_cast<int32_t>(sizeof(GuiLine));
    block->freePlaces[block->freeCount] = static_cast<uint16_t>(place);
    block->freeCount += 1;
    if (number < self->firstFree) self->firstFree = number;
    self->lockDepth -= 1;
    leaveLock(self->lock);
}

// gives back the blocks nobody uses; the last block takes the place of a lost one
inline void __fastcall trimCurvePool(Pool<CurveBlock>* self, int /*edx*/) {
    for (uint32_t i = 0; i < self->count;) {
        CurveBlock* const block = self->blocks[i];
        if (block->freeCount != 64) {
            ++i;
            continue;
        }
        freeMemory(block);
        self->blocks[i] = self->blocks[self->count - 1];
        self->count -= 1;
        if (i < self->count) {
            CurveBlock* const moved = self->blocks[i];
            for (uint32_t place = 0; place < 64; ++place) moved->blockOf(place) = i;
        }
    }
    findFreeBlock(self, 0);
}

// enters the pool in the list of all pools, room for 32 blocks
inline Pool<SectionBlock>* __fastcall constructSectionPool(Pool<SectionBlock>* self, int /*edx*/) {
    Ptr32<Pool<SectionBlock>>& listHead = global<Ptr32<Pool<SectionBlock>>>(game::kLastPool);
    self->vtable = game::kPoolBaseVtable;
    self->previous = nullptr;
    self->next = listHead;
    if (listHead != nullptr) listHead->previous = self;
    listHead = self;
    self->vtable = game::kGuiSectionPoolVtable;
    initializeLock(self->lock);
    self->lockDepth = 0;
    self->blocks = nullptr;
    self->count = 0;
    self->capacity = 0;
    self->firstFree = kNoBlock;
    growPool(self, 32);
    return self;
}

// frees all blocks and the lock, leaves the list of all pools
inline void __fastcall destroyScrollbarPool(Pool<ScrollbarBlock>* self, int /*edx*/) {
    self->vtable = game::kGuiScrollbarPoolVtable;
    for (uint32_t i = 0; i < self->count; ++i) freeMemory(static_cast<ScrollbarBlock*>(self->blocks[i]));
    if (self->blocks != nullptr) freeArray(static_cast<Ptr32<ScrollbarBlock>*>(self->blocks));
    while (self->lockDepth > 0) {
        self->lockDepth -= 1;
        leaveLock(self->lock);
    }
    deleteLock(self->lock);
    self->vtable = game::kPoolBaseVtable;
    if (self->previous != nullptr) self->previous->next = self->next;
    else global<Ptr32<Pool<ScrollbarBlock>>>(game::kLastPool) = self->next;
    if (self->next != nullptr) self->next->previous = self->previous;
}

}  // namespace gui::text_curve_layout
