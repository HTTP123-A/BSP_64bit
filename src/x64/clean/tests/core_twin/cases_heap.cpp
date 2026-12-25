// cases_heap.cpp - malloc, free, operator new (own/runtime_library/heap.cpp) and the random numbers of a thread (own/shared/random.cpp) against the frozen translation
// modules: own/runtime_library/heap.cpp own/runtime_library/locks.cpp own/shared/random.cpp
// lifted: BF9F1A BF9DC8 BF9E1E BF9E56 BF9E9C BF681B BF55BE BF65AC BF6989 C07C00 C07C45 C11C21 C11B31 BD2F40 BD2FC0
// What an exception does on its way through these functions, and the throw of operator new: tests/crt_twin/cases_heap.cpp (it has the exe's handlers).
#include "../effects_twin/twin.h"
#include <vector>
using namespace twin;
#define DIRECT(VA) extern "C" void k3_00##VA(x32::Cpu& c) { x32::call(c, 0x##VA##u); }   // our C++ calls our C++ directly there: the twin answers it as it answers the exe
DIRECT(BA2C20) DIRECT(BD2ED0)

constexpr u32 kHeapAlloc = 0xCE20F8, kHeapFree = 0xCE20FC, kLastError = 0xCE2258, kEnter = 0xCE2218, kLeave = 0xCE2210;
constexpr u32 kProcessHeap = 0x109E1BC, kHeapKind = 0x109ED7C, kSmallLimit = 0x109ED6C, kNewMode = 0x109E314, kLocks = 0xE16478, kLockCount = 36;
constexpr Function kMalloc{0xBF9F1A, "malloc", 1, Pops::None, Gives::Eax};
constexpr Function kNew[2] = {{0xBF681B, "operator new", 1, Pops::None, Gives::Eax}, {0xBF55BE, "operator new[]", 1, Pops::None, Gives::Eax}};
constexpr Function kFree[3] = {{0xBF9DC8, "free", 1, Pops::None, Gives::Nothing}, {0xBF65AC, "operator delete", 1, Pops::None, Gives::Nothing}, {0xBF6989, "operator delete[]", 1, Pops::None, Gives::Nothing}};

// the library and Windows around the heap. tries: how often there is no memory before there is some; helps: how often the new handler says "try again"
static void library(u32 tries, u32 helps) {
    for (u32 va : {0xBF9F1A, 0xBF9DC8, 0xBF9E1E, 0xBF9E56, 0xBF9E9C, 0xBF681B, 0xBF65AC, 0xC07C00, 0xC07C45, 0xC11C21, 0xC11B31}) through(va);
    const char* const thrown = "operator new without memory throws: tests/crt_twin/cases_heap.cpp reaches it";
    unreached(0xBF683F, thrown); unreached(0xBF6866, thrown);
    unreached(0xC11C47, "the lock of the heap is made at the start of the program (C11A93), nobody takes it before");
    const u32 count = arena(12), error = arena(4), sections = arena(24 * kLockCount);    // count: calls so far, in memory so that both sides begin at 0
    m32(error) = 7777; for (u32 i = 0; i < kLockCount; ++i) m32(kLocks + 8 * i) = sections + 24 * i; m32(kProcessHeap) = 0x4EA90000; m32(kHeapKind) = oneOf<u32>({1, 1, 1, 2, 3, 3, 3}); m32(kSmallLimit) = oneOf<u32>({0, 100, 1016}); m32(kNewMode) = number(2);
    const u32 again = chance(0.3f) ? oneOf<u32>({1, 2, 3}) : 0, block = 0x40000000 + 16 * number(100000), osError = oneOf<u32>({0, 1, 2, 5, 6, 8, 18, 19, 36, 37, 87, 188, 202, 203, 487, 1816});
    const u32 small = chance() ? 0x20000010 + 16 * number(1000) : 0, freed = chance(0.6f);
    m32(kHeapAlloc) = madeUp({"HeapAlloc", "x x i i i", 3, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = m32(count)++ < tries ? 0 : block; }});
    m32(kHeapFree) = madeUp({"HeapFree", "x x i i i", 3, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = freed; }});
    m32(kLastError) = madeUp({"GetLastError", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = osError; }, Pops::All, false});
    m32(kEnter) = madeUp({"EnterCriticalSection", "x x i", 1, Gives::Nothing});
    m32(kLeave) = madeUp({"LeaveCriticalSection", "x x i", 1, Gives::Nothing});
    callee(0xBFFB8B, {"errno", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = error; }, Pops::None, false});      // not logged: the exe asks twice for the same place
    callee(0xBFFB50, {"errno of a Windows error", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& r) { r.eax = 100 + argument(c, 0); }, Pops::None});
    // the new handler may change what the next try finds
    callee(0xC055B1, {"new handler", "x x i", 1, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = m32(count + 4)++ < helps ? 1 + again : 0; if (again) { m32(kHeapKind) = again; m32(kProcessHeap) += 0x10000; } }, Pops::None});
    callee(0xC12968, {"small block", "x x i", 1, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = small; }, Pops::None});
    callee(0xC11D3D, {"region of a small block", "x x i", 1, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = small ? 0x20000000 : 0; }, Pops::None});
    callee(0xC11D68, {"free a small block", "x x i i", 2, Gives::Nothing, {}, Pops::None});
    callee(0xC05B68, {"banner", "x x", 0, Gives::Nothing, {}, Pops::None});
    callee(0xC059A8, {"message", "x x i", 1, Gives::Nothing, {}, Pops::None});
    callee(0xBFBA53, {"end of the program", "x x i", 1, Gives::Nothing, [](Cpu&, Answer&) { m32(kProcessHeap) = 0x4EA90000; }, Pops::None});      // the real one does not come back
}
static u32 anySize() { return chance(0.6f) ? number(2000) : oneOf<u32>({0, 1, 15, 16, 17, 100, 101, 1016, 1017, 0x7FFFFFFF, 0x80000000u, 0xFFFFFFD1u, 0xFFFFFFDFu, 0xFFFFFFE0u, 0xFFFFFFE1u, 0xFFFFFFFFu}); }

TWIN(malloc) {
    const u32 tries = chance(0.5f) ? 0 : 1 + number(3); library(tries, number(4));
    if (chance(0.1f)) m32(kProcessHeap) = 0;
    both(kMalloc, 0, 0, {anySize()});
}
TWIN(operatorNew) {
    const u32 tries = number(4); library(tries, 1000);                     // the handler helps until there is memory
    u32 size = anySize(); if (size > 0xFFFFFFE0u) size = 0xFFFFFFE0u;      // more is never there: the exe asks for ever
    both(kNew[number(2)], 0, 0, {size});
}
TWIN(free) { library(0, 0); both(kFree[number(3)], 0, 0, {chance(0.15f) ? 0 : 0x40000000 + 8 * number(100000)}); }
TWIN(unlockHeap) { library(0, 0); both({0xBF9E1E, "the __finally of free", 0, Pops::None, Gives::Nothing}, 0, 0, {}); }
TWIN(longRow) {                                                            // blocks come and go; the kind of the heap stays, as in the game
    library(0, 0);
    struct Call { u32 kind, size; }; std::vector<Call> calls(500); for (Call& c : calls) c = {number(8), number(3000)};
    bothInTurn("a long row", [&](const Step& step) {
        std::vector<u32> out;
        for (const Call& c : calls) {
            if (c.kind == 0) out.push_back(step(kMalloc, 0, {c.size}));
            else if (c.kind < 4) out.push_back(step(kNew[c.kind & 1], 0, {c.size}));
            else if (!out.empty()) { step(kFree[c.kind % 3], 0, {out.back()}); out.pop_back(); }
        }
    });
}

// ---- random numbers. The generator is a made-up address: only its two flags are read, and only by the exe
static u32 draws(u32 bits) {
    const u32 generator = arena(0x9C8); fill(generator, 0x9C8);
    m8(generator + 0x9C5) = chance() ? 0 : 1 + number(255); if (m8(generator + 0x9C5)) m8(generator + 0x9C4) = 1 + number(255);
    callee(0xBD2ED0, {"generator of the thread", "i x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = generator; }});
    callee(0xBA2C20, {"next number", "i x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = bits; }});
    unreached(0xBD2F60, "not allowed for this thread: the exe writes to address 0 to end the program; BA2C20, which we call next, does the same first");
    return bits;
}
static u32 anyBits() { return chance(0.7f) ? number(0x10000) << 16 | number(0x10000) : oneOf<u32>({0, 1, 0x7FFFFFFF, 0x80000000u, 0x80000001u, 0xFFFFFF7Fu, 0xFFFFFF80u, 0xFFFFFFFFu, 0x01000001, 0x81000001u}); }
TWIN(randomBits) { draws(anyBits()); both({0xBD2FC0, "RandomThreads_NextU32", 0, Pops::All, Gives::Eax}, number(2), 0, {}); }
TWIN(randomShare) { draws(anyBits()); both({0xBD2F40, "RandomThreads_DrawUnsignedFraction", 0, Pops::All, Gives::Float}, number(2), 0, {}); }
