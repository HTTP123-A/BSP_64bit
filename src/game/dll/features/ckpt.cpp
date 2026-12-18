// ckpt.cpp - checkpoint rings (see bsp_ckpt.h). L 11/12, CHUA THU.
// One ring per thread (VirtualAlloc'ed on the thread's first record, never freed: a dump after the thread ended still
// shows its last events). File format (little endian):
//   "BSPCKPT1" u32 pid u32 nthreads u64 tsc_now u64 tsc_per_ms  then per thread:  u32 tid u32 written  Entry[kSlots]
//   Entry = u64 tsc, u32 a, u32 b, u32 caller, u16 cat_bit_index, u16 id   (24 bytes; written % kSlots = next slot)
#include "ultra.h"
#include "bsp_ckpt.h"
#include <windows.h>
#include <intrin.h>
#include <cstring>

namespace ckpt {
volatile uint32_t g_mask;

namespace {
constexpr uint32_t kSlots = 4096, kMaxThreads = 512, kMaxDumps = 8;
#pragma pack(push, 1)
struct Entry { uint64_t tsc; uint32_t a, b, caller; uint16_t cat, id; };
#pragma pack(pop)
static_assert(sizeof(Entry) == 24, "ckpt entry layout");
struct Ring { uint32_t tid; volatile uint32_t written; Entry e[kSlots]; };
Ring* volatile g_rings[kMaxThreads];
volatile LONG g_nRings, g_dumps, g_dumping;
thread_local Ring* t_ring;
thread_local uint32_t t_count[16];
uint32_t g_sample[16];   // [ckpt] sample_<cat>=N (0/1 = every record)
const char* const kCatNames[] = {"init", "alloc", "table", "load", "ipc", "exit", "port", "render", "heap"};
char g_dir[MAX_PATH];
uint64_t g_tscPerMs, g_tsc0;
LARGE_INTEGER g_qpc0, g_qpf;

uint16_t BitIndex(uint32_t cat) { unsigned long i = 0; _BitScanForward(&i, cat ? cat : 1); return uint16_t(i); }

Ring* NewRing() {
    const LONG slot = InterlockedIncrement(&g_nRings) - 1;
    if (slot >= LONG(kMaxThreads)) return nullptr;
    auto* r = static_cast<Ring*>(VirtualAlloc(nullptr, sizeof(Ring), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!r) return nullptr;
    r->tid = GetCurrentThreadId();
    g_rings[slot] = r;
    return r;
}
char* Dec(char* p, unsigned v) { char t[12]; int n = 0; do { t[n++] = char('0' + v % 10); v /= 10; } while (v); while (n) *p++ = t[--n]; return p; }
}  // namespace

void Rec(uint32_t cat, uint32_t id, uint32_t a, uint32_t b, void* caller) {
    const uint16_t bit = BitIndex(cat);
    if (const uint32_t n = g_sample[bit & 15]; n > 1 && (t_count[bit & 15]++ % n) != 0) return;   // sample_<cat>=N
    Ring* r = t_ring;
    if (!r) { r = t_ring = NewRing(); if (!r) return; }
    const uint32_t w = r->written;
    Entry& e = r->e[w % kSlots];
    e.tsc = __rdtsc(); e.a = a; e.b = b; e.caller = uint32_t(reinterpret_cast<uintptr_t>(caller));
    e.cat = bit; e.id = uint16_t(id);
    r->written = w + 1;   // one writer per ring: plain store after the entry
}

void Install() {
    g_mask = uint32_t(ultra::IniInt("ckpt", "mask", 0));
    for (int i = 0; i < 9; ++i) { char k[32] = "sample_"; strcat_s(k, kCatNames[i]);
        g_sample[i] = uint32_t(ultra::IniInt("ckpt", k, 1)); }
    GetModuleFileNameA(nullptr, g_dir, MAX_PATH);
    if (char* sl = strrchr(g_dir, 92)) strcpy_s(sl + 1, MAX_PATH - (sl + 1 - g_dir), "_ultra_tools");
    // DX11 11/12: no spin at init (it ran under the loader lock, even with mask 0): keep (tsc0, qpc0) and calibrate at
    // Dump over the whole run (minutes: more accurate). QPC/rdtsc only: safe in the crash path.
    g_tsc0 = __rdtsc(); QueryPerformanceCounter(&g_qpc0); QueryPerformanceFrequency(&g_qpf);
    if (g_mask) ultra::Log("ckpt: checkpoint rings on, mask 0x%X (%u entries per thread; dumps to _ultra_tools\\ckpt)", g_mask, kSlots);
}

void Dump(const char* reason) {
    if (!g_mask || !g_dir[0]) return;
    if (InterlockedExchange(&g_dumping, 1)) return;
    if (InterlockedIncrement(&g_dumps) > LONG(kMaxDumps)) { InterlockedExchange(&g_dumping, 0); return; }
    static char path[MAX_PATH + 64];
    char* p = path;
    for (const char* s = g_dir; *s; ) *p++ = *s++;
    *p = 0; CreateDirectoryA(path, nullptr);
    for (const char* s = "\\ckpt"; *s; ) *p++ = *s++;
    *p = 0; CreateDirectoryA(path, nullptr);
    for (const char* s = "\\ckpt_"; *s; ) *p++ = *s++;
    p = Dec(p, GetCurrentProcessId()); *p++ = '_'; p = Dec(p, unsigned(g_dumps)); *p++ = '_';
    for (const char* s = reason; *s && p < path + sizeof path - 8; ++s) *p++ = (*s == ' ' || *s == 92 || *s == 47 || *s == ':') ? '-' : *s;
    for (const char* s = ".bin"; *s; ) *p++ = *s++;
    *p = 0;
    HANDLE h = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) {
        DWORD w;
        const LONG n = g_nRings < LONG(kMaxThreads) ? g_nRings : LONG(kMaxThreads);
        struct { char magic[8]; uint32_t pid, nthreads; uint64_t tscNow, tscPerMs; } hdr{};
        memcpy(hdr.magic, "BSPCKPT1", 8); hdr.pid = GetCurrentProcessId(); hdr.tscNow = __rdtsc(); LARGE_INTEGER q1; QueryPerformanceCounter(&q1);
        const int64_t dq = q1.QuadPart - g_qpc0.QuadPart;
        hdr.tscPerMs = (dq > 0 && g_qpf.QuadPart) ? uint64_t(double(hdr.tscNow - g_tsc0) * double(g_qpf.QuadPart) / (double(dq) * 1000.0)) : 0;
        for (LONG i = 0; i < n; ++i) if (g_rings[i]) ++hdr.nthreads;
        WriteFile(h, &hdr, sizeof hdr, &w, nullptr);
        for (LONG i = 0; i < n; ++i)
            if (Ring* r = g_rings[i]) WriteFile(h, r, sizeof(Ring), &w, nullptr);
        CloseHandle(h);
    }
    InterlockedExchange(&g_dumping, 0);
}
}  // namespace ckpt
