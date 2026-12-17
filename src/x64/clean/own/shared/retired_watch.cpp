// retired_watch.cpp - see retired_watch.h. Windows only; elsewhere retire() only records the range.
#include "retired_watch.h"
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <vector>
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <tlhelp32.h>
#endif

#if defined(_WIN32)
namespace ultra { void IniString(const char*, const char*, const char*, char*, unsigned); }   // bsp_ultra.ini of the game
#endif

namespace game {
namespace {
struct Range { std::uint32_t address, bytes; const char* name; };
std::vector<Range>& ranges() { static std::vector<Range> list; return list; }
std::mutex& lock() { static std::mutex m; return m; }

#if defined(_WIN32)
constexpr int kDebugSlots = 4, kMostLines = 256;
std::FILE* logFile = nullptr;
volatile LONG lines = 0;
bool useGuards = false;
thread_local std::uint32_t guardToRestore = 0;

bool onGuardedPage(std::uint64_t address) {
    for (const Range& r : ranges()) if (address >= (r.address & ~0xFFFull) && address < ((static_cast<std::uint64_t>(r.address) + r.bytes + 0xFFF) & ~0xFFFull)) return true;
    return false;
}
const Range* rangeOf(std::uint64_t address) {
    for (const Range& r : ranges()) if (address >= r.address && address < static_cast<std::uint64_t>(r.address) + r.bytes) return &r;
    return nullptr;
}
void note(const Range* range, std::uint64_t address, std::uint64_t code, const char* how) {
    if (!logFile || InterlockedIncrement(&lines) > kMostLines) return;
    HMODULE module = nullptr;
    char name[MAX_PATH] = "?";
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(code), &module))
        GetModuleFileNameA(module, name, sizeof name);
    std::fprintf(logFile, "retired %s %08llX %s by code %016llX (%s+%llX) thread %lu\n", range ? range->name : "?", static_cast<unsigned long long>(address), how,
                 static_cast<unsigned long long>(code), name, static_cast<unsigned long long>(code - reinterpret_cast<std::uint64_t>(module)), GetCurrentThreadId());
    std::fflush(logFile);
}
void protectGuards() {
    for (const Range& r : ranges()) {
        DWORD old;
        VirtualProtect(reinterpret_cast<void*>(static_cast<std::uintptr_t>(r.address)), r.bytes, PAGE_READWRITE | PAGE_GUARD, &old);
    }
}
LONG CALLBACK onException(EXCEPTION_POINTERS* e) {
    const DWORD code = e->ExceptionRecord->ExceptionCode;
    CONTEXT* c = e->ContextRecord;
    if (code == STATUS_GUARD_PAGE_VIOLATION && useGuards && onGuardedPage(e->ExceptionRecord->ExceptionInformation[1])) {   // stacks have guard pages, too
        const std::uint64_t address = e->ExceptionRecord->ExceptionInformation[1];
        if (const Range* range = rangeOf(address)) note(range, address, c->Rip, e->ExceptionRecord->ExceptionInformation[0] ? "written" : "read");
        guardToRestore = 1;                                      // the guard is gone for this one access: step over it, then guard again
        c->EFlags |= 0x100;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (code == EXCEPTION_SINGLE_STEP) {
        bool ours = false;
        if (guardToRestore) { guardToRestore = 0; protectGuards(); ours = true; }
        const DWORD64 hits = c->Dr6 & 0xF;
        if (hits && !useGuards) {
            for (int slot = 0; slot < kDebugSlots; ++slot) {
                if (!(hits & (1ull << slot))) continue;
                const std::uint64_t address = (&c->Dr0)[slot];
                note(rangeOf(address), address, c->Rip, "touched");
            }
            c->Dr6 = 0;
            ours = true;
        }
        if (ours) return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
// The debug registers belong to each thread: the watcher sets them on every thread of the game now and on new threads later.
void armThreads() {
    std::uint64_t slot[kDebugSlots] = {};
    int used = 0;
    for (const Range& r : ranges())
        for (std::uint32_t a = r.address & ~3u; a < r.address + r.bytes && used < kDebugSlots; a += 4) slot[used++] = a;
    DWORD64 control = 0;
    for (int i = 0; i < used; ++i) control |= (1ull << (2 * i)) | (3ull << (16 + 4 * i)) | (3ull << (18 + 4 * i));   // local, read or write, 4 bytes
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return;
    THREADENTRY32 entry{sizeof entry};
    const DWORD self = GetCurrentThreadId(), process = GetCurrentProcessId();
    for (BOOL more = Thread32First(snapshot, &entry); more; more = Thread32Next(snapshot, &entry)) {
        if (entry.th32OwnerProcessID != process || entry.th32ThreadID == self) continue;
        HANDLE thread = OpenThread(THREAD_GET_CONTEXT | THREAD_SET_CONTEXT | THREAD_SUSPEND_RESUME, FALSE, entry.th32ThreadID);
        if (!thread) continue;
        if (SuspendThread(thread) != static_cast<DWORD>(-1)) {
            CONTEXT c{};
            c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
            if (GetThreadContext(thread, &c) && c.Dr7 != control) {
                c.Dr0 = slot[0]; c.Dr1 = slot[1]; c.Dr2 = slot[2]; c.Dr3 = slot[3];
                c.Dr7 = control;
                SetThreadContext(thread, &c);
            }
            ResumeThread(thread);
        }
        CloseHandle(thread);
    }
    CloseHandle(snapshot);
}
DWORD WINAPI watcher(void*) {
    for (;;) {
        if (useGuards) protectGuards(); else armThreads();
        Sleep(2000);
    }
}
// where the log goes: BSP_WATCH_RETIRED, else [debug] watch_retired= of bsp_ultra.ini; empty = no watch
const char* logPath() {
    static char path[512] = "";
    if (const char* fromEnvironment = std::getenv("BSP_WATCH_RETIRED"); fromEnvironment && *fromEnvironment) return fromEnvironment;
    if (!path[0]) ultra::IniString("debug", "watch_retired", "", path, sizeof path);
    return path;
}
void start() {
    const char* path = logPath();
    if (!path || !*path || logFile) return;
    logFile = std::fopen(path, "a");
    if (!logFile) return;
    std::uint32_t dwords = 0;
    for (const Range& r : ranges()) dwords += ((r.address + r.bytes + 3) & ~3u) / 4 - (r.address & ~3u) / 4;
    useGuards = dwords > kDebugSlots;
    std::fprintf(logFile, "retired watch: %u ranges, %s\n", static_cast<unsigned>(ranges().size()), useGuards ? "guard pages" : "debug registers");
    for (const Range& r : ranges()) std::fprintf(logFile, "  %08X +%u %s\n", r.address, r.bytes, r.name);
    std::fflush(logFile);
    AddVectoredExceptionHandler(1, onException);
    CloseHandle(CreateThread(nullptr, 0, watcher, nullptr, 0, nullptr));
}
#else
void start() {}
#endif
}  // namespace

bool retire(std::uint32_t address, std::uint32_t bytes, const char* name) {
    std::lock_guard<std::mutex> guard(lock());
    ranges().push_back({address, bytes, name});
    return true;
}

namespace {
// The watch starts once the game's own start-up has run (the ranges come from static rows of many modules).
struct Starter { Starter() {
#if defined(_WIN32)
    // always a short-lived thread: the ini of the game is read only once the game has started (5 s), and it ends at once when the watch is off
    CloseHandle(CreateThread(nullptr, 0, [](void*) -> DWORD { Sleep(5000); std::lock_guard<std::mutex> guard(lock()); start(); return 0; }, nullptr, 0, nullptr));
#endif
} } starter;
}  // namespace
}  // namespace game
