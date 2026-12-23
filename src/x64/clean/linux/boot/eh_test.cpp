// eh_test.cpp - plan L1: guest threads, TLS and SEH of boot.exe on Linux (eh/eh.cpp, eh/tls.cpp unchanged in logic; threads_linux.cpp,
// seh_linux.cpp, kobj.cpp), with the runtime and the translation linked as in boot_probe. Built with -fnon-call-exceptions. Cases:
//   main     attach("main"): TEB at fs, its self pointer and stack bounds, the host stack of the guest below 4 GB
//   tls      TlsAlloc / TlsSetValue / TlsGetValue / TlsFree through the import table entries the guest would call
//   threads  32 guest threads by the CreateThread import (entry = a guest pointer), each with its own TEB, TLS value, guest stack and a
//            host stack below 4 GB; their handles become signaled when they end; CREATE_SUSPENDED runs only after ResumeThread
//   seh      a guest SEH frame on fs:[0]: an access violation on a page that is not there reaches the guest handler with code C0000005 and
//            the address; the handler makes the page and says "continue": the instruction runs again and reads the value
//   unwind   a guest handler that leaves by a C++ exception (as a guest __except does with Resume) out of a division by zero (C0000094)
//            and out of an access violation: the exception reaches the host try around the faulting code
// "EH PASS" / "EH FAIL: ...". Plant BOOT_EH_PLANT=nosig: no signal handler, the first guest fault ends the process (runner: CAUGHT).
#include "../../../eh/eh.h"
#include <windows.h>
#include "kobj.h"
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>
#include <sys/mman.h>
#include <vector>
namespace x32 { void load_image(const char* path); void bind_imports(); }
using namespace x32;
namespace {
std::vector<std::string> failures;
void fail(const char* fmt, ...) { char b[300]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a); std::printf("  FAIL %s\n", b); failures.push_back(b); }
u32 imp(const char* name) { const u32 a = import_address("kernel32", name); if (!a) fail("no import kernel32!%s", name); return a; }

// ---- threads: the guest entry is a host function behind a guest pointer (as a callback); stdcall, one argument
std::atomic<int> ran{0}; u32 g_slot = 0; u32 g_tls_get = 0, g_tls_set = 0;
u32 results[64];
void thread_entry(Cpu& c) {
    const u32 k = m32(c.esp + 4); int local = 0;
    u32 ok = 1;
    if ((u64)&local >> 32) ok = 0;                                      // host stack below 4 GB
    if (m32(g_fs + 0x18) != g_fs) ok = 0;                                // TEB self pointer
    if (c.esp < m32(g_fs + 8) || c.esp > m32(g_fs + 4)) ok = 0;          // the guest esp inside this thread's guest stack
    gcall(c, g_tls_set, {g_slot, 0x1000 + k});
    for (int i = 0; i < 50; ++i) { Sleep(1); if (gcall(c, g_tls_get, {g_slot}) != 0x1000 + k) { ok = 0; break; } }
    results[k] = ok ? 0xC0DE0000u + k : 0xBAD; ++ran;
    c.eax = k; c.esp += 8;
}
// ---- seh: a guest frame {next, handler}; the handler is a host function (cdecl: rec, frame, ctx, disp)
u32 g_page = 0; std::atomic<u32> seen_code{0}, seen_addr{0}; int mode = 0;   // 0: repair and continue, 1: throw
struct Escape { u32 code; };
void handler(Cpu& c) {
    const u32 rec = m32(c.esp + 4); const auto* r = gp<G_Rec>(rec);
    if (r->flags & (XF_UNWINDING | XF_EXIT)) { c.eax = 1; c.esp += 4; return; }
    seen_code = r->code; seen_addr = r->n >= 2 ? r->info[1] : 0;
    if (mode == 1) throw Escape{r->code};                               // leaves through the signal frame (-fnon-call-exceptions)
    if (r->code == 0xC0000005u && seen_addr - g_page < 0x1000) { mprotect(gp(g_page), 0x1000, PROT_READ | PROT_WRITE); m32(g_page + 0x10) = 0x5EE5EE; c.eax = 0; c.esp += 4; return; }   // ExceptionContinueExecution
    c.eax = 1; c.esp += 4;                                              // ExceptionContinueSearch
}
__attribute__((noinline)) u32 touch(u32 a) { return *(volatile u32*)gp(a); }
volatile int g_zero = 0, g_seven = 7; volatile int g_sink;
__attribute__((noinline)) int divide(int a, int b) { int q; asm volatile("cltd; idivl %2" : "=a"(q) : "a"(a), "r"(b) : "edx", "cc"); return q; }   // the instruction itself: the compiler may not fold it
}

int main() {
    std::setvbuf(stdout, nullptr, _IOLBF, 0);
    load_image(""); bind_imports();
    Cpu& c = *attach("main", 0x100000);
    // main
    if (!g_fs || m32(g_fs + 0x18) != g_fs) fail("main: no TEB at fs (%08X)", g_fs);
    if (m32(g_fs + 4) <= m32(g_fs + 8) || c.esp > m32(g_fs + 4) || c.esp < m32(g_fs + 8)) fail("main: guest esp %08X outside the stack %08X..%08X", c.esp, m32(g_fs + 8), m32(g_fs + 4));
    if (m32(g_fs) != 0xFFFFFFFFu) fail("main: fs:[0] = %08X, not the end of the chain", m32(g_fs));
    std::printf("main: TEB %08X, guest stack %08X..%08X\n", g_fs, m32(g_fs + 8), m32(g_fs + 4));
    // tls
    const u32 alloc = imp("TlsAlloc"), freeS = imp("TlsFree"); g_tls_get = imp("TlsGetValue"); g_tls_set = imp("TlsSetValue");
    g_slot = gcall(c, alloc, {}); if (g_slot == 0xFFFFFFFFu || !g_slot) fail("tls: TlsAlloc gave %08X", g_slot);
    gcall(c, g_tls_set, {g_slot, 0xABCD}); if (gcall(c, g_tls_get, {g_slot}) != 0xABCD) fail("tls: value not kept");
    const u32 slot2 = gcall(c, alloc, {}); for (u32 k = 0; k < 70; ++k) gcall(c, alloc, {});   // past the 64 slots inside the TEB
    gcall(c, g_tls_set, {slot2 + 70, 0x77}); if (gcall(c, g_tls_get, {slot2 + 70}) != 0x77) fail("tls: slot %u (outside the TEB) not kept", slot2 + 70);
    std::printf("tls: slots %u and %u (expansion) keep their values\n", g_slot, slot2 + 70);
    // threads
    const u32 create = imp("CreateThread"), resume = imp("ResumeThread"), entry = host_fn("test!thread", thread_entry);
    std::vector<u32> hs; const u32 idp = gmalloc(4, true);
    for (u32 k = 0; k < 32; ++k) { const u32 h = gcall(c, create, {0, 0, entry, k, k == 31 ? 4u : 0u, idp}); if (!h) { fail("threads: CreateThread %u gave 0", k); break; } hs.push_back(h); }
    Sleep(200); const int before = ran.load();
    if (hs.size() == 32) gcall(c, resume, {hs[31]});
    for (u32 h : hs) { kobj::Object* o = kobj::handle_get(h, "thread"); if (!o) { fail("threads: handle %08X is no thread object", h); continue; } if (kobj::wait_one(o, 10000) != 0) fail("threads: %08X did not end in 10 s", h); kobj::release(o); }
    if (before != 31) fail("threads: %d of 31 ran before the suspended one was resumed (want 31)", before);
    int good = 0; for (u32 k = 0; k < 32; ++k) if (results[k] == 0xC0DE0000u + k) ++good; else fail("threads: thread %u result %08X", k, results[k]);
    std::printf("threads: %d of 32 with their own TEB, TLS value, guest stack and a host stack below 4 GB; the suspended one ran after ResumeThread\n", good);
    // seh: continue after repair
    g_page = gpages(0x10000, 0, false, PAGE_NOACCESS); if (!g_page) fail("seh: no page");
    const u32 frame = (c.esp - 0x400) & ~15u; m32(frame) = m32(g_fs); m32(frame + 4) = host_fn("test!handler", handler); m32(g_fs) = frame;
    mode = 0; const u32 v = touch(g_page + 0x10);
    if (v != 0x5EE5EE || seen_code != 0xC0000005u || seen_addr != g_page + 0x10) fail("seh: read %08X, code %08X, address %08X (want 005EE5EE, C0000005, %08X)", v, seen_code.load(), seen_addr.load(), g_page + 0x10);
    else std::printf("seh: access violation at %08X reached the guest handler, repaired, the read ran again: %08X\n", seen_addr.load(), v);
    // unwind out of a fault by a C++ exception
    mode = 1; u32 caught = 0; const Cpu saved = c;                     // a throw out of a handler skips the dispatcher's own restore (as Resume does): put back here
    try { g_sink = divide(g_seven, g_zero); } catch (const Escape& e) { caught = e.code; }
    c = saved; m32(g_fs) = frame;
    if (caught != 0xC0000094u) fail("unwind: division by zero gave %08X, want C0000094", caught); else std::printf("unwind: division by zero -> C0000094 -> host catch\n");
    caught = 0; try { (void)touch(0x10); } catch (const Escape& e) { caught = e.code; }
    c = saved;
    if (caught != 0xC0000005u) fail("unwind: access violation gave %08X", caught); else std::printf("unwind: access violation at 00000010 -> C0000005 -> host catch\n");
    m32(g_fs) = m32(frame);
    gcall(c, freeS, {g_slot});
    if (!failures.empty()) { std::printf("EH FAIL: %zu failures\n", failures.size()); return 1; }
    std::printf("EH PASS\n"); return 0;
}
