// quit_linux.cpp - runtime/quit.cpp for the Linux boot (plan L1): the same calls (quit.h), POSIX inside. The Windows version parks every guest thread
// on its own Windows stack because TerminateProcess hung in the kernel with threads on low stacks (14.12); Linux has no such case, so here the way out
// is: the quit_add functions (newest first, each on a thread of its own with its time limit), then _exit(code). Other threads that ask to quit park.
// quit_wait (WaitForMultipleObjects that parks) belongs to the kernel32 wait objects of the Linux imports (plan L2): not here.
#include "../../../runtime/quit.h"
#include "../../lowstack.h"
#include <atomic>
#include <chrono>
#include <csignal>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <thread>
namespace x32 {
volatile LONG g_quit; HANDLE g_quit_ev = nullptr; __declspec(thread) bool t_low;
static std::atomic<int32_t> g_low{0}, g_first{0}, g_stops{0}; static u32 g_code;
static struct { const char* name; void (*fn)(); u32 ms; } g_stop[16];
void quit_add(const char* name, void (*fn)(), u32 ms) { const int32_t k = g_stops++; if (k < 16) g_stop[k] = {name, fn, ms}; }
[[noreturn]] void quit_park() { for (;;) pause(); }
u64 run_low(void* base, u64 size, u64 (*fn)(void*), void* arg) {   // u64 is unsigned long here: the same 64 bits as run_on_stack's unsigned long long
    ++g_low; t_low = true; const u64 r = run_on_stack(base, size, reinterpret_cast<unsigned long long (*)(void*)>(fn), arg); t_low = false; --g_low; return r;
}
static void lead() {
    InterlockedExchange(&g_quit, 1);
    std::thread([] { std::this_thread::sleep_for(std::chrono::seconds(20)); glog("QUIT: not finished after 20 s: _exit"); std::fflush(nullptr); _exit(g_code ? g_code : 97); }).detach();
    for (int32_t k = std::min<int32_t>(g_stops.load(), 16); k--;) {
        const auto t0 = std::chrono::steady_clock::now(); std::mutex m; std::condition_variable cv; bool done = false;
        std::thread([&, k] { g_stop[k].fn(); std::lock_guard l(m); done = true; cv.notify_one(); }).detach();
        std::unique_lock l(m); const bool ok = cv.wait_for(l, std::chrono::milliseconds(g_stop[k].ms), [&] { return done; });
        glog("QUIT: %s %s, %lld ms", g_stop[k].name, ok ? "closed" : "NOT closed in time", (long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count());
        if (!ok) { l.release(); }                                     // the helper still holds m and cv: leave them to it (the process ends below)
    }
    glog("QUIT: _exit(%u), %ld guest threads were on low stacks", g_code, g_low.load()); std::fflush(nullptr); _exit(static_cast<int>(g_code));
}
[[noreturn]] void quit_all(u32 code, const char* why) {
    if (!g_first.exchange(1)) { g_code = code; glog("QUIT: code %u, %s", code, why); std::thread(lead).detach(); }
    quit_park();
}
void quit_sleep(DWORD ms) { quit_point(); for (DWORD left = ms; ; ) { const DWORD s = left < 20 ? left : 20; Sleep(s); quit_point(); if (ms == INFINITE) continue; left -= s; if (!left) return; } }
static u32 g_sec; static void (*g_report)(const char*);
static void on_term(int) { static std::atomic<int> once{0}; if (!once.exchange(1)) std::thread([] { quit_all(98, "asked from outside (SIGTERM)"); }).detach(); }
void quit_watch(u32 seconds, void (*report)(const char*)) {
    g_sec = seconds; g_report = report; std::signal(SIGTERM, on_term);   // Linux stand-in for the stop event Local\BSP_x64_stop_<pid>
    if (seconds) std::thread([] { std::this_thread::sleep_for(std::chrono::seconds(g_sec)); if (g_report) g_report("time limit"); quit_all(99, "time limit"); }).detach();
}
}
