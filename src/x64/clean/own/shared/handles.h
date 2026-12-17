// handles.h - 64-bit owners of the game's objects, found again through handles (slot + generation) instead of addresses.
// A handle names one life of one owner: when the owner ends, its slot's generation moves on, and an old handle finds nothing.
// Bridge from the exe's objects (still in the low 4 GB): Owners<T>::of(address) finds the owner made for that object, and
// Owners<T>::adopt makes one for an object the game made before the owner existed (a captured state, a load).
// Owners, their tables and their OwnedVectors live in owner memory (below), never in the low 4 GB.
#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <mutex>
#include <new>
#include <unordered_map>
#include <utility>
#include <vector>
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <sys/mman.h>
#endif

namespace game {

// ---- memory of the 64-bit owners: never in the low 4 GB, where the exe's objects live (and a test harness keeps its copies of them).
// Windows: a heap of our own, made after the game has reserved its low 4 GB. Elsewhere: pages of their own, which the system places high.
#if defined(_WIN32)
inline HANDLE ownerHeap() { static const HANDLE heap = HeapCreate(0, 0, 0); return heap; }
#endif
inline void* ownerAllocate(std::size_t bytes) {
#if defined(_WIN32)
    void* block = HeapAlloc(ownerHeap(), 0, bytes);
#else
    void* block = mmap(nullptr, bytes + 16, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (block == MAP_FAILED) block = nullptr;
    else { *static_cast<std::size_t*>(block) = bytes + 16; block = static_cast<char*>(block) + 16; }
#endif
    if (!block) throw std::bad_alloc();
    return block;
}
inline void ownerRelease(void* block) {
    if (!block) return;
#if defined(_WIN32)
    HeapFree(ownerHeap(), 0, block);
#else
    char* start = static_cast<char*>(block) - 16;
    munmap(start, *reinterpret_cast<std::size_t*>(start));
#endif
}
template <class T> struct OwnerMemory {
    using value_type = T;
    OwnerMemory() = default;
    template <class U> OwnerMemory(const OwnerMemory<U>&) {}
    T* allocate(std::size_t n) { return static_cast<T*>(ownerAllocate(n * sizeof(T))); }
    void deallocate(T* p, std::size_t) { ownerRelease(p); }
    template <class U> bool operator==(const OwnerMemory<U>&) const { return true; }
    template <class U> bool operator!=(const OwnerMemory<U>&) const { return false; }
};
template <class T> using OwnedVector = std::vector<T, OwnerMemory<T>>;

struct Handle {
    std::uint32_t slot = 0, generation = 0;                      // generation 0 = no owner
    explicit operator bool() const { return generation != 0; }
    friend bool operator==(Handle a, Handle b) { return a.slot == b.slot && a.generation == b.generation; }
};

// Every Owners<T> of the program, so that a test harness can forget all owners between two cases: its made-up objects are not
// made by our constructors, so an owner left at an address from the case before would be taken for the new object's.
// The game never calls bsp_owners_reset (its objects are made through our rows, and make() replaces a stale owner).
inline std::vector<void (*)(void*)>& ownerResetters() { static std::vector<void (*)(void*)> all; return all; }
inline std::vector<void*>& ownerSets() { static std::vector<void*> all; return all; }
inline std::mutex& ownerSetsMutex() { static std::mutex m; return m; }

template <class T>
class Owners {
public:
    Owners() {
        std::lock_guard<std::mutex> lock(ownerSetsMutex());
        ownerSets().push_back(this);
        ownerResetters().push_back([](void* owners) { static_cast<Owners*>(owners)->dropAll(); });
    }
    ~Owners() {
        std::lock_guard<std::mutex> lock(ownerSetsMutex());
        for (std::size_t i = 0; i < ownerSets().size(); ++i)
            if (ownerSets()[i] == this) { ownerSets().erase(ownerSets().begin() + i); ownerResetters().erase(ownerResetters().begin() + i); break; }
    }
    void dropAll() {
        std::lock_guard<std::mutex> lock(mutex_);
        while (!byAddress_.empty()) dropLocked(byAddress_.begin()->first);
    }
    // The owner of the game's object at `address`, or null.
    T* of(std::uint32_t address) {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto found = byAddress_.find(address);
        return found == byAddress_.end() ? nullptr : at(found->second);
    }
    T* get(Handle handle) {
        std::lock_guard<std::mutex> lock(mutex_);
        return at(handle);
    }
    // A new owner for the object at `address`; an owner left there by an object that ended without telling us ends first.
    template <class... A>
    T* make(std::uint32_t address, A&&... arguments) {
        std::lock_guard<std::mutex> lock(mutex_);
        dropLocked(address);
        Handle handle = freeSlot();
        slots_[handle.slot].owner = new (ownerAllocate(sizeof(T))) T(std::forward<A>(arguments)...);
        byAddress_[address] = handle;
        return slots_[handle.slot].owner;
    }
    // The owner of `address`, made from the object as it stands if there is none yet.
    template <class Adopt>
    T* adopt(std::uint32_t address, Adopt&& fromObject) {
        if (T* owner = of(address)) return owner;
        T* owner = make(address);
        fromObject(*owner);
        return owner;
    }
    void drop(std::uint32_t address) {
        std::lock_guard<std::mutex> lock(mutex_);
        dropLocked(address);
    }
    Handle handleOf(std::uint32_t address) {
        std::lock_guard<std::mutex> lock(mutex_);
        const auto found = byAddress_.find(address);
        return found == byAddress_.end() ? Handle{} : found->second;
    }
    std::size_t size() {
        std::lock_guard<std::mutex> lock(mutex_);
        return byAddress_.size();
    }

private:
    struct Slot { std::uint32_t generation = 0; T* owner = nullptr; };
    T* at(Handle handle) {
        if (!handle || handle.slot >= slots_.size()) return nullptr;
        Slot& slot = slots_[handle.slot];
        return slot.generation == handle.generation ? slot.owner : nullptr;
    }
    Handle freeSlot() {
        std::uint32_t index;
        if (!free_.empty()) { index = free_.back(); free_.pop_back(); }
        else { index = static_cast<std::uint32_t>(slots_.size()); slots_.emplace_back(); }
        Slot& slot = slots_[index];
        if (++slot.generation == 0) slot.generation = 1;
        return {index, slot.generation};
    }
    void dropLocked(std::uint32_t address) {
        const auto found = byAddress_.find(address);
        if (found == byAddress_.end()) return;
        Slot& slot = slots_[found->second.slot];
        slot.owner->~T();
        ownerRelease(slot.owner);
        slot.owner = nullptr;
        if (++slot.generation == 0) slot.generation = 1;     // old handles of this life find nothing
        free_.push_back(found->second.slot);
        byAddress_.erase(found);
    }
    std::mutex mutex_;
    OwnedVector<Slot> slots_;
    OwnedVector<std::uint32_t> free_;
    std::unordered_map<std::uint32_t, Handle, std::hash<std::uint32_t>, std::equal_to<std::uint32_t>, OwnerMemory<std::pair<const std::uint32_t, Handle>>> byAddress_;
};

}  // namespace game

// The harness's "forget every owner" (see ownerResetters above).
extern "C" inline void bsp_owners_reset() {
    std::lock_guard<std::mutex> lock(game::ownerSetsMutex());
    for (std::size_t i = 0; i < game::ownerSets().size(); ++i) game::ownerResetters()[i](game::ownerSets()[i]);
}

