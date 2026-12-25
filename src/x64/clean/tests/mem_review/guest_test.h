// guest_test.h - the ground of the mem_review tests: the REAL product .cpp is included by a test and runs here without the game, under
// -fsanitize=address,undefined (run.py). Offered: guest memory below 4 GB with poisoned zones round every block, a low stack (rows hand
// addresses of their locals to the game), a dispatcher that reaches the rows of the included files by themselves, and stubs for the rest.
//   #include "guest_test.h"            first
//   #include "../../own/....cpp"       the unit under test
//   together(8, 2000, [&](int thread, int round) { ... })   the same rows from several threads at once, each with a guest stack and registers of its own
//   TEST("what must hold") { u32 a = block(0x838); stub(0x46CF40, [](Cpu& c) { c.eax = 1; }); ... CHECK(x == 1); }
// A call of a game function without row or stub ends the test with its address. One process = one test (run.py), so a fault names its test.
#pragma once
#define K3_VIA_DISPATCHER
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>
#include <map>
#include <pthread.h>
#include <string>
#include <sys/mman.h>
#include <sanitizer/asan_interface.h>
#include "../../pre_x64.h"
#include "../../own/hot.h"
#include "../../own/shared/mission_end.cpp"                                // units with a list of a mission register there before main()

namespace x32 { extern thread_local u32 g_fs; }
namespace guest_test {
using x32::Cpu; using x32::u8; using x32::u32; using x32::s32;
struct Test { const char* name; void (*run)(); Test* next; };
inline Test* tests = nullptr;
struct Register { Test t; Register(const char* n, void (*f)()) : t{n, f, tests} { tests = &t; } };
inline std::map<u32, std::function<void(Cpu&)>>& stubs() { static std::map<u32, std::function<void(Cpu&)>> s; return s; }
inline std::map<u32, x32::Fn>& rows() { static std::map<u32, x32::Fn> r; return r; }
inline void stub(u32 function, std::function<void(Cpu&)> f) { stubs()[function] = std::move(f); }
inline std::function<void(Cpu&)> stubsOf(u32 function) { return stubs()[function]; }
inline int logged = 0; inline std::string lastLog;                         // glog lines
constexpr u32 kRoom = 0x30000000, kRoomBytes = 0x4000000;                 // blocks: poisoned until block() gives them out
inline u32 used = kRoom + 0x1000;
inline std::recursive_mutex& heapLock() { static std::recursive_mutex m; return m; }
inline u32 block(u32 bytes) {                                             // zeroed; 64 bytes before and after it are poisoned
    const std::lock_guard<std::recursive_mutex> hold(heapLock());
    const u32 at = used; used += ((bytes + 15) & ~15u) + 64;
    if (used > kRoom + kRoomBytes) { printf("the test asks for too much memory (%u)\n", bytes); exit(3); }
    ASAN_UNPOISON_MEMORY_REGION(reinterpret_cast<void*>(uintptr_t(at)), bytes);
    std::memset(reinterpret_cast<void*>(uintptr_t(at)), 0, bytes);
    return at;
}
inline std::map<u32, u32>& sizes() { static std::map<u32, u32> s; return s; }
inline u32 take(u32 bytes) { const std::lock_guard<std::recursive_mutex> hold(heapLock()); const u32 a = block(bytes); sizes()[a] = bytes; return a; }   // the game's heap: give() makes the block unreadable
inline void give(u32 at) {
    if (!at) return;
    const std::lock_guard<std::recursive_mutex> hold(heapLock());
    const auto f = sizes().find(at);
    if (f == sizes().end()) { printf("FAIL give back of %08X, which is no block (or a second time)\n", at); fflush(stdout); abort(); }
    ASAN_POISON_MEMORY_REGION(reinterpret_cast<void*>(uintptr_t(at)), f->second); sizes().erase(f);
}
inline u32 text(const char* s) { const u32 n = u32(std::strlen(s)) + 1, a = block(n); std::memcpy(reinterpret_cast<void*>(uintptr_t(a)), s, n); return a; }
inline void setText(u32 at, const char* s) { std::strcpy(reinterpret_cast<char*>(uintptr_t(at)), s); }
inline char* chars(u32 at) { return reinterpret_cast<char*>(uintptr_t(at)); }
inline u32& word(u32 at) { return x32::m32(at); }
inline void reads(u32 at) { const volatile u32 seen = *reinterpret_cast<const volatile u32*>(uintptr_t(at)); (void)seen; }   // a stub reads its object as the game's function does: word(at); alone is left out by the compiler
inline u32 arg(const Cpu& c, int i) { return x32::m32(c.esp + 4 + 4 * i); }
inline void answer(Cpu& c, u32 eax) { c.eax = eax; }
inline void answerFloat(Cpu& c, double v) { c.top = (c.top - 1) & 7; c.st[c.top & 7] = v; }
inline int failed = 0;
inline bool lenient = false;                                              // a long loader of which one part is tested: calls without row or stub answer 0
#define CHECK(x) do { if (!(x)) { ++guest_test::failed; printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #x); } } while (0)
#define TEST_CAT_(a, b) a##b
#define TEST_CAT(a, b) TEST_CAT_(a, b)
#define TEST(name) static void TEST_CAT(test_, __LINE__)(); static guest_test::Register TEST_CAT(reg_, __LINE__)(name, TEST_CAT(test_, __LINE__)); static void TEST_CAT(test_, __LINE__)()
inline void* place(u32 at, u32 bytes) {
    void* p = mmap(reinterpret_cast<void*>(uintptr_t(at)), bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE | MAP_NORESERVE, -1, 0);
    if (p != reinterpret_cast<void*>(uintptr_t(at))) { printf("no memory at %08X\n", at); exit(3); }
    return p;
}
inline const char* wanted = nullptr;
// 25.12 (USN09, a table of the bomb sight without a lock): the workers of the frame run one hook for several objects at once. Every thread starts its rounds together
// with the others; a table that is not safe is read in pieces, used after its memory moved (the sanitizer names it) or gives a wrong answer (CHECK). No proof: a race
// can be missed, so a plant without the lock must be caught (plants.tsv)
inline void together(int threads, int rounds, const std::function<void(int, int)>& work) {
    constexpr u32 kHost = 0x24000000, kGuest = 0x2A000000, kEach = 0x200000;
    static const bool laid = [] { place(kHost, 16 * kEach); place(kGuest, 16 * kEach); return true; }(); (void)laid;
    struct Job { int n, rounds; const std::function<void(int, int)>* work; std::atomic<int>* ready; int threads; };
    std::atomic<int> ready{0}; std::vector<Job> jobs(threads); std::vector<pthread_t> ids(threads);
    for (int i = 0; i < threads; ++i) {
        jobs[i] = {i, rounds, &work, &ready, threads};
        pthread_attr_t a; pthread_attr_init(&a); pthread_attr_setstack(&a, reinterpret_cast<void*>(uintptr_t(kHost + i * kEach)), kEach);   // low, as the game's threads
        if (pthread_create(&ids[i], &a, [](void* p) -> void* {
            const Job& j = *static_cast<Job*>(p); x32::cur()->esp = kGuest + (j.n + 1) * kEach - 0x1000; x32::g_fs = block(16);
            j.ready->fetch_add(1); while (j.ready->load() < j.threads) std::this_thread::yield();
            for (int r = 0; r < j.rounds; ++r) (*j.work)(j.n, r);
            return nullptr; }, &jobs[i])) { puts("no thread"); exit(3); }
        pthread_attr_destroy(&a);
    }
    for (pthread_t t : ids) pthread_join(t, nullptr);
}
inline void* body(void*) {
    static Cpu dummy; (void)dummy;
    x32::cur()->esp = 0x2FFF0000u - 0x10000u; x32::g_fs = block(16);
    for (Test* t = tests; t; t = t->next) if (!std::strcmp(t->name, wanted)) { t->run(); return t; }
    printf("no test %s\n", wanted); failed = 1; return nullptr;
}
}
namespace x32 {
Cpu* cur() { static thread_local Cpu c{}; return &c; }
thread_local u32 g_fs = 0;                                                // where the rows keep their chain of handlers: body() gives it a place
void glog(const char* f, ...) { char b[1024]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); ++guest_test::logged; guest_test::lastLog = b; }
void gstop(Cpu*, const char* f, ...) { va_list a; va_start(a, f); printf("STOP "); vprintf(f, a); va_end(a); printf("\n"); fflush(stdout); _Exit(4); }
Rep::Rep(u32 v, const char* m, const char* n, Fn f) : va(v), module(m), name(n), fn(f), next(nullptr) { guest_test::rows()[v] = f; }
bool rep_own(Rep*) { return true; }
bool rep_on(const char*, u32) { return true; }
void call(Cpu& c, u32 address) {
    if (const auto s = guest_test::stubs().find(address); s != guest_test::stubs().end()) { s->second(c); return; }
    if (const auto r = guest_test::rows().find(address); r != guest_test::rows().end()) { r->second(c); return; }
    if (guest_test::lenient) { c.eax = 0; return; }
    printf("FAIL unexpected call of %08X\n", address); fflush(stdout); _Exit(5);
}
}
// own/shared/memory.cpp over the checked heap (weak: a test that includes memory.cpp itself keeps that)
namespace game {
[[gnu::weak]] void* allocate(x32::u32 bytes) { return reinterpret_cast<void*>(uintptr_t(guest_test::take(bytes))); }
[[gnu::weak]] void release(void* block) { guest_test::give(x32::u32(uintptr_t(block))); }
[[gnu::weak]] void* poolAllocate(x32::u32 bytes) { return reinterpret_cast<void*>(uintptr_t(guest_test::take(bytes))); }
[[gnu::weak]] void poolRelease(void* block, x32::u32) { guest_test::give(x32::u32(uintptr_t(block))); }
}
using guest_test::block; using guest_test::take; using guest_test::give; using guest_test::setText; using guest_test::chars; using guest_test::word; using guest_test::reads;
#ifndef GUEST_TEST_WITHOUT_TEXT                                            // for a unit with a namespace of that name
using guest_test::text;
#endif
using guest_test::arg; using guest_test::stub; using guest_test::stubsOf; using guest_test::answer; using guest_test::answerFloat; using x32::Cpu; using x32::u8; using x32::u16; using x32::u32; using x32::s32;

int main(int argc, char** argv) {
    using namespace guest_test;
    if (argc < 2) { for (Test* t = tests; t; t = t->next) puts(t->name); return 0; }
    wanted = argv[1];
    place(0xCE0000, 0x590000);                                            // the game's constants and variables (zero until a test writes them)
    place(kRoom, kRoomBytes); ASAN_POISON_MEMORY_REGION(reinterpret_cast<void*>(uintptr_t(kRoom)), kRoomBytes);
    place(0x2FF00000, 0xF0000);                                           // the guest stack
    void* stack = place(0x28000000, 0x1000000);                           // the host stack: below 4 GB as in boot.exe
    pthread_attr_t a; pthread_attr_init(&a); pthread_attr_setstack(&a, stack, 0x1000000); pthread_t t;
    if (pthread_create(&t, &a, body, nullptr)) { puts("no thread"); return 3; }
    void* found; pthread_join(t, &found);
    printf("%s: %s\n", failed ? "FAILED" : "ok", wanted);
    return failed != 0;
}
