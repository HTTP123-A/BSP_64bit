// media_rt.cpp - plan L6: the guest runtime as far as imports/imp_fmod.cpp and imports/imp_films.cpp need it, for their unit tests only (see media_rt.h).
// Guest memory = one block below 4 GB (a bump heap; the last block given back is reused), host functions = small guest tokens, gcall = a host call
// with the words on the guest stack. glog prints "log: ...", gstop prints "STOP ..." and ends the test with exit code 3.
#include "media_rt.h"
#include "../../../runtime/quit.h"   // windows.h (Linux: the stub of clean/linux/native/inc)
#ifndef _WIN32
#include <sys/mman.h>
#include <unistd.h>
#ifndef MAP_FIXED_NOREPLACE
#define MAP_FIXED_NOREPLACE 0x100000
#endif
#endif
#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <thread>
using namespace x32;
namespace {
u8* g_base; u32 g_size, g_top, g_last; std::mutex g_mm;      // g_last: the newest block (given back = top goes back)
std::map<std::string, int> g_live; std::string g_home; int g_bad;
std::map<u32, Fn> g_fns; u32 g_fn_area, g_fn_next;
thread_local Cpu* t_cpu; thread_local u32 t_err;
Imp* g_imps;
bool reserve(u32 bytes) {
    for (uintptr_t at : {0x10000000u, 0x20000000u, 0x40000000u, 0x60000000u}) {
#ifdef _WIN32
        void* p = VirtualAlloc((void*)at, bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
#else
        void* p = mmap((void*)at, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
        if (p == MAP_FAILED) p = nullptr; else if (p != (void*)at) { munmap(p, bytes); p = nullptr; }
#endif
        if (p) { g_base = (u8*)p; g_size = bytes; g_top = 0x10000; return true; }   // the first 64 KB stay unused: no guest pointer is null
    }
    return false;
}
u32 bump(u32 n, u32 align) {
    std::lock_guard l(g_mm); const u32 at = (g_top + 16 + align - 1) & ~(align - 1); if (!g_base || (u64)at + n > g_size) return 0;
    memcpy(g_base + at - 8, &n, 4); g_top = at + n; g_last = at; return (u32)(uintptr_t)(g_base + at);
}
}
namespace x32 {
Imp::Imp(const char* d, const char* n, void (*f)(Cpu&)) : dll(d), name(n), fn(f), next(g_imps) { g_imps = this; }
u32 ga(const void* p) { const uintptr_t a = (uintptr_t)p; if (a >> 32) gstop(nullptr, "host pointer %p is not below 4 GB", p); return (u32)a; }
u32 gmalloc(u32 n, bool zero) { const u32 a = bump(n ? n : 1, 16); if (a && zero) memset(gp(a), 0, n); return a; }
void gfree(u32 p) { std::lock_guard l(g_mm); if (p && g_base && p - (u32)(uintptr_t)g_base == g_last) { g_top = g_last - 16; g_last = 0; } }
u32 gsize(u32 p) { u32 n = 0; if (p) memcpy(&n, gp<u8>(p) - 8, 4); return n; }
u32 grealloc(u32 p, u32 n, bool zero) { const u32 q = gmalloc(n, zero); if (q && p) memcpy(gp(q), gp(p), std::min(n, gsize(p))); gfree(p); return q; }
u32 gpages(u32 bytes, u32, bool, u32) { const u32 a = bump(bytes, 0x10000); if (a) memset(gp(a), 0, bytes); return a; }
bool gpages_free(u32) { return true; }
u32 gstr(const char* s) { const u32 n = (u32)strlen(s) + 1, a = gmalloc(n); if (a) memcpy(gp(a), s, n); return a; }
u32 gwstr(const wchar_t* s) { u32 n = 0; while (s[n]) ++n; const u32 a = gmalloc(2 * (n + 1)); for (u32 i = 0; i <= n; ++i) gp<u16>(a)[i] = (u16)s[i]; return a; }
u32 host_fn(const char*, void (*fn)(Cpu&)) { std::lock_guard l(g_mm); for (auto& x : g_fns) if (x.second == fn) return x.first; const u32 a = g_fn_next; g_fn_next += 16; g_fns[a] = fn; return a; }
u32 import_address(const char* dll, const char* name) { for (Imp* i = g_imps; i; i = i->next) if (!strcmp(i->dll, dll) && !strcmp(i->name, name)) return host_fn(name, i->fn); return 0; }
u32 gcall(Cpu& c, u32 va, std::initializer_list<u32> st, u32 ecx, u32 edx) {
    Fn f = nullptr; { std::lock_guard l(g_mm); auto i = g_fns.find(va); if (i != g_fns.end()) f = i->second; } if (!f) gstop(&c, "gcall of %08X: no host function there (no translated code in this test)", va);
    const u32 sp = c.esp; c.esp -= 4 * (u32)st.size(); u32 k = 0; for (u32 v : st) m32(c.esp + 4 * k++) = v; c.esp -= 4; m32(c.esp) = 0; c.ecx = ecx; c.edx = edx; f(c); c.esp = sp; return c.eax;
}
Cpu* cur() { return t_cpu; }
Cpu* attach(const char*, u32 stack) { Cpu* c = new Cpu{}; const u32 s = gpages(stack); if (!s) gstop(nullptr, "no guest stack"); c->esp = s + stack - 64; c->cw = 0x27F; t_cpu = c; return c; }
void detach() { t_cpu = nullptr; }
void set_err(u32 e) { t_err = e; } u32 get_err() { return t_err; }
void glog(const char* fmt, ...) { char b[2048]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a); printf("log: %s\n", b); fflush(stdout); }
void gstop(Cpu*, const char* fmt, ...) { char b[2048]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a); printf("STOP %s\n", b); fflush(stdout); std::_Exit(3); }
int live(const char* key, int def) { auto i = g_live.find(key); return i == g_live.end() ? def : i->second; }
const std::string& home() { return g_home; }
// paths: the tests pass real paths, so a guest path is its own real path
std::wstring wide(const char* s) { std::wstring w; for (; s && *s; ++s) w += (wchar_t)(unsigned char)*s; return w; }
bool is_device(const std::wstring&) { return false; }
std::wstring path_full(const std::wstring& p) { return p; }
std::wstring path_map(const std::wstring& p, bool) { return p; }
// runtime/quit.h: nothing quits in a test; run_low runs on the caller's stack
volatile LONG g_quit; HANDLE g_quit_ev; __declspec(thread) bool t_low;
void quit_park() { for (;;) std::this_thread::sleep_for(std::chrono::seconds(1)); }
u64 run_low(void*, u64, u64 (*fn)(void*), void* arg) { t_low = true; return fn(arg); }
}
namespace mrt {
void init(const std::string& home) {
    g_home = home; if (!g_home.empty() && g_home.back() != '/' && g_home.back() != '\\') g_home += '/';
    if (!reserve(1u << 30)) { printf("STOP no guest memory below 4 GB\n"); std::_Exit(3); }
    g_fn_area = gmalloc(0x10000, true); g_fn_next = g_fn_area; attach("test main");
}
void set_live(const char* key, int value) { g_live[key] = value; }
static u32 run(Fn f, const char* what, std::initializer_list<u32> args) {
    Cpu& c = *t_cpu; const u32 sp = c.esp; c.esp -= 4 * (u32)args.size(); u32 k = 0; for (u32 v : args) m32(c.esp + 4 * k++) = v; c.esp -= 4; m32(c.esp) = 0xC0DE0000u;
    f(c); if (c.esp != sp) { ++g_bad; printf("POP %s: %d words popped, %u passed\n", what, (int)(c.esp - (sp - 4 - 4 * (u32)args.size())) / 4 - 1, (u32)args.size()); fflush(stdout); }
    c.esp = sp; return c.eax;
}
static Imp* find(const char* dll, const char* name, bool prefix) { for (Imp* i = g_imps; i; i = i->next) if (!strcmp(i->dll, dll) && (prefix ? !strncmp(i->name, name, strlen(name)) : !strcmp(i->name, name))) return i; return nullptr; }
bool has(const char* dll, const char* name) { return find(dll, name, false) != nullptr; }
u32 call(const char* dll, const char* name, std::initializer_list<u32> args) { Imp* i = find(dll, name, false); if (!i) gstop(nullptr, "no shim %s!%s", dll, name); return run(i->fn, name, args); }
u32 call_prefix(const char* dll, const char* start, std::initializer_list<u32> args) { Imp* i = find(dll, start, true); if (!i) gstop(nullptr, "no shim %s!%s...", dll, start); return run(i->fn, i->name, args); }
u32 vcall(u32 obj, int slot, std::initializer_list<u32> args) {
    const u32 va = m32(m32(obj) + 4 * slot); Fn f = nullptr; { std::lock_guard l(g_mm); auto i = g_fns.find(va); if (i != g_fns.end()) f = i->second; } if (!f) gstop(nullptr, "vcall: slot %d of %08X is no host function", slot, obj);
    u32 w[16]; u32 n = 0; w[n++] = obj; for (u32 v : args) if (n < 16) w[n++] = v;
    switch (n) {   // initializer_list cannot be built at run time: up to 8 words with this
        case 1: return run(f, "vcall", {w[0]}); case 2: return run(f, "vcall", {w[0], w[1]}); case 3: return run(f, "vcall", {w[0], w[1], w[2]});
        case 4: return run(f, "vcall", {w[0], w[1], w[2], w[3]}); case 5: return run(f, "vcall", {w[0], w[1], w[2], w[3], w[4]});
        case 6: return run(f, "vcall", {w[0], w[1], w[2], w[3], w[4], w[5]}); case 7: return run(f, "vcall", {w[0], w[1], w[2], w[3], w[4], w[5], w[6]});
        case 8: return run(f, "vcall", {w[0], w[1], w[2], w[3], w[4], w[5], w[6], w[7]});
    }
    gstop(nullptr, "vcall with %u words", n);
}
int bad_pops() { return g_bad; }
u32 mem(u32 n) { return gmalloc(n, true); }
u32 str(const char* s) { return gstr(s); }
u32 callback(void (*fn)(Cpu&)) { return host_fn("test callback", fn); }
}
