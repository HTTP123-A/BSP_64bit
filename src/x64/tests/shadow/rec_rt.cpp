// rec_rt.cpp - takes the place of rt.obj in a recording build of boot.exe (tests/shadow/build_rec.py): the same runtime + a recorder of real calls.
// Every function of ours that is switched on gets a small entry that counts and, now and then, writes down the call: registers, top of the stack, what the arguments point to.
// At given times of the mission the main thread stops all other threads at a frame boundary and writes the whole guest memory as a minidump. tests/shadow/replay.cpp runs the calls again on it.
// A run that faults, stops or hangs leaves a case: mem_91/92/93.dmp (first fault / STOP / main thread 90 s without a frame), calls_9x.bin = the calls of ours that were open then, innermost first, and the last 64
// finished ones (registers and 64 words of stack as at their entry; the memory is that of the stop), note_9x.txt. A replay of such a case must come back: "must not stop".
//   environment: SHADOW_OUT = folder; SHADOW_AT = seconds after the first simulated frame, e.g. L20,L40,5,20,40
#include "src/runtime/guest.h"
#define glog glog_orig
#include "src/runtime/rt.cpp"
#undef glog
#include "src/clean/clean.h"
#include <tlhelp32.h>
#include <atomic>
namespace x32 {
struct Fun { u32 va; const char* module; const char* name; Fn fn; volatile u32 all, burst, kept; };
static Fun* F; static u32 NF; static std::atomic<bool> g_on, g_burst; static u64 g_at; static u8* g_buf; static const u64 BUFN = 1400ull << 20; static std::string g_out; static std::vector<double> g_when, g_early; static double g_start; static size_t g_next; static double g_first = -1; static u32 g_shot = 0, g_frames = 0;
static double now_s() { LARGE_INTEGER t, f; QueryPerformanceCounter(&t); QueryPerformanceFrequency(&f); return (double)t.QuadPart / f.QuadPart; }
/* no __try: the vectored handler of the guest would take the fault first */ static bool grab(void* d, u32 a, u32 n) { SIZE_T k = 0; return ReadProcessMemory(GetCurrentProcess(), gp(a), d, n, &k) && k == n; }
// The file calls_N.bin: pieces in the order of time. "REC": head + Cpu. "PAG": pages written since the piece before (Windows keeps the list: MEM_WRITE_WATCH, build_rec.py puts it into mem.cpp; the
// globals of the exe are held against a copy). So every call has the memory of its own moment; only other threads can have moved on by some microseconds.
struct Rec { u32 magic, bytes, fun, va, shot, tid, nth, chunks; u32 fs, wide, r1, r2; };
static const u32 LO = 0x10000000u, HI = 0x7FF00000u, GLO = 0xE08000u, GHI = 0x1270000u; static SRWLOCK g_wl = SRWLOCK_INIT; static u8* g_copy; static u64 g_pages; static double g_spent;
static bool piece(const void* head, u32 hn, const void* d, u32 n) { if (g_at + hn + n > BUFN) return false; memcpy(g_buf + g_at, head, hn); if (n) memcpy(g_buf + g_at + hn, d, n); g_at += hn + n; return true; }
static u32 changed(bool keep) {   // keep = false: only start anew (the whole memory has just been written)
    static PVOID L[262144]; u32 k = 0; const auto page = [&](u32 a) { u32 h[2] = {a, 0}; static u8 b[4096]; if (keep && grab(b, a, 4096) && piece(h, 4, b, 4096)) ++k; };
    MEMORY_BASIC_INFORMATION m; for (u64 a = LO; a < HI && VirtualQuery((void*)a, &m, sizeof m);) {   // each reservation of its own: the call does not cross them
        const u64 base = (u64)m.AllocationBase; u64 e = (u64)m.BaseAddress + m.RegionSize; if (m.State != MEM_FREE) while (e < HI && VirtualQuery((void*)e, &m, sizeof m) && m.State != MEM_FREE && (u64)m.AllocationBase == base) e = (u64)m.BaseAddress + m.RegionSize;
        if (base && a >= base) { ULONG_PTR n = 262144; DWORD g; if (!GetWriteWatch(WRITE_WATCH_FLAG_RESET, (void*)a, e - a, L, &n, &g)) for (ULONG_PTR i = 0; i < n; ++i) page((u32)(u64)L[i]); } a = e; if (a >= HI) break; }
    if (!g_copy) g_copy = (u8*)VirtualAlloc(nullptr, GHI - GLO, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    for (u32 a = GLO; a < GHI; a += 4096) if (memcmp(g_copy + (a - GLO), gp(a), 4096)) { memcpy(g_copy + (a - GLO), gp(a), 4096); page(a); }
    return k;
}
static void write(Cpu& c, u32 i, u32 nth, bool wide) {
    const double t = now_s(); AcquireSRWLockExclusive(&g_wl); const u64 p = g_at; u32 h[3] = {0x00474150u, 0, 0};
    if (p + (256u << 20) < BUFN && piece(h, 12, nullptr, 0)) { const u32 k = changed(true); *(u32*)(g_buf + p + 4) = u32(g_at - p); *(u32*)(g_buf + p + 8) = k; g_pages += k; const Rec r{0x43455253u, (u32)(sizeof(Rec) + sizeof(Cpu)), i, F[i].va, g_shot, GetCurrentThreadId(), nth, 0, g_fs, wide}; piece(&r, sizeof r, &c, sizeof c); }
    g_spent += now_s() - t; ReleaseSRWLockExclusive(&g_wl);
}
struct Open { u32 i, nth, words[64], nw; Cpu c; }; struct Chain { DWORD tid; u32 n, last; Open open[128], done[64]; }; static Chain* g_chains[64]; static volatile LONG g_nch; static __declspec(thread) Chain* t_ch; static volatile ULONGLONG g_beat;
static void note_open(Open& o, u32 i, const Cpu& c) { o.i = i; o.nth = F[i].all; o.c = c; o.nw = std::min(64u, (4096 - (c.esp & 4095)) / 4); if (o.nw) memcpy(o.words, gp(c.esp), 4 * o.nw); }   // up to the end of the page: that much is certainly there
struct Level { Chain* h; Level(u32 i, const Cpu& c) : h(t_ch) { if (!h) { const LONG k = InterlockedIncrement(&g_nch) - 1; if (k >= 64) return; h = t_ch = (Chain*)VirtualAlloc(nullptr, sizeof(Chain), MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE); h->tid = GetCurrentThreadId(); g_chains[k] = h; } if (h->n < 128) note_open(h->open[h->n], i, c); ++h->n; }
    ~Level() { if (h && --h->n < 128) h->done[h->last++ & 63] = h->open[h->n]; } };   // also when an exception passes
static void common(Cpu& c, u32 i) {
    Fun& f = F[i]; const Level level(i, c);
    if (g_on) { const u32 n = f.all = f.all + 1;   /* no lock: a lost count does not matter */
        if (g_burst) { const u32 b = f.burst = f.burst + 1; if (!(b & (b - 1)) && b <= 256) { f.kept = f.kept + 1; write(c, i, n, false); } } else if (g_shot && f.kept < 8 && f.burst < 4) { f.kept = f.kept + 1; f.burst = f.burst + 1; write(c, i, n, true); } }
    f.fn(c);
}
static HANDLE calls_file() { return CreateFileA((g_out + "\\calls_" + std::to_string(g_shot) + ".bin").c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr); }
static void flush_rec(HANDLE h) { const u64 n = std::min<u64>(g_at, BUFN); DWORD w; for (u64 p = 0; p < n; p += w) if (!WriteFile(h, g_buf + p, (DWORD)std::min<u64>(n - p, 64 << 20), &w, nullptr) || !w) break; CloseHandle(h); g_at = 0; }
static void list() { if (FILE* f = fopen((g_out + "\\functions.tsv").c_str(), "w")) { for (u32 i = 0; i < NF; ++i) fprintf(f, "%u\t%08X\t%s\t%s\t%u\t%u\n", i, F[i].va, F[i].module, F[i].name, F[i].all, F[i].kept); fclose(f); } if (FILE* f = fopen((g_out + "\\stubs.tsv").c_str(), "w")) { fprintf(f, "%u\n", STUB0); for (auto& h : g_host) fprintf(f, "%s\n", h.first.c_str()); fclose(f); } }
static std::vector<HANDLE> others() { std::vector<HANDLE> T; HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0); THREADENTRY32 e{sizeof e}; for (BOOL ok = Thread32First(s, &e); ok; ok = Thread32Next(s, &e)) if (e.th32OwnerProcessID == GetCurrentProcessId() && e.th32ThreadID != GetCurrentThreadId()) if (HANDLE h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, 0, e.th32ThreadID)) T.push_back(h); CloseHandle(s); return T; }
static void halt(const std::vector<HANDLE>& T) { for (HANDLE x : T) SuspendThread(x); for (HANDLE x : T) { CONTEXT c; c.ContextFlags = CONTEXT_CONTROL; GetThreadContext(x, &c); } }
static u64 memory(HANDLE h) {   // the others are stopped: no heap use here
    struct Reg { u64 a; u32 n, o; }; static Reg R[60000]; u32 n = 0;
    MEMORY_BASIC_INFORMATION m; R[n++] = {0xE08000, 0x1270000 - 0xE08000, 0}; for (u64 a = 0x1270000; a < LO && VirtualQuery((void*)a, &m, sizeof m) && n < 50000; a = (u64)m.BaseAddress + m.RegionSize) if (m.State == MEM_COMMIT && m.Type == MEM_IMAGE && (m.Protect & 0xFF) < 0x10 && !(m.Protect & (PAGE_NOACCESS | PAGE_GUARD))) R[n++] = {(u64)m.BaseAddress, (u32)m.RegionSize, 0};   /* the second: constants and variables of our own program, guest memory points to them */ for (u64 a = LO; a < HI && VirtualQuery((void*)a, &m, sizeof m) && n < 60000; a = (u64)m.BaseAddress + m.RegionSize) if (m.State == MEM_COMMIT && m.Type == MEM_PRIVATE && !(m.Protect & (PAGE_NOACCESS | PAGE_GUARD))) R[n++] = {(u64)m.BaseAddress, (u32)m.RegionSize, 0};
    u32 hd[11] = {0x504D444D, 0xA793, 1, 32, 0, 0, 0, 0, 5, 4 + 16 * n, 44}; u64 o = 48 + 16ull * n, sum = 0; static u32 L[4 * 60000 + 1]; L[0] = n; for (u32 i = 0; i < n; ++i) { L[1 + 4 * i] = (u32)R[i].a; L[2 + 4 * i] = 0; L[3 + 4 * i] = R[i].n; L[4 + 4 * i] = (u32)o; o += R[i].n; sum += R[i].n; }
    DWORD w; WriteFile(h, hd, 44, &w, nullptr); WriteFile(h, L, 4 + 16 * n, &w, nullptr); for (u32 i = 0; i < n; ++i) WriteFile(h, (void*)R[i].a, R[i].n, &w, nullptr); return sum;
}
static HANDLE file(const char* what, u32 no, const char* ext) { return CreateFileA((g_out + "\\" + what + std::to_string(no) + ext).c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr); }
static void stop_case(u32 no, DWORD tid, const char* why) {   // 91 first fault, 92 STOP, 93 hang; tid = the thread it is about
    static volatile LONG had[4]; if (!F || InterlockedExchange(&had[no - 90], 1) || (no == 92 && had[3])) return; const bool memory_too = no != 92 || !had[1]; std::vector<HANDLE> T = others(); HANDLE m = memory_too ? file("mem_", no, ".dmp") : nullptr, k = file("calls_", no, ".bin"), n = file("note_", no, ".txt");
    static char b[65536]; Chain* h = nullptr; for (Chain* x : g_chains) if (x && x->tid == tid) h = x; halt(T); if (m) { memory(m); CloseHandle(m); }
    DWORD w; u32 at = (u32)_snprintf_s(b, sizeof b, _TRUNCATE, "%s\nthread %lu%s\nmemory: mem_%u.dmp\n", why, tid, h ? "" : " (no call of ours)", memory_too ? no : 91); const auto put = [&](const Open& o, u32 kind, u32 depth) {
        const Rec r{0x43455253u, u32(sizeof(Rec) + sizeof(Cpu) + 8 + 4 * o.nw), o.i, F[o.i].va, no, tid, o.nth, 1, 0, 0, kind, depth}; const u32 q[2] = {o.c.esp, 4 * o.nw}; WriteFile(k, &r, sizeof r, &w, nullptr); WriteFile(k, &o.c, sizeof(Cpu), &w, nullptr); WriteFile(k, q, 8, &w, nullptr); WriteFile(k, o.words, 4 * o.nw, &w, nullptr);
        if (at + 300 < sizeof b) at += (u32)_snprintf_s(b + at, sizeof b - at, _TRUNCATE, "%s %u: %08X %s %s call %u, this %08X esp %08X\n", kind == 1 ? "open" : "done", depth, F[o.i].va, F[o.i].module, F[o.i].name, o.nth, o.c.ecx, o.c.esp); };
    if (h) { for (u32 i = std::min(h->n, 128u); i--;) put(h->open[i], 1, h->n - i); for (u32 i = 0; i < std::min(h->last, 64u); ++i) put(h->done[(h->last - 1 - i) & 63], 2, i + 1); } WriteFile(n, b, at, &w, nullptr); CloseHandle(k); CloseHandle(n); for (HANDLE x : T) { ResumeThread(x); CloseHandle(x); }
    list(); glog_orig("SHADOW: case %u written: %s", no, why);
}
static void (*g_note_before)(void**, u32); static void stopped(void** pc, u32 n) { stop_case(92, GetCurrentThreadId(), "STOP"); if (g_note_before) g_note_before(pc, n); }
static DWORD g_main; static DWORD WINAPI watch(void*) { for (;;) { Sleep(5000); if (g_beat && GetTickCount64() - g_beat > 90000) { stop_case(93, g_main, "main thread: no frame for 90 s"); return 0; } } }
static void snapshot() {   // main thread, frame boundary
    const double t0 = now_s(); std::vector<HANDLE> T = others(); const HANDLE h = file("mem_", g_shot + 1, ".dmp"), calls = g_shot ? calls_file() : nullptr; halt(T); const u64 sum = memory(h); CloseHandle(h);
    if (g_shot) flush_rec(calls); else g_at = 0; changed(false); ++g_shot; for (u32 i = 0; i < NF; ++i) F[i].burst = 0; g_frames = 0; g_burst = true; g_on = true;
    for (HANDLE x : T) { ResumeThread(x); CloseHandle(x); } list(); glog_orig("SHADOW: memory %u written, %llu MB, %u threads stopped, %.1f s", g_shot, sum >> 20, (u32)T.size(), now_s() - t0);
}
static Fn g_frame; static void frame_(Cpu& c) {
    g_main = GetCurrentThreadId(); g_beat = GetTickCount64();
    static size_t e = 0; if (g_first < 0 && e < g_early.size() && now_s() - g_start > g_early[e]) { while (e < g_early.size() && now_s() - g_start > g_early[e]) ++e; snapshot(); }   // L...: while the mission loads, seconds after the start
    if (g_first > 0 && g_next < g_when.size() && now_s() - g_first > g_when[g_next]) { ++g_next; snapshot(); } else if (g_burst && ++g_frames > 4) { g_burst = false; }
    g_frame(c);
}
static void install() {
    const char* o = getenv("SHADOW_OUT"); if (!o) return; g_out = o; CreateDirectoryA(o, nullptr); for (const char* p = getenv("SHADOW_AT") ? getenv("SHADOW_AT") : "10"; p && *p; p = strchr(p, ',') ? strchr(p, ',') + 1 : nullptr) if (*p == 'L') g_early.push_back(atof(p + 1)); else g_when.push_back(atof(p)); g_start = now_s();
    g_buf = (u8*)VirtualAlloc(nullptr, BUFN, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE); std::vector<std::pair<u32, Rep*>> L; std::map<u32, int> seen;
    for (Rep* r = rep_list(); r; r = r->next) if (rep_on(r->module, r->va) && !seen[r->va]) { const Entry* e = entry_of(r->va); if (e && *e->slot == r->fn) { seen[r->va] = 1; L.push_back({r->va, r}); } }
    NF = (u32)L.size(); F = new Fun[NF]{}; u8* t = (u8*)VirtualAlloc(nullptr, 24 * NF + 4096, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE);
    for (u32 i = 0; i < NF; ++i) { Rep* r = L[i].second; F[i].va = r->va; F[i].module = r->module; F[i].name = r->name; F[i].fn = r->fn; u8* q = t + 24 * i; q[0] = 0xBA; *(u32*)(q + 1) = i; q[5] = 0x48; q[6] = 0xB8; *(u64*)(q + 7) = (u64)&common; q[15] = 0xFF; q[16] = 0xE0;   /* mov edx, i; mov rax, common; jmp rax: no frame of its own, so nothing to unwind */
        *entry_of(r->va)->slot = (Fn)q; if (r->va < T1) g_dir[r->va - T0] = (Fn)q; else g_far[r->va] = (Fn)q; }
    const Entry* e = entry_of(0x737A50); g_frame = *e->slot; *e->slot = frame_; g_dir[0x737A50 - T0] = frame_; g_note_before = g_stop_note; g_stop_note = stopped; CreateThread(nullptr, 0, watch, nullptr, 0, nullptr); glog_orig("SHADOW: %u functions of ours are watched", NF); list();
}
void glog(const char* fmt, ...) {
    char b[4096]; va_list a; va_start(a, fmt); vsnprintf(b, sizeof b, fmt, a); va_end(a); glog_orig("%s", b);
    if (!F && !strncmp(fmt, "clean C++: %u functions on", 26)) install();
    if (F && !strncmp(fmt, "guest fault", 11)) stop_case(91, GetCurrentThreadId(), b);
    if (F && g_first < 0 && !strncmp(fmt, "MISSION first simulated", 23)) g_first = now_s();
    if (F && !strncmp(fmt, "MISSION RESULT", 14)) g_beat = 0; if (F && g_shot && !strncmp(fmt, "MISSION RESULT", 14)) { g_on = false; flush_rec(calls_file()); list(); glog_orig("SHADOW: done, %llu pages, %.1f s for writing calls down", g_pages, g_spent); }
}
}
