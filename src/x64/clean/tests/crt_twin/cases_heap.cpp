// cases_heap.cpp - heap.cpp: malloc, free, operator new; frames.cpp: the frame of a function with __try. The heap itself is that of the small Windows (world.cpp),
// the functions of the small block heap are answered here. What every malloc and free of the game does, in long rows: tests/core_twin/cases_heap.cpp.
#include "common.h"
using namespace crt_twin;
namespace {
constexpr u32 kSmall = 0x30020000, kRegion = 0x20000000;           // kSmall: a block that the small block heap gives
const Function kMalloc{0xBF9F1A, "allocateBlock"}, kNew{0xBF681B, "newMemory"}, kNewArray{0xBF55BE, "newMemory[]"}, kUnlock{0xBF9E1E, "unlockHeap", Pops::None, Gives::Nothing};
const Function kFree[3] = {{0xBF9DC8, "releaseBlock", Pops::None, Gives::Nothing}, {0xBF65AC, "releaseBlock, delete", Pops::None, Gives::Nothing}, {0xBF6989, "releaseBlock, delete[]", Pops::None, Gives::Nothing}};
// throws: an exception goes through while the lock is held
void realHeap(u32 kind, bool throws = false) {
    startLibrary(); unstub(0xBF9F1A); unstub(0xBF9DC8); compare({0xC11A93, "makeFirstLocks"}, {}); compare({0xC11B5E, "makeLock"}, {4});
    word(var::crt::heapKind) = kind; word(var::crt::smallBlockLimit) = oneOf<u32>({0, 100, 1016}); word(var::crt::newHandlerForMalloc) = number(2);
    static u32 found; found = chance(0.6) ? kRegion : 0;
    const auto answer = [throws](u32 value) { return [throws, value](Call& k) -> u32 { if (throws) throwNow(k.c); return value; }; };
    stub(0xC12968, "smallBlock", 1, Pops::None, answer(found ? kSmall : 0));
    stub(0xC11D68, "releaseSmall", 2, Pops::None, answer(0));
    if (throws && chance(0.5)) stub(0xC11D3D, "findSmall", 1, Pops::None, answer(0));
    else stub(0xC11D3D, "findSmall", 1, Pops::None, [](Call&) { return found; });
    stub(0xC055B1, "askNewHandler", 1, Pops::None, [](Call&) { return number(3) ? 1u : 0u; });
}
u32 anySize() { return oneOf<u32>({0, 1, 15, 16, 17, 100, 101, 1016, 1017, 0xFFFFFFE0u, 0xFFFFFFE1u, 0xFFFFFFFFu, number(2000), number(2000), number(2000)}); }
void failSome() { for (u32 i = 0, n = number(4); i < n; ++i) failNext("memory", i); }
}
TWIN(heap_malloc_free) {
    realHeap(oneOf<u32>({1, 2, 3, 3})); failSome();
    const u32 block = compare(kMalloc, {anySize()}); windows.failures.clear();
    if (chance(0.2)) { word(var::crt::processHeap) = 0; stub(0xC05B68, "banner", 0, Pops::None); stub(0xC059A8, "message", 1, Pops::None); stub(0xBFBA53, "exitProcess", 1, Pops::None, [](Call& k) -> u32 { endNow(k.c); }); compare(kMalloc, {number(99)}); return; }
    if (block == kSmall && word(var::crt::heapKind) != 3) return;
    if (chance(0.3)) { windows.lastError = oneOf<u32>({0, 2, 5, 6, 8, 87, 487}); stub(m32(0xCE20FC), "HeapFree", 3, Pops::All, [](Call&) { return 0u; }); }      // a broken heap
    if (block != kSmall || word(var::crt::heapKind) == 3) { stub(m32(0xCE20FC), "HeapFree", 3, Pops::All, [refuses = chance(0.3)](Call&) { return refuses ? 0u : 1u; }); compare(kFree[number(3)], {chance(0.1) ? 0 : block}); }
}
TWIN(heap_exception_with_lock) {                                                               // the lock must be let go
    realHeap(3, true); word(var::crt::smallBlockLimit) = 1016; stub(m32(0xCE20FC), "HeapFree", 3, Pops::All, [](Call&) { return 1u; });
    if (chance(0.4)) compare(kMalloc, {number(1017)}); else compare(kFree[number(3)], {kSmall});
}
TWIN(heap_unlock) { realHeap(3); compare(kUnlock, {}); }
TWIN(heap_operator_new) {
    realHeap(oneOf<u32>({1, 1, 3})); failSome(); if (chance(0.5)) failSome();
    if (chance(0.5)) {                                                                        // bad_alloc is made already; the text may belong to it, the copy then gets one of its own
        const u32 first = var::crt::badAllocation; word(var::crt::badAllocationMade) = 1; word(first) = 0xD6923C; word(first + 4) = chance(0.8) ? text("bad allocation") : 0; word(first + 8) = number(2);
    }
    stub(0xBF6FF5, "atExit", 1, Pops::None);
    stub(0xBF6885, "throwObject", 2, Pops::All, [](Call& k) -> u32 {
        const u32 object = k.word(0), said = m32(object + 4); note("object", {m32(object), said, m32(object + 8)}); if (said) note("text", {m32(said), m32(said + 4)}); throwNow(k.c); });
    const u32 size = anySize(); compare(chance(0.5) ? kNew : kNewArray, {size > 0xFFFFFFE0u ? number(100) : size});
}
// ---- the frame of a function with __try
TWIN(frame_laid) {
    Registers r; for (u32* w : {&r.eax, &r.ecx, &r.edx, &r.ebx, &r.ebp, &r.esi, &r.edi}) *w = number(0xFFFFFFFF);
    word(var::crt::securityCookie) = chance(0.5) ? 0xBB40E64E : number(0xFFFFFFFF);
    compare({0xC07C00, "layFrameOfCaller", Pops::None, Gives::Stack}, {0xE02DF0 + 16 * number(50), 8 + 4 * number(60)}, r);
}
TWIN(frame_taken) {
    const u32 base = stackBytes(0x40) + 0x30; Registers r; r.ebp = base; r.eax = number(0xFFFFFFFF); r.edx = number(0xFFFFFFFF);
    word(base) = number(0xFFFFFFFF); word(base - 16) = chance(0.3) ? 0xFFFFFFFF : base + 4 * number(1000);
    ignore(base, 4);                                                                          // below esp at the end: the exe uses it for its return address once more
    compare({0xC07C45, "takeFrameOfCaller", Pops::None, Gives::Stack}, {number(0xFFFFFFFF), number(0xFFFFFFFF), number(0xFFFFFFFF), number(0xFFFFFFFF)}, r);
}
TWIN(frame_of_the_exe) {                                                                      // realloc is still the exe's: it lays our frame, and its __finally must find it
    realHeap(3, chance(0.5)); unstub(0xBFDCEC); stub(0xC12232, "resizeSmall", 3, Pops::None, [](Call&) { return 1u; });
    stub(0xC11D3D, "findSmall", 1, Pops::None, [throws = chance(0.5)](Call& k) -> u32 {
        const u32 frame = m32(x32::g_fs); note("frame", {m32(frame), m32(frame + 4), m32(frame + 8), m32(frame + 12), frame - m32(frame - 8), k.c.ebp - frame, m32(k.c.ebp + 8), m32(k.c.ebp + 12)}); if (throws) throwNow(k.c); return kRegion; });
    word(var::crt::smallBlockLimit) = 1016; word(var::crt::longestWait) = 0; compare({0xC048A2, "reallocateWaiting"}, {kSmall, 1 + number(1000)});
}
