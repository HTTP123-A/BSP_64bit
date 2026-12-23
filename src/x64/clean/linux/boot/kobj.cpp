// kobj.cpp - the handle table of kobj.h (plan L1; L2 builds the waits on it). Linux only.
#include "kobj.h"
#include <climits>
#include <ctime>
#include <linux/futex.h>
#include <string_view>
#include <sys/syscall.h>
#include <unistd.h>
#include <vector>
namespace x32::kobj {
namespace {
std::atomic<uint32_t> g_gen{0};
std::mutex g_tm; std::vector<Object*> g_tab;                             // [k] = handle 0x1000 + 4 * k
constexpr uint32_t kFirst = 0x1000, kMost = 1 << 20;
}
uint32_t handle_new(Object* o) {
    std::lock_guard l(g_tm);
    for (size_t k = 0; k < g_tab.size(); ++k) if (!g_tab[k]) { g_tab[k] = o; return kFirst + 4 * static_cast<uint32_t>(k); }
    if (g_tab.size() >= kMost) return 0;
    g_tab.push_back(o); return kFirst + 4 * static_cast<uint32_t>(g_tab.size() - 1);
}
Object* handle_get(uint32_t h, const char* type) {
    std::lock_guard l(g_tm);
    if (h < kFirst || (h & 3)) return nullptr;
    const size_t k = (h - kFirst) / 4; if (k >= g_tab.size() || !g_tab[k]) return nullptr;
    Object* o = g_tab[k]; if (type && std::string_view(o->type) != type) return nullptr;
    ++o->refs; return o;
}
bool handle_close(uint32_t h) {
    Object* o = nullptr;
    { std::lock_guard l(g_tm); if (h < kFirst || (h & 3)) return false; const size_t k = (h - kFirst) / 4; if (k >= g_tab.size() || !g_tab[k]) return false; o = g_tab[k]; g_tab[k] = nullptr; }
    release(o); return true;
}
uint32_t handle_dup(uint32_t h) { Object* o = handle_get(h); if (!o) return 0; const uint32_t d = handle_new(o); if (!d) release(o); return d; }
void release(Object* o) { if (o && --o->refs == 0) delete o; }
void signal(Object* o) {
    { std::lock_guard l(o->m); o->signaled = true; } if (o->manual) o->cv.notify_all(); else o->cv.notify_one();
    g_gen.fetch_add(1); syscall(SYS_futex, &g_gen, FUTEX_WAKE_PRIVATE, INT_MAX, nullptr, nullptr, 0);
}
uint32_t generation() { return g_gen.load(); }
void wait_change(uint32_t gen, uint32_t ms) {
    const timespec t{static_cast<time_t>(ms / 1000), static_cast<decltype(timespec::tv_nsec)>(ms % 1000) * 1000000};
    syscall(SYS_futex, &g_gen, FUTEX_WAIT_PRIVATE, gen, ms == 0xFFFFFFFFu ? nullptr : &t, nullptr, 0);
}
void reset(Object* o) { std::lock_guard l(o->m); o->signaled = false; }
uint32_t wait_one(Object* o, uint32_t ms) {
    std::unique_lock l(o->m);
    const auto ready = [o] { return o->signaled; };
    if (ms == 0xFFFFFFFFu) o->cv.wait(l, ready);
    else if (!o->cv.wait_for(l, std::chrono::milliseconds(ms), ready)) return 0x102;
    if (!o->manual) o->signaled = false;
    return 0;
}
}
