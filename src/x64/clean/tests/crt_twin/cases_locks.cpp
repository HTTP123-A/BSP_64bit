// cases_locks.cpp - locks.cpp: numbered locks and the memory calls.
#include "world.h"
using namespace crt_twin;
namespace {
constexpr u32 kTable = 0xE16478, kHeapKind = 0x109ED7C, kProcessHeap = 0x109E1BC, kNewMode = 0x109E314, kLongestWait = 0x109DE30, kLimit = 0x109ED6C;
void firstLocks() { m32(kProcessHeap) = 0x4EA9; compare({0xC11A93, "makeFirstLocks"}, {}); }
}
TWIN(first_locks) { m32(kProcessHeap) = 0x4EA9; if (chance(0.4)) failNext("section", number(14)); compare({0xC11A93, "makeFirstLocks"}, {}); }
TWIN(make_lock) {
    firstLocks(); if (chance(0.2)) { m32(kProcessHeap) = 0; stub(0xC05B68, "banner", 0, Pops::None); stub(0xC059A8, "message", 1, Pops::None); stub(0xBFBA53, "exitProcess", 1, Pops::None); }
    if (chance(0.3)) failNext("memory"); if (chance(0.3)) failNext("section");
    const u32 n = number(36); if (chance(0.2)) stub(0xCE2218, "x", 0, Pops::None);
    if (chance(0.25)) { static u32 raced; raced = kTable + 8 * n; stub(m32(0xCE2218), "Enter", 1, Pops::All, [](Call&) { m32(raced) = 0x30000100; return 0u; }); }      // another thread makes it meanwhile
    compare({0xC11B5E, "makeLock"}, {n}); compare({0xC11B5E, "makeLock"}, {n});
}
TWIN(lock) { firstLocks(); if (chance(0.2)) { failNext("section"); m32(kTable + 8 * 5) = 0; } const u32 n = chance(0.3) ? 5 : number(36); if (n != 5 || chance(0.5)) compare({0xC11C21, "lock", Pops::None, Gives::Nothing}, {n}); compare({0xBFBA68, "lockExit", Pops::None, Gives::Nothing}, {}); compare({0xBFBA71, "unlockExit", Pops::None, Gives::Nothing}, {}); }
TWIN(start_section) { compare({0xBF62BE, "startSectionPlain", Pops::None, Gives::Nothing}, {arena(24)}); }
TWIN(waiting) {
    m32(kProcessHeap) = 0x4EA9; m32(kLongestWait) = oneOf<u32>({0, 0, 500, 1000, 2500, 0xFFFFFFFF});
    for (u32 i = 0, n = number(5); i < n; ++i) failNext("memory", i);
    const u32 bytes = number(300); const u32 a = compare({0xC0481A, "allocateWaiting"}, {bytes});
    for (u32 i = 0, n = number(5); i < n; ++i) failNext("memory", i);
    compare({0xC048A2, "reallocateWaiting"}, {a, chance(0.2) && a ? 0 : number(400) + 1});
    for (u32 i = 0, n = number(5); i < n; ++i) failNext("memory", i);
    compare({0xC0485A, "allocateZeroWaiting"}, {number(20), number(30)});
}
TWIN(allocate_zero) {
    firstLocks(); static int asks; asks = 0;
    m32(kHeapKind) = oneOf<u32>({1, 3, 3}); m32(kLimit) = oneOf<u32>({0, 100, 1000}); m32(kNewMode) = number(2);
    stub(0xC055B1, "askNewHandler", 1, Pops::None, [](Call&) { return number(2); }); stub(0xC12968, "smallBlock", 1, Pops::None, [](Call& k) { return chance(0.5) ? 0x30020000u : 0u; });
    for (u32 i = 0, n = number(3); i < n; ++i) failNext("memory", i);
    const u32 error = arena(4), count = oneOf<u32>({0, 1, 3, 17, 0x10000, 0xFFFFFFFF}), size = oneOf<u32>({0, 1, 16, 33, 0x10000, 0xFFFFFFE0, 0xFFFFFFF0});
    arena(0x20000 > 0 ? 0x21000 : 0);
    compare({0xC1C50F, "allocateZero"}, {count, size, chance(0.3) ? 0 : error});
    for (u32 i = 0, n = number(3); i < n; ++i) failNext("memory", i);
    compare({0xC1C62D, "allocateZeroPlain"}, {count, size});
}
TWIN(size_of_block) {
    firstLocks(); m32(kHeapKind) = oneOf<u32>({1, 3, 3}); stub(0xC11D3D, "findSmall", 1, Pops::None, [](Call&) { return number(2); });
    const u32 a = compare({0xC0481A, "allocateWaiting"}, {number(100)}); const u32 small = arena(32); m32(small + 12) = 9 + number(500);
    compare({0xC07B5C, "sizeOfBlock"}, {oneOf<u32>({0, a, small + 16})});
}
