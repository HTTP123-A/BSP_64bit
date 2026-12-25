// block_ring.h - the free blocks of a pool, by size: one ring of places for all sizes (the pool of the strings and the allocator of the scripts have one each).
#pragma once
#include "game.h"

namespace game {
// A size owns the places first .. last; when its part grows into the next one, that part moves up by one place (its first block goes to its end), and so on.
template <u32 SIZES> struct BlockRing {
    static constexpr u32 kPlaces = 0x80000, kPlaceMask = kPlaces - 1;

    Ref<void> places[kPlaces];
    u32 first[SIZES], last[SIZES];                                        // last + 1 == first: none free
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
        for (u32 next = (size + 1) % SIZES; next != size && last[part] == first[next]; next = (next + 1) % SIZES) {
            if (!isEmpty(next)) std::swap(carried, places[first[next]].address);
            first[next] = after(first[next]);
            last[next] = after(last[next]);
            part = next;
        }
        places[last[part]].address = carried;
        most = std::max(most, ++count);
    }
    void clear() {
        for (u32 size = 0; size < SIZES; ++size) {
            first[size] = size * (kPlaces / SIZES);
            last[size] = (first[size] - 1) & (size == 0 ? kPlaceMask : ~0u);
        }
        count = most = 0;
    }
};
}  // namespace game
