// storm.cpp - storm IMAGE [rounds]: 15 guest threads started at once through the guest's own CreateThread (eh/threads.cpp), again and again, beside memory traffic. Every wait has a limit; the program
// always leaves by returning from main or ExitProcess, it never ends a thread or itself by force. Exit 0 = good. Build and run: tests/eh/storm.py
#include "../../eh/eh.h"
#include <cstdio>
#include <cstdlib>
#include <windows.h>
namespace x32 { void load_image(const char*); void bind_imports(); void host_stacks_report(); }
void boot_report(const char* why) { printf("REPORT: %s\n", why); fflush(stdout); }      // asked for by runtime/quit.cpp; the game has it in boot/hooks.cpp
using namespace x32;
static u32 imp(Cpu& c, const char* n, std::initializer_list<u32> a) { return gcall(c, import_address("kernel32", n), a); }
static HANDLE g_go; static volatile long g_in, g_bad, g_stop, g_traffic; static const u32 T = 15;
static void worker(Cpu& c) {                                                      // DWORD __stdcall worker(u32 k)
    const u32 k = A(0); InterlockedIncrement(&g_in); volatile u32 here[256]; for (u32 i = 0; i < 256; ++i) here[i] = k + i;
    if ((u64)(uintptr_t)here >> 32 || t_me->tid != GetCurrentThreadId() || m32(g_fs + 0x24) != t_me->tid) InterlockedIncrement(&g_bad);
    WaitForSingleObject(g_go, 30000); if (const u32 p = gmalloc(1000 + 64 * k, true)) { m32(p) = k; gfree(p); } for (u32 i = 0; i < 256; ++i) if (here[i] != k + i) { InterlockedIncrement(&g_bad); break; }
    if (k & 1) imp(c, "ExitThread", {k + 100}); c.eax = k + 100; c.esp += 8;                // both ways out of a guest thread
}
static DWORD WINAPI traffic(void*) {
    while (!g_stop) { void* p[8]; for (auto& x : p) if ((x = VirtualAlloc(nullptr, 0x400000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE)) != nullptr) for (u32 i = 0; i < 0x400000; i += 0x10000) ((char*)x)[i] = 1; for (auto x : p) if (x) { DWORD o; VirtualProtect(x, 0x1000, PAGE_READONLY, &o); VirtualFree(x, 0, MEM_RELEASE); }
        if (const u32 g = gpages(0x100000)) gpages_free(g); InterlockedIncrement(&g_traffic); }
    return 0;
}
static int threads() { int n = 0; each_thread([](GThread*, void* p) { ++*(int*)p; }, &n); return n; }
int main(int n, char** v) {
    load_image(v[1]); bind_imports(); Cpu& c = *attach("main", 0x100000); const u32 rounds = n > 2 ? atoi(v[2]) : 2000, fn = host_fn("worker", worker); g_go = CreateEventA(nullptr, TRUE, FALSE, nullptr);
    HANDLE tr[4]; for (auto& h : tr) h = CreateThread(nullptr, 0, traffic, nullptr, 0, nullptr); const DWORD t0 = GetTickCount(); DWORD slow = 0;
    for (u32 r = 0; r < rounds; ++r) {
        u32 h[T]; HANDLE q[T]; g_in = 0; ResetEvent(g_go); const DWORD t = GetTickCount(); for (u32 k = 0; k < T; ++k) if (!(h[k] = imp(c, "CreateThread", {0, 0, fn, k, 4, 0}))) { printf("round %u: CreateThread failed\n", r); return 3; } else q[k] = h64(h[k]);
        for (u32 k = 0; k < T; ++k) imp(c, "ResumeThread", {h[k]});      // made suspended, then started, as the game's job pool does (00BE2D70)
        while (g_in < (long)T && GetTickCount() - t < 20000) Sleep(0); if (g_in < (long)T) { printf("round %u: only %ld of %u threads arrived after 20 s\n", r, g_in, T); fflush(stdout); return 4; }
        SetEvent(g_go); if (WaitForMultipleObjects(T, q, TRUE, 20000) >= T) { printf("round %u: a thread does not end\n", r); fflush(stdout); return 5; }
        for (u32 k = 0; k < T; ++k) { DWORD e = 0; GetExitCodeThread(q[k], &e); if (e != k + 100) InterlockedIncrement(&g_bad); imp(c, "CloseHandle", {h[k]}); } slow = max(slow, GetTickCount() - t); if (r % 200 == 199) { printf("round %u, %lu ms\n", r + 1, GetTickCount() - t0); fflush(stdout); }
    }
    g_stop = 1; WaitForMultipleObjects(4, tr, TRUE, 20000); host_stacks_report(); printf("%u rounds of %u threads in %lu ms, slowest round %lu ms, memory rounds %ld, faults %ld, guest threads left %d\n", rounds, T, GetTickCount() - t0, slow, g_traffic, g_bad, threads()); return g_bad || threads() != 1 ? 6 : 0;
}
