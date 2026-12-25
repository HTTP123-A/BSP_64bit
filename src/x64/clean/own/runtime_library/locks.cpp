// locks.cpp - the numbered locks of the C library (a table of 36, some made at the start, the others at their first use) and its memory calls that wait
// and try again when Windows has no memory (_maxwait, 0 in the game: they give up at once).
#include "own/runtime_library/library.h"

namespace runtime_library {
namespace {
constexpr s32 kNoLock = 17;                                       // number of the message

constexpr u32 kFirstWait = 1000;                                   // milliseconds, one second more after each try
template <class F> void* waitFor(F take) {
    for (u32 wait = 0;;) {
        void* memory = take();
        const u32 longest = *state::longestWait;
        if (memory || !longest) return memory;
        system(var::import::kernel32_Sleep, {wait});
        wait += kFirstWait;
        if (wait > *state::longestWait) return nullptr;
    }
}

// C1C50F
// _calloc_impl
void* allocateZero(u32 count, u32 size, s32* error) {
    constexpr u32 kHeapZeroMemory = 8;
    if (count && kMostBytes / count < size) { refuse(kNoMemory); return nullptr; }
    const u32 wanted = count * size;
    u32 bytes = wanted ? wanted : 1;
    for (;;) {
        void* memory = nullptr;
        if (bytes <= kMostBytes) {
            if (*state::heapKind == kSmallBlockHeap) {
                bytes = (bytes + 15) & ~15u;
                memory = takeSmallBlock(wanted);
                if (memory) std::memset(memory, 0, wanted);
            }
            if (!memory) memory = system<void*>(var::imports::heapAlloc, {*state::processHeap, kHeapZeroMemory, bytes});
        }
        if (memory) return memory;
        if (!*state::newHandlerForMalloc || !library(fn::crt::askNewHandler, {bytes})) {
            if (error) *error = kNoMemory;
            return nullptr;
        }
    }
}

// BF62BE
void startSectionPlain(CriticalSection* section) { system(var::scene::startLock, {section}); }

// BFBA68, BFBA71
void lockExit() { lock(kLockExit); }
void unlockExit() { unlock(kLockExit); }
}  // namespace

// C11A93
// _mtinitlocks: makes the locks that must exist before the first thread
u32 makeFirstLocks() {
    CriticalSection* place = &*state::lockStorage;
    for (u32 i = 0; i < kLockCount; ++i) {
        NumberedLock& entry = numberedLock(i);
        if (entry.startedAhead != 1) continue;
        setRef(entry.section, place++);
        if (!startSection(entry.section.get())) { entry.section.address = 0; return 0; }
    }
    return 1;
}

// C11B5E
// _mtinitlocknum
u32 makeLock(u32 number) {
    if (!*state::processHeap) exitWithoutHeap();
    NumberedLock& entry = numberedLock(number);
    if (entry.section) return 1;
    CriticalSection* fresh = static_cast<CriticalSection*>(allocateWaiting(sizeof(CriticalSection)));
    if (!fresh) { errorNumber() = kNoMemory; return 0; }
    return whileLocked(kLockMakesLock, [&]() -> u32 {
        if (entry.section) { release(fresh); return 1; }           // another thread was faster
        if (!startSection(fresh)) { release(fresh); errorNumber() = kNoMemory; return 0; }
        setRef(entry.section, fresh);
        return 1;
    });
}

// C11C21
void lock(u32 number) {
    if (!numberedLock(number).section && !makeLock(number)) library(fn::crt::exitWithMessage, {kNoLock});
    enterSection(numberedLock(number).section.get());
}

// C0481A, C0485A, C048A2
void* allocateWaiting(u32 bytes) { return waitFor([=] { return allocate(bytes); }); }
void* allocateZeroWaiting(u32 count, u32 size) { return waitFor([=] { return allocateZero(count, size, nullptr); }); }
void* reallocateWaiting(void* memory, u32 bytes) {
    if (!bytes) return library<void*>(fn::crt::reallocate, {memory, bytes});       // that frees it
    return waitFor([=] { return library<void*>(fn::crt::reallocate, {memory, bytes}); });
}

// C1C62D
void* allocateZeroPlain(u32 count, u32 size) {
    s32 error = 0;
    void* memory = allocateZero(count, size, &error);
    if (!memory && error) errorNumber() = error;
    return memory;
}

// C07B5C
s32 sizeOfBlock(void* memory) {
    if (!memory) { refuse(kInvalid); return -1; }
    if (*state::heapKind == kSmallBlockHeap) {
        constexpr s32 kHeader = 9;                                 // the word before a small block: its size with the header, the lowest bit = in use
        s32 size = 0;
        const bool isSmall = whileLocked(kLockHeap, [&] {
            if (!library(fn::crt::smallBlockFind, {memory})) return false;
            size = static_cast<s32*>(memory)[-1] - kHeader;
            return true;
        });
        if (isSmall) return size;
    }
    return system<s32>(var::imports::heapSize, {*state::processHeap, 0, memory});
}

namespace {
x32::Rep rows[] = {
    {0xC11A93, "runtime_locks", "makeFirstLocks", GAME_CDECL(makeFirstLocks)},
    {0xC11B5E, "runtime_locks", "makeLock", GAME_CDECL(makeLock)},
    {0xC11C21, "runtime_locks", "lock", GAME_CDECL(lock)},
    {0xBFBA68, "runtime_locks", "lockExit", GAME_CDECL(lockExit)},
    {0xBFBA71, "runtime_locks", "unlockExit", GAME_CDECL(unlockExit)},
    {0xBF62BE, "runtime_locks", "startSectionPlain", GAME_CDECL(startSectionPlain)},
    {0xC0481A, "runtime_locks", "allocateWaiting", GAME_CDECL(allocateWaiting)},
    {0xC0485A, "runtime_locks", "allocateZeroWaiting", GAME_CDECL(allocateZeroWaiting)},
    {0xC048A2, "runtime_locks", "reallocateWaiting", GAME_CDECL(reallocateWaiting)},
    {0xC1C50F, "runtime_locks", "allocateZero", GAME_CDECL(allocateZero)},
    {0xC1C62D, "runtime_locks", "allocateZeroPlain", GAME_CDECL(allocateZeroPlain)},
    {0xC07B5C, "runtime_locks", "sizeOfBlock", GAME_CDECL(sizeOfBlock)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace runtime_library
