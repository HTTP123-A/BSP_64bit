// alloc_core.h (B17 allocator, claude2 09/12/2026): C++ port of the two sized pools of battlestationspacific.exe.
// Pure C++ (no Windows, no exe addresses): same header for the x86 hook (in place on the exe's own pool object) and for
// the 64-bit host / offline replay (own storage, 64-bit slot values).
//
// Exe facts (read from the disassembly, MOD\migrate\alloc\dis\*.asm, ALLOC_MAP.md):
//   string pool  0xBD1120 alloc / 0xBD1510 release / 0xBD12A0 ring push, ctor 0xBD1480 (ring 0xBD0F50), getter 0x419CC0
//   game pool    0xBD11F0 alloc / 0xBD1620 release / 0xBD13A0 ring push, ctor 0xBD1570 (ring 0xBD1000), getter 0xBD1680
//   - size < threshold: under the pool's CRITICAL_SECTION (+ depth counter at cs+18h): pop the newest free block of
//     EXACTLY that size (LIFO), else carve `size` bytes (game: rounded up to 4) from a bump arena. NO arena bounds check.
//   - release of size < threshold: push on the ring (only while [0x1090AA4] == 0, the shutdown flag); else _free.
//   - one shared ring of 0x80000 slots; class c owns the circular slice head[c]..tail[c]; a push that runs into the
//     next class's head rotates that class forward one slot (cascade, mod class count).
// Every operation below is a 1:1 transcription, including the order of the counter updates and the unmasked reads.
#pragma once
#include <cstdint>
#include <cstddef>

// Self-test mutations (alloc_replay / alloc_stress only): never defined in the game build.
#ifdef BSPALLOC_MUTATION
inline int g_bspalloc_mut = 0;
#define BSPALLOC_M(k) (::g_bspalloc_mut == (k))
#else
#define BSPALLOC_M(k) false
#endif

namespace bspalloc {

constexpr uint32_t kRingSlots = 0x80000u;
constexpr uint32_t kRingMask = 0x7FFFFu;

enum PoolKind : uint32_t { kStringPool = 0, kGamePool = 1 };

struct PoolSpec {
    uint32_t kind;
    uint32_t classes;      // number of size classes = idiv divisor of the ring push (0x96 / 0x81)
    uint32_t stride;       // ring slice per class at construction (0xDA7 / 0xFE0)
    uint32_t arenaBytes;   // bump arena size (7,000,000 / 10,000,000), never checked by the exe
    uint32_t round4;       // 1: carve (size + 3) & ~3 (game pool), 0: exact size (string pool)
    uint32_t threshold;    // vanilla cmp immediate (0x96 / 0x81). The installed exe patches the game pool to 0x01.
    // x86 object layout (offsets in the exe's pool object)
    uint32_t ringOff, arenaOff, bumpOff, csOff, objSize;
};

constexpr PoolSpec kSpecString{kStringPool, 0x96, 0xDA7, 7000000u, 0, 0x96, 0x6ACFCC, 0x8, 0x6ACFC8, 0x8AD484, 0x8AD4A0};
constexpr PoolSpec kSpecGame{kGamePool, 0x81, 0xFE0, 10000000u, 1, 0x81, 0x4, 0x200414, 0xB89A94, 0xB89A98, 0xB89AB4};

inline const PoolSpec& Spec(uint32_t kind) { return kind == kGamePool ? kSpecGame : kSpecString; }

// Ring storage seen through pointers. On x86 in place: slot = (uint32_t*)(pool + ringOff), head = slot + 0x80000,
// tail = head + classes, count = tail + classes, hw = count + 1 (exactly the exe's layout). Elsewhere: any storage.
template <class Slot>
struct Ring {
    Slot* slot;        // [kRingSlots]
    uint32_t* head;    // [classes]
    uint32_t* tail;    // [classes]
    int32_t* count;    // live blocks in the ring (signed: the exe compares with jle)
    int32_t* hw;       // high-water mark of count
    uint32_t classes;
};

inline Ring<uint32_t> RingInPlace32(void* ringBase, uint32_t classes) {
    auto* s = static_cast<uint32_t*>(ringBase);
    Ring<uint32_t> r;
    r.slot = s; r.head = s + kRingSlots; r.tail = r.head + classes;
    r.count = reinterpret_cast<int32_t*>(r.tail + classes); r.hw = r.count + 1; r.classes = classes;
    return r;
}

// 0xBD0F50 / 0xBD1000: head[i] = i*stride, tail[i] = i*stride - 1 (unmasked), count = hw = 0, then tail[0] = 0x7FFFF.
// The slots are not touched.
template <class Slot>
inline void RingConstruct(Ring<Slot>& r, uint32_t stride) {
    uint32_t v = 0;
    for (uint32_t i = 0; i < r.classes; ++i) { r.head[i] = v; r.tail[i] = v - 1u; v += stride; }
    *r.count = 0; *r.hw = 0;
    r.tail[0] = kRingMask;
}

inline bool RingEmpty(const uint32_t* head, const uint32_t* tail, uint32_t c) {
    if (BSPALLOC_M(7)) return tail[c] == head[c];
    return ((tail[c] + 1u) & kRingMask) == head[c];
}

// Pop part of 0xBD1120 / 0xBD11F0 (caller checked !RingEmpty): count-- first, then slot[tail], tail = (tail-1)&mask.
template <class Slot>
inline Slot RingPop(Ring<Slot>& r, uint32_t c) {
    if (!BSPALLOC_M(5)) --*r.count;
    const uint32_t t = r.tail[c];
    const Slot v = r.slot[BSPALLOC_M(1) ? ((t - 1u) & kRingMask) : t];
    r.tail[c] = (t - 1u) & kRingMask;
    return v;
}

// 0xBD12A0 / 0xBD13A0: push `block` into class s. Returns the number of classes rotated (cascade length, 0 = none).
// `touched` (optional, >= classes entries) receives the rotated class indices in order.
template <class Slot>
inline uint32_t RingPush(Ring<Slot>& r, Slot block, uint32_t s, uint32_t* touched = nullptr) {
    const int32_t n = static_cast<int32_t>(r.classes);
    uint32_t rotated = 0;
    r.tail[s] = (r.tail[s] + 1u) & kRingMask;
    int32_t j = (static_cast<int32_t>(s) + 1) % n;   // cdq / idiv (s < classes, never negative)
    uint32_t cur = s;
    if (j != static_cast<int32_t>(s)) {
        do {
            const uint32_t h = r.head[j];
            if (r.tail[cur] != (BSPALLOC_M(9) ? ((h + 1u) & kRingMask) : h)) break;   // no collision with the next class
            const uint32_t tj1 = (r.tail[j] + 1u) & kRingMask;
            if (h != tj1 && !BSPALLOC_M(2)) { const Slot t = r.slot[h]; r.slot[h] = block; block = t; }   // class j not empty: swap
            if (!BSPALLOC_M(3)) r.head[j] = (r.head[j] + 1u) & kRingMask;
            r.tail[j] = (r.tail[j] + 1u) & kRingMask;
            if (touched) touched[rotated] = static_cast<uint32_t>(j);
            ++rotated;
            cur = static_cast<uint32_t>(j);
            j = (j + 1) % (BSPALLOC_M(8) ? n - 1 : n);
        } while (j != static_cast<int32_t>(s));
    }
    r.slot[r.tail[cur]] = block;
    const int32_t c = ++*r.count;
    if (c > *r.hw && !BSPALLOC_M(6)) *r.hw = c;
    return rotated;
}

// Small-block part of the allocate (caller holds the lock and checked size < threshold <= classes).
// Returns the block; `fromArena` tells which path; `bump` is the arena offset (exe field at bumpOff), arenaBase its start.
// guard (NOT in the exe): when the carve would pass arenaBytes, return 0 and leave the bump untouched, so the caller
// can take the big path instead (the exe silently returns memory past the arena: GD3 crash 23/11/2026).
template <class Slot>
inline Slot SmallAlloc(Ring<Slot>& r, const PoolSpec& sp, uint32_t size, uint32_t& bump, Slot arenaBase, bool guard,
                       bool& fromArena) {
    if (!RingEmpty(r.head, r.tail, size)) { fromArena = false; return RingPop(r, size); }
    fromArena = true;
    const uint32_t take = (sp.round4 && !BSPALLOC_M(4)) ? ((size + 3u) & ~3u) : size;
    if (guard && (static_cast<uint64_t>(bump) + take > sp.arenaBytes)) return 0;
    const Slot p = static_cast<Slot>(arenaBase + bump);
    bump += take;
    return p;
}

// Statistics shared by the hook and the replay tools.
struct PoolStats {
    uint64_t allocSmall = 0, allocArena = 0, allocBig = 0, allocGuard = 0;
    uint64_t freeSmall = 0, freeBig = 0, freeDropped = 0;
    uint64_t cascades = 0, cascadeSlots = 0, cascadeMax = 0;
};

// ---- trace format (shadow recording in game, Unicorn selftest, offline / 64-bit replay): little endian
//   TraceHeader, then u32 head[classes], u32 tail[classes], u32 slot[0x80000] (state at attach), then TraceOp[...],
//   then optionally TraceEnd + the final state (same layout as the attach state).
constexpr uint32_t kTraceMagic = 0x544C4142u;   // "BALT"
constexpr uint32_t kTraceEndMagic = 0x31444E45u; // "END1"
#pragma pack(push, 1)
struct TraceHeader {
    uint32_t magic, version, kind, classes, stride, arenaBytes, round4, threshold, thresholdFree;
    uint32_t poolVa, arenaVa, bump; int32_t count, hw;
    uint32_t source;          // 0 game hook, 1 unicorn exe, 2 real-cpu exe
    uint32_t reserved[3];
};
enum TraceOpType : uint8_t {
    kOpAllocSmall = 1,   // size < threshold: value = returned pointer (ring or arena)
    kOpFreeSmall = 2,    // pushed on the ring: value = block
    kOpAllocBig = 3,     // _malloc: value = pointer (no pool state change)
    kOpFreeBig = 4,      // _free
    kOpFreeDropped = 5,  // size < threshold but shutdown flag set: nothing happens
    kOpConstruct = 6,    // ring constructor ran again (value = pool VA)
};
struct TraceOp { uint8_t type; uint8_t pad[3]; uint32_t size; uint32_t value; };
struct TraceEnd { uint32_t magic; uint32_t ops; uint32_t bump; int32_t count, hw; };
#pragma pack(pop)
static_assert(sizeof(TraceHeader) == 72, "TraceHeader layout");
static_assert(sizeof(TraceOp) == 12, "TraceOp layout");
static_assert(sizeof(TraceEnd) == 20, "TraceEnd layout");

}  // namespace bspalloc
