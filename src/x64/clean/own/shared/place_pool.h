#pragma once
#include "own/shared/handles.h"
#include <mutex>

namespace game {
// Both pools have 128 places per block. Only the bridge touches the game heap.
struct PoolBridge {
    const char* name;
    void* (*makeSlab)();
    void (*numberSlab)(void*, std::uint32_t);
    std::uint32_t (*blockNumberOf)(const void*);
};
class PlacePool {
    const PoolBridge source_;
public:
    explicit PlacePool(PoolBridge source) : source_(source) {}
    static constexpr std::uint32_t kPlaces = 128, kPlaceBytes = 16, kSlabBytes = 2308, kNone = 0xFFFFFFFFu, kFirstRoom = 32;
    struct Slab {                                                         // one block of the exe's pool
        void* places = nullptr;                                           // 128 places of 16 bytes in the game's heap
        std::uint32_t serial = 0;                                         // never used twice: a handle finds its block again after another one was let go
        std::uint16_t freeCount = 0;                                      // the exe's free stack: the last place given back goes out first
        std::uint16_t freeStack[kPlaces] = {};
        std::uint32_t life[kPlaces] = {};                                 // generation of each place: odd = in use, even = free (a place that was never taken: 0)
        bool changed = false;                                             // the count of the stack changed since the twin judge took the block in: it writes back what changed, as the exe's rows do
        std::uint16_t dirtyFrom = kPlaces, dirtyTo = 0;                   // the words of the stack that were written (a give writes one; a take reads only; a new block, all)
    };

    void* take(game::Handle* made = nullptr);                             // a place; null: the game's heap has no block for it
    bool give(void* place);                                               // false: it lies in no block of the pool or is free already (nothing happens, and the first of these are logged)
    void* resolve(game::Handle handle);                                   // the place of a handle that is still its own life, else null
    game::Handle handleOf(const void* place);                             // of a place in use, else none

    // The book itself, for the twin marshaller (effects/curve_pool_twin.cpp) and the tests; the pool's own methods keep these true.
    std::mutex lock;                                                      // the exe's guest critical section, now owner memory
    game::OwnedVector<Slab> slabs;
    std::int32_t room = static_cast<std::int32_t>(kFirstRoom);            // the game's room for its list of blocks (its capacity word): grows to twice plus two
    std::uint32_t firstWithSpace = kNone;                                 // no block before this one has a free place
    std::uint32_t nextSerial = 1;
    std::uint32_t refused = 0;                                            // gives that were refused (a count; the first few are logged)
    bool listChanged = false, firstChanged = false;                       // the list of blocks / the first block with space changed since the twin judge took the pool in (it writes back what the owner changed: code of the exe that
                                                                          // ran on the shell meanwhile, as a nested call of a text of the exe does in the judge, keeps its writes)

private:
    void findSpace(std::uint32_t from);
};

template<class Owner>
struct PoolOwner {
    static Owner& get() {
        static const bool registered = [] {
            std::lock_guard<std::mutex> guard(ownerSetsMutex());
            ownerSets().push_back(&instance);
            ownerResetters().push_back([](void*) { forget(); });
            return true;
        }();
        (void)registered;
        std::lock_guard<std::mutex> guard(lock);
        if (!instance) instance = new (ownerAllocate(sizeof(Owner))) Owner();
        return *instance;
    }
    static bool made() { return instance != nullptr; }
    static void forget() {
        std::lock_guard<std::mutex> guard(lock);
        if (!instance) return;
        instance->~Owner();
        ownerRelease(instance);
        instance = nullptr;
    }
private:
    inline static Owner* instance = nullptr;
    inline static std::mutex lock;
};
}  // namespace game
