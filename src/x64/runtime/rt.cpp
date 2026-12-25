// rt.cpp - address table, calls, import registry, objects, log and stop.
#include "guest.h"
#include "quit.h"
#include "async_log.h"
#include "import_parts.h"
#define NOMINMAX
#include <windows.h>
#include <dbghelp.h>
#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <vector>
namespace x32 {
__declspec(thread) u32 g_fs = 0;
extern const Entry exe_table[], more_table[]; extern const u32 exe_table_n, more_table_n;   // game_core: all functions; the few a run asked for (lifter/gen_more.py)
void (*g_ext)(Cpu&, u32) = nullptr;
static const u32 T0 = 0x401000, T1 = 0xCE3000, STUBN = 0x10000;   // .text; guest function pointers of host code (no access: data reads fault)
static std::map<u32, Fn> g_far;                                       // functions of .ultra / .ultra2 (our own patches)
static u32 STUB0;                                                     // address range of the host function pointers, set by the first host_fn
static Fn* g_dir;                                                    // [va - T0]: sparse
static std::vector<std::pair<std::string, Fn>> g_host;               // [k] at STUB0 + 8 * k
static std::map<std::string, u32> g_imp;                             // "dll!name" -> guest pointer
static std::recursive_mutex g_mx;
static void lower(std::string& s) { for (char& ch : s) ch = (char)tolower((u8)ch); if (s.size() > 4 && s.ends_with(".dll")) s.resize(s.size() - 4); }

void glog(const char* fmt, ...) {
    const whose::Scope in(whose::Log); char b[4096]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a);
    struct File { uint32_t to; LARGE_INTEGER t0, tf; };                       // the first line opens the file (the start of main); every other line only goes into the ring (async_log.h)
    static const File g = [] { File f; f.to = alog::add_file(_fsopen("guest64.log", "w", 0x20), "guest64.log", alog::kText64) | alog::console(); QueryPerformanceFrequency(&f.tf); QueryPerformanceCounter(&f.t0); return f; }();
    LARGE_INTEGER t; QueryPerformanceCounter(&t);
    alog::print(g.to, "[%9.3f t%u] %s", double(t.QuadPart - g.t0.QuadPart) / g.tf.QuadPart, (unsigned)GetCurrentThreadId(), b);
}
void (*g_stop_note)(void** pc, u32 n) = nullptr;                          // clean/replace.cpp: names our own functions on the host stack
static bool text(u32 v) { return v - T0 < 0x8E1000u; }
static bool readable(u32 a) { MEMORY_BASIC_INFORMATION m; return VirtualQuery(gp(a), &m, sizeof m) && m.State == MEM_COMMIT && !(m.Protect & (PAGE_NOACCESS | PAGE_GUARD)); }
volatile xlong32 g_saves_off;
void saves_off(const char* why) { if (!InterlockedExchange(&g_saves_off, 1)) glog("saves: no profile or save is written from now on (%s)", why); }
// the place in the PROGRAM where a guest fault happened, with its two callers: " in considerUnit [140938E9A] < ..". A guest return address alone says nothing there:
// C++ that calls C++ leaves the constant C0DE in its place (own/shared/game.h). seh.cpp / seh_linux.cpp set t_fault_ip before the guest's handlers run.
__declspec(thread) u64 t_fault_ip = 0;
static std::string host_name(u64 a) {
    alignas(8) char sb[sizeof(SYMBOL_INFO) + 400] = {}; auto* y = (SYMBOL_INFO*)sb; y->SizeOfStruct = sizeof(SYMBOL_INFO); y->MaxNameLen = 399; DWORD64 d = 0; char q[160];
    const bool named = SymFromAddr(GetCurrentProcess(), (DWORD64)a, &d, y) && d < 0x40000 && y->Name[0]; snprintf(q, sizeof q, "%llx", (unsigned long long)a); const bool only = !strcmp(q, y->Name);   // Linux: no name = the address as text
    snprintf(q, sizeof q, "%.90s%s%llX", named && !only ? y->Name : "", named && !only ? " " : "", (unsigned long long)a); return q;
}
std::string fault_place() {
    if (!t_fault_ip) return ""; void* st[48]; const u32 n = CaptureStackBackTrace(0, 48, st, nullptr); SymInitialize(GetCurrentProcess(), nullptr, TRUE);
    std::string s = " in " + host_name(t_fault_ip); u32 i = 0; while (i < n && (u64)st[i] != t_fault_ip) ++i;
    for (u32 k = i + 1; k < n && k <= i + 2; ++k) s += " < " + host_name((u64)st[k]); return s;
}
[[noreturn]] void gstop(Cpu* c, const char* fmt, ...) {
    char b[2048]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a); saves_off("STOP"); glog("STOP: %s", b);
    if (c) {
        glog("  eax %08X ecx %08X edx %08X ebx %08X esp %08X ebp %08X esi %08X edi %08X cw %04X", c->eax, c->ecx, c->edx, c->ebx, c->esp, c->ebp, c->esi, c->edi, c->cw);
        std::string s; char n[16]; u32 k = 0;
        for (u32 p = c->esp; k < 24 && p - c->esp < 0x2000; p += 4) { if (!(p & 0xFFF) || p == c->esp) if (!readable(p)) break; const u32 v = m32(p);
            if (text(v) && (m8(v - 5) == 0xE8 || m8(v - 2) == 0xFF || m8(v - 3) == 0xFF || m8(v - 6) == 0xFF)) { snprintf(n, sizeof n, " %06X", v); s += n; ++k; } }
        glog("  guest return addresses:%s", s.c_str());
    }
    void* st[40]; const u32 n = CaptureStackBackTrace(1, 40, st, nullptr); std::string s; char q[300];   // names need guest64.pdb next to the program
    const HANDLE pr = GetCurrentProcess(); SymInitialize(pr, nullptr, TRUE);
    for (u32 i = 0; i < n; ++i) { alignas(8) char sb[sizeof(SYMBOL_INFO) + 200] = {}; auto* y = (SYMBOL_INFO*)sb; y->SizeOfStruct = sizeof(SYMBOL_INFO); y->MaxNameLen = 199; DWORD64 d; if (SymFromAddr(pr, (DWORD64)st[i], &d, y)) { snprintf(q, sizeof q, " %s", y->Name); s += q; } }
    glog("  host:%s", s.c_str()); if (g_stop_note) g_stop_note(st, n); alog::flush(); quit_all(3, "STOP");
}
void trap(Cpu& c, u32 va) { gstop(&c, "instruction without translation at %08X", va); }

u32 host_fn(const char* name, Fn fn) {
    std::lock_guard l(g_mx); if (g_host.empty()) { g_host.reserve(STUBN / 8); STUB0 = gpages(STUBN, 0, false, PAGE_NOACCESS); }
    if (g_host.size() >= STUBN / 8) gstop(cur(), "host function table full");
    g_host.emplace_back(name, fn); return STUB0 + 8 * u32(g_host.size() - 1);
}
// Functions of the game the translator never saw, because no code calls them directly: they are handed on as a number (atexit) or stand in a table (a destructor,
// what copies a thrown object, the math function by the kind of its numbers). Our C++ is their only code (own/runtime_library); a row for any other address
// without a translation stays refused. tools/checks/call_targets.py finds them.
static void only_ours(Cpu& c) { gstop(&c, "a function that only our C++ has is switched off"); }
static Fn g_ours[7];
static const Entry ours_table[] = {{0xBF5668, only_ours, &g_ours[0]}, {0xBF5752, only_ours, &g_ours[1]}, {0xBF5AA2, only_ours, &g_ours[2]}, {0xBF5B81, only_ours, &g_ours[3]},
                                   {0xBF5CA6, only_ours, &g_ours[4]}, {0xC0829F, only_ours, &g_ours[5]}, {0xCE1122, only_ours, &g_ours[6]}};
static const Entry* entry_of(u32 va) { for (u32 i = 0; i < more_table_n; ++i) if (more_table[i].va == va) return &more_table[i]; for (const Entry& e : ours_table) if (e.va == va) return &e; u32 lo = 0, hi = exe_table_n; while (lo < hi) { const u32 m = (lo + hi) / 2; if (exe_table[m].va < va) lo = m + 1; else hi = m; } return lo < exe_table_n && exe_table[lo].va == va ? &exe_table[lo] : nullptr; }
Fn core_fn(u32 va) { const Entry* e = entry_of(va); return e ? e->fn : nullptr; }
bool set_fn(u32 va, Fn fn, const char* who) {
    static std::map<u32, std::string> own; std::lock_guard l(g_mx);
    const Entry* e = entry_of(va); if (!e) gstop(nullptr, "set_fn %08X: no such function", va);
    if (own.count(va)) { glog("set_fn %08X by %s refused: belongs to %s", va, who, own[va].c_str()); return false; }
    own[va] = who; *e->slot = fn; if (va < T1) g_dir[va - T0] = fn; else g_far[va] = fn; return true;
}
Fn wrap_fn(u32 va, Fn fn) { const Entry* e = entry_of(va); if (!e) return nullptr; const Fn old = *e->slot; *e->slot = fn; if (va < T1) g_dir[va - T0] = fn; else g_far[va] = fn; return old; }   // for measuring (clean/time_calls.cpp): goes round whatever runs now
Fn find(u32 va) { if (va - T0 < T1 - T0) return g_dir[va - T0]; if (va - T1 < 0x1261000u - T1) { auto i = g_far.find(va); return i == g_far.end() ? nullptr : i->second; }
    // reserve keeps elements stable, but host_fn still changes size and initializes STUB0.
    std::lock_guard l(g_mx);
    const u32 k = (va - STUB0) / 8; return va - STUB0 < STUBN && k < g_host.size() ? g_host[k].second : nullptr; }
static const Landing* landing(u32 va);
void call(Cpu& c, u32 va) {
    if (va - T0 < T1 - T0) { if (Fn f = g_dir[va - T0]) { f(c); return; } }
    else if (Fn f = find(va)) { f(c); return; }
    if (landing(va)) resume_at(c, va);                               // CRT code jumping back into a function (longjmp, catch, __except)
    gstop(&c, "call of %08X: no C++ there", va);
}
u32 gcall(Cpu& c, u32 va, std::initializer_list<u32> st, u32 ecx, u32 edx) {
    const Cpu old = c; u32 sp = (c.esp - 4 * (u32)st.size() - 64) & ~15u; sp -= 4; u32 k = sp + 4; m32(sp) = 0x0000C0DEu; for (u32 v : st) { m32(k) = v; k += 4; }
    c.esp = sp; c.ecx = ecx; c.edx = edx; call(c, va); const u32 r = c.eax, d = c.edx;
    if (c.esp != sp + 4 && c.esp != sp + 4 + 4 * st.size()) gstop(&c, "callback %08X left esp %08X, expected %08X", va, c.esp, sp + 4);
    const u16 cw = c.cw; c = old; c.cw = cw; c.edx = d; return r;
}
volatile u64 g_vtime;
// ---- imports
static Imp* g_list;
Imp::Imp(const char* d, const char* n, void (*f)(Cpu&)) : dll(d), name(n), fn(f), next(g_list) { g_list = this; }
static void imports_load() { for (Imp* i = g_list; i; i = i->next) { std::string k = std::string(i->dll) + "!" + i->name; lower(k); if (g_imp.count(k)) gstop(nullptr, "two shims for %s", k.c_str()); g_imp[k] = host_fn(_strdup(k.c_str()), whose::round_import(i->dll, i->name, i->fn)); } }   // round_import: whose time a call is (import_parts.h)
static std::string key(const char* dll, const char* name) { std::string d = dll; lower(d); if (size_t q = d.find_last_of("\\/"); q != d.npos) d.erase(0, q + 1); for (char& ch : d) if (ch == '.') ch = '_'; std::string k = d + "!" + name; lower(k); return k; }
u32 import_address(const char* dll, const char* name) { std::lock_guard l(g_mx); auto i = g_imp.find(key(dll, name)); if (i != g_imp.end()) return i->second; glog("GetProcAddress %s!%s: not there", dll, name); return 0; }
static void missing(Cpu& c);                                         // a called import nobody wrote
static std::map<u32, std::string> g_missing;
static void missing(Cpu& c) { gstop(&c, "import without shim, called from %08X (name: see the lines 'import open' and [iat])", m32(c.esp)); }
// Import order (plan L1, docs/proposals/linux_native_plan.md): G64_IMPORT_ORDER=1 logs the first call of every import ("IMPORT ORDER <k> <dll!name> from <VA>"),
// on Windows (the real order, all shims there) and on Linux. G64_IMPORT_SURVEY=1 (Linux boot): an import without a shim logs the same line with "(no shim)", pops its
// stack words (g_import_words: clean/linux/boot/import_args.inc) and returns 0 instead of stopping; the run may then go another way than with real answers.
int (*g_import_words)(const char* key, bool& is_cdecl) = nullptr;
static std::atomic<u32> g_order_n{0};
static bool env_on(const char* n) { const char* v = getenv(n); return v && *v && *v != '0'; }
static void order_note(const std::string& name, bool& seen, Cpu& c, const char* how) { if (!seen) { seen = true; glog("IMPORT ORDER %u %s from %08X%s", ++g_order_n, name.c_str(), m32(c.esp), how); } }
template <u32 N> struct Miss { static std::string name; static bool seen; static void f(Cpu& c) {
    static const bool survey = env_on("G64_IMPORT_SURVEY"); bool cd = false; const int w = survey && g_import_words ? g_import_words(name.c_str(), cd) : -1;
    if (w < 0) gstop(&c, "import without shim: %s, called from %08X", name.c_str(), m32(c.esp));
    order_note(name, seen, c, " (no shim)"); c.eax = 0; c.esp += cd ? 4u : 4u + 4u * (u32)w; } };
template <u32 N> bool Miss<N>::seen;
template <u32 N> struct Order { static std::string name; static Fn next; static bool seen; static void f(Cpu& c) { order_note(name, seen, c, ""); next(c); } };
template <u32 N> std::string Order<N>::name; template <u32 N> Fn Order<N>::next; template <u32 N> bool Order<N>::seen;
template <u32... I> static u32 order(u32 k, const std::string& s, u32 shim, std::integer_sequence<u32, I...>) {   // a shim with the order note round it
    static Fn const t[] = {Order<I>::f...}; static std::string* const q[] = {&Order<I>::name...}; static Fn* const x[] = {&Order<I>::next...};
    if (k >= sizeof...(I)) return shim; *q[k] = s; *x[k] = find(shim); return host_fn(_strdup(("order " + s).c_str()), t[k]);
}
template <u32 N> std::string Miss<N>::name;
template <u32... I> static u32 miss(u32 k, const std::string& s, std::integer_sequence<u32, I...>) { static Fn const t[] = {Miss<I>::f...}; static std::string* const q[] = {&Miss<I>::name...}; if (k >= sizeof...(I)) return host_fn("missing", missing); *q[k] = s; return host_fn(_strdup(s.c_str()), t[k]); }
void bind_imports() {
    imports_load(); const u32 h = 0x400000 + m32(0x40003C); u32 ok = 0, open = 0; std::string first;
    for (u32 o = 0x400000 + m32(h + 24 + 104); m32(o + 12); o += 20) { const char* dll = gp<char>(0x400000 + m32(o + 12));
        for (u32 k = 0;; ++k) { const u32 th = m32(0x400000 + (m32(o) ? m32(o) : m32(o + 16)) + 4 * k); if (!th) break;
            const std::string n = th >> 31 ? "#" + std::to_string(th & 0xFFFF) : std::string(gp<char>(0x400002 + th)), q = key(dll, n.c_str()); auto i = g_imp.find(q);
            static const bool ord = env_on("G64_IMPORT_ORDER"); static const char* const unbind = getenv("G64_UNBIND");   // G64_UNBIND=dll!name (lower case): a plant, this import is left open
            if (unbind && q == unbind) i = g_imp.end();
            m32(0x400000 + m32(o + 16) + 4 * k) = i != g_imp.end() ? (++ok, ord ? order(ok - 1, q, i->second, std::make_integer_sequence<u32, 450>{}) : i->second) : miss(open++, q, std::make_integer_sequence<u32, 450>{}); } }
    glog("imports: %u with a shim, %u open", ok, open);
}
// ---- 64-bit objects behind guest tokens
struct Obj { std::string type; void* p; }; static std::vector<Obj> g_obj;
u32 obj_new(const char* type, void* p) { std::lock_guard l(g_mx); for (u32 i = 0; i < g_obj.size(); ++i) if (!g_obj[i].p) { g_obj[i] = {type, p}; return 0xE0000000u + i; } g_obj.push_back({type, p}); return 0xE0000000u + (u32)g_obj.size() - 1; }
void* obj_get(u32 t, const char* type) { std::lock_guard l(g_mx); const u32 i = t - 0xE0000000u; return i < g_obj.size() && g_obj[i].type == type ? g_obj[i].p : nullptr; }
void obj_del(u32 t) { std::lock_guard l(g_mx); const u32 i = t - 0xE0000000u; if (i < g_obj.size()) g_obj[i] = {"", nullptr}; }
void set_err(u32 e) { m32(g_fs + 0x34) = e; } u32 get_err() { return m32(g_fs + 0x34); }

// ---- landing in the middle of a function
static const Landing* landing(u32 va);
[[noreturn]] void resume_at(Cpu& c, u32 va) { const Landing* l = landing(va); if (!l) gstop(&c, "%08X is no landing point", va); throw Resume{va, l->owner, l->by_ebp ? c.ebp : c.esp}; }
static const Landing* landing(u32 va) { u32 lo = 0, hi = landing_table_n; while (lo < hi) { const u32 m = (lo + hi) / 2; if (landing_table[m].va < va) lo = m + 1; else hi = m; } return lo < landing_table_n && landing_table[lo].va == va ? &landing_table[lo] : nullptr; }
void run_resume(Cpu& c, u32 owner, void (*body)(Cpu&, u32)) {
    const u32 esp0 = c.esp; u32 va = 0;
    for (;;) try { body(c, va); return; }
        catch (const Resume& r) { if (r.owner != owner || r.frame > esp0) throw; va = r.va; }   // not ours or a frame further out
}
// ---- image
}
extern "C" x32::u8 guest_space;
namespace x32 {
const std::string& home();
void load_image(const char* path) {
    const u64 lo = (u64)&guest_space; if (lo > 0x400000 || lo + 0xE80000 < 0x400000 + 0xE70000) gstop(nullptr, "space.asm lies at %llX, not around 0x400000", lo);
#if !defined(_WIN32)   // Linux boot: guest_space is the address 0x400000 (clean/linux/boot/space_linux.S), the range is mapped here; the program is linked at 0x70000000
    if (mmap(gp(0x400000), 0xE80000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != gp(0x400000)) gstop(nullptr, "guest image range 0x400000: taken (errno %d)", errno);
#endif
    DWORD old; if (!VirtualProtect(gp(0x400000), 0xE70000, PAGE_READWRITE, &old)) gstop(nullptr, "guest image range: error %lu", GetLastError());
    std::vector<u8> file; const u8* pe = nullptr;                   // "" = resource BSP_GUEST of boot.exe (boot/guest.rc: the game); a file: the test programs (clean/tests, tests/d3d9)
#if !defined(_WIN32)   // Linux: no resources in an ELF file; the image is a file next to the program (or G64_GUEST)
    std::string guest_file; if (!*path) { const char* g = getenv("G64_GUEST"); guest_file = g && *g ? g : home() + "bsp_guest.exe"; path = guest_file.c_str(); }
    if (!*path) gstop(nullptr, "exe image: none");   // (never: the else below reads the file)
#else
    if (!*path) { HRSRC r = FindResourceW(nullptr, L"BSP_GUEST", MAKEINTRESOURCEW(10)); HGLOBAL g = r ? LoadResource(nullptr, r) : nullptr; pe = g ? (const u8*)LockResource(g) : nullptr; if (!pe || SizeofResource(nullptr, r) < 0x400) gstop(nullptr, "exe image: no resource BSP_GUEST in boot.exe"); path = "<resource BSP_GUEST>"; }
#endif
    else { FILE* f = _fsopen(path, "rb", 0x40); if (!f) gstop(nullptr, "exe image %s?", path); fseek(f, 0, SEEK_END); file.resize(ftell(f)); rewind(f); fread(file.data(), 1, file.size(), f); fclose(f); pe = file.data(); }
    auto d = [&](u32 o) { return *(const u32*)&pe[o]; }; const u32 h = d(60), ns = *(const u16*)&pe[h + 6], opt = h + 24, tab = opt + *(const u16*)&pe[h + 20];
    if (d(opt + 28) != 0x400000 || d(opt + 56) > 0xE70000) gstop(nullptr, "unexpected image size %X", d(opt + 56));
    memcpy(gp(0x400000), pe, d(opt + 60));
    for (u32 i = 0; i < ns; ++i) { const u32 vs = d(tab + i * 40 + 8), va = d(tab + i * 40 + 12), rs = d(tab + i * 40 + 16), ra = d(tab + i * 40 + 20); const u32 pages = (vs + 0xFFF) & ~0xFFFu; if (rs) memcpy(gp(0x400000 + va), &pe[ra], vs && pages < rs ? pages : rs); }
    g_dir = (Fn*)VirtualAlloc(nullptr, (T1 - T0) * sizeof(Fn), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    for (u32 i = 0; i < exe_table_n; ++i) if (exe_table[i].va < T1) g_dir[exe_table[i].va - T0] = exe_table[i].fn; else g_far[exe_table[i].va] = exe_table[i].fn;
    for (u32 i = 0; i < more_table_n; ++i) if (more_table[i].va < T1) g_dir[more_table[i].va - T0] = more_table[i].fn; else g_far[more_table[i].va] = more_table[i].fn;
    for (u32 i = 0; i < landing_table_n; ++i) if (landing_table[i].va < T1) g_dir[landing_table[i].va - T0] = nullptr;   // a landing is never called as a function of its own: call() resumes its owner
    glog("image %s, entry %08X, %u translated functions", path, 0x400000 + d(opt + 16), exe_table_n);
}
}
