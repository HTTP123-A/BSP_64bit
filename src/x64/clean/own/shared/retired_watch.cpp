// retired_watch.cpp - see retired_watch.h. Log mode (BSP_WATCH_RETIRED): Windows only. Stop mode (retiredStopNow, S4 20.12): Windows and Linux. Elsewhere retire() only records the range.
#include "retired_watch.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <vector>
#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <tlhelp32.h>
#include <dbghelp.h>                                                    // the structs only: the functions are looked up in dbghelp.dll when a touch is reported
#else
#include <csignal>
#include <dlfcn.h>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <ucontext.h>
#include <unistd.h>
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
bool stopOnTouch = false;                                                // stop mode: the pages have no access at all, the first touch of a retired byte ends the program
thread_local std::uint32_t guardToRestore = 0;
constexpr UINT kStopCode = 86;

bool onGuardedPage(std::uint64_t address) {
    for (const Range& r : ranges()) if (address >= (r.address & ~0xFFFull) && address < ((static_cast<std::uint64_t>(r.address) + r.bytes + 0xFFF) & ~0xFFFull)) return true;
    return false;
}
const Range* rangeOf(std::uint64_t address) {
    for (const Range& r : ranges()) if (address >= r.address && address < static_cast<std::uint64_t>(r.address) + r.bytes) return &r;
    return nullptr;
}
// the function that holds `code`, with its offset: from the program's symbols (a pdb next to the program or on the symbol path), else empty
const char* functionOf(std::uint64_t code, char* out, std::size_t size) {
    out[0] = 0;
    using InitFn = BOOL(WINAPI*)(HANDLE, PCSTR, BOOL);
    using OptionsFn = DWORD(WINAPI*)(DWORD);
    using FromFn = BOOL(WINAPI*)(HANDLE, DWORD64, PDWORD64, PSYMBOL_INFO);
    static HMODULE dbghelp = LoadLibraryA("dbghelp.dll");
    static InitFn init = dbghelp ? reinterpret_cast<InitFn>(GetProcAddress(dbghelp, "SymInitialize")) : nullptr;
    static OptionsFn options = dbghelp ? reinterpret_cast<OptionsFn>(GetProcAddress(dbghelp, "SymSetOptions")) : nullptr;
    static FromFn from = dbghelp ? reinterpret_cast<FromFn>(GetProcAddress(dbghelp, "SymFromAddr")) : nullptr;
    static const bool ready = init && options && from && (options(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS), init(GetCurrentProcess(), nullptr, TRUE));
    if (!ready) return out;
    alignas(SYMBOL_INFO) char buffer[sizeof(SYMBOL_INFO) + 256];
    auto* symbol = reinterpret_cast<SYMBOL_INFO*>(buffer);
    std::memset(symbol, 0, sizeof *symbol);
    symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
    symbol->MaxNameLen = 255;
    DWORD64 displacement = 0;
    if (from(GetCurrentProcess(), code, &displacement, symbol)) std::snprintf(out, size, "%s+0x%llX", symbol->Name, static_cast<unsigned long long>(displacement));
    return out;
}
// the functions that called the one that touched: up to three frames, from the unwind data of the program (x64)
void callersOf(const CONTEXT* at, char* out, std::size_t size) {
    CONTEXT context = *at;
    std::size_t used = 0;
    out[0] = 0;
    for (int frame = 0; frame < 3 && used + 8 < size; ++frame) {
        DWORD64 base = 0;
        const RUNTIME_FUNCTION* entry = RtlLookupFunctionEntry(context.Rip, &base, nullptr);
        if (!entry) break;
        void* handlerData = nullptr;
        DWORD64 establisher = 0;
        RtlVirtualUnwind(UNW_FLAG_NHANDLER, base, context.Rip, const_cast<RUNTIME_FUNCTION*>(entry), &context, &handlerData, &establisher, nullptr);
        if (!context.Rip) break;
        char name[300];
        functionOf(context.Rip, name, sizeof name);
        used += static_cast<std::size_t>(std::snprintf(out + used, size - used, " called by %s", name[0] ? name : "?"));
    }
}
void note(const Range* range, std::uint64_t address, std::uint64_t code, const char* how, const CONTEXT* at = nullptr) {
    FILE* to = logFile ? logFile : (stopOnTouch ? stderr : nullptr);
    if (!to || InterlockedIncrement(&lines) > kMostLines) return;
    HMODULE module = nullptr;
    char name[MAX_PATH] = "?", function[300];
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(code), &module))
        GetModuleFileNameA(module, name, sizeof name);
    functionOf(code, function, sizeof function);
    char callers[900] = "";
    if (at) callersOf(at, callers, sizeof callers);
    std::fprintf(to, "retired %s %08llX %s by %s%s code %016llX (%s+%llX) thread %lu\n", range ? range->name : "?", static_cast<unsigned long long>(address), how, function[0] ? function : "?", callers,
                 static_cast<unsigned long long>(code), name, static_cast<unsigned long long>(code - reinterpret_cast<std::uint64_t>(module)), GetCurrentThreadId());
    std::fflush(to);
}
void protectGuards() {
    for (const Range& r : ranges()) {
        DWORD old;
        VirtualProtect(reinterpret_cast<void*>(static_cast<std::uintptr_t>(r.address)), r.bytes, stopOnTouch ? PAGE_NOACCESS : PAGE_READWRITE | PAGE_GUARD, &old);
    }
}
void openPages() {                                                       // stop mode: a neighbour on the same page is let through for one instruction
    for (const Range& r : ranges()) {
        DWORD old;
        VirtualProtect(reinterpret_cast<void*>(static_cast<std::uintptr_t>(r.address)), r.bytes, PAGE_READWRITE, &old);
    }
}
LONG CALLBACK onException(EXCEPTION_POINTERS* e) {
    const DWORD code = e->ExceptionRecord->ExceptionCode;
    CONTEXT* c = e->ContextRecord;
    if (code == EXCEPTION_ACCESS_VIOLATION && stopOnTouch && e->ExceptionRecord->NumberParameters >= 2 && onGuardedPage(e->ExceptionRecord->ExceptionInformation[1])) {
        const std::uint64_t address = e->ExceptionRecord->ExceptionInformation[1];
        if (const Range* range = rangeOf(address)) {
            note(range, address, c->Rip, e->ExceptionRecord->ExceptionInformation[0] ? "written" : "read", c);
            if (logFile) std::fclose(logFile);
            std::fprintf(stderr, "retired watch: stop (exit %u)\n", static_cast<unsigned>(kStopCode));
            std::fflush(stderr);
            TerminateProcess(GetCurrentProcess(), kStopCode);
        }
        openPages();                                                     // not a retired byte: the access goes through, then the pages close again
        guardToRestore = 1;
        c->EFlags |= 0x100;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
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
    if (const char* stop = std::getenv("BSP_RETIRED_STOP"); stop && *stop && *stop != '0') stopOnTouch = true;
    useGuards = stopOnTouch || dwords > kDebugSlots;
    std::fprintf(logFile, "retired watch: %u ranges, %s\n", static_cast<unsigned>(ranges().size()), stopOnTouch ? "no access (stops at the first touch)" : useGuards ? "guard pages" : "debug registers");
    for (const Range& r : ranges()) std::fprintf(logFile, "  %08X +%u %s\n", r.address, r.bytes, r.name);
    std::fflush(logFile);
    AddVectoredExceptionHandler(1, onException);
    CloseHandle(CreateThread(nullptr, 0, watcher, nullptr, 0, nullptr));
}
#else
// ---- Linux: stop mode only. The pages of every retired range lose all access; a touch of a retired byte is reported and ends the program, a touch of a neighbour on the same page is let through
constexpr int kStopCode = 86;
bool stopOnTouch = false;
std::FILE* logFile = nullptr;
volatile sig_atomic_t stepping = 0;
std::uint64_t pageDown(std::uint64_t a) { return a & ~0xFFFull; }
bool onGuardedPage(std::uint64_t address) {
    for (const Range& r : ranges()) if (address >= pageDown(r.address) && address < pageDown(static_cast<std::uint64_t>(r.address) + r.bytes + 0xFFF)) return true;
    return false;
}
const Range* rangeOf(std::uint64_t address) {
    for (const Range& r : ranges()) if (address >= r.address && address < static_cast<std::uint64_t>(r.address) + r.bytes) return &r;
    return nullptr;
}
void protectPages(int how) {
    for (const Range& r : ranges()) mprotect(reinterpret_cast<void*>(pageDown(r.address)), pageDown(static_cast<std::uint64_t>(r.address) + r.bytes + 0xFFF) - pageDown(r.address), how);
}
void onSegv(int, siginfo_t* info, void* context) {
    auto* uc = static_cast<ucontext_t*>(context);
    const auto address = reinterpret_cast<std::uint64_t>(info->si_addr);
    if (!onGuardedPage(address)) { signal(SIGSEGV, SIG_DFL); return; }   // not ours: the access faults again, with the default action
    if (const Range* range = rangeOf(address)) {
        const auto code = static_cast<std::uint64_t>(uc->uc_mcontext.gregs[REG_RIP]);
        Dl_info where{};
        const bool known = dladdr(reinterpret_cast<void*>(code), &where) && where.dli_sname;
        std::FILE* to = logFile ? logFile : stderr;
        std::fprintf(to, "retired %s %08llX %s by %s code %016llX (%s+%llX) thread %ld\n", range->name, static_cast<unsigned long long>(address),
                     (uc->uc_mcontext.gregs[REG_ERR] & 2) ? "written" : "read", known ? where.dli_sname : "?", static_cast<unsigned long long>(code),
                     where.dli_fname ? where.dli_fname : "?", static_cast<unsigned long long>(code - reinterpret_cast<std::uint64_t>(where.dli_fbase)), static_cast<long>(syscall(SYS_gettid)));
        std::fprintf(to, "retired watch: stop (exit %d)\n", kStopCode);
        std::fflush(to);
        _exit(kStopCode);
    }
    protectPages(PROT_READ | PROT_WRITE);                                // a neighbour: the access goes through, one instruction, then the pages close again
    uc->uc_mcontext.gregs[REG_EFL] |= 0x100;
    stepping = 1;
}
void onTrap(int, siginfo_t*, void* context) {
    if (!stepping) return;
    stepping = 0;
    static_cast<ucontext_t*>(context)->uc_mcontext.gregs[REG_EFL] &= ~0x100ll;
    protectPages(PROT_NONE);
}
void start() {}
#endif
}  // namespace

bool retire(std::uint32_t address, std::uint32_t bytes, const char* name) {
    std::lock_guard<std::mutex> guard(lock());
    ranges().push_back({address, bytes, name});
    return true;
}

bool retiredStopNow(const char* logPath) {
    std::lock_guard<std::mutex> guard(lock());
    if (stopOnTouch) return true;
    if (logPath && *logPath) logFile = std::fopen(logPath, "a");
    stopOnTouch = true;
#if defined(_WIN32)
    useGuards = true;
    AddVectoredExceptionHandler(1, onException);
    protectGuards();
#else
    struct sigaction segv {}, trap {};
    segv.sa_sigaction = onSegv; segv.sa_flags = SA_SIGINFO | SA_NODEFER; sigemptyset(&segv.sa_mask);
    trap.sa_sigaction = onTrap; trap.sa_flags = SA_SIGINFO; sigemptyset(&trap.sa_mask);
    sigaction(SIGSEGV, &segv, nullptr);
    sigaction(SIGTRAP, &trap, nullptr);
    protectPages(PROT_NONE);
#endif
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
