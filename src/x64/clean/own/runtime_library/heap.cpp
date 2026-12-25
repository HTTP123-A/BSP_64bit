// heap.cpp - malloc, free and operator new: all memory of the game comes through here, a good part of it many times in every frame.
// The blocks come from the heap of Windows. The library can also cut them out of regions of its own (the "small block heap" of Visual C++ 6); it does so only
// when the environment variable __MSVCRT_HEAP_SELECT asks for it at the start. That heap stays with the game's functions (__sbh_...); its lock is held here.
// malloc and free of the exe lay a frame for exceptions, free with every call. Ours need none: a C++ object lets go of the lock (whileLocked).
#include "own/runtime_library/library.h"

namespace runtime_library {
void exitWithoutHeap() {
    constexpr s32 kNoHeapMessage = 30;
    constexpr u32 kExitCode = 255;
    library(fn::crt::writeBanner);
    library(fn::crt::writeMessage, {kNoHeapMessage});
    library(fn::crt::exitProcess, {kExitCode});
}

// _V6_HeapAlloc (BF9E56). null = too big for this heap, or it is full
void* takeSmallBlock(u32 bytes) {
    if (bytes > *state::smallBlockLimit) return nullptr;
    return whileLocked(kLockHeap, [bytes] { return library<void*>(fn::crt::smallBlockAllocate, {bytes}); });
}

namespace {
void* takeFromHeap(u32 bytes) {
    if (!*state::processHeap) exitWithoutHeap();
    const s32 kind = *state::heapKind;
    if (kind == kSmallBlockHeap) {
        if (void* block = takeSmallBlock(bytes)) return block;
    }
    u32 wanted = bytes ? bytes : 1;                                // 0 bytes: a block, too, with an address of its own
    if (kind != kSystemHeap) wanted = (wanted + 15) & ~15u;
    return system<void*>(var::imports::heapAlloc, {*state::processHeap, 0, wanted});
}
bool newHandlerMadeRoom(u32 bytes) { return library(fn::crt::askNewHandler, {bytes}) != 0; }

void* noMemory() {
    errorNumber() = kNoMemory;
    return nullptr;
}

// BF9F1A
// malloc: null and errno when there is no memory
void* allocateBlock(u32 bytes) {
    if (bytes > kMostBytes) {
        newHandlerMadeRoom(bytes);                                 // sic: asked, but no answer could help
        return noMemory();
    }
    for (;;) {
        if (void* block = takeFromHeap(bytes)) return block;
        if (!*state::newHandlerForMalloc || !newHandlerMadeRoom(bytes)) return noMemory();
    }
}

// false: the block does not lie in a region of the small block heap
bool releaseSmallBlock(void* block) {
    return whileLocked(kLockHeap, [block] {
        void* region = library<void*>(fn::crt::smallBlockFind, {block});
        if (region) library(fn::crt::smallBlockRelease, {region, block});
        return region != nullptr;
    });
}

// BF9DC8, BF65AC, BF6989
// free, and the two jumps to it that stand for operator delete and delete[]
void releaseBlock(void* block) {
    if (!block) return;
    if (*state::heapKind == kSmallBlockHeap && releaseSmallBlock(block)) return;
    if (system(var::imports::heapFree, {*state::processHeap, 0, block})) return;
    s32& error = errorNumber();
    error = library<s32>(fn::crt::errorOfOsError, {lastError()});
}

// BF9E1E
// the __finally of the exe's free
void unlockHeap() { unlock(kLockHeap); }

// throws the exe's std::bad_alloc: a copy of one that is made when it is first needed
void throwBadAllocation() {
    constexpr u32 kMade = 1;
    BadAllocation& first = *state::badAllocation;
    if (!(*state::badAllocationMade & kMade)) {
        *state::badAllocationMade |= kMade;
        call(fn::crt::makeBadAllocation, &first);
        library(fn::scene::atEnd, {fn::crt::endBadAllocation});
    }
    BadAllocation thrown;
    call(fn::other::exception_00bf63a6, &thrown, {&first});        // the copy constructor of the base class, so the table is set after it
    thrown.table = var::rdata::rdata_D6923C;
    library(fn::other::fn_BF6885, {&thrown, var::rdata::rdata_E03CC0});     // _CxxThrowException
}

// BF681B, BF55BE
// operator new, and the jump to it that stands for new[]. Never null
void* newMemory(u32 bytes) {
    for (;;) {
        if (void* block = allocateBlock(bytes)) return block;
        if (newHandlerMadeRoom(bytes)) continue;
        throwBadAllocation();
        return nullptr;                                            // nobody comes here
    }
}

x32::Rep rows[] = {
    {0xBF9F1A, "runtime_heap", "allocateBlock", GAME_CDECL(allocateBlock)},
    {0xBF9DC8, "runtime_heap", "releaseBlock", GAME_CDECL(releaseBlock)},
    {0xBF65AC, "runtime_heap", "releaseBlock", GAME_CDECL(releaseBlock)},
    {0xBF6989, "runtime_heap", "releaseBlock", GAME_CDECL(releaseBlock)},
    {0xBF9E1E, "runtime_heap", "unlockHeap", GAME_CDECL(unlockHeap)},
    {0xBF681B, "runtime_heap", "newMemory", GAME_CDECL(newMemory)},
    {0xBF55BE, "runtime_heap", "newMemory", GAME_CDECL(newMemory)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace runtime_library
