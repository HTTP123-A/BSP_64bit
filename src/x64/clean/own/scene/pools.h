// pools.h - the game's pools for scene objects: blocks of COUNT places, each place = the object and the number of its block.
#pragma once
#include "../shared/memory.h"
#include "../shared/containers.h"

namespace game {
template <u32 BYTES, u32 COUNT> struct PoolBlock {
    struct Place { u8 object[BYTES]; u32 block; };
    Place places[COUNT];
    u16 freePlaces[COUNT];                                                // a pile: the last one given back goes out first
    u16 freeCount;

    void start(u32 number) {                                              // place 0 goes out first
        freeCount = COUNT;
        for (u32 i = 0; i < COUNT; ++i) { freePlaces[i] = static_cast<u16>(COUNT - 1 - i); places[i].block = number; }
    }
};
struct PoolHead { u32 table; Ref<PoolHead> newer, older; };               // all pools of the game hang in one list
template <class BLOCK> struct Pool : PoolHead {
    static constexpr u32 kNone = 0xFFFFFFFF;
    Lock lock;
    Array<Ref<BLOCK>> blocks;
    u32 firstWithSpace;                                                   // no block before this one has a free place

    static BLOCK* makeBlock() { return static_cast<BLOCK*>(allocate(sizeof(BLOCK))); }
    void* take() {
        const Guard guard(&lock);
        if (firstWithSpace == kNone) {
            auto* block = makeBlock();
            block->start(static_cast<u32>(blocks.count));
            if (blocks.count == blocks.capacity) blocks.reserve(2 * blocks.capacity + 2);
            firstWithSpace = static_cast<u32>(blocks.count);
            Ref<BLOCK> place;
            setRef(place, block);
            blocks.append(place);
        }
        BLOCK& block = *blocks[static_cast<s32>(firstWithSpace)].get();
        void* object = &block.places[block.freePlaces[--block.freeCount]];
        if (block.freeCount == 0) findSpace(firstWithSpace + 1);
        return object;
    }
    void give(void* object) {
        const Guard guard(&lock);
        auto* place = static_cast<typename std::remove_extent_t<decltype(BLOCK::places)>*>(object);
        BLOCK& block = *blocks[static_cast<s32>(place->block)].get();
        const s32 bytes = static_cast<s32>(addressOf(place) - addressOf(block.places));   // the game divides the bytes (signed, AF60B0), no pointer difference
        constexpr u32 size = sizeof(*place);                              // DIFFS1219: a size that is a power of two is a bare shift (924449 `sar ecx,4`): rounds down, not to 0
        block.freePlaces[block.freeCount++] = static_cast<u16>(std::has_single_bit(size) ? bytes >> std::countr_zero(size) : bytes / static_cast<s32>(size));
        firstWithSpace = std::min(firstWithSpace, place->block);
    }
    void trim() {                                                         // blocks that are all free go back to the heap
        constexpr u32 all = std::extent_v<decltype(BLOCK::places)>;
        for (s32 i = 0; i < blocks.count;) {
            if (blocks[i]->freeCount != all) { ++i; continue; }
            release(blocks[i].get());
            blocks.removeUnordered(i);
            if (i < blocks.count) for (auto& place : blocks[i]->places) place.block = static_cast<u32>(i);
        }
        findSpace(0);
    }
private:
    void findSpace(u32 from) {
        firstWithSpace = kNone;
        for (u32 i = from; i < static_cast<u32>(blocks.count); ++i)
            if (blocks[static_cast<s32>(i)]->freeCount != 0) { firstWithSpace = i; return; }
    }
};
using PoolOfFour = Pool<PoolBlock<4, 4>>;
static_assert(offsetof(PoolOfFour, firstWithSpace) == 0x34);
}  // namespace game
