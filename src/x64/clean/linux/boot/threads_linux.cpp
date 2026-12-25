// threads_linux.cpp - eh/threads.cpp for the Linux boot (plan L1): guest thread = Cpu + guest stack + guest TEB (4 pages: TEB, static TLS array,
// TLS slots 64.., FLS slots), the same layout and rules as on Windows. Our own threads run on a host stack below 4 GB (clean C++ hands
// addresses of its locals to translated code as u32): run_low on a pool stack from gpages. Differences from Windows:
//   - a host thread the guest only borrowed (main, sound, ...) ends through a pthread key destructor instead of an FLS callback;
//   - a guest thread handle is a kobj thread object (kobj.h): signaled when the thread ends, exit code kept; L2's waits work on it;
//   - CREATE_SUSPENDED: the new thread waits for ResumeThread; SuspendThread of a running thread is not possible on Linux (logged, refused);
//   - priorities are kept and reported back (Linux threads of one user cannot be raised); affinity goes to pthread_setaffinity_np.
#include "../../../eh/eh.h"
#include <windows.h>
#include "../../lowstack.h"
#include "../../../runtime/quit.h"
#include "kobj.h"
#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <map>
#include <mutex>
#include <pthread.h>
#include <sched.h>
#include <thread>
#define ONCE_LOG(...) do { static std::atomic_flag once_ = ATOMIC_FLAG_INIT; if (!once_.test_and_set()) { x32::glog(__VA_ARGS__); } } while (0)   // as imports/imp.h
namespace x32 {
__declspec(thread) GThread* t_me;
static std::mutex g_l; static GThread* g_first; static u32 g_made;
extern "C" GThread** const g64_threads = &g_first;                     // for tests/prof: the guest threads, read from outside without stopping anything
Cpu* cur() { return t_me ? t_me->c : nullptr; }
void each_thread(void (*f)(GThread*, void*), void* p) { std::lock_guard l(g_l); for (GThread* t = g_first; t; t = t->next) f(t, p); }

// the thread object behind a guest thread handle
struct ThreadObj final : kobj::Object {
    ThreadObj() : kobj::Object("thread") {}
    u32 tid = 0, code = 259;                                            // STILL_ACTIVE until the thread ends
    std::atomic<int> priority{0}; bool suspended = false; std::condition_variable resume; pthread_t pt{};
};
static std::mutex g_tm; static std::map<u32, ThreadObj*> g_by_tid;       // tid -> object (one reference), for GetCurrentThread / ResumeThread by id

// A thread that does not reach enter() within 5 s is named in the log once (and again when it comes after all)
struct Wait_ { int64_t id; DWORD t0; u32 fn; bool said; }; static Wait_ g_wait[64]; static std::mutex g_wl;
static void late() { for (;;) { Sleep(1000); std::lock_guard l(g_wl); for (Wait_& w : g_wait) if (w.id && w.t0 && !w.said && (int32_t)(GetTickCount() - w.t0) > 5000) { w.said = true; glog("THREAD %lld (%08X) has not started after %u ms", (long long)w.id, w.fn, GetTickCount() - w.t0); } } }
static void expect(int64_t id, u32 fn, bool runs) { std::lock_guard l(g_wl); for (Wait_& w : g_wait) if (!w.id) { w = {id, runs ? GetTickCount() | 1 : 0, fn, false}; break; } }
static void resumed(int64_t id) { std::lock_guard l(g_wl); for (Wait_& w : g_wait) if (w.id == id && !w.t0) w.t0 = GetTickCount() | 1; }
static void arrived(int64_t id) { std::lock_guard l(g_wl); for (Wait_& w : g_wait) if (w.id == id) { if (w.said) glog("THREAD %lld came after %u ms", (long long)id, GetTickCount() - w.t0); w.id = 0; } }

// host stacks below 4 GB: a pool made at the first attach(), larger ones on demand; back in the list when the thread has ended, never freed
struct HStack { u32 base, size; HStack* next; };
static const u32 HS = 0x400000, HN = 48; static std::mutex g_hl; static HStack g_pool[HN], *g_hfree; static u32 g_hmade, g_hused, g_hmost;
static void host_stacks() {
    std::lock_guard l(g_hl); if (!g_hmade) if (const u32 b = gpages(HS * HN)) for (; g_hmade < HN; ++g_hmade) { g_pool[g_hmade] = {b + HS * g_hmade, HS, g_hfree}; g_hfree = &g_pool[g_hmade]; }
}
static HStack* host_take(u32 n) {
    std::lock_guard l(g_hl); HStack** q = &g_hfree; while (*q && (*q)->size < n) q = &(*q)->next; HStack* h = *q;
    if (h) *q = h->next; else if (const u32 b = gpages(n)) { h = new HStack{b, n, nullptr}; ++g_hmade; }
    if (h && !low_stack(gp(h->base), h->size)) { h->next = g_hfree; g_hfree = h; h = nullptr; }
    if (h && ++g_hused > g_hmost) g_hmost = g_hused; return h;
}
static void host_give(HStack* h) { std::lock_guard l(g_hl); h->next = g_hfree; g_hfree = h; --g_hused; }
void host_stacks_report() {
    u32 most = 0; std::lock_guard l(g_hl);
    // The pool lock prevents reuse of free stacks. Running threads write their stacks without it.
    for (HStack* h = g_hfree; h; h = h->next) if (h->size == HS) { const u64* p = gp<u64>(h->base + 0x11000); u32 i = 0; const u32 n = (HS - 0x11000) / 8; while (i < n && !p[i]) ++i; most = std::max(most, HS - 0x11000 - 8 * i); }
    glog("host stacks: %u made, %u in use, %u at most, deepest use of a free pool stack %u KB of %u", g_hmade, g_hused, g_hmost, most >> 10, HS >> 10);
}
static GThread* make(const char* name, u32 size) {                    // everything that can fail, done by the creator
    size = ((size + 0xFFFF) & ~0xFFFFu) + GUARD; const u32 s = gpages(size), teb = s ? gpages(0x4000) : 0; if (!teb) { if (s) gpages_free(s); return nullptr; }
    DWORD o; VirtualProtect(gp(s), GUARD, PAGE_NOACCESS, &o);
    m32(teb) = 0xFFFFFFFFu; m32(teb + 4) = s + size; m32(teb + 8) = s + GUARD; m32(teb + 0x18) = teb; m32(teb + 0x20) = GetCurrentProcessId(); m32(teb + 0xE0C) = s;
    auto* c = new Cpu(); memset((void*)c, 0, sizeof *c); c->df = 1; c->cw = 0x27F; c->esp = s + size - 0x100;
    auto* t = new GThread{c, s, size, teb, 0, name, 1, false, nullptr, nullptr}; tls_thread_init(teb); return t;
}
static void unmake(GThread* t) { if (const u32 b = m32(t->teb + 0x1000)) gfree(b); gpages_free(t->stack); gpages_free(t->teb); delete t->c; delete t; }
static void enter(GThread* t) {                                       // on the new thread
    t_me = t; t->tid = GetCurrentThreadId(); g_fs = t->teb; m32(t->teb + 0x24) = t->tid; faults_on();
    bool first; { std::lock_guard l(g_l); t->next = g_first; if (g_first) g_first->prev = t; g_first = t; first = !g_made++; }
    tls_thread_start(*t->c, first);
}
static void leave() {                                                 // FLS callbacks of the guest, TLS callbacks, then the memory
    GThread* t = t_me; tls_thread_end(*t->c);
    { std::lock_guard l(g_l); (t->prev ? t->prev->next : g_first) = t->next; if (t->next) t->next->prev = t->prev; }
    t_me = nullptr; g_fs = 0; unmake(t);
}
// a host thread the guest only borrowed: its guest side ends with it (pthread key destructor; the main thread's never runs, as on Windows at exit)
static pthread_key_t g_end_key; static std::once_flag g_end_once;
static void host_end(void* v) { if (v && t_me == v && !quitting()) { t_me->nest = 0; leave(); } }
Cpu* attach(const char* name, u32 size) {
    if (t_me) { ++t_me->nest; return t_me->c; }
    host_stacks(); static std::once_flag w; std::call_once(w, [] { std::thread(late).detach(); });
    GThread* t = make(name, size); if (!t) gstop(nullptr, "no memory for thread %s", name);
    std::call_once(g_end_once, [] { pthread_key_create(&g_end_key, host_end); }); enter(t); pthread_setspecific(g_end_key, t);
    { auto* o = new ThreadObj(); o->tid = t->tid; o->pt = pthread_self(); std::lock_guard l(g_tm); g_by_tid[o->tid] = o; }   // GetCurrentThread() of a borrowed thread
    glog("guest thread %s: stack %08X+%X, TEB %08X", name, t->stack, t->size, t->teb); return t->c;
}
void detach() { if (t_me && t_me->nest > 0) --t_me->nest; }

struct Start { GThread* t; u32 fn, arg; HStack* h; ThreadObj* obj; };
static u64 body(void* p) {                                            // on the low stack: nothing may be thrown out of here
    const Start s = *(Start*)p; delete (Start*)p; s.t->own = true; enter(s.t); arrived((int64_t)s.obj->tid); Cpu& c = *s.t->c; u32 code = 0; const u32 top = c.esp;
    try { code = gcall(c, s.fn, {s.arg}); } catch (const ThreadExit& e) { code = e.code; }
    catch (const Resume& r) { gstop(&c, "jump to %08X: its function %08X is not on the stack of this thread", r.va, r.owner); }
    c.esp = top; m32(g_fs) = 0xFFFFFFFFu; leave(); return code;
}
static u32 host_size(const GThread* t) { return t->size <= 0x410000 ? HS : std::min(t->size * 4, 0x1000000u); }
static void* run(void* p) {
    auto* s = (Start*)p; HStack* const h = s->h; ThreadObj* const o = s->obj;
    {
        std::unique_lock startup(o->m);
        o->tid = GetCurrentThreadId();
        expect((int64_t)o->tid, s->fn, !o->suspended);
        o->cv.notify_all();
        o->resume.wait(startup, [o] { return !o->suspended; });
    }
    // The creator may hold g_tm until CreateThread returns. Register before entering guest code.
    { std::lock_guard l(g_tm); g_by_tid[o->tid] = o; }
    const u32 code = (u32)run_low(gp(h->base), h->size, body, p); host_give(h);
    { std::lock_guard l(o->m); o->code = code; }
    kobj::signal(o);
    { std::lock_guard l(g_tm); g_by_tid.erase(o->tid); } kobj::release(o);
    return nullptr;
}
static ThreadObj* thread_of(u32 h) {                                  // + one reference; GetCurrentThread's pseudo handle = this thread
    if (h == 0xFFFFFFFEu) { std::lock_guard l(g_tm); auto i = g_by_tid.find(GetCurrentThreadId()); if (i == g_by_tid.end()) return nullptr; ++i->second->refs; return i->second; }
    return static_cast<ThreadObj*>(kobj::handle_get(h, "thread"));
}
IMP(kernel32, CreateThread, 6) {
    const u32 h = 0x400000 + m32(0x40003C), def = m32(h + 24 + 72); u32 size = A(1);
    if (!size) size = def; else if (!(A(4) & 0x10000u)) size = size >= def ? (size + 0xFFFFF) & ~0xFFFFFu : def;   // STACK_SIZE_PARAM_IS_A_RESERVATION
    GThread* t = size > 0x20000000u ? nullptr : make("CreateThread", size); if (!t) { glog("guest CreateThread: no guest stack of %X bytes (from %08X)", size, m32(c.esp)); set_err(ERROR_NOT_ENOUGH_MEMORY); RET32(0); }
    HStack* const hs = host_take(host_size(t)); if (!hs) { glog("guest CreateThread: no host stack (from %08X)", m32(c.esp)); unmake(t); set_err(ERROR_NOT_ENOUGH_MEMORY); RET32(0); }
    auto* o = new ThreadObj(); o->suspended = A(4) & 4u;                // CREATE_SUSPENDED
    const u32 handle = kobj::handle_new(o); if (!handle) { kobj::release(o); host_give(hs); unmake(t); set_err(ERROR_NOT_ENOUGH_MEMORY); RET32(0); }
    ++o->refs;                                                       // the thread's own: the caller may close the handle before the thread runs its first line
    const u32 stack = t->stack, size_ = t->size;                      // t is the thread's as soon as it runs, a short one ends before the line in the log below
    auto* s = new Start{t, A(2), A(3), hs, o};
    pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstacksize(&at, 0x800000);   /* 8 MB (reserved, touched as used): glibc puts the static TLS block in this stack and refuses (EINVAL) a stack smaller than it; with the rows the TLS is ~390 KB */ pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED);
    { std::unique_lock l(o->m); if (const int e = pthread_create(&o->pt, &at, run, s); e != 0) { glog("guest CreateThread: pthread_create %d", e); l.unlock(); pthread_attr_destroy(&at); delete s; kobj::release(o); kobj::handle_close(handle); host_give(hs); unmake(t); set_err(ERROR_NOT_ENOUGH_MEMORY); RET32(0); }
      o->cv.wait(l, [o] { return o->tid != 0; }); }                   // the id is known before CreateThread returns, as on Windows
    pthread_attr_destroy(&at);
    if (A(5)) m32(A(5)) = o->tid;
    glog("guest CreateThread(%08X, %08X) -> %04X id %u, stack %08X+%X, called from %08X", A(2), A(3), handle, o->tid, stack, size_, m32(c.esp));
    RET32(handle);
}
IMP(kernel32, ExitThread, 1) {
    const u32 code = A(0); GThread* t = t_me; if (t->own) throw ThreadExit{code};
    c.esp = t->stack + t->size - 0x100; m32(g_fs) = 0xFFFFFFFFu; pthread_setspecific(g_end_key, nullptr); leave(); pthread_exit(nullptr);
}
IMP(kernel32, ResumeThread, 1) {
    ThreadObj* o = thread_of(A(0)); if (!o) { set_err(ERROR_INVALID_HANDLE); RET32(0xFFFFFFFFu); }
    u32 was; { std::lock_guard l(o->m); was = o->suspended ? 1 : 0; o->suspended = false; } o->resume.notify_all(); if (was) resumed((int64_t)o->tid);
    kobj::release(o); RET32(was);
}
IMP(kernel32, SuspendThread, 1) {                                     // Linux cannot stop another thread from outside
    ThreadObj* o = thread_of(A(0)); if (!o) { set_err(ERROR_INVALID_HANDLE); RET32(0xFFFFFFFFu); }
    ONCE_LOG("SuspendThread: not possible on Linux, refused (first from %08X)", m32(c.esp)); kobj::release(o); set_err(ERROR_ACCESS_DENIED); RET32(0xFFFFFFFFu);
}
IMP(kernel32, SetThreadPriority, 2) { ThreadObj* o = thread_of(A(0)); if (!o) { set_err(ERROR_INVALID_HANDLE); RET32(0); } o->priority = (int)A(1); kobj::release(o); RET32(1); }
IMP(kernel32, GetThreadPriority, 1) { ThreadObj* o = thread_of(A(0)); if (!o) { set_err(ERROR_INVALID_HANDLE); RET32(0x7FFFFFFFu); } const int p = o->priority; kobj::release(o); RET32(p); }
IMP(kernel32, SetThreadAffinityMask, 2) {
    ThreadObj* o = thread_of(A(0)); if (!o) { set_err(ERROR_INVALID_HANDLE); RET32(0); }
    cpu_set_t cs; CPU_ZERO(&cs); for (int i = 0; i < 32; ++i) if (A(1) >> i & 1) CPU_SET(i, &cs);
    const pthread_t pt = A(0) == 0xFFFFFFFEu ? pthread_self() : o->pt; kobj::release(o);
    if (pthread_setaffinity_np(pt, sizeof cs, &cs) != 0) { set_err(ERROR_INVALID_PARAMETER); RET32(0); }
    RET32(0xFFFFFFFFu);                                                 // the old mask is not kept by Linux: "all of the first 32"
}
}
namespace x32 { kobj::Object* current_thread_obj() { return thread_of(0xFFFFFFFEu); } }   // + one reference (L2's DuplicateHandle of GetCurrentThread())
