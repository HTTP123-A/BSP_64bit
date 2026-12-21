// capture_calls.cpp - fault sim CAPTURE (16.12): a few real calls of each replaced row, written down so that the Ubuntu replay runs the exe and our C++
// from the SAME real state (tools/faultsim/capture/README.md). OFF by default: nothing happens without boot\capture_calls.txt beside the program.
// boot\capture_calls.txt, one item a line:  "*" (every row that is on) | a module name | modules=a,b,c | an address (whoever runs there) | -module or -ADDRESS (never)
//   | snapshot=1 [snapshot_after=N (s into the mission, default 30)] [snapshot_mb=N (default 3072)] [snapshot_mode=atomic (default) | thread]: one world snapshot (below); works without any row line
//   | start=mission (default: only while the mission clock runs) | start=N (N s into the mission) | start=boot (from the first call; not for "*") | per=N (calls per row, default 3)
//   | bytes=N (bytes kept of each object an argument points to, default 512) | depth=N (pointer levels followed, default 2) | objects=N (per call, default 48)
//   | mb=N (file size limit, default 512) | g ADDRESS LENGTH (a global range kept with every call)
//   | budget=P (at most P % of wall time capturing, default 4) | skipfile=PATH (addresses never captured, e.g. fault sim's certified/tested list)
//   | gr ROW ADDRESS LENGTH (17.12 evening): a global range kept with every call of that row only | gfile=PATH: lines "ROW ADDRESS LENGTH" (the same, many rows;
//     tools/faultsim/capture/cpp_globals.py writes it: the globals OUR C++ of the row reads, which the exe's row may never touch). The pointer words of every
//     kept global (g and gr) are followed like the registers (depth, objects): replay gets the objects our C++ reaches through them.
//   | reads=KB (17.12: file bytes kept per captured call, default 256, 0 = off): every synchronous ReadFile the call makes (in nested calls too)
// Output boot\captures\cap_<pid>.bin, records "CAP1": va, thread, eax..edi, x87 control word, 32 stack words from esp, the objects before the call
// (address, length, bytes); then "POST": eax, edx and the same objects after the call (what the row wrote). A row never sampled = one more reason to fly it.
// 17.12: if the call read files, then "RDF1": va, count, and per read in call order: guest handle, u64 file offset before the read, bytes asked,
// bytes got, bytes kept (<= got; the reads=KB budget of the call cut it), the kept bytes. The judge (ORA_CAPTURE) gives them back in the same order.
// Same thunk idea as count_calls.cpp (one piece of code in front of each row); a thread inside a capture does not capture again.
#include "clean.h"
#include "../runtime/quit.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <share.h>
#include <string>
#include <vector>
#define NOMINMAX
#include <windows.h>
#include <tlhelp32.h>
#include "capture_probe.h"
namespace x32 {
void k3_hooked(Fn direct, u32 va, Cpu& c);   // own/shared/k3_direct.cpp (namespace scope: a block-scope declaration links as ::k3_hooked under MSVC, 17.12 B10.66 LNK2019)
Rep* rep_list(); bool rep_on(const char* module, u32 va);
extern bool (*g_read_watch)(); extern void (*g_read_note)(u32 handle, u64 offset, const void* bytes, u32 asked, u32 got);   // imports/imp_kernel32_file.cpp
namespace {
struct Row { u32 va; volatile LONG left; Fn old; Fn thunk; volatile LONG unwrapped; };
// ---- file reads of a captured call (17.12): imports/imp_kernel32_file.cpp ReadFile calls g_read_note while g_read_watch() is true on its thread.
// A stack: a captured call can run inside another captured call (the thunk lets nested rows capture); a read belongs to every open level.
struct Reads { std::string b; u32 count = 0, kept = 0; bool cut = false; };
u32 g_read_kb = 256; volatile LONG64 g_read_bytes = 0, g_read_cut = 0; thread_local std::vector<Reads*> t_reads;
bool read_watch() { return !t_reads.empty(); }
void read_note(u32 handle, u64 offset, const void* bytes, u32 asked, u32 got) {
    for (Reads* r : t_reads) {
        const u32 room = g_read_kb * 1024u > r->kept ? g_read_kb * 1024u - r->kept : 0u, keep = std::min(got, room); if (keep < got && !r->cut) { r->cut = true; InterlockedIncrement64(&g_read_cut); }
        const u32 h[2] = {handle, (u32)offset}, t[4] = {(u32)(offset >> 32), asked, got, keep}; r->b.append((const char*)h, 8); r->b.append((const char*)t, 16); r->b.append((const char*)bytes, keep);
        ++r->count; r->kept += keep; InterlockedAdd64(&g_read_bytes, keep);
    }
}
std::vector<Row> g_rows; u32 g_bytes = 512, g_depth = 2, g_objects = 48; u64 g_limit = 512ull << 20; volatile LONG64 g_written = 0;
std::vector<std::pair<u32, u32>> g_globals; std::map<u32, std::vector<std::pair<u32, u32>>> g_row_globals; SRWLOCK g_lock = SRWLOCK_INIT; FILE* g_out = nullptr; thread_local bool t_busy = false;
// B10.21 (16.12): the first version read through __try; the runtime's VECTORED handler sees the access violation first (before any __try frame) and stops the
// game ("guest fault C0000005 at 10000A80", a reserved but uncommitted guest page, at CRT start). So never touch memory that is not committed and readable.
// 16.12 (fps): one VirtualQuery per object was ~50 system calls per captured call. Regions found readable are kept for the rest of ONE capture
// (t_rc, cleared before each gather and again before the POST read, because the call itself may free memory).
struct Region { u64 lo, hi; }; thread_local Region t_rc[16]; thread_local int t_nrc = 0;
bool copy_guest(void* to, u32 from, u32 n) {          // false: not readable (no object there)
    if (from < 0x10000) return false;
    for (int i = 0; i < t_nrc; ++i) if (from >= t_rc[i].lo && (u64)from + n <= t_rc[i].hi) { memcpy(to, (const void*)(uintptr_t)from, n); return true; }
    MEMORY_BASIC_INFORMATION m; if (!VirtualQuery((const void*)(uintptr_t)from, &m, sizeof m)) return false;
    const DWORD pr = m.Protect & 0xFF; const bool ok = m.State == MEM_COMMIT && !(m.Protect & (PAGE_GUARD | PAGE_NOACCESS)) && (pr & (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY));
    if (!ok) return false;
    const u64 lo = (u64)(uintptr_t)m.BaseAddress, hi = lo + m.RegionSize; t_rc[t_nrc++ & 15] = {lo, hi}; if (t_nrc > 16) t_nrc = 16;
    if ((u64)from + n > hi) { if (readable(from, n) < n) return false; }          // spans regions: the careful way
    memcpy(to, (const void*)(uintptr_t)from, n); return true;
}
// start: 0 = at once (start=boot), else only while the mission clock runs (gameTime 0xF876A4 > start-1 s; start=mission is the default: no CRT start-up,
// no menu, nothing before the wrapper and the guest heap are ready)
float g_start = 1.0f; constexpr u32 kGameTime = 0xF876A4;
bool armed() { return g_start <= 0 || *(volatile const float*)(uintptr_t)kGameTime >= g_start - 1.0f + 0.001f; }   // in the image's data: always there, read on every call (no system call)
struct Obj { u32 at, len; std::vector<u8> pre; };
bool is_code(u32 p) {   // an executable region (the exe's code is skipped by address already; this catches host DLLs mapped below 4 GB)
    MEMORY_BASIC_INFORMATION m; if (!VirtualQuery((const void*)(uintptr_t)p, &m, sizeof m)) return false;
    return (m.Protect & 0xFF) == PAGE_EXECUTE || (m.Protect & 0xFF) == PAGE_EXECUTE_READ; }   // read-only code only: a writable RWX region may be guest data
void gather(const Cpu& c, std::vector<Obj>& L, u32 va) {
    std::vector<u32> todo = {c.ecx, c.edx, c.eax, c.esi, c.edi, c.ebx}; u32 st[32] = {}; copy_guest(st, c.esp, sizeof st);
    for (int i = 1; i < 17; ++i) todo.push_back(st[i]);
    size_t nglob = 0; const auto keep_global = [&](const std::pair<u32, u32>& g) { if (nglob >= 64) return; Obj o{g.first, g.second, std::vector<u8>(g.second)}; if (!copy_guest(o.pre.data(), g.first, g.second)) return;
        for (u32 k = 0; k + 4 <= o.len; k += 4) { u32 w; memcpy(&w, &o.pre[k], 4); if (w >= 0x10000 && !(w & 3)) todo.push_back(w); }   // 17.12 evening: followed like a register
        L.push_back(std::move(o)); ++nglob; };   // the globals do not count against objects=N
    for (auto& g : g_globals) keep_global(g);
    if (const auto it = g_row_globals.find(va); it != g_row_globals.end()) for (auto& g : it->second) keep_global(g);
    for (u32 level = 0; level <= g_depth && !todo.empty(); ++level) {
        std::vector<u32> next;
        for (u32 p : todo) {
            if (L.size() >= g_objects + nglob) return;
            if (p < 0x10000 || (p & 3) || (p >= 0x400000 && p < 0x1270000)) continue;          // small numbers; the image itself is the same on the replay side
            bool have = false; for (auto& o : L) if (p >= o.at && p < o.at + o.len) { have = true; break; }
            if (have) continue;
            if (is_code(p)) continue;                                                          // 17.12 evening: host code pages (DLLs below 4 GB) are no object
            Obj o{p, g_bytes, std::vector<u8>(g_bytes)};
            if (!copy_guest(o.pre.data(), p, g_bytes)) {                                       // 17.12 evening: as much as is readable (was: 64 bytes), so a big
                const u32 k = readable(p, g_bytes) & ~3u; o.len = k >= 64 ? k : 64; o.pre.resize(o.len);   // bytes=N does not lose objects near a region end
                if (!copy_guest(o.pre.data(), p, o.len)) continue; }
            if (level < g_depth) for (u32 k = 0; k + 4 <= o.len; k += 4) { u32 w; memcpy(&w, &o.pre[k], 4); if (w >= 0x10000 && !(w & 3)) next.push_back(w); }
            L.push_back(std::move(o));
        }
        todo.swap(next);
    }
}
// ---- world snapshot (16.12, for the Linux host and the replay): once, snapshot_after=N s into the mission (default 30), every committed, readable page of
// the guest (the exe image's data: Game 0xE188A8, 0xF8BBF8, 0xE198C4, 0xF8753C, ...; the guest heap and stacks 0x10000000..0xE0000000) into
// boot\captures\snap_<pid>.bin. Read with ReadProcessMemory: a page freed meanwhile gives a short read, never a fault (the vectored handler).
// snapshot_mode=atomic (default, 16.12 evening; lane B: the B10.25 IJN12 thread snapshot was torn, a pointer to garbage in the Linux host's frame run):
//   the fixed step 0x875BB0 is wrapped; at its first entry after snapshot_after the thread that runs it SUSPENDS every other thread of the process,
//   dumps, resumes them, then runs the step. Nothing that can take a user-mode lock runs while the others are parked: the file is a CreateFile handle,
//   the buffer and the thread list are made before, the dump uses only VirtualQuery / ReadProcessMemory / WriteFile (no CRT, no heap). One hitch of ~1-3 s.
// snapshot_mode=thread: the old way (its own thread while the game runs; one pass, not one instant).
// Format "SNP1" (tools/faultsim/capture/snapread.py reads it): u32 'SNP1', u32 version 1, float mission clock, u32 pid;
//   then regions: u32 'REG1', u32 base, u32 length, u32 protect, length bytes;  last: u32 'END1', u32 regions, u64 bytes.
u32 g_snap = 0, g_snap_atomic = 1; float g_snap_after = 30.0f; u64 g_snap_limit = 3072ull << 20; volatile LONG g_snap_done = 0; Fn g_snap_old = nullptr;
constexpr u32 kFixedStep = 0x875BB0;
struct SnapOut { HANDLE f; u8* buf; u32 regions; u64 bytes; };
void snap_w(SnapOut& o, const void* p, DWORD n) { DWORD w = 0; WriteFile(o.f, p, n, &w, nullptr); }
void snap_dump(SnapOut& o, float clock) {          // no CRT, no heap: safe while the other threads are suspended
    const u32 head[4] = {0x31504E53u, 1, 0, GetCurrentProcessId()}; snap_w(o, head, 8); snap_w(o, &clock, 4); snap_w(o, &head[3], 4);
    for (u64 a = 0x400000; a < 0xE0000000ull && o.bytes < g_snap_limit;) {
        MEMORY_BASIC_INFORMATION m; if (!VirtualQuery((const void*)a, &m, sizeof m)) break;
        const u64 end = (u64)(uintptr_t)m.BaseAddress + m.RegionSize; const DWORD pr = m.Protect & 0xFF;
        const bool take = m.State == MEM_COMMIT && !(m.Protect & PAGE_GUARD) && (pr & (PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY))
                          && !(a >= 0x400000 && a < 0x1270000 && (pr & (PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)));   // the image's code is the same file on the replay side
        for (u64 p = a; take && p < end && o.bytes < g_snap_limit;) {
            const u32 n = (u32)std::min<u64>(end - p, 1u << 20); SIZE_T got = 0;
            if (!ReadProcessMemory(GetCurrentProcess(), (const void*)p, o.buf, n, &got) || !got) break;
            const u32 rh[4] = {0x31474552u, (u32)p, (u32)got, m.Protect}; snap_w(o, rh, 16); snap_w(o, o.buf, (DWORD)got); ++o.regions; o.bytes += got; p += got;
        }
        a = end;
    }
    const u32 tail[2] = {0x31444E45u, o.regions}; snap_w(o, tail, 8); snap_w(o, &o.bytes, 8);
}
// 21/12: the game changes its current folder to the game data folder, so "boot\\..." is looked for there first and, if the switch file is not found, in the folder of the exe (g_boot)
std::string g_boot;
bool snap_open(SnapOut& o, char* name, size_t nn) {
    snprintf(name, nn, "%sboot\\captures\\snap_%lu.bin", g_boot.c_str(), GetCurrentProcessId()); o = {CreateFileA(name, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr), nullptr, 0, 0};
    if (o.f == INVALID_HANDLE_VALUE) { glog("snapshot: cannot write %s", name); return false; }
    o.buf = (u8*)VirtualAlloc(nullptr, 1u << 20, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE); if (!o.buf) { CloseHandle(o.f); glog("snapshot: no buffer"); return false; } return true;
}
void snap_close(SnapOut& o) { CloseHandle(o.f); VirtualFree(o.buf, 0, MEM_RELEASE); }
DWORD WINAPI snap_thread(void*) {
    while (*(volatile const float*)(uintptr_t)kGameTime < g_snap_after) Sleep(200);
    char name[80]; SnapOut o; if (!snap_open(o, name, sizeof name)) return 0;
    const DWORD t0 = GetTickCount(); const float clock = *(volatile const float*)(uintptr_t)kGameTime; snap_dump(o, clock); snap_close(o);
    glog("snapshot (thread, not atomic): %s, mission clock %.1f s, %u regions, %llu MB, %lu ms", name, clock, o.regions, o.bytes >> 20, GetTickCount() - t0); return 0;
}
void snap_frame(Cpu& c) {              // wraps the fixed step: between two steps, on the thread that runs them
    if (!g_snap_done && *(volatile const float*)(uintptr_t)kGameTime >= g_snap_after && !InterlockedExchange(&g_snap_done, 1)) {
        char name[80]; SnapOut o;
        if (snap_open(o, name, sizeof name)) {
            std::vector<HANDLE> parked; parked.reserve(512); const DWORD me = GetCurrentThreadId(), pid = GetCurrentProcessId(); u32 failed = 0;
            std::vector<DWORD> ids; ids.reserve(512);
            if (HANDLE ts = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0); ts != INVALID_HANDLE_VALUE) {
                THREADENTRY32 te{}; te.dwSize = sizeof te; for (BOOL ok = Thread32First(ts, &te); ok && ids.size() < 512; ok = Thread32Next(ts, &te)) if (te.th32OwnerProcessID == pid && te.th32ThreadID != me) ids.push_back(te.th32ThreadID);
                CloseHandle(ts); }
            const DWORD t0 = GetTickCount(); const float clock = *(volatile const float*)(uintptr_t)kGameTime;
            for (DWORD id : ids) { HANDLE h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, id); if (!h) { ++failed; continue; } if (SuspendThread(h) == (DWORD)-1) { CloseHandle(h); ++failed; continue; }
                CONTEXT cx{}; cx.ContextFlags = CONTEXT_CONTROL; GetThreadContext(h, &cx); parked.push_back(h); }   // GetThreadContext: the suspension has really happened
            snap_dump(o, clock);
            for (HANDLE h : parked) { ResumeThread(h); CloseHandle(h); }
            const DWORD t1 = GetTickCount(); snap_close(o);
            glog("snapshot (atomic, %zu threads parked, %u not): %s, mission clock %.1f s, %u regions, %llu MB, game stopped %lu ms", parked.size(), failed, name, clock, o.regions, o.bytes >> 20, t1 - t0);
        }
    }
    g_snap_old(c);
}
void put(const void* p, size_t n, std::string& b) { b.append((const char*)p, n); }
// ---- cost (16.12, lane B: "*" took TRN9 to 13.5 fps on the Lenovo):
//  * a row that has its N calls takes its thunk out (wrap_fn back to the old body; exe rows below 0xCE3000 only, where the dispatcher entry is one
//    pointer store): after that the row costs nothing. Rows of the far table keep the thunk (one check).
//  * budget=P (percent of wall time, default 4): the time spent capturing is counted (QueryPerformanceCounter); over P % in the current 250 ms window
//    a call is not captured (the row stays armed and is taken later), so capture can never cost more than ~P % of the frame time.
//  * records go to a writer thread (queue), the game thread never waits on the disk.
//  * skipfile=PATH: rows listed there (first word of a line = address, e.g. the CERTIFIED / TESTED list of fault sim) are never captured.
u32 g_budget = 4; volatile LONG64 g_win_start = 0, g_win_spent = 0, g_spent = 0, g_taken = 0, g_over = 0, g_unwrapped = 0; LONG64 g_qpf = 0;
SRWLOCK g_qlock = SRWLOCK_INIT; CONDITION_VARIABLE g_qcv = CONDITION_VARIABLE_INIT; std::vector<std::string> g_queue; volatile LONG g_stop = 0; HANDLE g_writer = nullptr;
LONG64 now_qpc() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart; }
bool in_budget() {
    const LONG64 t = now_qpc(), win = g_qpf / 4, st = g_win_start;
    if (t - st > win && InterlockedCompareExchange64(&g_win_start, t, st) == st) InterlockedExchange64(&g_win_spent, 0);
    if (g_win_spent * 100 > win * (LONG64)g_budget) { InterlockedIncrement64(&g_over); return false; } return true;
}
void unwrap(Row& r) {
    if (r.va >= 0xCE3000u || InterlockedExchange(&r.unwrapped, 1)) return;
    const Fn cur = wrap_fn(r.va, r.old); if (cur != r.thunk) wrap_fn(r.va, cur); else InterlockedIncrement64(&g_unwrapped);   // someone wrapped after us: leave theirs
}
DWORD WINAPI writer_thread(void*) {
    std::vector<std::string> mine;
    for (;;) {
        AcquireSRWLockExclusive(&g_qlock); while (g_queue.empty() && !g_stop) SleepConditionVariableSRW(&g_qcv, &g_qlock, 500, 0); mine.swap(g_queue); const bool stop = g_stop != 0; ReleaseSRWLockExclusive(&g_qlock);
        AcquireSRWLockExclusive(&g_lock); for (auto& b : mine) if (g_out) fwrite(b.data(), 1, b.size(), g_out); ReleaseSRWLockExclusive(&g_lock); mine.clear();   // g_lock: stop_capture closes the file under it
        if (stop) { AcquireSRWLockExclusive(&g_qlock); const bool empty = g_queue.empty(); ReleaseSRWLockExclusive(&g_qlock); if (empty) return 0; }
    }
}
void capture_run(Cpu& c, u64 idx, Fn run);
void capture(Cpu& c, u64 idx) { capture_run(c, idx, g_rows[idx].old); }
// 17.12: a direct C++ -> C++ call (K3, own/shared/k3_direct.h callRegistersVia) never passes the thunk at the exe entry: k3_hooked asks here.
std::vector<std::pair<u32, u32>> g_row_index;   // va -> row, sorted
bool capture_k3(Fn direct, u32 va, Cpu& c) {
    const auto i = std::lower_bound(g_row_index.begin(), g_row_index.end(), std::pair<u32, u32>{va, 0u}); if (i == g_row_index.end() || i->first != va) return false;
    capture_run(c, i->second, direct); return true;
}
void capture_run(Cpu& c, u64 idx, Fn run) {
    Row& r = g_rows[idx];
    if (r.left <= 0 || g_written > (LONG64)g_limit) { unwrap(r); run(c); return; }
    if (t_busy || !armed() || !in_budget() || InterlockedDecrement(&r.left) < 0) { run(c); return; }
    const LONG64 t0 = now_qpc(); t_busy = true; t_nrc = 0; std::vector<Obj> L; gather(c, L, r.va); std::string b; b.reserve(4096); u32 st[32] = {}; copy_guest(st, c.esp, sizeof st);
    const u32 head[2] = {0x31504143u, r.va}; const u32 tid = GetCurrentThreadId(); put(head, 8, b); put(&tid, 4, b); put(&c.eax, 32, b);
    const u16 cw = c.cw, n = (u16)L.size(); put(&cw, 2, b); put(&n, 2, b); put(st, sizeof st, b);
    for (auto& o : L) { put(&o.at, 4, b); put(&o.len, 4, b); put(o.pre.data(), o.len, b); }
    Reads rd; struct Pop { bool on; ~Pop() { if (on) t_reads.pop_back(); } } pop_{g_read_kb != 0}; if (pop_.on) t_reads.push_back(&rd);   // popped also if the call unwinds
    const LONG64 t1 = now_qpc(); t_busy = false; run(c); t_busy = true; const LONG64 t2 = now_qpc();
    if (pop_.on) { t_reads.pop_back(); pop_.on = false; }
    const u32 post[3] = {0x54534F50u, c.eax, c.edx}; put(post, 12, b); t_nrc = 0;
    for (auto& o : L) { std::vector<u8> now(o.len); if (!copy_guest(now.data(), o.at, o.len)) now = o.pre; put(now.data(), o.len, b); }
    if (rd.count) { const u32 h[3] = {0x31464452u, r.va, rd.count}; put(h, 12, b); b += rd.b; }   // "RDF1": the files the call read
    InterlockedAdd64(&g_written, (LONG64)b.size());
    AcquireSRWLockExclusive(&g_qlock); g_queue.push_back(std::move(b)); ReleaseSRWLockExclusive(&g_qlock); WakeConditionVariable(&g_qcv);
    const LONG64 cost = (t1 - t0) + (now_qpc() - t2); InterlockedAdd64(&g_win_spent, cost); InterlockedAdd64(&g_spent, cost); InterlockedIncrement64(&g_taken); t_busy = false;
    if (r.left <= 0) unwrap(r);
}
void stop_capture() {
    InterlockedExchange(&g_stop, 1); WakeConditionVariable(&g_qcv); if (g_writer) WaitForSingleObject(g_writer, 1500);
    AcquireSRWLockExclusive(&g_lock); if (g_out) { fclose(g_out); g_out = nullptr; } ReleaseSRWLockExclusive(&g_lock);
    glog("capture of calls: %lld calls taken, %.0f ms capturing (budget %u %%), %lld skipped over budget, %lld rows unwrapped of %zu, %lld MB; file reads kept %lld KB (%lld calls cut at reads=%u KB)",
         g_taken, g_qpf ? 1000.0 * g_spent / g_qpf : 0.0, g_budget, g_over, g_unwrapped, g_rows.size(), g_written >> 20, g_read_bytes >> 10, g_read_cut, g_read_kb);
}
}
void capture_calls_install() {
    FILE* f = _fsopen("boot\\capture_calls.txt", "r", 0x40);
    if (!f) { char exe[MAX_PATH]; GetModuleFileNameA(nullptr, exe, MAX_PATH); if (char* q = strrchr(exe, '\\')) { q[1] = 0; g_boot = exe; f = _fsopen((g_boot + "boot\\capture_calls.txt").c_str(), "r", 0x40); } }
    if (!f) return;
    glog("capture: switch file found (%sboot\\capture_calls.txt)", g_boot.c_str());
    std::set<std::string> wanted, skip; u32 per = 3;
    for (char w[100]; fscanf_s(f, " %99s", w, 100u) == 1;) {
        std::string s = w; u32 a = 0, n = 0;
        if (s.rfind("per=", 0) == 0) per = (u32)atoi(s.c_str() + 4); else if (s.rfind("bytes=", 0) == 0) g_bytes = (u32)atoi(s.c_str() + 6) & ~3u;
        else if (s.rfind("depth=", 0) == 0) g_depth = (u32)atoi(s.c_str() + 6); else if (s.rfind("objects=", 0) == 0) g_objects = (u32)atoi(s.c_str() + 8);
        else if (s.rfind("mb=", 0) == 0) g_limit = (u64)atoi(s.c_str() + 3) << 20;
        else if (s.rfind("budget=", 0) == 0) g_budget = (u32)atoi(s.c_str() + 7); else if (s.rfind("reads=", 0) == 0) g_read_kb = (u32)atoi(s.c_str() + 6);
        else if (s.rfind("skipfile=", 0) == 0) { if (FILE* k = _fsopen(s.c_str() + 9, "r", 0x40)) { char l[256]; while (fgets(l, sizeof l, k)) { char a8[9] = {}; if (sscanf_s(l, "%8[0-9A-Fa-f]", a8, 9u) == 1 && strlen(a8) == 8) { for (char& ch : a8) ch = (char)toupper(ch); skip.insert(a8); } } fclose(k); } }
        else if (s == "snapshot=1") g_snap = 1; else if (s == "snapshot_mode=thread") g_snap_atomic = 0; else if (s == "snapshot_mode=atomic") g_snap_atomic = 1; else if (s.rfind("snapshot_after=", 0) == 0) g_snap_after = (float)atof(s.c_str() + 15); else if (s.rfind("snapshot_mb=", 0) == 0) g_snap_limit = (u64)atoi(s.c_str() + 12) << 20;
        else if (s == "start=boot") g_start = 0; else if (s == "start=mission") g_start = 1.0f; else if (s.rfind("start=", 0) == 0) g_start = 1.0f + (float)atof(s.c_str() + 6);   // start=N: N s into the mission
        else if (s.rfind("modules=", 0) == 0) { for (size_t a = 8, b; a < s.size(); a = b + 1) { b = s.find(',', a); if (b == s.npos) b = s.size(); if (b > a) wanted.insert(s.substr(a, b - a)); } }
        else if (s[0] == '-') skip.insert(s.substr(1));                // -module or -ADDRESS: never captured
        else if (s == "g" && fscanf_s(f, " %x %x", &a, &n) == 2) g_globals.push_back({a, n});
        else if (u32 row = 0; s == "gr" && fscanf_s(f, " %x %x %x", &row, &a, &n) == 3) g_row_globals[row].push_back({a, n});
        else if (s.rfind("gfile=", 0) == 0) { if (FILE* k = _fsopen(s.c_str() + 6, "r", 0x40)) { u32 rr = 0; while (fscanf_s(k, " %x %x %x", &rr, &a, &n) == 3) if (n && n <= 0x10000) g_row_globals[rr].push_back({a, n}); fclose(k); } }
        else wanted.insert(s);
    }
    fclose(f); if (g_bytes < 64) g_bytes = 64;
    std::vector<u32> list; std::set<u32> seen;
    for (const std::string& w : wanted) if (w.size() == 8 && w.find_first_not_of("0123456789ABCDEF") == w.npos) if (const u32 one = (u32)strtoul(w.c_str(), nullptr, 16); seen.insert(one).second) list.push_back(one);
    char h[16];
    const auto skipped = [&](const char* module, u32 va) { snprintf(h, sizeof h, "%08X", va); return skip.count(h) || (module && (skip.count(module) || !strncmp(module, "crt", 3))); };   // the CRT: start-up and the C library
    std::erase_if(list, [&](u32 va) { return skipped(nullptr, va); });
    for (Rep* r = rep_list(); r; r = r->next) if ((wanted.count("*") || wanted.count(r->module)) && rep_on(r->module, r->va) && !skipped(r->module, r->va) && seen.insert(r->va).second) list.push_back(r->va);
    if (g_snap) { CreateDirectoryA((g_boot + "boot").c_str(), nullptr); CreateDirectoryA((g_boot + "boot\\captures").c_str(), nullptr);
        if (g_snap_atomic && (g_snap_old = wrap_fn(kFixedStep, snap_frame)) != nullptr) glog("snapshot: armed (atomic, at the fixed step %X), %.0f s into the mission", kFixedStep, g_snap_after);
        else { if (g_snap_atomic) glog("snapshot: the fixed step %X cannot be wrapped: thread mode", kFixedStep); if (HANDLE h = CreateThread(nullptr, 0, snap_thread, nullptr, 0, nullptr)) CloseHandle(h); glog("snapshot: armed (thread), %.0f s into the mission", g_snap_after); } }
    if (list.empty()) return;
    CreateDirectoryA((g_boot + "boot\\captures").c_str(), nullptr); char name[300]; snprintf(name, sizeof name, "%sboot\\captures\\cap_%lu.bin", g_boot.c_str(), GetCurrentProcessId());
    g_out = _fsopen(name, "wb", 0x20); if (!g_out) { glog("capture of calls: cannot write %s", name); return; }
    setvbuf(g_out, nullptr, _IOFBF, 4 << 20); { LARGE_INTEGER q; QueryPerformanceFrequency(&q); g_qpf = q.QuadPart; } g_win_start = now_qpc();
    g_writer = CreateThread(nullptr, 0, writer_thread, nullptr, 0, nullptr);
    if (g_read_kb) { g_read_note = read_note; g_read_watch = read_watch; }   // set before any row is wrapped
    struct Thunk { u8 code[24]; };
    auto* const page = (Thunk*)VirtualAlloc(nullptr, list.size() * sizeof(Thunk), MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE); if (!page) { glog("capture of calls: no memory"); return; }
    g_rows.reserve(list.size()); const u64 to = (u64)&capture;
    for (const u32 one : list) {
        u8* const p = page[g_rows.size()].code; const u32 idx = (u32)g_rows.size(); g_rows.push_back({one, (LONG)per, nullptr, nullptr, 0});
        p[0] = 0xBA; memcpy(p + 1, &idx, 4); p[5] = 0x48; p[6] = 0xB8; memcpy(p + 7, &to, 8); p[15] = 0xFF; p[16] = 0xE0;          // mov edx, idx; mov rax, capture; jmp rax (rcx = Cpu&)
        const Fn old = wrap_fn(one, (Fn)p); if (!old) { g_rows.pop_back(); continue; } g_rows.back().old = old; g_rows.back().thunk = (Fn)p;
    }
    FlushInstructionCache(GetCurrentProcess(), page, list.size() * sizeof(Thunk));
    for (u32 i = 0; i < (u32)g_rows.size(); ++i) g_row_index.push_back({g_rows[i].va, i}); std::sort(g_row_index.begin(), g_row_index.end());
    { extern void (*k3_hook)(Fn, u32, Cpu&); extern bool (*k3_capture)(Fn, u32, Cpu&); k3_capture = capture_k3; k3_hook = k3_hooked; }   // direct C++ -> C++ calls are captured too
    quit_add("capture of calls", stop_capture); glog("capture of calls: %zu functions (%zu skipped by list), %u calls each, budget %u %%, from %s, %s", g_rows.size(), skip.size(), per, g_budget, g_start <= 0 ? "boot" : "the mission clock", name);
}
}
