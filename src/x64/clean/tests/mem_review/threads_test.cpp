// threads_test.cpp - the Linux glue of guest threads and of the end of the game (linux/boot/threads_linux.cpp, quit_linux.cpp): a thread that is over before CreateThread has written its
// line, a handle that is closed before the thread has run its first line, a step of the end that needs more than its time, the signal that asks for the end. What must come late is delayed here, so each case comes every time.
#include <unistd.h>
#include <pthread.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int slowCreate, slowLog; static void testExit(int);
static int createSlowly(pthread_t* t, const pthread_attr_t* a, void* (*f)(void*), void* p) { const int e = pthread_create(t, a, f, p); usleep(slowCreate); return e; }
static int destroySlowly(pthread_attr_t* a) { usleep(slowLog); return pthread_attr_destroy(a); }
#include "../../linux/boot/kobj.cpp"
#define pthread_create createSlowly
#define pthread_attr_destroy destroySlowly
#undef IMP
#undef A
#undef RET32
enum { ERROR_ACCESS_DENIED = 5, ERROR_INVALID_HANDLE = 6, ERROR_INVALID_PARAMETER = 87, ERROR_NOT_ENOUGH_MEMORY = 8 };
#define IMP(dll, name, n) static void s_##name(x32::Cpu& c)
#define A(i) (x32::m32(c.esp + 4u + 4u * (i)))
#define RET32(v) do { c.eax = (x32::u32)(v); return; } while (0)
#include "../../linux/boot/threads_linux.cpp"
#undef pthread_create
#undef pthread_attr_destroy
#define _exit testExit
#define g_first g_firstToQuit
#include "../../linux/boot/quit_linux.cpp"
#undef _exit
#undef g_first
#include <atomic>
#include <new>
#include <sys/mman.h>
static thread_local bool isInSignal; static std::atomic<int> takenInSignal;                    // memory taken by the thread a signal has stopped: it may itself stand in malloc, with the lock
void* operator new(size_t n) { if (isInSignal) ++takenInSignal; if (void* p = malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { free(p); }
void operator delete(void* p, size_t) noexcept { free(p); }
extern "C" unsigned long long run_on_stack(void*, unsigned long long, unsigned long long (*fn)(void*), void* arg) { return fn(arg); }
static bool lastStepOver; static int bad;
static void check(bool ok, const char* what) { if (!ok) { printf("FAIL threads_test.cpp %s\n", what); bad = 1; } }
static void testExit(int) { check(takenInSignal == 0, "the signal handler takes memory"); check(lastStepOver, "the end came before its last step was over"); if (!bad) puts("ok: the end"); fflush(stdout); (_exit)(bad); }
namespace x32 {
__declspec(thread) u32 g_fs;
void glog(const char* f, ...) { char b[600]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); }   // it reads its arguments, as the real one does
void gstop(Cpu*, const char* f, ...) { printf("STOP %s\n", f); (_exit)(3); }
u32 gpages(u32 n, u32, bool, u32) { void* p = mmap(nullptr, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_32BIT, -1, 0); return p == MAP_FAILED ? 0 : u32(uintptr_t(p)); }
bool gpages_free(u32) { return true; }
u32 gcall(Cpu&, u32, std::initializer_list<u32>, u32, u32) { return 0; }  // the thread's own work: none, it ends at once
void gfree(u32) {} void faults_on() {} void tls_thread_init(u32) {} void tls_thread_start(Cpu&, bool) {} void tls_thread_end(Cpu&) {}
}
static x32::u32 newThread() {
    x32::u32 stack = x32::gpages(0x1000, 0, true, 4), h = x32::m32(0x40003C) = 0x100; x32::m32(0x400000 + h + 24 + 72) = 0x10000;   // the size of a stack in the head of the exe
    static x32::Cpu c{}; c.esp = stack + 0x800; for (x32::u32 i = 1; i <= 6; ++i) x32::m32(c.esp + 4 * i) = 0; x32::m32(c.esp + 12) = 0x401000; x32::s_CreateThread(c); return c.eax;
}
static void overBeforeTheLog() { slowLog = 200000; const x32::u32 h = newThread(); check(h != 0, "no thread"); check(x32::kobj::handle_close(h), "no handle"); }
static void closedBeforeItRuns() {
    slowCreate = 200000; x32::u32 h; { std::lock_guard l(x32::g_tm); h = newThread(); check(x32::kobj::handle_close(h), "no handle"); }   // the new thread waits at its second line meanwhile
    usleep(300000);
}
static void stepOverTime() {
    x32::quit_add("the last one", [] { usleep(700000); lastStepOver = true; }, 5000); x32::quit_add("needs too long", [] { usleep(300000); }, 50); x32::quit_all(0, "test");   // newest first
}
static void stoppedFromOutside() {
    lastStepOver = true; x32::quit_watch(0, nullptr); usleep(100000);
    isInSignal = true; raise(SIGTERM); isInSignal = false;
    for (int i = 0; i < 50; ++i) usleep(100000);                           // testExit looks at takenInSignal and ends the process: it may be there before this line
    check(false, "SIGTERM does not end the game");
}
int main(int argc, char** argv) {
    static const struct { const char* name; void (*run)(); } kTests[] = {{"a thread that is over before its line in the log", overBeforeTheLog}, {"a handle closed before the thread runs", closedBeforeItRuns}, {"a step of the end that needs too long", stepOverTime}, {"the game is asked to end by a signal", stoppedFromOutside}};
    if (argc < 2) { for (const auto& t : kTests) puts(t.name); return 0; }
    mmap(reinterpret_cast<void*>(0x400000), 0x1000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    for (const auto& t : kTests) if (!strcmp(argv[1], t.name)) { t.run(); if (!bad) printf("ok: %s\n", t.name); }
    fflush(stdout); (_exit)(bad);
}
