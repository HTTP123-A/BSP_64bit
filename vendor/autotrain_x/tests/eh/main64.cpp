// main64.cpp - x64 side of the test: image of the game exe + test code, the game's CRT heap and thread data started by the game's own code, then the test entry
#include "../../eh/eh.h"
#include <cstdio>
#include <cstdlib>
#include <windows.h>
namespace x32 { void load_image(const char*); void bind_imports(); }
using namespace x32;
static FILE* g_out;
static void h_put(Cpu& c) { fputs(AP(char, 0), g_out); fflush(g_out); c.esp += 8; }
// a thread Windows or a library made: two callbacks, the guest's FLS value must survive between them, its callback runs once when the host thread ends
static u32 g_slot, g_gone, g_errs; static void h_gone(Cpu& c) { InterlockedExchangeAdd((long*)&g_gone, A(0)); c.esp += 8; }
static u32 imp(Cpu& c, const char* n, std::initializer_list<u32> a) { return gcall(c, import_address("kernel32", n), a); }
static DWORD WINAPI lib(void* p) {
    const u32 k = (u32)(uintptr_t)p; u32 stack = 0;
    for (int i = 0; i < 3; ++i) { Cpu& c = *attach("library"); if (i && (imp(c, "FlsGetValue", {g_slot}) != k || stack != t_me->stack)) ++g_errs; if (!i) { stack = t_me->stack; imp(c, "FlsSetValue", {g_slot, k}); } if (attach("nested") != &c) ++g_errs; detach(); detach(); if (cur() != &c) ++g_errs; Sleep(1); }
    return 0;
}
static int count_threads() { int n = 0; each_thread([](GThread*, void* p) { ++*(int*)p; }, &n); return n; }
static void library_threads(Cpu& c) {
    g_slot = imp(c, "FlsAlloc", {host_fn("gone", h_gone)}); u32 sum = 0; MEMORYSTATUSEX m0{sizeof m0}, m1{sizeof m1}; GlobalMemoryStatusEx(&m0);
    for (int r = 0; r < 40; ++r) { HANDLE h[8]; for (u32 i = 0; i < 8; ++i) { sum += i + 1; h[i] = CreateThread(nullptr, 0, lib, (void*)(uintptr_t)(i + 1), 0, nullptr); } WaitForMultipleObjects(8, h, TRUE, INFINITE); for (HANDLE x : h) CloseHandle(x); }
    GlobalMemoryStatusEx(&m1); const long long lost = (long long)(m0.ullAvailVirtual - m1.ullAvailVirtual) >> 20; const int left = count_threads();
    glog("library threads: 320, errors %u, callbacks %s, threads left %d, address space lost %lld MB", g_errs, g_gone == sum ? "ok" : "WRONG", left, lost); if (g_errs || g_gone != sum || left != 1 || lost > 64) ExitProcess(5);
}
int main(int n, char** v) {                                           // main64 <image> <entry> <out> <rounds>
    load_image(v[1]); bind_imports(); Cpu& c = *attach("main", 0x100000); g_out = fopen(v[3], "wb");
    m32(0x109DD84) = 2; m32(0x109DD88) = 2600; m32(0x109DD8C) = 0x501; m32(0x109DD90) = 5; m32(0x109DD94) = 1;      // Windows version, else set by the start code
    if (!gcall(c, 0xC119BF, {1})) gstop(&c, "_heap_init"); if (!gcall(c, 0xC053DC)) gstop(&c, "_mtinit"); gcall(c, 0xBF6F8A);   // heap, thread data, atexit table
    for (u32 i = 0; i < 4; ++i) gcall(c, import_address("kernel32", "InitializeCriticalSection"), {0x109DC48 + 24 * i});   // locks of std::_Lockit (else a static constructor)
    const char* N[] = {"RaiseException", "CreateThread", "ResumeThread", "SuspendThread", "WaitForSingleObject", "CloseHandle", "TlsAlloc", "TlsFree", "TlsGetValue", "TlsSetValue", "FlsAlloc", "FlsFree", "FlsGetValue", "FlsSetValue", "ExitThread", "SetThreadPriority", "GetThreadPriority", "GetCurrentThreadId", "GetExitCodeThread", "GetLastError", "SetLastError", "VirtualAlloc", "VirtualProtect", "SetThreadAffinityMask", "RtlUnwind", "Sleep"};
    const u32 a = gmalloc(200, true); m32(a) = host_fn("put", h_put); u32 k = 4; for (auto s : N) { m32(a + k) = import_address("kernel32", s); k += 4; }
    const u32 sp = c.esp; LARGE_INTEGER t0, t1, f; QueryPerformanceCounter(&t0); gcall(c, strtoul(v[2], 0, 16), {a, (u32)atoi(v[4])}); QueryPerformanceCounter(&t1); QueryPerformanceFrequency(&f);
    library_threads(c); glog("test done in %.0f ms, esp %s, chain %08X", 1e3 * (t1.QuadPart - t0.QuadPart) / f.QuadPart, sp == c.esp ? "ok" : "WRONG", m32(g_fs)); fclose(g_out); return 0;
}
