// old_owners.h - Owners<T> as it was before 24.12.2026 (own/shared/handles.h of 64a309e95, unchanged): every function under one mutex, of() through the map, isLive() a walk.
// The measure of owners_test.cpp and owners_bench.cpp. Do not edit.
#pragma once
#include "own/shared/handles.h"

namespace old_owners {
using namespace game;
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
        std::lock_guard<watch::Mutex> lock(mutex_);
        while (!byAddress_.empty()) dropLocked(byAddress_.begin()->first);
    }
    // The owner of the game's object at `address`, or null.
    T* of(std::uint32_t address) {
        std::lock_guard<watch::Mutex> lock(mutex_);
        const auto found = byAddress_.find(address);
        return found == byAddress_.end() ? nullptr : at(found->second);
    }
    T* get(Handle handle) {
        std::lock_guard<watch::Mutex> lock(mutex_);
        return at(handle);
    }
    // A new owner for the object at `address`; an owner left there by an object that ended without telling us ends first.
    template <class... A>
    T* make(std::uint32_t address, A&&... arguments) {
        std::lock_guard<watch::Mutex> lock(mutex_);
        dropLocked(address);
        Handle handle = freeSlot();
        T* owner = slots_[handle.slot].owner = new (ownerAllocate(sizeof(T))) T(std::forward<A>(arguments)...);
        byAddress_[address] = handle;
#if defined(BSP_WORD_WATCH)
        if (watched) watch::mark(address, *watched);
#endif
        if constexpr (requires { owner->shellAddress = address; }) owner->shellAddress = address;                // an owner that other owners point to by the hundred knows its shell itself (shellOf)
        return owner;
    }
    // The owner of `address`, made from the object as it stands if there is none yet.
    template <class Adopt>
    T* adopt(std::uint32_t address, Adopt&& fromObject) {
        if (T* owner = of(address)) return owner;
        T* owner = make(address);
        [[maybe_unused]] const watch::Pause reading{};                // the import reads the old words (test builds watch them)
        fromObject(*owner);
        return owner;
    }
    void drop(std::uint32_t address) {
        std::lock_guard<watch::Mutex> lock(mutex_);
        dropLocked(address);
    }
    Handle handleOf(std::uint32_t address) {
        std::lock_guard<watch::Mutex> lock(mutex_);
        const auto found = byAddress_.find(address);
        return found == byAddress_.end() ? Handle{} : found->second;
    }
    // The shell (the game's object) of a live handle, 0 for none: the way back of handleOf, for the twin marshallers' ptr->handle export (own/native64).
    std::uint32_t shellOf(Handle handle) {
        std::lock_guard<watch::Mutex> lock(mutex_);
        if (!at(handle)) return 0;
        for (const auto& entry : byAddress_) if (entry.second == handle) return entry.first;
        return 0;
    }
    // The same for an owner that another owner points to (rule ptr->owner), 0 for none.
    std::uint32_t shellOf(const T* owner) {
        if (!owner) return 0;
#if defined(BSP_CHECK_ADDRESSES) && defined(__GNUC__)
        if constexpr (requires { owner->shellAddress; }) if (!isLive(owner)) ownerStop((std::string("a pointer to an owner that has ended, ") + __PRETTY_FUNCTION__).c_str(), owner);   // the judge: else a fault above 4 GB, which it passes over (the two plans of a captain, 20.12)
#endif
        if constexpr (requires { owner->shellAddress; }) return owner->shellAddress;
        std::lock_guard<watch::Mutex> lock(mutex_);
        for (const auto& entry : byAddress_) if (at(entry.second) == owner) return entry.first;
        return 0;
    }
    bool isLive(const T* owner) {
        std::lock_guard<watch::Mutex> lock(mutex_);
        for (const auto& entry : byAddress_) if (at(entry.second) == owner) return true;
        return false;
    }
    // f(shell address, owner) for every owner there is (the twin marshallers' export of a row that makes its object itself). f must not make or drop owners.
    template <class F> void each(F&& f) {
        std::vector<std::pair<std::uint32_t, T*>> all;                    // f runs with the lock let go: a function that stops the case by a jump (the judge's fault handler, a giant block) must not leave the lock held (S3b 20.12: the next case waited for ever)
        {
            std::lock_guard<watch::Mutex> lock(mutex_);
            for (const auto& entry : byAddress_) if (T* owner = at(entry.second)) all.emplace_back(entry.first, owner);
        }
        for (const auto& one : all) f(one.first, *one.second);
    }
    std::size_t size() {
        std::lock_guard<watch::Mutex> lock(mutex_);
        return byAddress_.size();
    }
#if defined(BSP_WORD_WATCH)
    template <class F> bool look(std::uint32_t address, F&& f) {      // f(owner) while nobody can end it; false: no owner, or another thread has the lock
        std::unique_lock<watch::Mutex> lock(mutex_, std::try_to_lock);
        T* owner = lock ? of(address) : nullptr;
        if (owner) f(*owner);
        return owner != nullptr;
    }
    const watch::Layout* watched = nullptr;                          // the words that moved out of the shell (marshal.h sets it from the type table)
#endif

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
#if defined(BSP_WORD_WATCH)
        if (watched) watch::unmark(address, *watched);
#endif
        Slot& slot = slots_[found->second.slot];
        slot.owner->~T();
        ownerRelease(slot.owner);
        slot.owner = nullptr;
        if (++slot.generation == 0) slot.generation = 1;     // old handles of this life find nothing
        free_.push_back(found->second.slot);
        byAddress_.erase(found);
    }
    watch::Mutex mutex_;
    OwnedVector<Slot> slots_;
    OwnedVector<std::uint32_t> free_;
    std::unordered_map<std::uint32_t, Handle, std::hash<std::uint32_t>, std::equal_to<std::uint32_t>, OwnerMemory<std::pair<const std::uint32_t, Handle>>> byAddress_;
};
}  // namespace old_owners
