// Sampling profiler (L 12/12, USN21 fps): where do the busiest threads spend their time? [sampler] enabled=1 (default 0), hz=500, threads=3.
// Every 1/hz s: suspend one thread, read EIP and the top of its stack, resume. While a thread is suspended this code takes no lock and no heap (the
// thread may own them): only GetThreadContext, ReadProcessMemory, ResumeThread. Output next to the exe: sampler_<pid>.bin (records below) and
// sampler_<pid>.txt (modules, threads). Read with tools\sampler_report.py. Diagnosis only.
#include "../ultra.h"
#include <windows.h>
#include <tlhelp32.h>
#include <cstdio>
#include <cstring>
#pragma comment(lib, "winmm.lib")   // timeBeginPeriod

namespace ultra::sampler {
namespace {
constexpr unsigned kStackWords = 256, kRets = 10, kMaxThreads = 4;
struct Record {            // 48 bytes
    uint32_t ms;           // GetTickCount
    uint32_t tid;
    uint32_t eip;
    uint32_t ret[kRets - 1];   // first stack words that point into exe or DLL code, innermost first
};
static_assert(sizeof(Record) == 48);
struct Watched { DWORD tid; HANDLE handle; };
Watched g_watched[kMaxThreads];
unsigned g_watchedCount;
struct Seen { DWORD tid; ULONGLONG cpu; };
Seen g_seen[512];
unsigned g_seenCount;
Record g_buffer[2048];
unsigned g_used;
HANDLE g_out = INVALID_HANDLE_VALUE;
char g_textPath[MAX_PATH];
uint32_t g_exeLo, g_exeHi, g_dllLo, g_dllHi;
unsigned g_hz = 500, g_threads = 3;

void ImageRange(HMODULE module, uint32_t& lo, uint32_t& hi) {
    const auto* base = reinterpret_cast<const uint8_t*>(module);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + reinterpret_cast<const IMAGE_DOS_HEADER*>(base)->e_lfanew);
    const IMAGE_SECTION_HEADER* text = IMAGE_FIRST_SECTION(nt);
    lo = reinterpret_cast<uint32_t>(base) + text->VirtualAddress;
    hi = lo + text->Misc.VirtualSize;
}
ULONGLONG CpuTime(HANDLE thread) {
    FILETIME created, ended, kernel, user;
    if (!GetThreadTimes(thread, &created, &ended, &kernel, &user)) return 0;
    const auto wide = [](const FILETIME& t) { return (ULONGLONG(t.dwHighDateTime) << 32) | t.dwLowDateTime; };
    return wide(kernel) + wide(user);
}
// the busiest threads since the last call (nothing is suspended here)
void ChooseThreads() {
    struct Best { DWORD tid; ULONGLONG delta; } best[kMaxThreads] = {};
    static Seen now[512];
    unsigned count = 0;
    const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return;
    THREADENTRY32 entry{sizeof entry};
    for (BOOL more = Thread32First(snapshot, &entry); more && count < _countof(now); more = Thread32Next(snapshot, &entry)) {
        if (entry.th32OwnerProcessID != GetCurrentProcessId() || entry.th32ThreadID == GetCurrentThreadId()) continue;
        const HANDLE thread = OpenThread(THREAD_QUERY_INFORMATION, FALSE, entry.th32ThreadID);
        if (!thread) continue;
        const ULONGLONG cpu = CpuTime(thread);
        CloseHandle(thread);
        ULONGLONG before = cpu;
        for (unsigned i = 0; i < g_seenCount; ++i) if (g_seen[i].tid == entry.th32ThreadID) before = g_seen[i].cpu;
        now[count++] = {entry.th32ThreadID, cpu};
        Best candidate{entry.th32ThreadID, cpu - before};
        for (unsigned i = 0; i < g_threads; ++i)
            if (candidate.delta > best[i].delta) { const Best other = best[i]; best[i] = candidate; candidate = other; }
    }
    CloseHandle(snapshot);
    memcpy(g_seen, now, count * sizeof now[0]);
    g_seenCount = count;
    for (unsigned i = 0; i < g_watchedCount; ++i) CloseHandle(g_watched[i].handle);
    g_watchedCount = 0;
    for (unsigned i = 0; i < g_threads; ++i) {
        if (best[i].delta < 100000) continue;   // < 10 ms of CPU
        const HANDLE thread = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, best[i].tid);
        if (thread) g_watched[g_watchedCount++] = {best[i].tid, thread};
    }
}
void Flush() {
    DWORD written;
    if (g_used) WriteFile(g_out, g_buffer, g_used * sizeof(Record), &written, nullptr);
    g_used = 0;
}
void WriteModules() {
    const HANDLE file = CreateFileA(g_textPath, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
    MODULEENTRY32 entry{sizeof entry};
    char line[400];
    DWORD written;
    if (snapshot != INVALID_HANDLE_VALUE) {
        for (BOOL more = Module32First(snapshot, &entry); more; more = Module32Next(snapshot, &entry)) {
            const int n = _snprintf_s(line, sizeof line, _TRUNCATE, "%08X %08X %s\r\n", reinterpret_cast<unsigned>(entry.modBaseAddr), unsigned(entry.modBaseSize), entry.szExePath);
            if (n > 0) WriteFile(file, line, DWORD(n), &written, nullptr);
        }
        CloseHandle(snapshot);
    }
    CloseHandle(file);
}
void Sample(const Watched& watched) {
    static uint32_t stack[kStackWords];
    CONTEXT context;
    context.ContextFlags = CONTEXT_CONTROL;
    SIZE_T bytes = 0;
    if (SuspendThread(watched.handle) == DWORD(-1)) return;
    const BOOL ok = GetThreadContext(watched.handle, &context);   // also waits until the thread has really stopped
    if (ok && !ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(context.Esp), stack, sizeof stack, &bytes)) {
        const SIZE_T page = 0x1000 - (context.Esp & 0xFFF);       // near the stack base: only up to the page end
        if (!ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(context.Esp), stack, page < sizeof stack ? page : sizeof stack, &bytes)) bytes = 0;
    }
    ResumeThread(watched.handle);
    if (!ok) return;
    Record& record = g_buffer[g_used++];
    memset(&record, 0, sizeof record);
    record.ms = GetTickCount();
    record.tid = watched.tid;
    record.eip = context.Eip;
    unsigned found = 0;
    for (unsigned i = 0; i < bytes / 4 && found < _countof(record.ret); ++i) {
        const uint32_t word = stack[i];
        if ((word >= g_exeLo && word < g_exeHi) || (word >= g_dllLo && word < g_dllHi)) record.ret[found++] = word;
    }
    if (g_used == _countof(g_buffer)) Flush();
}
DWORD WINAPI Run(void*) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    timeBeginPeriod(1);
    LARGE_INTEGER frequency, next, now;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&next);
    DWORD lastChoice = 0, lastFlush = GetTickCount();
    for (;;) {
        next.QuadPart += frequency.QuadPart / g_hz;
        QueryPerformanceCounter(&now);
        const LONGLONG wait = (next.QuadPart - now.QuadPart) * 1000 / frequency.QuadPart;
        if (wait > 0) Sleep(static_cast<DWORD>(wait));
        else if (wait < -100) next = now;   // fell behind (loading): no burst
        const DWORD tick = GetTickCount();
        if (tick - lastChoice > 2000) { ChooseThreads(); lastChoice = tick; }
        if (tick - lastFlush > 10000) { Flush(); WriteModules(); lastFlush = tick; }
        for (unsigned i = 0; i < g_watchedCount; ++i) Sample(g_watched[i]);
    }
}
}  // namespace

void Install() {
    if (!IniInt("sampler", "enabled", 0)) return;
    const int hz = IniInt("sampler", "hz", 500), threads = IniInt("sampler", "threads", 3);
    g_hz = hz < 10 ? 10 : hz > 1000 ? 1000 : hz;
    g_threads = threads < 1 ? 1 : threads > int(kMaxThreads) ? kMaxThreads : threads;
    HMODULE self = nullptr;
    GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<const char*>(&Install), &self);
    ImageRange(GetModuleHandleA(nullptr), g_exeLo, g_exeHi);
    ImageRange(self, g_dllLo, g_dllHi);
    char path[MAX_PATH], dataPath[MAX_PATH];
    GetModuleFileNameA(nullptr, path, sizeof path);
    if (char* slash = strrchr(path, '\\')) slash[1] = 0;
    _snprintf_s(dataPath, sizeof dataPath, _TRUNCATE, "%ssampler_%lu.bin", path, GetCurrentProcessId());
    _snprintf_s(g_textPath, sizeof g_textPath, _TRUNCATE, "%ssampler_%lu.txt", path, GetCurrentProcessId());
    g_out = CreateFileA(dataPath, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    const HANDLE thread = g_out == INVALID_HANDLE_VALUE ? nullptr : CreateThread(nullptr, 0, &Run, nullptr, 0, nullptr);
    if (thread) CloseHandle(thread);
    Log("sampler: %s, %u Hz, %u threads, %s", thread ? "ON" : "FAILED", g_hz, g_threads, dataPath);
    if (thread) Log("sampler: NOTE GetThreadContext on a WoW64 thread inside a syscall can lose its x87 control word (x87_mode_1312, proven offline):"
                    " sampled threads may drift off PC24/PC53; the device thread is set back at Present by [x87] main_thread=1, other threads are not");
}
}  // namespace ultra::sampler
