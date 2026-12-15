// host.cpp - guest64 prototype: a 64-bit process that holds the 32-bit exe's image at 0x400000 and runs its code translated to C++.
// The small "Windows" below answers exactly like MOD\migrate\lua\vm64\tools\exevm.py (Unicorn reference), so guest memory must end byte-identical.
#include "x32lift.h"
#define NOMINMAX
#include <windows.h>
#include <intrin.h>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <map>
#include "host.h"
namespace x32 {
__declspec(thread) u32 g_fs = TEB;
void (*g_ext)(Cpu&, u32) = nullptr;
extern const Entry exe_table[]; extern const u32 exe_table_n;
static Fn* g_dir;                                   // [va - 0x401000] -> C++ function (sparse 72 MB, only touched pages exist)
static const u32 T0 = 0x401000, T1 = 0xCE3000;
u64 g_calls, g_icalls;
void set_fn(u32 va, Fn f) { g_dir[va - T0] = f; }
Fn find(u32 va) { return va - T0 < T1 - T0 ? g_dir[va - T0] : nullptr; }
void call(Cpu& c, u32 target) {
    ++g_icalls;
    if (target - T0 < T1 - T0) if (Fn f = g_dir[target - T0]) { f(c); return; }
    g_ext(c, target);
}
[[noreturn]] void die(Cpu& c, const char* what, u32 a) {
    printf("STOP %s %08X  eax %08X ecx %08X edx %08X esp %08X; code refs on the guest stack:", what, a, c.eax, c.ecx, c.edx, c.esp);
    for (u32 p = c.esp, n = 0; p < STACK + STACK_SIZE && n < 14; p += 4) if (m32(p) - T0 < 0x8E0000u) { printf(" %X", m32(p)); ++n; }
    printf("\n"); fflush(stdout); ExitProcess(3);
}
void trap(Cpu& c, u32 va) { die(c, "instruction without translation", va); }
// ---- _setjmp3 / longjmp: the guest's non-local return = a C++ exception that unwinds the host frames of the translated functions
struct LongJmp { u32 buf, val; };
static void h_setjmp(Cpu& c) {
    const u32 b = m32(c.esp + 4);
    m32(b) = c.ebp; m32(b + 4) = c.ebx; m32(b + 8) = c.edi; m32(b + 12) = c.esi; m32(b + 16) = c.esp; m32(b + 20) = m32(c.esp); m32(b + 24) = 0xFFFFFFFFu;
    c.eax = 0; c.esp += 4;
}
static void h_longjmp(Cpu& c) { throw LongJmp{m32(c.esp + 4), m32(c.esp + 8)}; }
// the CRT's memcpy jumps into its own middle through biased tables (the lifter cannot follow): host version
void h_memcpy(Cpu& c) { const u32 d = m32(c.esp + 4); memmove(&m8(d), &m8(m32(c.esp + 8)), m32(c.esp + 12)); c.eax = d; c.esp += 4; }
void run_setjmp(Cpu& c, void (*body)(Cpu&, u32)) {
    const u32 esp0 = c.esp; u32 resume = 0;
    for (;;) {
        try { body(c, resume); return; }
        catch (const LongJmp& j) {
            if (m32(j.buf + 16) >= esp0) throw;     // belongs to a function further out
            c.ebp = m32(j.buf); c.ebx = m32(j.buf + 4); c.edi = m32(j.buf + 8); c.esi = m32(j.buf + 12); c.esp = m32(j.buf + 16) + 4;
            c.eax = j.val ? j.val : 1; resume = m32(j.buf + 20);
        }
    }
}
}
using namespace x32;
// ---- guest heap: size classes of 16 bytes, LIFO (same addresses as the reference)
static u32 h_next = HEAP + 0x10; static std::map<u32, std::vector<u32>> h_big; static std::vector<u32> h_small[4096];
static std::vector<u32>& h_fl(u32 n) { return n < 65536 ? h_small[n / 16] : h_big[n]; }
static struct { std::vector<u32> v = std::vector<u32>(HEAP_USED / 16); u32& at(u32 p) { u32& r = v[(p - HEAP) / 16]; if (!r) { puts("free of a wild pointer"); ExitProcess(7); } return r; } } h_size;
u32 g_malloc(u32 n) {
    n = (n + 15) & ~15u; u32 p; auto& f = h_fl(n);
    if (!f.empty()) { p = f.back(); f.pop_back(); } else { p = h_next; h_next += n; if (h_next > HEAP + HEAP_USED) { puts("heap full"); ExitProcess(4); } }
    h_size.v[(p - HEAP) / 16] = n; return p;
}
void g_release(u32 p) { u32 n = h_size.at(p); h_size.at(p) = 0; h_fl(n).push_back(p); }
static u32 g_realloc(u32 p, u32 osize, u32 nsize) {
    if (!nsize) { if (p) g_release(p); return 0; }
    if (p && h_size.at(p) >= nsize && h_size.at(p) - nsize < 64) return p;
    u32 q = g_malloc(nsize);
    if (p) { memcpy((void*)(uintptr_t)q, (void*)(uintptr_t)p, osize < nsize ? osize : nsize); g_release(p); }
    return q;
}
u32 heap_end() { return h_next; }
static void h_lalloc(Cpu& c) { c.eax = g_realloc(c.edx, m32(c.esp + 4), m32(c.esp + 8)); c.esp += 12; }
// ---- stubs: imports, replaced functions, lua_CFunctions of the host. One 16-byte guest address each, same order as the reference
struct Stub { std::string name; void (*fn)(Cpu&); };
static std::vector<Stub> g_stub; static std::map<std::string, u32> g_proc; static std::map<u32, u32> g_tls; static u32 g_tls_next = 0x40, g_err;
u32 new_stub(const std::string& n, void (*f)(Cpu&)) { g_stub.push_back({n, f}); u32 a = STUB + 16 * ((u32)g_stub.size() - 1); m32(a) = 0xCCC381CDu; memset((void*)(uintptr_t)(a + 4), 0xCC, 12); m8(a+3) = 0xCC; return a; }
static void import(Cpu& c, const std::string& n) {
    auto arg = [&](u32 i) -> u32& { return m32(c.esp + 4 + 4 * i); };
    auto ret = [&](u32 eax, u32 pop) { c.eax = eax; c.esp += 4 + pop; };
    if (n == "TlsGetValue" || n == "FlsGetValue") ret(g_tls.count(arg(0)) ? g_tls[arg(0)] : 0, 4);
    else if (n == "TlsSetValue" || n == "FlsSetValue") { g_tls[arg(0)] = arg(1); ret(1, 8); }
    else if (n == "EncodePointer" || n == "DecodePointer") ret(arg(0), 4);
    else if (n == "GetLastError") ret(g_err, 0);
    else if (n == "SetLastError") { g_err = arg(0); ret(c.eax, 4); }
    else if (n == "GetCurrentThreadId") ret(0x1234, 0);
    else if (n == "InterlockedIncrement" || n == "InterlockedDecrement") { u32 v = m32(arg(0)) + (n[11] == 'I' ? 1 : -1); m32(arg(0)) = v; ret(v, 4); }
    else if (n == "InitializeCriticalSectionAndSpinCount") ret(1, 8);
    else if (n == "InitializeCriticalSection" || n == "DeleteCriticalSection" || n == "EnterCriticalSection" || n == "LeaveCriticalSection") ret(c.eax, 4);
    else if (n == "GetModuleHandleA" || n == "GetModuleHandleW") ret(0x7FF00000u, 4);
    else if (n == "GetProcAddress") { std::string f((char*)(uintptr_t)arg(1)); if (!g_proc.count(f)) g_proc[f] = new_stub(f, nullptr); ret(g_proc[f], 8); }
    else if (n == "FlsAlloc") ret(++g_tls_next, 4); else if (n == "TlsAlloc") ret(++g_tls_next, 0);
    else if (n == "FlsFree" || n == "TlsFree") ret(1, 4);
    else if (n == "HeapAlloc") { u32 k = arg(2) ? arg(2) : 1, p = g_malloc(k); if (arg(1) & 8) memset((void*)(uintptr_t)p, 0, (k + 15) & ~15u); ret(p, 12); }
    else if (n == "HeapFree") { if (arg(2)) g_release(arg(2)); ret(1, 12); }
    else if (n == "HeapSize") ret(h_size.at(arg(2)), 12);
    else if (n == "HeapReAlloc") ret(g_realloc(arg(2), h_size.at(arg(2)), arg(3)), 16);
    else if (n == "IsProcessorFeaturePresent") ret(0, 4);
    else if (n == "GetProcessHeap") ret(0x7FE00000u, 0);
    else { printf("import %s\n", n.c_str()); die(c, "import without shim, from", m32(c.esp)); }
}
static void ext(Cpu& c, u32 t) {
    if (t - STUB < 16 * g_stub.size()) { const Stub s = g_stub[(t - STUB) / 16]; if (s.fn) s.fn(c); else import(c, s.name); return; }
    die(c, "no C++ for", t);
}
static void map_at(u32 a, u32 n) {
    void* p = VirtualAlloc((void*)(uintptr_t)a, n, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (p != (void*)(uintptr_t)a) { printf("cannot map %08X+%X (error %lu)\n", a, n, GetLastError()); ExitProcess(5); }
}
void boot(const char* exe) {
    map_at(0x400000, IMAGE);                            // image at its preferred base: data live, code bytes only as data
    for (u32 a : {STACK, TEB, STUB, SCRATCH, HEAP}) map_at(a, a == STACK ? STACK_SIZE : a == TEB ? 0x10000 : a == STUB ? 0x10000 : a == HEAP ? HEAP_USED : 0x100000);
    FILE* f = fopen(exe, "rb"); std::vector<u8> pe; if (!f) { puts("exe?"); ExitProcess(6); }
    fseek(f, 0, SEEK_END); pe.resize(ftell(f)); rewind(f); fread(pe.data(), 1, pe.size(), f); fclose(f);
    auto d = [&](u32 o) { return *(u32*)&pe[o]; }; const u32 h = d(60), ns = *(u16*)&pe[h + 6], opt = h + 24, tab = opt + *(u16*)&pe[h + 20];
    memcpy((void*)0x400000ull, pe.data(), d(opt + 60));
    for (u32 i = 0; i < ns; ++i) { u32 vs = d(tab + i * 40 + 8), va = d(tab + i * 40 + 12), rs = d(tab + i * 40 + 16), ra = d(tab + i * 40 + 20); if (rs) memcpy((void*)(uintptr_t)(0x400000 + va), &pe[ra], vs && vs < rs ? vs : rs); }
    for (u32 o = 0x400000 + d(opt + 104); m32(o + 12); o += 20) for (u32 k = 0;; ++k) {
        u32 th = m32(0x400000 + (m32(o) ? m32(o) : m32(o + 16)) + 4 * k); if (!th) break;
        m32(0x400000 + m32(o + 16) + 4 * k) = new_stub(th >> 31 ? "#" + std::to_string(th & 0xFFFF) : std::string((char*)(0x400002ull + th)), nullptr);
    }
    g_dir = (Fn*)VirtualAlloc(nullptr, (T1 - T0) * sizeof(Fn), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    for (u32 i = 0; i < exe_table_n; ++i) set_fn(exe_table[i].va, exe_table[i].fn);
    g_ext = ext;
    set_fn(0xA6A1D0, h_lalloc); set_fn(0xC034F4, h_setjmp); set_fn(0xC03570, h_longjmp); new_stub("alloc", 0); new_stub("setjmp", 0); new_stub("longjmp", 0);
    m32(TEB) = 0xFFFFFFFFu; m32(TEB + 0x18) = TEB; m32(0x109EEA0) = 1;
}
// call a guest function: fastcall registers + stack words; returns eax. cw = x87 control word (007F game thread, 027F job threads)
u16 g_cw = 0x7F;
u32 gcall(u32 va, u32 ecx, u32 edx, std::initializer_list<u32> st, double* st0) {
    static Cpu c;   // registers survive between calls, as in the reference
    u32 sp = STACK + STACK_SIZE - 0x1000 - 4 - 4 * (u32)st.size(), k = sp + 4; m32(sp) = 0x06200000u; for (u32 v : st) { m32(k) = v; k += 4; }
    c.esp = sp; c.ecx = ecx; c.edx = edx; c.cw = g_cw; c.top = 0; ++g_calls;
    call(c, va);
    if (c.esp != sp + 4 + 4 * st.size() && c.esp != sp + 4) die(c, "stack pointer wrong after", va);
    if (st0) { *st0 = ST(0); FPOP(); }
    return c.eax;
}
void crt_thread_init() {   // what the CRT start did for a game thread (reference: ExeLua._crt_thread_init)
    for (int i = 0; i < 36; ++i) { u32 cs = g_malloc(0x18); memset((void*)(uintptr_t)cs, 0, 32); m32(0xE16478 + 8 * i) = cs; }
    m32(0x109DD84) = 2; m32(0x109DD90) = 6; m32(0x109E1BC) = 0x7FE00000u; m32(0xE15B00) = 0x30; m32(0xE15AFC) = 0x31;
    for (const char* n : {"FlsAlloc", "FlsGetValue", "FlsSetValue", "FlsFree"}) g_proc[n] = new_stub(n, nullptr);
    g_tls[0x30] = g_proc["FlsGetValue"]; m32(0x109DE38) = g_proc["FlsGetValue"]; m32(0x109DE3C) = g_proc["FlsSetValue"]; m32(0x109DE40) = g_proc["FlsFree"];
    u32 ptd = g_malloc(0x214); memset((void*)(uintptr_t)ptd, 0, 0x220); g_tls[0x31] = ptd; m32(0x109EEA4) = 1;
    gcall(0xBF6A58, 0, 0, {0}); gcall(0xC050F8, 0, 0, {ptd, 0}); m32(ptd) = 0x1234; m32(ptd + 4) = 0xFFFFFFFFu; g_tls[0x31] = ptd;
}
