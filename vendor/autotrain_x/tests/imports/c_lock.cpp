// critical section under load: 6 threads, recursion, TryEnter; the plain counter must come out exact on both sides
#include "t.h"
#define K "kernel32.dll"
static W g_cs, g_ev; static volatile long g_n, g_in, g_bad, g_try; static const int T = 6, N = 60000;
static DWORD WINAPI worker(void* p) {
#if defined(_WIN64)
    x32::attach("worker");
#endif
    unsigned r = (unsigned)(uintptr_t)p * 7919;
    for (int i = 0; i < N; ++i) {
        r = r * 1103515245 + 12345; const bool t = (r >> 16) % 8 == 0;
        if (t) { if (!call(K, "TryEnterCriticalSection", {g_cs})) { call(K, "EnterCriticalSection", {g_cs}); } else ++g_try; } else call(K, "EnterCriticalSection", {g_cs});
        call(K, "EnterCriticalSection", {g_cs}); if (_InterlockedIncrement(&g_in) != 1) ++g_bad; g_n = g_n + 1; if ((r >> 20) % 4096 == 0) Sleep(1); _InterlockedDecrement(&g_in); call(K, "LeaveCriticalSection", {g_cs}); call(K, "LeaveCriticalSection", {g_cs});
    }
#if defined(_WIN64)
    x32::detach();
#endif
    return 0;
}
void cases() {
    g_cs = mem(24); call(K, "InitializeCriticalSectionAndSpinCount", {g_cs, 4000}); HANDLE h[T]; for (int i = 0; i < T; ++i) h[i] = CreateThread(nullptr, 0, worker, (void*)(uintptr_t)(i + 1), 0, nullptr);
    const DWORD w = WaitForMultipleObjects(T, h, TRUE, 100000); W* s = P<W>(g_cs); OUT("wait %lu count %ld overlap %ld; end: lock %d rec %d owner %u sem %u", w, g_n, g_bad, (int)s[1], (int)s[2], s[3], s[4]);
}
