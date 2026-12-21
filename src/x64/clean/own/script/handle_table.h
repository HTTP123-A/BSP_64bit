// handle_table.h - what a script holds in place of the address of a game object: 32 bits, slot << 12 | generation (step 2b, Lua handles).
// One life of one object has one handle. After retire() the handle finds nothing, also when its slot or the object's address is used again.
// The game's one table and who uses it: lua_handles.h. Test: src/x64/clean/tests/lua_handles.
// The slot is the high part, so every handle stays below the guest heap (10000000) while fewer than 65,536 slots exist: no handle looks like an address.
#pragma once
#include "own/shared/handles.h"
#include <deque>

namespace script {
class HandleTable {
public:
    static constexpr std::uint32_t kGenerationBits = 12, kMostLives = (1u << kGenerationBits) - 1;      // generations 1 .. 4095
    static constexpr std::uint32_t kMostSlots = 1u << (32 - kGenerationBits);
    // Slot 0 is never given: a handle is at least 1 << 12, so a small word (1, 2: a flag or a count where a script or a start keeps one) finds no object.
    HandleTable() { slots_.emplace_back(); }

    // The handle of an object that is alive; the first call begins its life in the table. 0 for no object.
    std::uint32_t handleOf(const void* object) {
        if (!object) return 0;
        std::lock_guard<std::mutex> guard(lock_);
        const auto found = byObject_.find(object);
        if (found != byObject_.end()) return pack(found->second);
        const std::uint32_t slot = freeSlot();
        byObject_.emplace(object, slot);
        slots_[slot].object = object;
        return pack(slot);
    }
    // The object of a handle, null when it has ended or the word is no handle.
    void* find(std::uint32_t handle) const {
        std::lock_guard<std::mutex> guard(lock_);
        const std::uint32_t slot = handle >> kGenerationBits;
        if (slot >= slots_.size() || slots_[slot].generation != (handle & kMostLives)) return nullptr;
        return const_cast<void*>(slots_[slot].object);
    }
    // The object ends: call it before its memory is given back. False: no script ever got it.
    bool retire(const void* object) {
        std::lock_guard<std::mutex> guard(lock_);
        const auto found = byObject_.find(object);
        if (found == byObject_.end()) return false;
        const std::uint32_t slot = found->second;
        byObject_.erase(found);
        slots_[slot].object = nullptr;
        slots_[slot].isEffect = false;
        if (slots_[slot].generation < kMostLives) {                          // a slot without a life left is never used again: generations do not wrap
            ++slots_[slot].generation;
            free_.push_back(slot);
        }
        return true;
    }
    // An effect, not a unit: a save writes units as their number and effects as nil.
    void markEffect(const void* object) {
        handleOf(object);
        std::lock_guard<std::mutex> guard(lock_);
        if (const auto found = byObject_.find(object); found != byObject_.end()) slots_[found->second].isEffect = true;
    }
    bool isEffect(const void* object) const {
        std::lock_guard<std::mutex> guard(lock_);
        const auto found = byObject_.find(object);
        return found != byObject_.end() && slots_[found->second].isEffect;
    }
    // For the scan of the Lua heap: did this table ever give out the word (its life may be over), and is there a live object at this address.
    bool wasGiven(std::uint32_t handle) const {
        std::lock_guard<std::mutex> guard(lock_);
        const std::uint32_t slot = handle >> kGenerationBits, generation = handle & kMostLives;
        if (slot >= slots_.size() || generation == 0) return false;
        return generation < slots_[slot].generation || (generation == slots_[slot].generation && (slots_[slot].object || generation == kMostLives));
    }
    bool knows(const void* object) const {
        std::lock_guard<std::mutex> guard(lock_);
        return byObject_.count(object) != 0;
    }
    std::size_t live() const {
        std::lock_guard<std::mutex> guard(lock_);
        return byObject_.size();
    }

private:
    struct Slot { const void* object = nullptr; std::uint32_t generation = 1; bool isEffect = false; };     // generation: of the life now, or of the next one
    std::uint32_t pack(std::uint32_t slot) const { return slot << kGenerationBits | slots_[slot].generation; }
    std::uint32_t freeSlot() {
        if (!free_.empty()) {                                                // the one that is free longest: generations are used up evenly
            const std::uint32_t slot = free_.front();
            free_.pop_front();
            return slot;
        }
        if (slots_.size() == kMostSlots) {
            game::ownerSay("script handles: all 1048575 slots are in use", true);
            std::abort();
        }
        slots_.emplace_back();
        return static_cast<std::uint32_t>(slots_.size() - 1);
    }
    template <class K, class V> using Map = std::unordered_map<K, V, std::hash<K>, std::equal_to<K>, game::OwnerMemory<std::pair<const K, V>>>;
    mutable std::mutex lock_;
    game::OwnedVector<Slot> slots_;
    std::deque<std::uint32_t, game::OwnerMemory<std::uint32_t>> free_;
    Map<const void*, std::uint32_t> byObject_;
};
}  // namespace script
