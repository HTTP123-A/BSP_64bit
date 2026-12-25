// handles.h - 64-bit owners of the game's objects, found again through handles (slot + generation) instead of addresses.
// A handle names one life of one owner: when the owner ends, its slot's generation moves on, and an old handle finds nothing.
// Bridge from the exe's objects (still in the low 4 GB): Owners<T>::of(address) finds the owner made for that object, and
// Owners<T>::adopt makes one for an object the game made before the owner existed (a captured state, a load).
// Owners, their tables and their OwnedVectors live in owner memory (below), never in the low 4 GB.
#pragma once
#include <atomic>
#include <bit>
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
// Two ways to lay out owner memory (sweep 24.12, JM16). BSP_OWNER_PAGES: every block has pages of its own, so a use after its end faults: test builds (Windows with
// BSP_CHECK_ADDRESSES, the Linux judge, the address sanitizer; on Linux also by hand with SAN=-DBSP_OWNER_PAGES). Otherwise size classes in 64 MB regions with a
// cache for each thread (OwnerArena): the player's builds. The Linux game had pages, too: a mapping for each small object, 39955 of the 65530 a process may have on
// JM16; at the end of them the game stops. The player's Linux rows are built without BSP_CHECK_ADDRESSES since lxparity (rows.mk, CHECKED), as boot.exe is; a Linux
// build with it and without the address sanitizer has the same arena, in regions where a pointer cut to 32 bits meets no memory (ownerCheckedPage).
#if !defined(BSP_OWNER_PAGES) && defined(BSP_CHECK_ADDRESSES) && (defined(_WIN32) || defined(BSP_ASAN) || !defined(BSP_LINUX_BOOT))
#define BSP_OWNER_PAGES
#endif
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
#if defined(BSP_ASAN) && !defined(_WIN32)
// The address sanitizer (Linux test flavour, asan_a40.sh) maps its shadow gap 8FFF7000..2008FFF7000 without access before any constructor runs:
// the 4-8 GB band and the truncated window below 4 GB lie inside it, so an access there faults just as with our own guards. Checked owner pages
// go above its high shadow (ends 10007FFF8000) and below its allocator (600000000000): bases 4098..24097 x 4 GB.
inline bool ownerGuardHeld(std::uintptr_t a, std::size_t n) { return a >= 2415882240ull && a + n <= 2201439137792ull; }   // 8FFF7000 .. 2008FFF7000
constexpr std::uint64_t kOwnerFirstBase = 4098, kOwnerBases = 20000;
#else
inline bool ownerGuardHeld(std::uintptr_t, std::size_t) { return false; }
constexpr std::uint64_t kOwnerFirstBase = 2, kOwnerBases = 30000;
#endif
inline void ownerReserveBand() {
    static const auto band = ownerGuardHeld(kOwnerLimit, kOwnerLimit) ? reinterpret_cast<void*>(kOwnerLimit) : ownerMap(kOwnerLimit, kOwnerLimit, false);
    if (!band) ownerStop("cannot reserve 4-8 GB", nullptr);
}
#if defined(BSP_CHECK_ADDRESSES)
// A zero-extended cast cannot reach the 4-8 GB guard. Protect a second window just
// beyond runtime/mem.cpp's guest pool and place checked pages at matching offsets.
constexpr auto kOwnerWindow = kOwnerLimit / 16;
constexpr auto kOwnerLow = kOwnerLimit - 2 * kOwnerWindow;
inline void ownerGuards() {
    ownerReserveBand();
    static const auto low = ownerGuardHeld(kOwnerLow, kOwnerWindow) ? reinterpret_cast<void*>(kOwnerLow) : ownerMap(kOwnerLow, kOwnerWindow, false);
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
        const auto base = (kOwnerFirstBase + (pos / kOwnerWindow) % kOwnerBases) * kOwnerLimit;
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
#endif
#if !defined(BSP_OWNER_PAGES)
#if defined(_WIN32)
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
inline void ownerCommit(char* at, std::size_t bytes) { if (!VirtualAlloc(at, bytes, MEM_COMMIT, PAGE_READWRITE)) throw std::bad_alloc(); }
inline void ownerRegionEnds(void* at, std::size_t) { VirtualFree(at, 0, MEM_RELEASE); }
constexpr DWORD kOwnerCommitted = MEM_COMMIT;
#else
inline void* ownerRegion(std::size_t bytes, unsigned) {                      // Linux gives the memory at the first touch
#if defined(BSP_CHECK_ADDRESSES)
    return ownerCheckedPage(bytes);
#else
    // at or above 8 GB as on Windows: Linux hands out addresses from the top (7f..), and 8 GB on is only asked for by name if it ever does not
    void* p = mmap(nullptr, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (p == MAP_FAILED) throw std::bad_alloc();
    if (reinterpret_cast<std::uintptr_t>(p) >= 2 * kOwnerLimit) return p;
    munmap(p, bytes);
    static std::atomic<std::uintptr_t> next{2 * kOwnerLimit};
    const auto stride = (bytes + (std::size_t(1) << 26) - 1) & ~((std::size_t(1) << 26) - 1);
    for (unsigned i = 0; i < 32768; ++i) if (void* q = ownerMap(next.fetch_add(stride, std::memory_order_relaxed), bytes, true)) return q;
    throw std::bad_alloc();
#endif
}
inline void ownerCommit(char*, std::size_t) {}
inline void ownerRegionEnds(void* at, std::size_t bytes) { munmap(at, bytes); }
constexpr unsigned kOwnerCommitted = 0;
#endif

struct alignas(16) OwnerBlock {
    union { OwnerBlock* next; std::size_t bytes; };                         // a free block: the next one; a block with a region of its own: how long that is
    unsigned bin;
};
constexpr unsigned ownerBins = 13; // 16 through 65536
struct OwnerArena {
#if defined(_WIN32)
    SRWLOCK mutex = SRWLOCK_INIT;
    void lock() { AcquireSRWLockExclusive(&mutex); }
    void unlock() { ReleaseSRWLockExclusive(&mutex); }
#else
    std::mutex mutex;                                                       // no constructor to run, no destructor: valid from the first static to the last
    void lock() { mutex.lock(); }
    void unlock() { mutex.unlock(); }
#endif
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
            ownerCommit(cursor + committed, n);
            committed += n;
        }
        auto p = new (cursor) OwnerBlock{{nullptr}, bin};
        cursor += stride;
        left -= stride;
        committed -= stride;
        return p;
    }
};
// Trivial storage stays valid for late static frees.
constinit inline OwnerArena ownerArena{};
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
        auto p = new (ownerRegion(bytes + sizeof(OwnerBlock), kOwnerCommitted)) OwnerBlock{{nullptr}, ownerBins};
        p->bytes = bytes + sizeof(OwnerBlock);
        return p;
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
#if !defined(BSP_OWNER_PAGES)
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
#if !defined(BSP_OWNER_PAGES)
    auto p = static_cast<OwnerBlock*>(block) - 1;
    const auto bin = p->bin;
    if (bin == ownerBins) {
        ownerRegionEnds(p, p->bytes);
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
#elif !defined(BSP_OWNER_PAGES)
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

// From an object's address to its owner without a lock: a table of {address, owner}, searched from the place the address hashes to up to the first empty place.
//   find        any thread, at any time
//   set, clear  one thread at a time (Owners calls them under its mutex); set only for an address without an owner
// A reader finds every owner that lives during its whole search: such an entry never moves within a table, and no place before it becomes empty. For an address
// that is set or cleared meanwhile it answers as before or as after that.
// An ended owner leaves its place without an owner but not empty, or a search would stop there too early; the next set takes it. Places at the end of a run become empty.
// A full table is copied to one twice as long, which is then published. The old one may still be read, so it is kept until the index ends; all old ones together are
// shorter than the one in use.
template <class T>
class OwnerIndex {
public:
    OwnerIndex() = default;
    OwnerIndex(const OwnerIndex&) = delete;
    OwnerIndex& operator=(const OwnerIndex&) = delete;
    ~OwnerIndex() {
        for (Table* table = table_.exchange(nullptr); table;) {
            Table* older = table->older;
            ownerRelease(table);
            table = older;
        }
    }
    T* find(std::uint32_t address) const {
        const Table* table = table_.load(std::memory_order_acquire);
        if (!table) return nullptr;
        for (std::uint32_t i = table->start(address);; i = (i + 1) & table->mask) {
            const Entry& entry = table->entries()[i];
            const std::uint64_t name = entry.name.load(std::memory_order_acquire);
            if (static_cast<std::uint32_t>(name) == address) {
                T* owner = entry.owner.load(std::memory_order_acquire);
                return entry.name.load(std::memory_order_relaxed) == name ? owner : nullptr;   // another name: our owner ended meanwhile, this one is another address's
            }
            if (!(name & kTaken)) return nullptr;
        }
    }
    void set(std::uint32_t address, T* owner) {
        Table* table = table_.load(std::memory_order_relaxed);
        if (!table || 2 * (table->taken + 1) > table->mask + 1) table = grow(table);
        put(*table, address, owner);
    }
    void clear(std::uint32_t address) {
        Table* table = table_.load(std::memory_order_relaxed);
        if (!table) return;
        Entry* entries = table->entries();
        std::uint32_t i = table->start(address);
        for (;; i = (i + 1) & table->mask) {
            const std::uint64_t name = entries[i].name.load(std::memory_order_relaxed);
            if (!(name & kTaken)) return;
            if (static_cast<std::uint32_t>(name) == address) break;
        }
        entries[i].owner.store(nullptr, std::memory_order_release);
        if (entries[(i + 1) & table->mask].name.load(std::memory_order_relaxed) & kTaken) return;
        for (;; i = (i - 1) & table->mask) {                          // no search goes on behind this place: it and the ones like it before it become empty
            const std::uint64_t name = entries[i].name.load(std::memory_order_relaxed);
            if (!(name & kTaken) || entries[i].owner.load(std::memory_order_relaxed)) return;
            entries[i].name.store(nextUse(name), std::memory_order_release);
            --table->taken;
        }
    }
    std::size_t places() const { const Table* table = table_.load(std::memory_order_acquire); return table ? std::size_t(table->mask) + 1 : 0; }

private:
    // An entry's name: the address, kTaken, and above it a count that moves on with every new name, so that a reader sees when the place changed hands under it.
    static constexpr std::uint64_t kTaken = std::uint64_t(1) << 32;
    static constexpr std::uint64_t nextUse(std::uint64_t name) { return ((name >> 33) + 1) << 33; }
    struct Entry {
        std::atomic<std::uint64_t> name{0};
        std::atomic<T*> owner{nullptr};
    };
    struct alignas(16) Table {
        std::uint32_t mask, shift, taken;                             // taken: places that are not empty, at most half of all
        Table* older;
        std::uint32_t start(std::uint32_t address) const { return (address * 0x9E3779B9u) >> shift; }
        Entry* entries() { return reinterpret_cast<Entry*>(this + 1); }
        const Entry* entries() const { return reinterpret_cast<const Entry*>(this + 1); }
    };
    static void put(Table& table, std::uint32_t address, T* owner) {
        Entry* entries = table.entries();
        std::uint32_t i = table.start(address);
        while (entries[i].owner.load(std::memory_order_relaxed)) i = (i + 1) & table.mask;
        const std::uint64_t name = entries[i].name.load(std::memory_order_relaxed);
        if (!(name & kTaken)) ++table.taken;
        entries[i].name.store(nextUse(name) | kTaken | address, std::memory_order_release);
        entries[i].owner.store(owner, std::memory_order_release);     // after the name: a reader that sees this owner sees this name, too
    }
    Table* grow(Table* old) {
        const unsigned bits = old ? 33 - old->shift : 4;
        const std::uint32_t count = 1u << bits;
        Table* table = new (ownerAllocate(sizeof(Table) + count * sizeof(Entry))) Table{count - 1, 32 - bits, 0, old};
        for (std::uint32_t i = 0; i < count; ++i) new (table->entries() + i) Entry;
        for (std::uint32_t i = 0; old && i <= old->mask; ++i)
            if (T* owner = old->entries()[i].owner.load(std::memory_order_relaxed)) put(*table, static_cast<std::uint32_t>(old->entries()[i].name.load(std::memory_order_relaxed)), owner);
        table_.store(table, std::memory_order_release);
        return table;
    }
    std::atomic<Table*> table_{nullptr};
};

// Threads: every function may be called from any thread; of() takes no lock, all others take the mutex. No function keeps an owner alive: who uses the pointer it
// got must know that the object does not end meanwhile. A new owner can be found once its constructor is done; an ending one is no longer found before its
// destructor runs. byAddress_ is the writers' own list; its order is the order of each() (an export of a list asks the game for blocks in that order).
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
    T* of(std::uint32_t address) { return index_.find(address); }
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
        T* owner = new (ownerAllocate(sizeof(T))) T(std::forward<A>(arguments)...);
        if constexpr (requires { owner->shellAddress = address; }) owner->shellAddress = address;                // an owner that other owners point to by the hundred knows its shell itself (shellOf)
        slots_[handle.slot].owner = owner;
        byAddress_[address] = handle;
        byOwner_[owner] = address;
        index_.set(address, owner);
#if defined(BSP_WORD_WATCH)
        if (watched) watch::mark(address, *watched);
#endif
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
        const auto found = byOwner_.find(at(handle));
        return found == byOwner_.end() ? 0 : found->second;
    }
    // The same for an owner that another owner points to (rule ptr->owner), 0 for none.
    std::uint32_t shellOf(const T* owner) {
        if (!owner) return 0;
#if defined(BSP_CHECK_ADDRESSES) && defined(__GNUC__)
        if constexpr (requires { owner->shellAddress; }) if (!isLive(owner)) ownerStop((std::string("a pointer to an owner that has ended, ") + __PRETTY_FUNCTION__).c_str(), owner);   // the judge: else a fault above 4 GB, which it passes over (the two plans of a captain, 20.12)
#endif
        if constexpr (requires { owner->shellAddress; }) return owner->shellAddress;
        std::lock_guard<watch::Mutex> lock(mutex_);
        const auto found = byOwner_.find(owner);
        return found == byOwner_.end() ? 0 : found->second;
    }
    bool isLive(const T* owner) {                                    // asks by the pointer alone: a dead owner's memory is not read
        std::lock_guard<watch::Mutex> lock(mutex_);
        return byOwner_.contains(owner);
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
        index_.clear(address);
        byOwner_.erase(slot.owner);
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
    template <class K, class V> using Map = std::unordered_map<K, V, std::hash<K>, std::equal_to<K>, OwnerMemory<std::pair<const K, V>>>;
    Map<std::uint32_t, Handle> byAddress_;
    Map<const T*, std::uint32_t> byOwner_;                               // the owners that live, and their shells
    OwnerIndex<T> index_;                                                // byAddress_ once more, for of()
};

}  // namespace game

// The harness's "forget every owner" (see ownerResetters above).
extern "C" inline void bsp_owners_reset() {
    std::lock_guard<std::mutex> lock(game::ownerSetsMutex());
    for (std::size_t i = 0; i < game::ownerSets().size(); ++i) game::ownerResetters()[i](game::ownerSets()[i]);
}

