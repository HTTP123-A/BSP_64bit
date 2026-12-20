// PlacePool keeps the block list, free stacks and generations for both pools.
// Each bridge supplies low memory for the places.
#include "curve_pool.h"
#include "own/native64/marshal.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <new>

namespace game {
using game::Handle;
namespace {
constexpr std::uint32_t kSlotBits = 7;                                    // a handle's slot = the serial of the block, then the place in it (128 places)
constexpr std::uint32_t kMostLogged = 8;
std::uint32_t nextLife(std::uint32_t life) { return (life & 1u) ? life + 2u : life + 1u; }   // to an odd number that has not been this place's life before
std::uint32_t nextFree(std::uint32_t life) { return (life & 1u) ? life + 1u : life + 2u; }   // to an even one
}  // namespace

void* PlacePool::take(Handle* made) {
    game::OwnedVector<Slab> storage;   // Old storage is freed after unlocking.
    std::unique_lock<std::mutex> guard(lock);
    if (firstWithSpace == kNone) {                                        // 9242F0: no block with a free place: the game makes one, numbers it, then grows its list
        Slab fresh;
        // The game allocator can take its own locks. A concurrent give wins first use.
        guard.unlock();
        fresh.places = source_.makeSlab();
        guard.lock();
        if (!fresh.places) return nullptr;
        while (slabs.size() == slabs.capacity()) {
            const auto needed = slabs.size() * 2 + 2;
            guard.unlock();
            storage.reserve(needed);
            guard.lock();
            if (slabs.size() < storage.capacity() && slabs.size() == slabs.capacity()) {
                storage.assign(slabs.begin(), slabs.end());
                slabs.swap(storage);
            }
        }
        const auto number = static_cast<std::uint32_t>(slabs.size());
        source_.numberSlab(fresh.places, number);
        fresh.serial = nextSerial++;
        fresh.freeCount = static_cast<std::uint16_t>(kPlaces);
        fresh.changed = true; fresh.dirtyFrom = 0; fresh.dirtyTo = kPlaces;
        for (std::uint32_t i = 0; i < kPlaces; ++i) fresh.freeStack[i] = static_cast<std::uint16_t>(kPlaces - 1 - i);   // place 0 goes out first
        if (static_cast<std::int32_t>(number) == room) room = static_cast<std::int32_t>(2u * static_cast<std::uint32_t>(room) + 2u);   // Array::reserve(2 * capacity + 2)
        if (firstWithSpace == kNone) firstWithSpace = number;
        listChanged = firstChanged = true;
        slabs.push_back(fresh);
    }
    Slab& slab = slabs[firstWithSpace];
    const std::uint32_t place = slab.freeStack[--slab.freeCount];
    std::uint32_t& life = slab.life[place & (kPlaces - 1)];
    life = nextLife(life);
    slab.changed = true;
    if (made) *made = Handle{(slab.serial << kSlotBits) | (place & (kPlaces - 1)), life};
    void* object = static_cast<char*>(slab.places) + place * kPlaceBytes;
    if (slab.freeCount == 0) findSpace(firstWithSpace + 1);
    return object;
}

bool PlacePool::give(void* place) {
    std::unique_lock<std::mutex> guard(lock);
    const auto refuse = [this, place, &guard](const char* why) {
        if (++refused <= kMostLogged) {
            guard.unlock();
            char text[160];
            std::snprintf(text, sizeof text, "native64: %s: a give of %p refused (%s)", source_.name, place, why);
            game::ownerSay(text, false);
        }
        return false;
    };
    const std::uint32_t number = source_.blockNumberOf(place);            // the word behind the object, 924420 reads it, too
    if (number >= slabs.size()) return refuse("its block number is no block of the pool");
    Slab& slab = slabs[number];
    const std::int32_t bytes = static_cast<std::int32_t>(game::native64::shellAddress(place) - game::native64::shellAddress(slab.places));   // signed bytes from the block: 924420 divides them
    if (bytes < 0 || bytes >= static_cast<std::int32_t>(kPlaces * kPlaceBytes)) return refuse("it lies outside the places of its block");
    const std::uint32_t index = static_cast<std::uint32_t>(bytes) / kPlaceBytes;   // an address inside a place gives that place, as the exe's shift
    if (!(slab.life[index] & 1u)) return refuse("this place is free already");   // a stale address (the exe would put it on the free stack twice)
    if (slab.freeCount >= kPlaces) return refuse("the free stack of its block is full");
    slab.dirtyFrom = std::min(slab.dirtyFrom, slab.freeCount);
    slab.dirtyTo = std::max<std::uint16_t>(slab.dirtyTo, static_cast<std::uint16_t>(slab.freeCount + 1));
    slab.freeStack[slab.freeCount++] = static_cast<std::uint16_t>(index);
    slab.changed = true;
    slab.life[index] = nextFree(slab.life[index]);
    if (number < firstWithSpace) { firstWithSpace = number; firstChanged = true; }
    return true;
}

void* PlacePool::resolve(Handle handle) {
    if (!handle) return nullptr;
    std::lock_guard<std::mutex> guard(lock);
    const std::uint32_t serial = handle.slot >> kSlotBits, index = handle.slot & (kPlaces - 1);
    for (const Slab& slab : slabs)
        if (slab.serial == serial) return slab.life[index] == handle.generation && (handle.generation & 1u) ? static_cast<char*>(slab.places) + index * kPlaceBytes : nullptr;
    return nullptr;                                                       // the block went back to the heap
}

Handle PlacePool::handleOf(const void* place) {
    std::lock_guard<std::mutex> guard(lock);
    for (const Slab& slab : slabs) {
        const auto from = static_cast<const char*>(slab.places), at = static_cast<const char*>(place);
        if (at < from || at >= from + kPlaces * kPlaceBytes) continue;
        const std::uint32_t index = static_cast<std::uint32_t>(at - from) / kPlaceBytes;
        return (slab.life[index] & 1u) ? Handle{(slab.serial << kSlotBits) | index, slab.life[index]} : Handle{};
    }
    return {};
}

void PlacePool::findSpace(std::uint32_t from) {
    firstWithSpace = kNone;
    firstChanged = true;
    for (std::uint32_t i = from; i < slabs.size(); ++i)
        if (slabs[i].freeCount != 0) { firstWithSpace = i; return; }
}

}  // namespace game

namespace effects {
using CurveOwner = game::PoolOwner<EffectsOwner>;
EffectsOwner& effectsOwner() { return CurveOwner::get(); }
bool effectsOwnerMade() { return CurveOwner::made(); }
void effectsOwnerForget() { CurveOwner::forget(); }
}  // namespace effects
