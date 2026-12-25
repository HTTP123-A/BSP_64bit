// quit.cpp - the one way out, see quit.h. Reason: on 14 Dec 2026 two programs stayed in the kernel for ever after TerminateProcess(self) with all threads running. Guest threads run on stacks below
// 4 GB with changed StackBase / StackLimit / DeallocationStack; before the process ends every one of them is back on the stack Windows gave it, all three fields as they were, and sleeps there.
#define NOMINMAX
#include <windows.h>
#include <tlhelp32.h>
#include "quit.h"
#include "async_log.h"
#include "../clean/lowstack.h"
#include <cstdio>
extern "C" void home_call(void (*fn)());                             // clean/lowstack.asm: leaves the low stack for good, fn runs on the thread's own stack
namespace x32 {
volatile LONG g_quit; HANDLE g_quit_ev = CreateEventW(nullptr, TRUE, FALSE, nullptr); __declspec(thread) bool t_low;
static volatile LONG g_low, g_parked, g_first; static u32 g_code;
static struct { const char* name; void (*fn)(); u32 ms; } g_stop[16]; static volatile LONG g_stops;
void quit_add(const char* name, void (*fn)(), u32 ms) { const LONG k = InterlockedIncrement(&g_stops) - 1; if (k < 16) g_stop[k] = {name, fn, ms}; }
static void sleep_here() { for (;;) Sleep(INFINITE); }
static void home() { InterlockedIncrement(&g_parked); sleep_here(); }
[[noreturn]] void quit_park() { if (t_low) { t_low = false; home_call(home); } sleep_here(); for (;;) {} }
u64 run_low(void* base, u64 size, u64 (*fn)(void*), void* arg) {
    InterlockedIncrement(&g_low); t_low = true; const u64 r = run_on_stack(base, size, fn, arg); t_low = false; InterlockedDecrement(&g_low); return r;
}
static DWORD WINAPI one(void* k) { g_stop[(size_t)k].fn(); return 0; }
static DWORD WINAPI last_resort(void*) { Sleep(20000); glog("QUIT: not finished after 20 s: TerminateProcess"); if (const HANDLE h = CreateThread(nullptr, 0, [](void*) -> DWORD { alog::flush(); return 0; }, nullptr, 0, nullptr)) WaitForSingleObject(h, 5000);   /* a dead disk must not keep the program */ TerminateProcess(GetCurrentProcess(), g_code ? g_code : 97); return 0; }
// every thread of the process to normal priority: the game has threads at idle, and the last one of them kept the ended process for 45 s while compilers used all processors
static void all_normal() {
    const HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0); if (s == INVALID_HANDLE_VALUE) return;
    THREADENTRY32 e{sizeof e}; u32 n = 0;
    for (BOOL r = Thread32First(s, &e); r; r = Thread32Next(s, &e)) if (e.th32OwnerProcessID == GetCurrentProcessId())
        if (const HANDLE h = OpenThread(THREAD_SET_INFORMATION | THREAD_QUERY_INFORMATION, FALSE, e.th32ThreadID)) { if (GetThreadPriority(h) < THREAD_PRIORITY_NORMAL && SetThreadPriority(h, THREAD_PRIORITY_NORMAL)) ++n; SetThreadPriorityBoost(h, FALSE); CloseHandle(h); }
    CloseHandle(s); glog("QUIT: %u threads raised to normal priority", n);
}
static DWORD WINAPI lead(void*) {
    CloseHandle(CreateThread(nullptr, 0, last_resort, nullptr, 0, nullptr)); InterlockedExchange(&g_quit, 1); SetEvent(g_quit_ev); all_normal();
    const ULONGLONG t = GetTickCount64(); while (g_parked < g_low && GetTickCount64() - t < 3000) Sleep(5);
    glog("QUIT: %ld of %ld guest threads on their own stack after %llu ms", g_parked, g_low, GetTickCount64() - t);
    glog("QUIT: setting a guard page moved the caller's StackLimit %ld times (last to %llX; put back each time)", low_stack_moved, low_stack_moved_to);
    for (LONG k = (g_stops < 16 ? g_stops : 16); k--;) { const ULONGLONG a = GetTickCount64(); const HANDLE h = CreateThread(nullptr, 0, one, (void*)(size_t)k, 0, nullptr);
        const bool ok = h && WaitForSingleObject(h, g_stop[k].ms) == WAIT_OBJECT_0; glog("QUIT: %s %s, %llu ms", g_stop[k].name, ok ? "closed" : "NOT closed in time", GetTickCount64() - a); }
    all_normal(); { char s[300]; alog::summary(s, sizeof s); glog("%s", s); } glog("QUIT: ExitProcess(%u)", g_code); alog::flush(); fflush(nullptr); ExitProcess(g_code);
}
[[noreturn]] void quit_all(u32 code, const char* why) {
    if (!InterlockedExchange(&g_first, 1)) { g_code = code; glog("QUIT: code %u, %s", code, why); const HANDLE h = CreateThread(nullptr, 0, lead, nullptr, 0, nullptr); if (!h) { alog::flush(); ExitProcess(code); } CloseHandle(h); }
    quit_park();
}
DWORD quit_wait(u32 n, const HANDLE* h, bool all, DWORD ms) {
    if (!t_low) return WaitForMultipleObjects(n, h, all, ms); quit_point();
    if (n < MAXIMUM_WAIT_OBJECTS && (!all || n == 1)) {
        HANDLE a[MAXIMUM_WAIT_OBJECTS]; for (u32 i = 0; i < n; ++i) a[i] = h[i]; a[n] = g_quit_ev;
        const DWORD r = WaitForMultipleObjects(n + 1, a, FALSE, ms); if (r == WAIT_OBJECT_0 + n) quit_park(); return r;
    }
    const ULONGLONG t = GetTickCount64();                            // all of them: in pieces
    for (;;) { const ULONGLONG d = GetTickCount64() - t; const DWORD left = ms == INFINITE ? 200 : d >= ms ? 0 : (DWORD)(ms - d < 200 ? ms - d : 200), r = WaitForMultipleObjects(n, h, all, left); if (r != WAIT_TIMEOUT || (ms != INFINITE && GetTickCount64() - t >= ms)) return r; quit_point(); }
}
void quit_sleep(DWORD ms) { quit_point(); if (ms < 20 || !t_low) { Sleep(ms); return; } if (WaitForSingleObject(g_quit_ev, ms) == WAIT_OBJECT_0) quit_park(); }
static u32 g_sec; static void (*g_report)(const char*);
static DWORD WINAPI watch(void*) {
    char b[16] = ""; GetEnvironmentVariableA("G64_FIRST", b, sizeof b); const u32 first = (u32)strtoul(b, nullptr, 10); char n[60]; sprintf_s(n, "Local\\BSP_x64_stop_%u", first ? first : (u32)GetCurrentProcessId());
    HANDLE h[2]; u32 k = 0; h[k++] = CreateEventA(nullptr, TRUE, FALSE, n); if (first) if (const HANDLE p = OpenProcess(SYNCHRONIZE, FALSE, first)) h[k++] = p;
    const DWORD r = WaitForMultipleObjects(k, h, FALSE, g_sec ? g_sec * 1000 : INFINITE);
    if (r == WAIT_TIMEOUT) { if (g_report) g_report("time limit"); quit_all(99, "time limit"); }
    quit_all(98, r == WAIT_OBJECT_0 ? "asked from outside (stop event)" : "the first boot.exe is gone");
}
void quit_watch(u32 seconds, void (*report)(const char*)) { g_sec = seconds; g_report = report; CloseHandle(CreateThread(nullptr, 0, watch, nullptr, 0, nullptr)); }
}
