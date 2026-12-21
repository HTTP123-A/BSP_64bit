// handles.h - 64-bit owners of the game's objects, found again through handles (slot + generation) instead of addresses.
// A handle names one life of one owner: when the owner ends, its slot's generation moves on, and an old handle finds nothing.
// Bridge from the exe's objects (still in the low 4 GB): Owners<T>::of(address) finds the owner made for that object, and
// Owners<T>::adopt makes one for an object the game made before the owner existed (a captured state, a load).
// Owners, their tables and their OwnedVectors live in owner memory (below), never in the low 4 GB.
#pragma once
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <mutex>
#include <new>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include "word_watch.h"
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#if !defined(BSP_CHECK_ADDRESSES)
#include <bit>
#endif
#else
#include <sys/mman.h>
#endif

namespace game {

// ---- memory of the 64-bit owners: never in the low 4 GB, where the exe's objects live (and a test harness keeps its copies of them).
constexpr std::uint64_t kOwnerLimit = std::uint64_t(1) << 32;         // owner memory lies at or above this
constexpr std::size_t kOwnerGranule = std::size_t(1) << 16;           // Windows' allocation granularity; the first granule below 4 GB is never mapped
using OwnerSink = void (*)(const char* text, bool fatal);       // boot/main.cpp sets it to glog / gstop; without it the text goes to stderr
inline OwnerSink& ownerSink() { static OwnerSink sink = nullptr; return sink; }
inline std::uintptr_t& ownerFirstBlock() { static std::uintptr_t first = 0; return first; }
inline bool ownerAbove4GB(const void* block) { return (reinterpret_cast<std::uintptr_t>(block) >> 32) != 0; }
inline void ownerSay(const char* text, bool fatal) {
    if (ownerSink()) ownerSink()(text, fatal);
    else { std::fprintf(stderr, "%s\n", text); std::fflush(stderr); }
}
[[noreturn]] inline void ownerStop(const char* what, const void* block) {
    char text[300]; std::snprintf(text, sizeof text, "native64: owner memory stops: %s (block at %p, must be at or above 4 GB)", what, block);
    ownerSay(text, true); std::abort();
}
// Reserve exact addresses only. Never replace a mapping belonging to the host or guest.
inline void* ownerMap(std::uintptr_t address, std::size_t size, bool writable) {
    void* at = reinterpret_cast<void*>(address);
#if defined(_WIN32)
    return VirtualAlloc(at, size, writable ? MEM_RESERVE | MEM_COMMIT : MEM_RESERVE,
                        writable ? PAGE_READWRITE : PAGE_NOACCESS);
#else
    void* got = mmap(at, size, writable ? PROT_READ | PROT_WRITE : PROT_NONE,
                     MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (got == at) return got;
    if (got != MAP_FAILED) munmap(got, size);
    return nullptr;
#endif
}
inline void ownerReserveBand() {
    static const auto band = ownerMap(kOwnerLimit, kOwnerLimit, false);
    if (!band) ownerStop("cannot reserve 4-8 GB", nullptr);
}
#if defined(BSP_CHECK_ADDRESSES)
// A zero-extended cast cannot reach the 4-8 GB guard. Protect a second window just
// beyond runtime/mem.cpp's guest pool and place checked pages at matching offsets.
constexpr auto kOwnerWindow = kOwnerLimit / 16;
constexpr auto kOwnerLow = kOwnerLimit - 2 * kOwnerWindow;
inline void ownerGuards() {
    ownerReserveBand();
    static const auto low = ownerMap(kOwnerLow, kOwnerWindow, false);
    if (!low) ownerStop("cannot reserve truncated owner addresses", nullptr);
}
#if !defined(_WIN32)
inline const bool ownerGuardsAtStartup = (ownerGuards(), true);
#endif
inline void* ownerCheckedPage(std::size_t size) {
    ownerGuards();
    if (size > kOwnerWindow) throw std::bad_alloc();
    static std::atomic<std::uintptr_t> next{0};
    const auto stride = (size + kOwnerGranule - 1) & ~(kOwnerGranule - 1);
    for (unsigned i = 0; i < 32768; ++i) {
        const auto pos = next.fetch_add(stride, std::memory_order_relaxed);
        const auto offset = pos % kOwnerWindow + size <= kOwnerWindow ? pos % kOwnerWindow : 0;
        const auto base = (2 + (pos / kOwnerWindow) % 30000) * kOwnerLimit;
        if (void* page = ownerMap(base + kOwnerLow + offset, size, true)) return page;
    }
    throw std::bad_alloc();
}
#endif
#if defined(_WIN32) && defined(BSP_CHECK_ADDRESSES)
inline HANDLE ownerHeapMade() {
    ownerGuards();
    for (int attempt = 0; ; ++attempt) {
        HANDLE heap = HeapCreate(0, 0, 0);
        void* probe = heap ? HeapAlloc(heap, 0, 16) : nullptr;
        if (!probe) ownerStop("cannot allocate first heap block", nullptr);
        if (ownerAbove4GB(probe)) {
            ownerFirstBlock() = reinterpret_cast<std::uintptr_t>(probe);
            HeapFree(heap, 0, probe);
            return heap;
        }
        if (attempt) ownerStop("heap first block below 4 GB after retry", probe);
        HeapDestroy(heap);
        ownerReserveBand();
    }
}
inline HANDLE ownerHeap() { static const HANDLE heap = ownerHeapMade(); return heap; }
#elif defined(_WIN32)
#pragma comment(lib, "onecore.lib")
inline void* ownerRegion(std::size_t bytes, DWORD flags) {
    MEM_ADDRESS_REQUIREMENTS range{};
    range.LowestStartingAddress = reinterpret_cast<void*>(2 * kOwnerLimit);
    MEM_EXTENDED_PARAMETER param{};
    param.Type = MemExtendedParameterAddressRequirements;
    param.Pointer = &range;
    void* p = VirtualAlloc2(nullptr, nullptr, bytes, MEM_RESERVE | flags, PAGE_READWRITE, &param, 1);
    if (!p) throw std::bad_alloc();
    return p;
}

struct alignas(16) OwnerBlock {
    OwnerBlock* next;
    unsigned bin;
};
constexpr unsigned ownerBins = 13; // 16 through 65536
struct OwnerArena {
    SRWLOCK mutex = SRWLOCK_INIT;
    void lock() { AcquireSRWLockExclusive(&mutex); }
    void unlock() { ReleaseSRWLockExclusive(&mutex); }
    OwnerBlock* free[ownerBins]{};
    char* cursor = nullptr;
    std::size_t left = 0, committed = 0;

    OwnerBlock* take(unsigned bin) {
        if (free[bin]) {
            auto p = free[bin];
            free[bin] = p->next;
            return p;
        }
        const auto stride = sizeof(OwnerBlock) + (16u << bin);
        if (left < stride) {
            constexpr auto region = 64u << 20;
            cursor = static_cast<char*>(ownerRegion(region, 0));
            left = region;
            committed = 0;
        }
        if (committed < stride) {
            const auto n = (stride - committed + kOwnerGranule - 1) & ~(kOwnerGranule - 1);
            if (!VirtualAlloc(cursor + committed, n, MEM_COMMIT, PAGE_READWRITE)) throw std::bad_alloc();
            committed += n;
        }
        auto p = new (cursor) OwnerBlock{nullptr, bin};
        cursor += stride;
        left -= stride;
        committed -= stride;
        return p;
    }
};
// Trivial storage stays valid for late static frees.
inline OwnerArena ownerArena;
struct OwnerCache {
    OwnerBlock* head[ownerBins];
    unsigned count[ownerBins];
    bool closed;
    void drain(unsigned bin, unsigned keep) {
        std::lock_guard guard(ownerArena);
        while (count[bin] > keep) {
            auto p = head[bin];
            head[bin] = p->next;
            --count[bin];
            p->next = ownerArena.free[bin];
            ownerArena.free[bin] = p;
        }
    }
};
inline thread_local OwnerCache ownerCache{};
struct OwnerDrain {
    ~OwnerDrain() {
        ownerCache.closed = true;
        for (unsigned i = 0; i < ownerBins; ++i)
            if (ownerCache.count[i]) ownerCache.drain(i, 0);
    }
};
inline OwnerCache& ownerLocal() {
    if (!ownerCache.closed) {
        static thread_local OwnerDrain drain;
        (void)drain;
    }
    return ownerCache;
}
inline OwnerBlock* ownerTake(std::size_t bytes) {
    if (bytes > kOwnerGranule) {
        if (bytes > SIZE_MAX - sizeof(OwnerBlock)) throw std::bad_alloc();
        return new (ownerRegion(bytes + sizeof(OwnerBlock), MEM_COMMIT)) OwnerBlock{nullptr, ownerBins};
    }
    const unsigned bin = bytes <= 16 ? 0 : std::bit_width(unsigned(bytes - 1)) - 4;
    auto& cache = ownerLocal();
    if (auto p = cache.head[bin]) {
        cache.head[bin] = p->next;
        --cache.count[bin];
        return p;
    }
    std::lock_guard guard(ownerArena);
    return ownerArena.take(bin);
}
#endif
inline void* ownerAllocate(std::size_t bytes) {
#if defined(_WIN32) && !defined(BSP_CHECK_ADDRESSES)
    void* block = ownerTake(bytes) + 1;
    static const bool first = (ownerFirstBlock() = reinterpret_cast<std::uintptr_t>(block), true);
    (void)first;
    if (!ownerAbove4GB(block)) ownerStop("heap block is below 4 GB", block);
    return block;
#else
    if (bytes > SIZE_MAX - 16) throw std::bad_alloc();
#if defined(BSP_CHECK_ADDRESSES)
    void* block = ownerCheckedPage(bytes + 16);
#else
    void* block = mmap(nullptr, bytes + 16, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (block == MAP_FAILED) throw std::bad_alloc();
#endif
    if (!ownerAbove4GB(block)) ownerStop("owner page is below 4 GB", block);
    *static_cast<std::size_t*>(block) = bytes + 16;
    return static_cast<char*>(block) + 16;
#endif
}
inline void ownerRelease(void* block) {
    if (!block) return;
#if defined(_WIN32) && !defined(BSP_CHECK_ADDRESSES)
    auto p = static_cast<OwnerBlock*>(block) - 1;
    const auto bin = p->bin;
    if (bin == ownerBins) {
        VirtualFree(p, 0, MEM_RELEASE);
        return;
    }
    auto& cache = ownerLocal();
    p->next = cache.head[bin];
    cache.head[bin] = p;
    if (++cache.count[bin] > 64 || cache.closed) cache.drain(bin, cache.closed ? 0 : 32);
#elif defined(_WIN32)
    VirtualFree(static_cast<char*>(block) - 16, 0, MEM_RELEASE);
#else
    char* start = static_cast<char*>(block) - 16;
    munmap(start, *reinterpret_cast<std::size_t*>(start));
#endif
}
inline std::uintptr_t ownerHeapStart() {
    static const bool said = [] {
#if defined(_WIN32) && defined(BSP_CHECK_ADDRESSES)
        (void)ownerHeap();
#elif defined(_WIN32)
        ownerRelease(ownerAllocate(1));
#else
        void* probe = ownerAllocate(1);
        ownerFirstBlock() = reinterpret_cast<std::uintptr_t>(probe);
        ownerRelease(probe);
#endif
        char line[120]; std::snprintf(line, sizeof line, "native64: owner heap at 0x%llx", static_cast<unsigned long long>(ownerFirstBlock()));
        ownerSay(line, false); return true;
    }();
    (void)said;
    return ownerFirstBlock();
}
template <class T> struct OwnerMemory {
    using value_type = T;
    OwnerMemory() = default;
    template <class U> OwnerMemory(const OwnerMemory<U>&) {}
    T* allocate(std::size_t n) {
        if (n > SIZE_MAX / sizeof(T)) throw std::bad_array_new_length();
        return static_cast<T*>(ownerAllocate(n * sizeof(T)));
    }
    void deallocate(T* p, std::size_t) { ownerRelease(p); }
    template <class U> bool operator==(const OwnerMemory<U>&) const { return true; }
    template <class U> bool operator!=(const OwnerMemory<U>&) const { return false; }
};
template <class T> using OwnedVector = std::vector<T, OwnerMemory<T>>;
using OwnedText = std::basic_string<char, std::char_traits<char>, OwnerMemory<char>>;   // the text of an owner (marshal rule String->std::string)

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

}  // namespace game

// The harness's "forget every owner" (see ownerResetters above).
extern "C" inline void bsp_owners_reset() {
    std::lock_guard<std::mutex> lock(game::ownerSetsMutex());
    for (std::size_t i = 0; i < game::ownerSets().size(); ++i) game::ownerResetters()[i](game::ownerSets()[i]);
}

