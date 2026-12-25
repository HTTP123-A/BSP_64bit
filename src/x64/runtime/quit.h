// quit.h - the one way out of boot.exe (runtime/quit.cpp). Nobody calls TerminateProcess or ExitProcess directly, nobody ends boot.exe from outside.
#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include "guest.h"
namespace x32 {
[[noreturn]] void quit_all(u32 code, const char* why);               // any thread: guest threads park on their own Windows stacks (3 s), then the quit_add functions, then ExitProcess(code)
void quit_add(const char* name, void (*stop)(), u32 ms = 2000);      // renderer, sound ...: called last added first, from a helper thread on a normal stack; each has ms
u64 run_low(void* base, u64 size, u64 (*fn)(void*), void* arg);      // run_on_stack (clean/lowstack.h) for guest threads: counted, so the way out can wait for them. base: prepared with low_stack
void quit_watch(u32 seconds, void (*report)(const char*));                                        // main, once: ends the run after that time (0 = no limit), when the event Local\BSP_x64_stop_<pid of the first boot.exe> is set, or when the first boot.exe is gone
extern volatile LONG g_quit; extern HANDLE g_quit_ev; [[noreturn]] void quit_park();
extern __declspec(thread) bool t_low;                                // this thread is inside run_low
inline bool quitting() {
#ifdef __linux__
    return __atomic_load_n(&g_quit, __ATOMIC_ACQUIRE) != 0;
#else
    return InterlockedCompareExchange(&g_quit, 0, 0) != 0;
#endif
}
inline void quit_point() { if (t_low && quitting()) quit_park(); }       // at the start of every guest call that can block or is polled
DWORD quit_wait(u32 n, const HANDLE* h, bool all, DWORD ms);         // WaitForMultipleObjects that parks when the run ends
void quit_sleep(DWORD ms);
}
