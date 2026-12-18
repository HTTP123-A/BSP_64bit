// r4rec_fast.h (frame_cost_1312, 13/12, CHUA THU in game): helpers of the [r4] fast_rec=1 recorder path in r4shadow.cpp.
// IdTable: native object address -> r4 id, open addressing with linear probing (backward-shift delete, no tombstones).
// It mirrors one std::unordered_map<uintptr_t, ...> of r4shadow.cpp (g_obj ids, g_sh, g_decl): every insert / erase of that map
// does the same on the table, so find() answers what map.find() would (id, or 0 = not there; ids start at r4::kFirstId, never 0).
// Key 0 (null pointer) is never stored: find(0) = 0, as the hooks expect for an unbound slot.
// Not thread safe: used under the recorder lock like the maps it mirrors. Memory is spent freely (load factor <= 1/2).
#pragma once
#include <cstdint>
#include <cstring>
#include <new>

namespace r4fast {

class IdTable {
public:
    IdTable() = default;
    IdTable(const IdTable&) = delete;
    IdTable& operator=(const IdTable&) = delete;
    ~IdTable() { delete[] slots_; }

    // id stored for key, 0 if none
    uint32_t find(uintptr_t key) const {
        if (!key || !slots_) return 0;
        for (uint32_t i = home(key);; i = (i + 1) & mask_) {
            const Slot& s = slots_[i];
            if (s.key == key) return s.id;
            if (!s.key) return 0;
        }
    }
    // insert or overwrite (map[key] = id). false = out of memory (the table is then marked broken, see ok())
    bool set(uintptr_t key, uint32_t id) {
        if (!key) return true;
        if (!slots_ || (count_ + 1) * 2 > mask_ + 1) { if (!grow()) { broken_ = true; return false; } }
        for (uint32_t i = home(key);; i = (i + 1) & mask_) {
            Slot& s = slots_[i];
            if (s.key == key) { s.id = id; return true; }
            if (!s.key) { s.key = key; s.id = id; ++count_; return true; }
        }
    }
    // map.erase(key)
    void erase(uintptr_t key) {
        if (!key || !slots_) return;
        uint32_t i = home(key);
        for (;; i = (i + 1) & mask_) {
            if (slots_[i].key == key) break;
            if (!slots_[i].key) return;
        }
        // backward shift: move later entries of the probe run into the hole when their home allows it
        uint32_t hole = i;
        for (uint32_t j = (i + 1) & mask_;; j = (j + 1) & mask_) {
            const uintptr_t k = slots_[j].key;
            if (!k) break;
            const uint32_t h = home(k);
            // k may fill the hole if its home is not in the cyclic range (hole, j]
            const bool inRange = hole <= j ? (h > hole && h <= j) : (h > hole || h <= j);
            if (!inRange) { slots_[hole] = slots_[j]; hole = j; }
        }
        slots_[hole].key = 0; slots_[hole].id = 0;
        --count_;
    }
    void clear() { if (slots_) memset(slots_, 0, sizeof(Slot) * (static_cast<size_t>(mask_) + 1)); count_ = 0; }
    uint32_t size() const { return count_; }
    bool ok() const { return !broken_; }   // false after an allocation failure: the caller must stop using the table

private:
    struct Slot { uintptr_t key; uint32_t id; };
    Slot* slots_ = nullptr;
    uint32_t mask_ = 0, count_ = 0, bits_ = 0;
    bool broken_ = false;

    uint32_t home(uintptr_t key) const {   // Fibonacci hashing of the address (low bits are alignment zeros)
        if constexpr (sizeof(uintptr_t) == 4) {
            return (static_cast<uint32_t>(key) * 0x9E3779B1u) >> (32 - bits_);
        } else {
            return static_cast<uint32_t>((static_cast<uint64_t>(key) * 0x9E3779B97F4A7C15ull) >> (64 - bits_));
        }
    }
    bool grow() {
        const uint32_t bits = slots_ ? bits_ + 1 : 12;   // 4096 slots to start
        if (bits > 28) return false;
        Slot* fresh = new (std::nothrow) Slot[size_t(1) << bits];
        if (!fresh) return false;
        memset(fresh, 0, sizeof(Slot) << bits);
        Slot* old = slots_; const uint32_t oldN = slots_ ? mask_ + 1 : 0;
        slots_ = fresh; bits_ = bits; mask_ = (1u << bits) - 1; count_ = 0;
        for (uint32_t i = 0; i < oldN; ++i)
            if (old[i].key)
                for (uint32_t j = home(old[i].key);; j = (j + 1) & mask_)
                    if (!slots_[j].key) { slots_[j] = old[i]; ++count_; break; }
        delete[] old;
        return true;
    }
};

}  // namespace r4fast
