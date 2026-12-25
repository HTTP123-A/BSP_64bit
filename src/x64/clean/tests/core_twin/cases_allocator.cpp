// cases_allocator.cpp - own/shared/game_allocator.cpp against the frozen translation
// modules: own/shared/game_allocator.cpp own/shared/memory.cpp
// lifted: BD11F0 BD13A0 BD1570 BD15D0 BD1620 BD1680 BD1780 BD17A0 BD1000 415350
#include "../effects_twin/twin.h"
#include <algorithm>
#include <vector>
using namespace twin;

// the object: 12 MB. Its 10 MB of storage are never read or written, only their addresses are given out: they are left out of the memory, so a touch fails.
// All the rest (ring, sizes, counts, used, lock) is there and compared.
constexpr u32 kPool = 0x31000000, kRing = kPool + 4, kFirst = kPool + 0x200004, kLast = kPool + 0x200208, kCount = kPool + 0x20040C, kMost = kPool + 0x200410;
constexpr u32 kUsed = kPool + 0xB89A94, kLock = kPool + 0xB89A98, kDepth = kLock + 0x18;
constexpr u32 kPlaces = 0x80000, kMask = kPlaces - 1, kSizes = 129;
constexpr u32 kGone = 0x1090AA4, kPlace = 0x1090AAC, kRegistry = 0x1090AA0;
constexpr u32 kInit = 0xCE220C, kLeave = 0xCE2210, kDelete = 0xCE2214, kEnter = 0xCE2218;

constexpr Function kTake{0xBD11F0, "GameAllocator_AllocateBlock", 1, Pops::All, Gives::Eax};
constexpr Function kPut{0xBD1620, "GameAllocator_ReturnBlock", 2, Pops::All, Gives::Nothing};           // its caller BD17A0 gives no result, and none of that one's callers reads eax
constexpr Function kPutSmall{0xBD13A0, "GameAllocator_PushFreeBlock", 2, Pops::All, Gives::Nothing};    // its caller BD1620 does not read eax
constexpr Function kScriptsTake{0xBD1780, "GameAllocator_Allocate", 1, Pops::None, Gives::Eax}, kScriptsPut{0xBD17A0, "GameAllocator_Release", 2, Pops::None, Gives::Nothing};      // no caller of BD17A0 reads eax
constexpr Function kGet{0xBD1680, "GameAllocator_GetSingleton", 0, Pops::All, Gives::Eax};

using Act = std::function<void(Cpu&, Answer&)>;
static void imports(Act entered = {}, Act left = {}) {
    // p28: the lock as it is at the call, the count of its holders too
    m32(kEnter) = madeUp({"EnterCriticalSection", "x x p28", 1, Gives::Nothing, entered});
    m32(kLeave) = madeUp({"LeaveCriticalSection", "x x p28", 1, Gives::Nothing, left});
    m32(kInit) = madeUp({"InitializeCriticalSection", "x x p28", 1, Gives::Nothing, [](Cpu& c, Answer&) { for (u32 i = 0; i < 7; ++i) m32(argument(c, 0) + 4 * i) = 0x1C0000 + i; }});
    m32(kDelete) = madeUp({"DeleteCriticalSection", "x x p28", 1, Gives::Nothing});
}
static void bigObject() { bigArea(kPool, 0x210000); bigArea(kPool + 0xB80000, 0x10000); }
// the ring: a part for each size, one behind the other from a chance place on, with or without room between them
static void layOut() {
    bigObject();
    const u32 salt = number(0x10000000) * 4;
    for (u32 i = 0; i < kPlaces; ++i) m32(kRing + 4 * i) = salt + 16 * i;      // every place its own block
    const u32 most = oneOf<u32>({0, 1, 3, 40, 4000}), roomy = number(3), full = chance(0.15f) ? number(kSizes) : kSizes;
    u32 lengths[kSizes], gaps[kSizes], sum = 0, at = chance(0.3f) ? kPlaces - number(300) : number(kPlaces);
    for (u32 i = 0; i < kSizes; ++i) {
        lengths[i] = number(most + 1); gaps[i] = roomy == 0 ? 0 : roomy == 1 ? number(8) / 6 : number(60); sum += lengths[i] + gaps[i];
    }
    if (full < kSizes) lengths[full] += kPlaces - sum - number(3);             // no or hardly any place is left in the whole ring
    u32 blocks = 0;
    for (u32 i = 0; i < kSizes; ++i) {
        m32(kFirst + 4 * i) = at & kMask; m32(kLast + 4 * i) = (at + lengths[i] - 1) & kMask; at += lengths[i] + gaps[i]; blocks += lengths[i];
    }
    m32(kPool) = 0xD68204; m32(kCount) = blocks; m32(kMost) = blocks + (chance() ? 0 : number(5));
    m32(kUsed) = chance(0.1f) ? 0 : number(10000000); fill(kLock, 0x18); m32(kDepth) = chance(0.8f) ? 0 : number(3);
}
static u32 wrongSize() { return oneOf<u32>({1, 2, 3, 4, 16, 64, 128, 129, 1000, 0x7FFFFFFF, 0x80000000u, 0xFFFFFFFFu}); }
static void heap() {
    through(0xBD13A0);
    const u32 block = chance(0.2f) ? 0 : 0x40000000 + 16 * number(100000);     // 0: the heap has no more
    callee(0xBF9F1A, {"malloc", "x x i", 1, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = block; }, Pops::None});
    callee(0xBF9DC8, {"free", "x x i", 1, Gives::Nothing, {}, Pops::None});
}
// what another thread does to the pool while this one waits for the lock, and at once when the lock is free again: nothing may be read before or written after
static void otherThreads(bool busy) {
    if (!busy) return imports();
    const u32 taken = number(3), used = 4 * number(1000);
    imports([=](Cpu&, Answer&) { m32(kLast) = (m32(kLast) + taken) & kMask; m32(kUsed) += used; m32(kCount) += taken; m32(kMost) += taken / 2; },
            [=](Cpu&, Answer&) { m32(kLast) = (m32(kLast) - 1) & kMask; m32(kUsed) += used + 4; m32(kRing + 4 * m32(kLast)) ^= 0x55555550; --m32(kCount); });
}

TWIN(take) {
    layOut(); heap(); otherThreads(chance(0.4f));
    if (chance(0.3f)) m32(kLast) = (m32(kFirst) - 1) & kMask;                  // no free block of this size
    both(kTake, kPool, 0, {chance(0.75f) ? 0 : wrongSize()});
}
TWIN(put) {
    layOut(); heap(); otherThreads(chance(0.4f));
    if (chance(0.25f)) m32(kGone) = oneOf<u32>({1, 2, 0x100, 0x80000000u});
    both(kPut, kPool, 0, {chance(0.1f) ? 0 : 0x48000000 + 16 * number(1000), chance(0.75f) ? 0 : wrongSize()});
}
TWIN(putSmall) {
    layOut(); imports();
    const u32 block = arena(4), size = chance(0.2f) ? oneOf<u32>({0, 127, 128}) : number(kSizes); m32(block) = 0x48000000 + 16 * number(1000);
    if (chance(0.2f)) m32(kCount) = static_cast<u32>(-static_cast<s32>(number(4))), m32(kMost) = number(2);      // the counts have a sign
    both(kPutSmall, kRing, 0, {block, size});
}
TWIN(construct) {
    layOut(); imports(); m32(kPool) = number(1000); through(0xBD1000);
    both({0xBD1570, "GameAllocator_Construct", 0, Pops::All, Gives::Eax}, kPool, 0, {});
}
TWIN(destroy) {
    layOut(); imports(); m32(kPlace) = kPool; m32(kGone) = number(2);
    m32(kDepth) = oneOf<u32>({0, 0, 1, 2, 5, 0xFFFFFFFFu});
    both({0xBD15D0, "GameAllocator_Destroy", 0, Pops::All, Gives::Nothing}, kPool, 0, {});       // its caller BD1750 gives back the object, not eax
}

// the list of one-of-a-kind objects {allocator, first, last, limit, lock}; it, too, is made when first asked for
static u32 registry(bool made) {
    const u32 list = arena(0x14), lock = chance(0.8f) ? arena(0x1C) : 0;
    fill(list, 0x10); if (lock) fill(lock, 0x18);
    if (made) { m32(kRegistry) = list; m32(list + 0x10) = lock; }
    unreached(0x4153A3, "no memory for the 20 bytes of the list: the exe then reads the lock at address 10 and ends there");
    callee(0xBD0960, {"construct the list", "p20 x", 0, Gives::Eax, [=](Cpu&, Answer& r) { m32(list + 0x10) = lock; r.eax = list; }});
    callee(0xBD0C30, {"add to the list", "p20 x i", 1, Gives::Nothing});
    through(0x415350); through(0xBD1570); through(0xBD1000);
    return list;
}
static void newMemory(u32 list, bool fails) {
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer& r) { r.eax = argument(c, 0) == 0x14 ? list : fails ? 0 : kPool; }, Pops::None});
}
TWIN(getSingleton) {
    layOut();
    const u32 list = registry(chance(0.7f)), faster = chance(0.25f) ? 0x20000000 + 4 * number(1000) : 0;
    if (chance(0.25f)) m32(kPlace) = kPool;
    imports([=](Cpu&, Answer&) { if (faster) m32(kPlace) = faster; });         // another thread made it while this one waited
    newMemory(list, chance(0.25f));
    both(kGet, 0, 0, {});
}

TWIN(scripts) {                                                            // the two that Lua calls: the pool is made when it is not there yet
    layOut(); heap(); const u32 list = registry(chance(0.7f)); if (chance(0.75f)) m32(kPlace) = kPool;
    imports(); newMemory(list, false); through(0xBD11F0); through(0xBD1620); through(0xBD1680);
    const u32 size = chance() ? 0 : wrongSize();
    if (chance()) both(kScriptsTake, 0, 0, {size}); else both(kScriptsPut, 0, 0, {0x48000000 + 16 * number(1000), size});
}

// ---- long rows of calls from the first one on, which makes the allocator; blocks go out and come back, those of the other sizes straight into the ring
TWIN(longRow) {
    struct Call { u32 kind, size, which; };
    static bool longest = true;
    const u32 steps = longest ? 100000 : 200 + number(3000); longest = false;
    const bool crowded = chance(0.7f), emptyFirst = chance(0.8f);
    if (emptyFirst) bigObject(); else { layOut(); m32(kPlace) = kPool; m32(kDepth) = 0; }
    const u32 list = registry(emptyFirst ? chance() : true), block = arena(4);
    imports(); heap(); newMemory(list, false);
    std::vector<Call> calls(steps);
    for (Call& c : calls) c = {number(16), number(kSizes), number(1 << 20)};
    bothInTurn("a long row", [&](const Step& step) {
        std::vector<u32> out;
        u32 pool = step(kGet, 0, {}), fresh = 0x60000000;
        if (emptyFirst && crowded) {                                           // the parts side by side: every block that comes in moves the next ones
            for (u32 i = 0; i < kSizes; ++i) { m32(kFirst + 4 * i) = kPlaces - 60 + i; m32(kLast + 4 * i) = kPlaces - 61 + i; }
            for (u32 i = 0; i < kSizes; ++i) { m32(kFirst + 4 * i) &= kMask; m32(kLast + 4 * i) &= kMask; }
        }
        for (const Call& c : calls) {
            if (c.kind < 5) out.push_back(step(kTake, pool, {0}));
            else if (c.kind < 10 && !out.empty()) { const u32 i = c.which % out.size(); step(kPut, pool, {out[i], 0}); out[i] = out.back(); out.pop_back(); }
            else if (c.kind < 14) { m32(block) = fresh += 16; step(kPutSmall, pool + 4, {block, c.size}); }
            else if (c.kind == 14) { const u32 heapBlock = step(kTake, pool, {c.size + 1}); step(kPut, pool, {heapBlock, c.size + 1}); }
            else pool = step(kGet, 0, {});
        }
    });
}
