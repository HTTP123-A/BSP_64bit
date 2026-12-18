// R5b "null device" (MIGRATE_MAP 6.9): a Direct3D 9 device implemented on the CPU only. It owns no GPU resource and
// draws nothing: every call is recorded by r4shadow.cpp (its hooks patch these vtables exactly like DXVK's) and the
// 64-bit bsp_r4host.exe is the only renderer. Turned on by [r4] null_device=1 (needs the host; falls back to a real
// device when the host cannot start).
//
// What it keeps: object descriptions, CPU memory of every lockable level/buffer (allocated on first lock, kept so
// read-back locks and D3DX filtering see their data), all device state with D3D9 defaults (Get* return what was Set),
// reference counts (public = COM, private = bindings to the device), private data.
// What it cannot do: return GPU results. GetRenderTargetData / GetFrontBufferData / queries answer without data
// (the game used none of them in R5 tests, 07/12; they are logged).
// IDirect3D9 (adapters, caps, formats) stays the real runtime's: the device answers GetDeviceCaps through it.
#define CINTERFACE
#define NOMINMAX
#include "entry_link.h"
#include "entry_input.h"
#include "entry_pad.h"
#include "bsp_ckpt.h"
#include "ultra.h"
#include "safe_probe.h"   // ultra::t_safeProbe (L 09/12)
#include <d3d9.h>
#include <psapi.h>
#include <intrin.h>   // _ReturnAddress (exit trace)
#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <cstring>
#include <deque>
#include <map>
#include <new>
#include <unordered_map>
#include <vector>

namespace ultra::r4shadow {   // r4shadow.cpp: R6 read-back of static buffers from the host
bool ReadBackReady();
bool ReadBackBuffer(const void* buffer, uint32_t offset, uint32_t bytes, void* dst);
uint32_t BufId(const void* buffer);   // WP1012: r4 id of a buffer (0 = unknown); takes the recorder lock - never call under MemGuard
}
namespace ultra::r4null {
// [heapcheck] drawlist (L 11/12): counters it reads per end-of-frame reset (A9ECB8 hunt)
volatile LONG g_dlPresents, g_dlTexFrees, g_dlSweeps;
namespace {

// ------------------------------------------------------------------ formats
struct FmtInfo { uint32_t bpb, bw; };   // bytes per pixel (or per 4x4 block), block width (1 or 4)
FmtInfo Fmt(D3DFORMAT f) {
    switch (static_cast<uint32_t>(f)) {
    case MAKEFOURCC('D', 'X', 'T', '1'): case MAKEFOURCC('A', 'T', 'I', '1'): return {8, 4};
    case MAKEFOURCC('D', 'X', 'T', '2'): case MAKEFOURCC('D', 'X', 'T', '3'): case MAKEFOURCC('D', 'X', 'T', '4'):
    case MAKEFOURCC('D', 'X', 'T', '5'): case MAKEFOURCC('A', 'T', 'I', '2'): return {16, 4};
    case D3DFMT_A8R8G8B8: case D3DFMT_X8R8G8B8: case D3DFMT_A8B8G8R8: case D3DFMT_X8B8G8R8: case D3DFMT_A2R10G10B10:
    case D3DFMT_A2B10G10R10: case D3DFMT_G16R16: case D3DFMT_R32F: case D3DFMT_G16R16F: case D3DFMT_D24S8: case D3DFMT_D24X8:
    case D3DFMT_D24X4S4: case D3DFMT_D24FS8: case D3DFMT_D32: case D3DFMT_D32F_LOCKABLE: case D3DFMT_Q8W8V8U8: case D3DFMT_X8L8V8U8:
    case D3DFMT_V16U16: case D3DFMT_A2W10V10U10: case D3DFMT_INDEX32: case D3DFMT_D32_LOCKABLE:
    case MAKEFOURCC('I', 'N', 'T', 'Z'): case MAKEFOURCC('R', 'A', 'W', 'Z'): case MAKEFOURCC('D', 'F', '2', '4'):
    case MAKEFOURCC('N', 'U', 'L', 'L'): return {4, 1};
    case D3DFMT_R5G6B5: case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5: case D3DFMT_A4R4G4B4: case D3DFMT_X4R4G4B4:
    case D3DFMT_A8R3G3B2: case D3DFMT_A8L8: case D3DFMT_L16: case D3DFMT_R16F: case D3DFMT_D16: case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D15S1: case D3DFMT_V8U8: case D3DFMT_L6V5U5: case D3DFMT_A8P8: case D3DFMT_CxV8U8: case D3DFMT_INDEX16:
    case D3DFMT_UYVY: case D3DFMT_YUY2: case D3DFMT_R8G8_B8G8: case D3DFMT_G8R8_G8B8: case MAKEFOURCC('D', 'F', '1', '6'): return {2, 1};
    case D3DFMT_L8: case D3DFMT_A8: case D3DFMT_P8: case D3DFMT_R3G3B2: case D3DFMT_A4L4: case D3DFMT_S8_LOCKABLE: return {1, 1};
    case D3DFMT_R8G8B8: return {3, 1};
    case D3DFMT_A16B16G16R16: case D3DFMT_A16B16G16R16F: case D3DFMT_G32R32F: case D3DFMT_Q16W16V16U16: return {8, 1};
    case D3DFMT_A32B32G32R32F: return {16, 1};
    default: {
        static uint32_t logged[16]; static int n;
        bool seen = false; for (int i = 0; i < n; ++i) seen |= logged[i] == static_cast<uint32_t>(f);
        if (!seen && n < 16) { logged[n++] = f; Log("r4null: format %08X unknown, taken as 4 bytes/pixel", f); }
        return {4, 1};
    }
    }
}
struct Layout { uint32_t pitch, rows, slice; size_t bytes; };
Layout LayoutOf(D3DFORMAT f, uint32_t w, uint32_t h, uint32_t d) {
    const FmtInfo fi = Fmt(f);
    Layout L{};
    if (fi.bw == 4) { L.pitch = std::max(1u, (w + 3) / 4) * fi.bpb; L.rows = std::max(1u, (h + 3) / 4); }
    else { L.pitch = (w * fi.bpb + 3) & ~3u; L.rows = h; }
    L.slice = L.pitch * L.rows;
    L.bytes = static_cast<size_t>(L.slice) * std::max(1u, d);
    return L;
}
volatile LONG64 g_cpuBytes;    // R6: bytes of CPU copies the null device holds right now (all objects)
volatile LONG g_frame;         // R6: frames presented (Dev_Present / SC_Present)
// R6: the device is created MULTITHREADED: a loader thread may lock a resource while the render thread frees CPU copies.
// Every Lock (pointer hand-out + locked flag) and every free runs under this lock.
SRWLOCK g_memLock = SRWLOCK_INIT;
struct MemGuard { MemGuard() { AcquireSRWLockExclusive(&g_memLock); } ~MemGuard() { ReleaseSRWLockExclusive(&g_memLock); } MemGuard(const MemGuard&) = delete; };
void MemReport();
bool g_texReportAll;   // [r4] null_free_tex_trap: the last MemReport (device destroyed) checks every kept texture, not 32 (DX11 review)
void ModOff(uintptr_t a, char* out, size_t n);   // module+offset text (defined with CrashLog at the end of the file)

// ------------------------------------------------------------------ CPU memory (HEAPREUSE 11/12, claude3 heapreuse_fix_1211)
// Real D3D9 / DXVK keep the CPU side of a resource OUTSIDE the game's heap (runtime / Vulkan mapped memory), and a managed
// buffer's system copy lives as long as the buffer. The game relies on that: a pointer it got from Lock stays harmless
// after Unlock, and (white panel dumps 09-10/12: 96-byte guicursor0T3 VBs carrying another buffer's quad / u16 index list)
// it still writes through such pointers. Until 11/12 this device took every CPU copy from _aligned_malloc = the PROCESS
// heap, which is the only heap of bsp_hybrid.exe (dllcrash_su25_1211: PEB NumberOfHeaps = 1; exe objects such as
// Dyn::CollisionSystem, the DLL's own objects and these copies share its LFH buckets), and R6 / Release handed blocks back
// to it at once. So a late write by the game landed in whatever reused the block: another buffer (white panel) or a heap
// object (crash). Now:
//  1. every CPU copy comes from memory of its own: blocks up to 4 KB from 64 KB-aligned chunks cut in fixed-size cells with
//     the free lists OUTSIDE the cells (a stray write can never hit allocator metadata or a game / DLL object), bigger ones
//     from a private Win32 heap (HeapCreate). Nothing of this device is ever handed to the process heap again.
//  2. R6 never frees a static buffer below 64 KB (kR6SmallFloor, whatever null_free_min_bytes says): the copy lives for the
//     buffer's life like D3D9's (cost measured 10/12: ~4 MB).
//  3. a released buffer's block (any buffer below null_release_hold_bytes, or a buffer released while locked) is HELD for
//     null_release_hold_frames frames (default 600, ~10 s) before its cell is reused; total bounded by null_release_hold_kb
//     (default 16 MB; the oldest leave early if more, counted). A changed hash when it leaves = "LATE WRITE after Release".
//  4. [r4] null_late_catch=N (MB, default 0 = off; diagnosis): buffers up to 4 KB get a 4 KB page each from an N MB slab and
//     the page is made read-only while held after Release; a vectored handler catches the first write, logs the writing
//     instruction + exe return addresses + where the buffer's last Lock came from ("LATE WRITER caught"), makes the page
//     writable and lets the game go on (the write lands in the held page, nobody else's).
constexpr int kR6SmallFloor = 65536;
constexpr uint32_t kChunk = 64 * 1024, kPage = 4096;
constexpr uint32_t kCellSize[] = {16, 32, 48, 64, 96, 128, 192, 256, 384, 512, 768, 1024, 1536, 2048, 3072, 4096};   // all multiples of 16
constexpr int kCells = static_cast<int>(sizeof kCellSize / sizeof kCellSize[0]);
constexpr uint8_t kTagSlab = 0xFF;
uint8_t g_chunkTag[65536];                 // (address >> 16) -> 0 = private heap block, 1..kCells = cell size class + 1, kTagSlab = catch page
SRWLOCK g_cellLock = SRWLOCK_INIT;
std::deque<uint8_t*>* g_cellFree[kCells];   // free cells per class, FIFO (kept outside the cells): a freed cell is reused LAST
volatile LONG64 g_cellChunkBytes;
void* volatile g_cpuHeap;
volatile LONG g_badFree;
int CellClass(size_t n) { for (int i = 0; i < kCells; ++i) if (n <= kCellSize[i]) return i; return -1; }
HANDLE CpuHeap() {
    if (!g_cpuHeap) {
        HANDLE h = HeapCreate(0, 0, 0);
        if (!h) h = GetProcessHeap();   // cannot happen in practice; still correct (only isolation is lost)
        if (InterlockedCompareExchangePointer(&g_cpuHeap, h, nullptr) != nullptr && h != GetProcessHeap()) HeapDestroy(h);
    }
    return g_cpuHeap;
}
uint8_t* CellAlloc(int c) {
    AcquireSRWLockExclusive(&g_cellLock);
    std::deque<uint8_t*>*& fl = g_cellFree[c];
    if (!fl) fl = new (std::nothrow) std::deque<uint8_t*>;
    uint8_t* p = nullptr;
    if (fl && fl->empty()) {
        if (auto* ch = static_cast<uint8_t*>(VirtualAlloc(nullptr, kChunk, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE))) {   // 64 KB aligned
            g_chunkTag[reinterpret_cast<uintptr_t>(ch) >> 16] = static_cast<uint8_t>(c + 1);
            const uint32_t sz = kCellSize[c];
            for (uint32_t o = 0; o + sz <= kChunk; o += sz) fl->push_back(ch + o);
            InterlockedExchangeAdd64(&g_cellChunkBytes, kChunk);
        }
    }
    if (fl && !fl->empty()) { p = fl->front(); fl->pop_front(); }
    ReleaseSRWLockExclusive(&g_cellLock);
    return p;
}
// ---- catch slab (null_late_catch): one page per small buffer, read-only while held after Release
struct PageInfo { uint32_t bytes, usage, relFrame; uint8_t kind, held; volatile LONG caught; uintptr_t lockSite[4]; };
uint8_t* g_slab; uint32_t g_slabPages, g_slabNext; std::vector<uint32_t>* g_slabFree; PageInfo* g_pageInfo; SRWLOCK g_slabLock = SRWLOCK_INIT;
volatile LONG g_slabFull;
uint8_t* SlabAlloc() {
    if (!g_slab) return nullptr;
    AcquireSRWLockExclusive(&g_slabLock);
    uint32_t pg = UINT32_MAX;
    if (!g_slabFree->empty()) { pg = g_slabFree->back(); g_slabFree->pop_back(); }
    else if (g_slabNext < g_slabPages && VirtualAlloc(g_slab + static_cast<size_t>(g_slabNext) * kPage, kPage, MEM_COMMIT, PAGE_READWRITE)) pg = g_slabNext++;
    if (pg != UINT32_MAX) { PageInfo& pi = g_pageInfo[pg]; pi.held = 0; pi.caught = 0; }
    ReleaseSRWLockExclusive(&g_slabLock);
    if (pg == UINT32_MAX) { InterlockedIncrement(&g_slabFull); return nullptr; }
    return g_slab + static_cast<size_t>(pg) * kPage;
}
uint32_t SlabPage(const uint8_t* p) { return static_cast<uint32_t>((p - g_slab) / kPage); }
void SlabFree(uint8_t* p) {
    const uint32_t pg = SlabPage(p);
    AcquireSRWLockExclusive(&g_slabLock);
    if (g_pageInfo[pg].held) { DWORD old; VirtualProtect(g_slab + static_cast<size_t>(pg) * kPage, kPage, PAGE_READWRITE, &old); g_pageInfo[pg].held = 0; }
    g_slabFree->push_back(pg);
    ReleaseSRWLockExclusive(&g_slabLock);
}
uint8_t* Alloc(size_t n, bool catchPage = false) {
    uint8_t* p = nullptr; size_t got = 0;
    if (catchPage && n <= kPage && (p = SlabAlloc()) != nullptr) got = kPage;
    else if (const int c = CellClass(n); c >= 0 && (p = CellAlloc(c)) != nullptr) got = kCellSize[c];
    else if (auto* raw = static_cast<uint8_t*>(HeapAlloc(CpuHeap(), 0, std::max<size_t>(n, 16) + 16))) {   // x86 HeapAlloc: 8-aligned
        p = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(raw) + 16) & ~static_cast<uintptr_t>(15));
        p[-1] = static_cast<uint8_t>(p - raw);   // 8 or 16
        got = HeapSize(CpuHeap(), 0, raw);
    }
    if (!p) { Log("r4null: out of memory (%u bytes)", static_cast<unsigned>(n)); return nullptr; }
    memset(p, 0, n); InterlockedExchangeAdd64(&g_cpuBytes, static_cast<LONG64>(got));
    return p;
}
// ---- [r4] null_fence (11/12, coordinator's "electric fence" for the A9ECB8 hunt; default 0) ------------------------------
// 1 = every vertex/index buffer CPU copy, 2 = + texture levels, gets its own VirtualAlloc block: the data is right-aligned
// against a PAGE_NOACCESS guard page (an overflow faults on the writing instruction), and a freed block is never
// released, only made PAGE_NOACCESS (a stale write faults too). A VEH logs "FENCE HIT" with the block's kind, size,
// state and the exe callers of its last Lock, then lets the crash logger dump. Costs >= 64 KB of address space per block.
constexpr uint8_t kTagFence = 0xFE;
constexpr uint32_t K_VB_TAG = 1, K_IB_TAG = 2, K_TEX_TAG = 3;
int g_fence = 0;
struct FenceRec { uintptr_t base = 0, user = 0; size_t size = 0, total = 0; uint32_t kind = 0, frame = 0; bool freed = false; uintptr_t site[4] = {}; };
std::map<uintptr_t, FenceRec>* g_fenceRecs; SRWLOCK g_fenceLock = SRWLOCK_INIT;
volatile LONG g_fenceBlocks, g_fenceHits; volatile LONG64 g_fenceBytes;
// DX11 review 0E207059: address-space budget. New blocks stop being fenced (logged once) when the fence holds more than
// [r4] null_fence_mb (default 512) or the largest free VA region drops below 256 MB (checked by MemReport), so the
// fence can never make the game run out of address space (an OOM crash would look like a result).
int g_fenceMb = 512; volatile LONG g_fenceStopped;
bool FenceFree(uint8_t* p);
void FenceInstallVeh();
int ExeCallers(const uintptr_t* sp, int words, uintptr_t* out, int n);   // defined with the late-write catch below
void FreeMem(uint8_t*& p) {
    if (!p) return;
    const uint8_t tag = g_chunkTag[reinterpret_cast<uintptr_t>(p) >> 16];
    if (tag == kTagFence) { if (FenceFree(p)) { p = nullptr; return; } }
    if (tag == kTagSlab) { InterlockedExchangeAdd64(&g_cpuBytes, -static_cast<LONG64>(kPage)); SlabFree(p); }
    else if (tag) {
        InterlockedExchangeAdd64(&g_cpuBytes, -static_cast<LONG64>(kCellSize[tag - 1]));
        AcquireSRWLockExclusive(&g_cellLock); g_cellFree[tag - 1]->push_back(p); ReleaseSRWLockExclusive(&g_cellLock);
    } else {
        const uint8_t off = p[-1];
        if (off != 8 && off != 16) { if (InterlockedIncrement(&g_badFree) <= 5) Log("r4null: CPU block %p has a broken header (%u): leaked, not freed", static_cast<void*>(p), off); }
        else { uint8_t* raw = p - off; InterlockedExchangeAdd64(&g_cpuBytes, -static_cast<LONG64>(HeapSize(CpuHeap(), 0, raw))); HeapFree(CpuHeap(), 0, raw); }
    }
    p = nullptr;
}

uint8_t* FenceAlloc(size_t n, uint32_t kind) {
    if (g_fenceStopped) return nullptr;
    if (g_fenceBytes > (static_cast<LONG64>(g_fenceMb) << 20)) {
        if (!InterlockedExchange(&g_fenceStopped, 1))
            Log("r4null: FENCE budget reached (%u MB > null_fence_mb=%d): new blocks are no longer fenced", static_cast<unsigned>(g_fenceBytes >> 20), g_fenceMb);
        return nullptr;
    }
    const size_t pg = 4096, body = (std::max<size_t>(n, 1) + 15) & ~static_cast<size_t>(15), pages = (body + pg - 1) / pg, total = (pages + 1) * pg;
    auto* base = static_cast<uint8_t*>(VirtualAlloc(nullptr, total, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
    if (!base) { static volatile LONG warned; if (!InterlockedExchange(&warned, 1)) Log("r4null: FENCE out of address space (%u bytes): this block comes from the normal allocator", static_cast<unsigned>(n)); return nullptr; }
    DWORD old; VirtualProtect(base + pages * pg, pg, PAGE_NOACCESS, &old);
    uint8_t* user = base + pages * pg - body;   // right-aligned: byte body is the first guard byte
    for (uintptr_t a = reinterpret_cast<uintptr_t>(base) >> 16; a <= (reinterpret_cast<uintptr_t>(base) + total - 1) >> 16; ++a) g_chunkTag[a] = kTagFence;
    FenceRec r; r.base = reinterpret_cast<uintptr_t>(base); r.user = reinterpret_cast<uintptr_t>(user); r.size = n; r.total = total; r.kind = kind; r.frame = static_cast<uint32_t>(g_frame);
    AcquireSRWLockExclusive(&g_fenceLock);
    if (!g_fenceRecs) g_fenceRecs = new std::map<uintptr_t, FenceRec>;
    (*g_fenceRecs)[r.base] = r;
    ReleaseSRWLockExclusive(&g_fenceLock);
    InterlockedIncrement(&g_fenceBlocks); InterlockedExchangeAdd64(&g_fenceBytes, static_cast<LONG64>(total)); InterlockedExchangeAdd64(&g_cpuBytes, static_cast<LONG64>(n));
    FenceInstallVeh();
    return user;   // VirtualAlloc memory is zeroed
}
FenceRec* FenceFind(uintptr_t a) {   // caller holds g_fenceLock (shared or exclusive)
    if (!g_fenceRecs || g_fenceRecs->empty()) return nullptr;
    auto it = g_fenceRecs->upper_bound(a);
    if (it == g_fenceRecs->begin()) return nullptr;
    --it;
    return a < it->second.base + it->second.total ? &it->second : nullptr;
}
bool FenceFree(uint8_t* p) {   // never released: the whole block becomes PAGE_NOACCESS (quarantine for the process life)
    AcquireSRWLockExclusive(&g_fenceLock);
    FenceRec* r = FenceFind(reinterpret_cast<uintptr_t>(p));
    if (r && !r->freed) {
        DWORD old; VirtualProtect(reinterpret_cast<void*>(r->base), r->total, PAGE_NOACCESS, &old);
        r->freed = true; r->frame = static_cast<uint32_t>(g_frame);
        InterlockedExchangeAdd64(&g_cpuBytes, -static_cast<LONG64>(r->size));
    }
    ReleaseSRWLockExclusive(&g_fenceLock);
    return r != nullptr;
}
void FenceSite(uint8_t* p, const uintptr_t* site) {   // the exe callers of the last Lock of this block
    AcquireSRWLockExclusive(&g_fenceLock);
    if (FenceRec* r = FenceFind(reinterpret_cast<uintptr_t>(p))) { memcpy(r->site, site, sizeof r->site); r->frame = static_cast<uint32_t>(g_frame); }
    ReleaseSRWLockExclusive(&g_fenceLock);
}
LONG CALLBACK FenceVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || e->ExceptionRecord->NumberParameters < 2) return EXCEPTION_CONTINUE_SEARCH;
    const uintptr_t a = e->ExceptionRecord->ExceptionInformation[1];
    if (g_chunkTag[a >> 16] != kTagFence) return EXCEPTION_CONTINUE_SEARCH;
    if (ultra::t_safeProbe > 0) return EXCEPTION_CONTINUE_SEARCH;   // L 11/12: our own guarded probe (bsprec Rd32 ...): its __except handles it, not a game write
    if (InterlockedIncrement(&g_fenceHits) > 8) return EXCEPTION_CONTINUE_SEARCH;
    FenceRec r{}; bool found = false;
    if (TryAcquireSRWLockShared(&g_fenceLock)) { if (FenceRec* f = FenceFind(a)) { r = *f; found = true; } ReleaseSRWLockShared(&g_fenceLock); }
    uintptr_t st[6] = {};
    ExeCallers(reinterpret_cast<const uintptr_t*>(e->ContextRecord->Esp), 96, st, 6);
    const char* where = !found ? "unknown fence block" : r.freed ? "FREED block (stale pointer)" : a >= r.user + ((r.size + 15) & ~static_cast<size_t>(15)) ? "past the end (overflow)" : a < r.user ? "before the start" : "inside";
    Log("r4null: FENCE HIT %s at eip %08X addr %08X (%s): %s %s, %u bytes, data %08X, frame %u (now %ld); last Lock callers %08X %08X %08X %08X; stack %08X %08X %08X %08X %08X %08X",
        e->ExceptionRecord->ExceptionInformation[0] == 1 ? "WRITE" : "READ", static_cast<unsigned>(e->ContextRecord->Eip), static_cast<unsigned>(a), where,
        r.kind == K_VB_TAG ? "vertex buffer" : r.kind == K_IB_TAG ? "index buffer" : "texture level", r.freed ? "freed" : "live", static_cast<unsigned>(r.size),
        static_cast<unsigned>(r.user), r.frame, g_frame, static_cast<unsigned>(r.site[0]), static_cast<unsigned>(r.site[1]), static_cast<unsigned>(r.site[2]), static_cast<unsigned>(r.site[3]),
        static_cast<unsigned>(st[0]), static_cast<unsigned>(st[1]), static_cast<unsigned>(st[2]), static_cast<unsigned>(st[3]), static_cast<unsigned>(st[4]), static_cast<unsigned>(st[5]));
    return EXCEPTION_CONTINUE_SEARCH;   // the crash logger writes CRASH + dump; no_gpf_box ends the process
}
void FenceInstallVeh() {
    static volatile LONG once; if (InterlockedExchange(&once, 1)) return;
    AddVectoredExceptionHandler(1, &FenceVeh);
    Log("r4null: FENCE on (null_fence=%d): %s CPU copies in their own pages, guard page after each, freed blocks never reused (PAGE_NOACCESS)",
        g_fence, g_fence >= 2 ? "vertex/index buffer and texture" : "vertex/index buffer");
}

// ------------------------------------------------------------------ objects
enum Kind : uint32_t { K_DEV, K_SC, K_TEX, K_CUBE, K_VOLTEX, K_SURF, K_VOL, K_VB, K_IB, K_DECL, K_VS, K_PS, K_QUERY, K_SB };
struct NDev;
struct PrivItem { std::vector<uint8_t> data; IUnknown* unk = nullptr; };
struct GuidLess { bool operator()(const GUID& a, const GUID& b) const { return memcmp(&a, &b, sizeof(GUID)) < 0; } };
using PrivMap = std::map<GUID, PrivItem, GuidLess>;
// Layout rule: the COM vtable pointer is the first member of every object (no C++ virtual functions anywhere).
struct NObj {
    const void* vtbl;
    volatile LONG pub = 1, priv = 0;
    Kind kind;
    NDev* dev;
    NObj* owner = nullptr;            // level surface / volume: their container (references go to it)
    PrivMap* pdata = nullptr;
    DWORD priority = 0;
    // 07/12: like D3D9, a resource the game created keeps the device alive while the game holds it (holdsDev: takes a
    // device reference whenever pub > 0; devRef: holds it now). Before, Release(device) deleted the device while textures
    // were still alive, and the game crashed on exit (0xC0000005 / 0xC0000096 right after "device destroyed").
    bool holdsDev = false, devRef = false;
    NObj(const void* v, Kind k, NDev* d) : vtbl(v), kind(k), dev(d) {}
};
struct NSurf : NObj {
    D3DSURFACE_DESC desc{}; uint32_t level = 0, face = 0; Layout lay{}; uint8_t* mem = nullptr; bool locked = false;
    uint8_t* trap = nullptr; uint64_t trapHash = 0;   // [r4] null_free_tex_trap (11/12): R6-freed level kept + hashed
    HDC dc = nullptr; HBITMAP bmp = nullptr; HGDIOBJ oldBmp = nullptr; void* dib = nullptr;
    using NObj::NObj;
};
struct NVol : NObj {
    D3DVOLUME_DESC desc{}; uint32_t level = 0; Layout lay{}; uint8_t* mem = nullptr; bool locked = false;
    uint8_t* trap = nullptr; uint64_t trapHash = 0;   // [r4] null_free_tex_trap (11/12)
    using NObj::NObj;
};
struct NTex : NObj {          // 2D, cube (surfs[face * levels + level]) and volume (vols[level]) textures
    uint32_t w = 0, h = 0, d = 1, levels = 0; DWORD usage = 0; D3DFORMAT fmt = D3DFMT_UNKNOWN; D3DPOOL pool = D3DPOOL_DEFAULT;
    DWORD lod = 0; D3DTEXTUREFILTERTYPE autoGen = D3DTEXF_LINEAR; bool freed = false, pinned = false, bound = false;
    uint32_t lastLock = 0;        // R6: frame of the last lock of any level (free only after null_free_age quiet frames)
    std::vector<NSurf*> surfs; std::vector<NVol*> vols;
    using NObj::NObj;
};
struct NBuf : NObj {
    UINT bytes = 0; DWORD usage = 0, fvf = 0; D3DFORMAT fmt = D3DFMT_UNKNOWN; D3DPOOL pool = D3DPOOL_DEFAULT; uint8_t* mem = nullptr;
    uint32_t lockDepth = 0, lastLock = 0; bool freed = false, pinned = false, bound = false;   // R6 (see FreeBufCpu)
    uint8_t* trap = nullptr; uint64_t trapHash = 0; uint32_t trapFrame = 0;                    // [r4] null_free_trap (see TrapCheck)
    uintptr_t lockSite[4] = {};                                                                 // HEAPREUSE null_late_catch: exe callers of the last Lock
    uintptr_t madeBy[8] = {}; uint8_t madeN = 0; bool written = false, nlShown = false;            // [r4] never_locked: creator, write-Locked yet?
    uint32_t watchHash = 0; bool watchValid = false;                                           // [r4] watch_buf / watch_panel: content at the last Unlock
    using NObj::NObj;
};
// 09/12 (L + DX11, white panel B21/B22: static 96-byte GUI VBs drawn with ANOTHER buffer's bytes, e.g. a quad index list).
// Suspect: the game keeps the pointer of an old Lock of a static buffer and writes through it after Unlock. Real D3D9 keeps
// the managed system copy for the buffer's life, so that is harmless there; R6 freed the block, the heap handed the same
// 96 bytes to the next 96-byte buffer, and the late write landed in that buffer (sent under its id).
// [r4] null_free_trap=1 (hunt only): a freed buffer keeps its block (hash taken); the next lock / Release / MemReport checks
// the hash and logs a LATE WRITE. The block is not reused, so the corruption itself cannot happen in that mode.
// WP1012 (10/12, white box 44x44 on the score panel of bsm_08 phase 2): [r4] null_free_small_trap=N (default 0 = off, DX11 10/12): a static
// buffer smaller than N bytes that R6 would free is TRAPPED instead (block kept, hash taken), whatever null_free_trap and
// null_free_min_bytes say. The 96-byte GUI quads can then never hand their block to another buffer (no corruption possible),
// a write the game makes outside Lock/Unlock is logged (LATE WRITE + r4 id at the next lock), and the next lock ADOPTS the
// kept block (D3D9 keeps the managed copy for the buffer's life, so the game's late bytes are the buffer's real content)
// instead of a host read-back. Cost: the CPU copy of small buffers (R6 saved ~4 MB of 74 MB with them). 0 = old behaviour.
int g_smallTrap = 0;   // DX11 10/12: new flags default 0; arm C sets 4096 in the ini
volatile LONG g_lateWrites, g_trapChecks, g_trappedBuf, g_trapAdopted, g_trapAdoptedLate;
uint64_t Fnv(const uint8_t* p, size_t n) { uint64_t h = 1469598103934665603ull; for (size_t i = 0; i < n; ++i) { h ^= p[i]; h *= 1099511628211ull; } return h; }
bool TrapDirty(NBuf* b) { return b->trap && Fnv(b->trap, b->bytes) != b->trapHash; }
bool TrapCheck(NBuf* b, const char* where, bool release) {   // caller holds MemGuard (or the buffer is being deleted); true = late write seen
    if (!b->trap) return false;
    InterlockedIncrement(&g_trapChecks);
    const bool dirty = TrapDirty(b);
    if (dirty) {
        if (InterlockedIncrement(&g_lateWrites) <= 30) {
            char hx[3 * 32 + 1]; uint32_t k = 0;
            for (uint32_t i = 0; i < std::min<uint32_t>(b->bytes, 32); ++i) k += static_cast<uint32_t>(snprintf(hx + k, sizeof hx - k, i % 4 == 3 ? "%02X " : "%02X", b->trap[i]));
            hx[k] = 0;
            Log("r4null: LATE WRITE to a freed %s buffer %p (%u bytes, usage %08lX, freed at frame %u, found at %s, frame %ld): the game wrote through an old Lock pointer; bytes now %s",
                b->kind == K_VB ? "vertex" : "index", static_cast<void*>(b), b->bytes, b->usage, b->trapFrame, where, g_frame, hx);
        }
        b->trapHash = Fnv(b->trap, b->bytes);   // report each burst of writes once
    }
    if (release) FreeMem(b->trap);
    return dirty;
}
// L 10/12 (white panel, coordinator: prove the writer). Dumps 225000_f900 / MERGE3 23:11: the guicursor0T3 draw's 96-byte VB
// carried ANOTHER buffer's bytes (a whole-panel quad 1.333 x 0.267 -> the white box; a u16 quad index list). The R6 trap above
// covers blocks R6 frees; a block freed by the game's own Release goes straight back to the heap, so a write through an old
// Lock pointer after Release lands in the next owner the same way (the 09/12 bisect: "R6 off" was NOT clean).
// HEAPREUSE 11/12: the v2 ring ([r4] null_release_quarantine=N blocks, default off) is replaced by a HOLD that is on by
// default and bounded by TIME and BYTES (a ring of N blocks lasted 10 s at 420 small Releases/s in arm C1, but 1 s at 10x
// that): [r4] null_release_hold_frames (default 600; 0 = off), null_release_hold_kb (default 16384), null_release_hold_bytes
// (default 65536: buffers from this size on are freed at once, unless released while locked). Every 60 frames and when a
// block leaves the hold its hash is checked: a change = "LATE WRITE after Release". A held block is only reused after it left.
int g_holdFrames = 600, g_holdKb = 16384, g_holdMaxBytes = 65536;
volatile LONG g_relLate, g_relQuarIn, g_holdEarly;
struct RelQ { uint8_t* p; uint64_t h; uint32_t bytes, frame, usage; uint8_t kind; bool slab; };
std::vector<RelQ>* g_held; size_t g_heldHead; uint64_t g_heldBytes; SRWLOCK g_relLock = SRWLOCK_INIT;   // FIFO: [g_heldHead, size)
uint64_t HoldHash(const uint8_t* p, uint32_t n) {   // 8 bytes per step (FNV per byte cost ~1 ns/byte under the hold lock)
    uint64_t h = 1469598103934665603ull ^ n; uint32_t i = 0;
    for (; i + 8 <= n; i += 8) { uint64_t w; memcpy(&w, p + i, 8); h = (h ^ w) * 1099511628211ull; h ^= h >> 29; }
    for (; i < n; ++i) h = (h ^ p[i]) * 1099511628211ull;
    return h;
}
void RelCheck(RelQ& q, const char* where) {   // g_relLock held
    if (!q.p || HoldHash(q.p, q.bytes) == q.h) return;
    const bool caught = q.slab && g_pageInfo[SlabPage(q.p)].caught;   // null_late_catch already logged the writer
    if (InterlockedIncrement(&g_relLate) <= 30 && !caught) {
        char hx[3 * 32 + 1]; uint32_t k = 0;
        for (uint32_t i = 0; i < std::min<uint32_t>(q.bytes, 32); ++i) k += static_cast<uint32_t>(snprintf(hx + k, sizeof hx - k, i % 4 == 3 ? "%02X " : "%02X", q.p[i]));
        hx[k] = 0;
        Log("r4null: LATE WRITE after Release: %s buffer %p (%u bytes, usage %08X, released at frame %u, found at %s, frame %ld): the game wrote into a buffer it had released (held block, nobody else hit); bytes now %s",
            q.kind == K_VB ? "vertex" : "index", static_cast<void*>(q.p), q.bytes, q.usage, q.frame, where, g_frame, hx);
    }
    q.h = HoldHash(q.p, q.bytes);
}
void HoldExpire(bool all) {   // g_relLock held: blocks old enough (or over the byte cap) go back to their allocator
    const uint64_t cap = static_cast<uint64_t>(std::max(0, g_holdKb)) << 10;
    while (g_held && g_heldHead < g_held->size()) {
        RelQ& q = (*g_held)[g_heldHead];
        const bool old = static_cast<uint32_t>(g_frame) - q.frame >= static_cast<uint32_t>(std::max(0, g_holdFrames));
        if (!all && !old && g_heldBytes <= cap) break;
        if (!old && !all) InterlockedIncrement(&g_holdEarly);
        RelCheck(q, "hold exit");
        g_heldBytes -= std::max<uint32_t>(q.bytes, 16);
        FreeMem(q.p);
        ++g_heldHead;
    }
    if (g_held && g_heldHead > 4096 && g_heldHead * 2 > g_held->size()) {   // compaction, amortised O(1)
        g_held->erase(g_held->begin(), g_held->begin() + static_cast<ptrdiff_t>(g_heldHead)); g_heldHead = 0;
    }
}
void SlabHold(uint8_t* p, NBuf* b) {   // the page becomes read-only: the next write to it raises an AV that LateCatch logs
    const uint32_t pg = SlabPage(p);
    AcquireSRWLockExclusive(&g_slabLock);
    PageInfo& pi = g_pageInfo[pg];
    pi.bytes = b->bytes; pi.usage = b->usage; pi.relFrame = static_cast<uint32_t>(g_frame); pi.kind = static_cast<uint8_t>(b->kind);
    memcpy(pi.lockSite, b->lockSite, sizeof pi.lockSite); pi.caught = 0; pi.held = 1;
    DWORD old; VirtualProtect(g_slab + static_cast<size_t>(pg) * kPage, kPage, PAGE_READONLY, &old);
    ReleaseSRWLockExclusive(&g_slabLock);
}
bool RelQuarantine(NBuf* b, uint8_t*& blk) {   // true = the hold took the block (caller must not free it)
    if (!blk || g_holdFrames <= 0 || (b->bytes >= static_cast<UINT>(std::max(0, g_holdMaxBytes)) && !b->lockDepth)) return false;
    const bool slab = g_chunkTag[reinterpret_cast<uintptr_t>(blk) >> 16] == kTagSlab;
    RelQ q{ blk, HoldHash(blk, b->bytes), b->bytes, static_cast<uint32_t>(g_frame), static_cast<uint32_t>(b->usage), static_cast<uint8_t>(b->kind), slab };
    if (slab) SlabHold(blk, b);
    AcquireSRWLockExclusive(&g_relLock);
    if (!g_held) g_held = new std::vector<RelQ>;
    g_held->push_back(q); g_heldBytes += std::max<uint32_t>(b->bytes, 16);
    HoldExpire(false);
    ReleaseSRWLockExclusive(&g_relLock);
    InterlockedIncrement(&g_relQuarIn); blk = nullptr;
    return true;
}
void RelSweep() {   // every 60 frames: expiry + hash check of held blocks for an early report (at most 64 KB per call, rotating:
    if (!g_held) return;   // the render thread must not hash 16 MB in one frame; every block is checked again when it leaves anyway)
    static size_t pos;
    AcquireSRWLockExclusive(&g_relLock);
    HoldExpire(false);
    if (pos < g_heldHead || pos >= g_held->size()) pos = g_heldHead;
    for (uint32_t hashed = 0; pos < g_held->size() && hashed < (64u << 10); ++pos) { RelCheck((*g_held)[pos], "sweep"); hashed += (*g_held)[pos].bytes; }
    ReleaseSRWLockExclusive(&g_relLock);
}
// ---- null_late_catch: vectored handler for writes into held (read-only) slab pages
int g_catchMb = 0;
uintptr_t g_exeLo, g_exeHi;
struct CatchEv { uintptr_t eip, addr, stack[6]; uint32_t page, frame; PageInfo info; volatile LONG ready; };
constexpr LONG kCatchMax = 64;
CatchEv g_catch[kCatchMax]; volatile LONG g_catchN, g_catchLogged;
bool InExe(uintptr_t v) { return v >= g_exeLo && v < g_exeHi; }
bool AfterCall(uintptr_t v) {   // v looks like a return address: the bytes before it are a call (E8 rel32 / FF /2)
    const auto* c = reinterpret_cast<const uint8_t*>(v);
    if (c[-5] == 0xE8) return true;
    for (int k = 2; k <= 7; ++k) if (c[-k] == 0xFF && ((c[-k + 1] >> 3) & 7) == 2) return true;
    return false;
}
int ExeCallers(const uintptr_t* sp, int words, uintptr_t* out, int n) {   // first n exe return addresses on a stack (no frame pointers needed)
    const auto top = reinterpret_cast<uintptr_t>(reinterpret_cast<const NT_TIB*>(NtCurrentTeb())->StackBase);   // never read past this thread's stack
    const uintptr_t at = reinterpret_cast<uintptr_t>(sp);
    if (at >= top) return 0;
    words = static_cast<int>(std::min<uintptr_t>(static_cast<uintptr_t>(words), (top - at) / sizeof(uintptr_t)));
    int k = 0;
    for (int i = 0; i < words && k < n; ++i) { const uintptr_t v = sp[i]; if (InExe(v) && v - g_exeLo > 8 && AfterCall(v)) out[k++] = v; }
    return k;
}
LONG CALLBACK LateCatch(EXCEPTION_POINTERS* e) {
    const EXCEPTION_RECORD* r = e->ExceptionRecord;
    if (r->ExceptionCode != EXCEPTION_ACCESS_VIOLATION || r->NumberParameters < 2 || r->ExceptionInformation[0] != 1) return EXCEPTION_CONTINUE_SEARCH;
    const uintptr_t a = r->ExceptionInformation[1];
    if (!g_slab || a < reinterpret_cast<uintptr_t>(g_slab) || a >= reinterpret_cast<uintptr_t>(g_slab) + static_cast<size_t>(g_slabPages) * kPage) return EXCEPTION_CONTINUE_SEARCH;
    const uint32_t pg = SlabPage(reinterpret_cast<const uint8_t*>(a));
    PageInfo& pi = g_pageInfo[pg];
    if (!pi.held) return EXCEPTION_CONTINUE_SEARCH;   // not ours to explain
    if (InterlockedExchange(&pi.caught, 1) == 0) {
        const LONG k = InterlockedIncrement(&g_catchN) - 1;
        if (k < kCatchMax) {
            CatchEv& ev = g_catch[k];
            ev.eip = e->ContextRecord->Eip; ev.addr = a; ev.page = pg; ev.frame = static_cast<uint32_t>(g_frame); ev.info = pi;
            memset(ev.stack, 0, sizeof ev.stack);
            ExeCallers(reinterpret_cast<const uintptr_t*>(e->ContextRecord->Esp), 96, ev.stack, 6);
            InterlockedExchange(&ev.ready, 1);
        }
    }
    DWORD old; VirtualProtect(g_slab + static_cast<size_t>(pg) * kPage, kPage, PAGE_READWRITE, &old);   // the write lands in the held page
    return EXCEPTION_CONTINUE_EXECUTION;
}
void CatchInit() {
    if (g_catchMb <= 0 || g_slab) return;
    const size_t bytes = static_cast<size_t>(std::min(g_catchMb, 512)) << 20;
    auto* s = static_cast<uint8_t*>(VirtualAlloc(nullptr, bytes, MEM_RESERVE, PAGE_READWRITE));
    if (!s) { Log("r4null: null_late_catch: cannot reserve %d MB", g_catchMb); return; }
    g_pageInfo = new (std::nothrow) PageInfo[bytes / kPage]();
    g_slabFree = new (std::nothrow) std::vector<uint32_t>;
    if (!g_pageInfo || !g_slabFree) { VirtualFree(s, 0, MEM_RELEASE); return; }
    if (HMODULE exe = GetModuleHandleA(nullptr)) {
        auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(exe);
        g_exeLo = reinterpret_cast<uintptr_t>(exe);
        g_exeHi = g_exeLo + reinterpret_cast<const IMAGE_NT_HEADERS*>(reinterpret_cast<const uint8_t*>(exe) + dos->e_lfanew)->OptionalHeader.SizeOfImage;
    }
    for (size_t u = 0; u < bytes >> 16; ++u) g_chunkTag[(reinterpret_cast<uintptr_t>(s) >> 16) + u] = kTagSlab;
    g_slabPages = static_cast<uint32_t>(bytes / kPage);
    AddVectoredExceptionHandler(1, &LateCatch);
    g_slab = s;   // last: SlabAlloc / LateCatch use the slab only from here on
    Log("r4null: null_late_catch ON: buffers up to 4 KB get a page each from a %u MB slab; a write after Release is caught and logged (LATE WRITER caught)", static_cast<unsigned>(bytes >> 20));
}
void LogCaught() {   // FrameDone: write what LateCatch recorded (the handler itself does not log)
    const LONG caught = g_catchN, n = std::min(caught, kCatchMax);
    while (g_catchLogged < n && g_catch[g_catchLogged].ready) {
        const CatchEv& ev = g_catch[g_catchLogged++];
        char at[160], st[6 * 48 + 8] = "", ls[4 * 48 + 8] = ""; ModOff(ev.eip, at, sizeof at);
        for (uintptr_t s : ev.stack) if (s) { char m[48]; ModOff(s, m, sizeof m); strncat_s(st, m, _TRUNCATE); strncat_s(st, " ", _TRUNCATE); }
        for (uintptr_t s : ev.info.lockSite) if (s) { char m[48]; ModOff(s, m, sizeof m); strncat_s(ls, m, _TRUNCATE); strncat_s(ls, " ", _TRUNCATE); }
        Log("r4null: LATE WRITER caught: %s wrote into a released %s buffer (%u bytes, usage %08X) at offset %u, %u frames after its Release (frame %u); "
            "writer's exe callers: %s| the buffer's last Lock came from: %s",
            at, ev.info.kind == K_VB ? "vertex" : "index", ev.info.bytes, ev.info.usage, static_cast<unsigned>(ev.addr & (kPage - 1)),
            ev.frame - ev.info.relFrame, ev.frame, st[0] ? st : "? ", ls[0] ? ls : "?");
    }
}
struct NDecl : NObj { std::vector<D3DVERTEXELEMENT9> el; using NObj::NObj; };
struct NShader : NObj { std::vector<DWORD> code; using NObj::NObj; };
struct NQuery : NObj { D3DQUERYTYPE type = D3DQUERYTYPE_EVENT; using NObj::NObj; };
struct NSB : NObj { using NObj::NObj; };
struct NSc : NObj { using NObj::NObj; };

constexpr int kSamplers = 21;   // 0..15 PS, D3DDMAPSAMPLER, D3DVERTEXTEXTURESAMPLER0..3
int SamplerIndex(DWORD s) {
    if (s < 16) return static_cast<int>(s);
    if (s == D3DDMAPSAMPLER) return 16;
    if (s >= D3DVERTEXTEXTURESAMPLER0 && s <= D3DVERTEXTEXTURESAMPLER3) return 17 + static_cast<int>(s - D3DVERTEXTEXTURESAMPLER0);
    return -1;
}

struct NDev : NObj {
    IDirect3D9* d3d = nullptr; UINT adapter = 0; D3DDEVTYPE type = D3DDEVTYPE_HAL; HWND focus = nullptr; DWORD flags = 0;
    D3DPRESENT_PARAMETERS pp{};
    NSc* sc = nullptr; NSurf* bb = nullptr; NSurf* autoDS = nullptr;
    NSurf* rt[4] = {}; NSurf* ds = nullptr;
    NObj* tex[kSamplers] = {};
    DWORD rs[256] = {}; DWORD ss[kSamplers][14] = {}; DWORD tss[8][33] = {};
    std::map<DWORD, D3DMATRIX> xf;
    D3DVIEWPORT9 vp{}; RECT scissor{}; float clip[6][4] = {};
    D3DMATERIAL9 mat{}; std::map<DWORD, D3DLIGHT9> lights; std::map<DWORD, BOOL> lightOn;
    NBuf* vb[16] = {}; UINT vbOff[16] = {}, vbStride[16] = {}, freq[16] = {}; NBuf* ib = nullptr;
    NDecl* decl = nullptr; DWORD fvf = 0; NShader* vs = nullptr; NShader* ps = nullptr;
    float vsF[256][4] = {}, psF[256][4] = {}; int vsI[16][4] = {}, psI[16][4] = {}; BOOL vsB[16] = {}, psB[16] = {};
    D3DGAMMARAMP gamma{}; BOOL swvp = FALSE; float npatch = 0; D3DCLIPSTATUS9 clipStatus{};
    UINT palette = 0; bool cursorShown = false;
    using NObj::NObj;
};

// ------------------------------------------------------------------ reference counting
// pub = the COM count the game sees; priv = bindings held by the device (D3D9 keeps bound objects alive).
// A level surface / volume forwards both to its texture, the swap chain and the implicit surfaces to the device.
void Destroy(NObj* o);
NObj* Root(NObj* o) { while (o && o->owner) o = o->owner; return o; }
NObj* DevObj(NObj* o) { return reinterpret_cast<NObj*>(o->dev); }   // NDev derives only from NObj (offset 0)
// device references held by resources live in the device's priv count (Bind/Unbind never count the device)
void DevRefTake(NObj* o) { if (o->holdsDev && !o->devRef && o->dev) { o->devRef = true; InterlockedIncrement(&DevObj(o)->priv); } }
void DevRefDrop(NObj* d) { if (d && InterlockedDecrement(&d->priv) == 0 && d->pub == 0) Destroy(d); }
void HoldDev(NObj* o) { o->holdsDev = true; DevRefTake(o); }
template <class T> T* Held(T* o) { HoldDev(o); return o; }
ULONG AddRefPub(NObj* o) {
    o = Root(o);
    const LONG n = InterlockedIncrement(&o->pub);
    if (n == 1) DevRefTake(o);   // a bound object the game had released is handed out again (GetTexture...)
    return static_cast<ULONG>(n);
}
ULONG ReleasePub(NObj* o) {
    o = Root(o);
    const LONG n = InterlockedDecrement(&o->pub);
    if (n > 0) return static_cast<ULONG>(n);
    if (n < 0) { InterlockedIncrement(&o->pub); return 0; }   // over-release: ignore
    if (o->kind == K_DEV) {      // like D3D9: the device lives on while resources the game holds refer to it
        const LONG held = o->priv;
        if (held == 0) Destroy(o);
        return static_cast<ULONG>(std::max<LONG>(held, 0));
    }
    NObj* d = o->devRef ? DevObj(o) : nullptr; o->devRef = false;
    if (o->priv == 0) Destroy(o);
    DevRefDrop(d);               // may destroy the device: this was the last resource the game held
    return 0;
}
// The device's own implicit surfaces bound to it (back buffer as render target 0, auto depth) do not keep it alive.
void Bind(NObj* o) { if ((o = Root(o)) != nullptr && o->kind != K_DEV) InterlockedIncrement(&o->priv); }
void Unbind(NObj* o) {
    if ((o = Root(o)) == nullptr || o->kind == K_DEV) return;
    if (InterlockedDecrement(&o->priv) == 0 && o->pub == 0) Destroy(o);
}
template <class T> void SetBound(T*& slot, T* v) { if (slot == v) return; Bind(v); T* old = slot; slot = v; Unbind(old); }

void FreePriv(NObj* o) {
    if (!o->pdata) return;
    for (auto& kv : *o->pdata) if (kv.second.unk) kv.second.unk->lpVtbl->Release(kv.second.unk);
    delete o->pdata; o->pdata = nullptr;
}
void LiveRemove(NObj* o);
void FreeSurf(NSurf* s) {
    LiveRemove(s);   // also back buffer / auto depth: registered at creation, their owner (the device) is set afterwards
    if (s->dc) { SelectObject(s->dc, s->oldBmp); DeleteDC(s->dc); }
    if (s->bmp) DeleteObject(s->bmp);
    FreeMem(s->mem); FreePriv(s); delete s;
}
void ReleaseDeviceState(NDev* d);
// R6: registry of resource objects (textures, buffers, standalone surfaces) for the memory breakdown in MemReport
CRITICAL_SECTION g_liveCs; bool g_liveInit; std::vector<NObj*>* g_live;   // unordered: swap-remove by index kept in liveIx
std::unordered_map<NObj*, size_t>* g_liveIx;
void LiveAdd(NObj* o) {
    if (!g_liveInit) { InitializeCriticalSection(&g_liveCs); g_live = new std::vector<NObj*>; g_liveIx = new std::unordered_map<NObj*, size_t>; g_liveInit = true; }
    EnterCriticalSection(&g_liveCs); (*g_liveIx)[o] = g_live->size(); g_live->push_back(o); LeaveCriticalSection(&g_liveCs);
}
void LiveRemove(NObj* o) {
    if (!g_liveInit) return;
    EnterCriticalSection(&g_liveCs);
    auto it = g_liveIx->find(o);
    if (it != g_liveIx->end()) { const size_t i = it->second; NObj* last = g_live->back(); (*g_live)[i] = last; (*g_liveIx)[last] = i; g_live->pop_back(); g_liveIx->erase(o); }
    LeaveCriticalSection(&g_liveCs);
}
void TexTrapCheck(NTex* t, const char* where);   // [r4] null_free_tex_trap (defined with FreeTexCpu)
void Destroy(NObj* o) {
    if (o->kind == K_TEX || o->kind == K_CUBE || o->kind == K_VOLTEX || o->kind == K_VB || o->kind == K_IB || (o->kind == K_SURF && !o->owner)) LiveRemove(o);
    switch (o->kind) {
    case K_TEX: case K_CUBE: case K_VOLTEX: {
        auto* t = static_cast<NTex*>(o);
        TexTrapCheck(t, "release");
        for (NSurf* s : t->surfs) { if (s->trap) { FreeMem(s->trap); s->trap = nullptr; } FreeSurf(s); }
        for (NVol* v : t->vols) { if (v->trap) { FreeMem(v->trap); v->trap = nullptr; } FreeMem(v->mem); FreePriv(v); delete v; }
        FreePriv(t); delete t; break;
    }
    case K_SURF: FreeSurf(static_cast<NSurf*>(o)); break;
    case K_VB: case K_IB: {
        auto* b = static_cast<NBuf*>(o);
        if (b->trap) { TrapCheck(b, "release", false); if (!RelQuarantine(b, b->trap)) FreeMem(b->trap); }
        if (!RelQuarantine(b, b->mem)) FreeMem(b->mem);
        FreePriv(b); delete b; break;
    }
    case K_DECL: delete static_cast<NDecl*>(o); break;
    case K_VS: case K_PS: delete static_cast<NShader*>(o); break;
    case K_QUERY: delete static_cast<NQuery*>(o); break;
    case K_SB: delete static_cast<NSB*>(o); break;
    case K_SC: delete static_cast<NSc*>(o); break;
    case K_DEV: {
        auto* d = static_cast<NDev*>(o);
        ReleaseDeviceState(d);
        if (d->bb) FreeSurf(d->bb);
        if (d->autoDS) FreeSurf(d->autoDS);
        delete d->sc;
        if (d->d3d) d->d3d->lpVtbl->Release(d->d3d);
        g_texReportAll = true; MemReport();   // R6 numbers of the whole run (objects the game still holds are counted as held)
        Log("r4null: device destroyed");
        delete d; break;
    }
    default: delete o; break;
    }
}

// ------------------------------------------------------------------ common IUnknown / resource methods
NDev* DevOf(void* self) { return static_cast<NObj*>(self)->dev; }
template <class I> ULONG STDMETHODCALLTYPE M_AddRef(I* self) { return AddRefPub(reinterpret_cast<NObj*>(self)); }
template <class I> ULONG STDMETHODCALLTYPE M_Release(I* self) { return ReleasePub(reinterpret_cast<NObj*>(self)); }
template <class I> HRESULT STDMETHODCALLTYPE M_GetDevice(I* self, IDirect3DDevice9** out) {
    if (!out) return D3DERR_INVALIDCALL;
    NDev* d = DevOf(self); AddRefPub(d); *out = reinterpret_cast<IDirect3DDevice9*>(d); return D3D_OK;
}
template <class I> HRESULT STDMETHODCALLTYPE M_SetPrivateData(I* self, REFGUID g, const void* data, DWORD size, DWORD flags) {
    auto* o = reinterpret_cast<NObj*>(self);
    if (!o->pdata) o->pdata = new PrivMap();
    PrivItem& it = (*o->pdata)[g];
    if (it.unk) { it.unk->lpVtbl->Release(it.unk); it.unk = nullptr; }
    if (flags & D3DSPD_IUNKNOWN) {
        it.unk = static_cast<IUnknown*>(const_cast<void*>(data));
        if (it.unk) it.unk->lpVtbl->AddRef(it.unk);
        it.data.assign(reinterpret_cast<const uint8_t*>(&it.unk), reinterpret_cast<const uint8_t*>(&it.unk) + sizeof(void*));
    } else it.data.assign(static_cast<const uint8_t*>(data), static_cast<const uint8_t*>(data) + size);
    return D3D_OK;
}
template <class I> HRESULT STDMETHODCALLTYPE M_GetPrivateData(I* self, REFGUID g, void* data, DWORD* size) {
    auto* o = reinterpret_cast<NObj*>(self);
    if (!size) return D3DERR_INVALIDCALL;
    if (!o->pdata) return D3DERR_NOTFOUND;
    auto it = o->pdata->find(g);
    if (it == o->pdata->end()) return D3DERR_NOTFOUND;
    const DWORD n = static_cast<DWORD>(it->second.data.size());
    if (!data) { *size = n; return D3D_OK; }
    if (*size < n) { *size = n; return D3DERR_MOREDATA; }
    memcpy(data, it->second.data.data(), n); *size = n;
    if (it->second.unk) it->second.unk->lpVtbl->AddRef(it->second.unk);
    return D3D_OK;
}
template <class I> HRESULT STDMETHODCALLTYPE M_FreePrivateData(I* self, REFGUID g) {
    auto* o = reinterpret_cast<NObj*>(self);
    if (!o->pdata) return D3DERR_NOTFOUND;
    auto it = o->pdata->find(g);
    if (it == o->pdata->end()) return D3DERR_NOTFOUND;
    if (it->second.unk) it->second.unk->lpVtbl->Release(it->second.unk);
    o->pdata->erase(it);
    return D3D_OK;
}
template <class I> DWORD STDMETHODCALLTYPE M_SetPriority(I* self, DWORD p) { auto* o = reinterpret_cast<NObj*>(self); const DWORD old = o->priority; o->priority = p; return old; }
template <class I> DWORD STDMETHODCALLTYPE M_GetPriority(I* self) { return reinterpret_cast<NObj*>(self)->priority; }
template <class I> void STDMETHODCALLTYPE M_PreLoad(I*) {}

bool IsIID(REFIID a, const IID& b) { return memcmp(&a, &b, sizeof(IID)) == 0; }
HRESULT QI(NObj* o, REFIID r, void** out, std::initializer_list<const IID*> ids) {
    if (!out) return E_POINTER;
    if (IsIID(r, IID_IUnknown)) { AddRefPub(o); *out = o; return S_OK; }
    for (const IID* i : ids) if (IsIID(r, *i)) { AddRefPub(o); *out = o; return S_OK; }
    *out = nullptr; return E_NOINTERFACE;
}

// ------------------------------------------------------------------ surfaces
IDirect3DSurface9Vtbl vSurf; IDirect3DVolume9Vtbl vVol; IDirect3DTexture9Vtbl vTex; IDirect3DCubeTexture9Vtbl vCube;
IDirect3DVolumeTexture9Vtbl vVolTex; IDirect3DVertexBuffer9Vtbl vVB; IDirect3DIndexBuffer9Vtbl vIB; IDirect3DVertexDeclaration9Vtbl vDecl;
IDirect3DVertexShader9Vtbl vVS; IDirect3DPixelShader9Vtbl vPS; IDirect3DQuery9Vtbl vQuery; IDirect3DStateBlock9Vtbl vSB;
IDirect3DSwapChain9Vtbl vSC; IDirect3DDevice9Vtbl vDev;

NSurf* NewSurf(NDev* d, NObj* owner, uint32_t w, uint32_t h, D3DFORMAT f, DWORD usage, D3DPOOL pool, D3DMULTISAMPLE_TYPE ms, DWORD q) {
    auto* s = new NSurf(&vSurf, K_SURF, d);
    s->owner = owner;
    s->desc.Format = f; s->desc.Type = D3DRTYPE_SURFACE; s->desc.Usage = usage; s->desc.Pool = pool;
    s->desc.MultiSampleType = ms; s->desc.MultiSampleQuality = q; s->desc.Width = w; s->desc.Height = h;
    s->lay = LayoutOf(f, w, h, 1);
    if (!owner) LiveAdd(s);
    return s;
}
void TexLockedAfterFree(NObj* owner, uint32_t level, DWORD fl, bool partial);
void TexTouched(NObj* owner);
void TexTrapAdopt(NObj* owner);
HRESULT SurfLock(NSurf* s, D3DLOCKED_RECT* lr, const RECT* rc, DWORD fl = 0) {
    if (!lr) return D3DERR_INVALIDCALL;
    MemGuard g;
    if (s->owner) { if (!s->mem && s->trap) TexTrapAdopt(s->owner); if (!s->mem) TexLockedAfterFree(s->owner, s->level, fl, rc != nullptr); TexTouched(s->owner); }
    if (!s->mem && g_fence >= 2 && s->owner) s->mem = FenceAlloc(s->lay.bytes, K_TEX_TAG);
    if (!s->mem && !(s->mem = Alloc(s->lay.bytes))) return E_OUTOFMEMORY;
    const FmtInfo fi = Fmt(s->desc.Format);
    size_t off = 0;
    if (rc) off = static_cast<size_t>(rc->top / static_cast<LONG>(fi.bw)) * s->lay.pitch + static_cast<size_t>(rc->left / static_cast<LONG>(fi.bw)) * fi.bpb;
    lr->pBits = s->mem + off; lr->Pitch = static_cast<INT>(s->lay.pitch);
    s->locked = true;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Surf_QueryInterface(IDirect3DSurface9* self, REFIID r, void** out) {
    return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DResource9, &IID_IDirect3DSurface9});
}
D3DRESOURCETYPE STDMETHODCALLTYPE Surf_GetType(IDirect3DSurface9*) { return D3DRTYPE_SURFACE; }
HRESULT STDMETHODCALLTYPE Surf_GetContainer(IDirect3DSurface9* self, REFIID r, void** out) {
    auto* s = reinterpret_cast<NSurf*>(self);
    if (!out) return D3DERR_INVALIDCALL;
    NObj* c = s->owner ? s->owner : s->dev;            // level -> texture; standalone and implicit -> device
    if (c == s->dev && s->dev && (s == s->dev->bb)) c = s->dev->sc;   // back buffer -> swap chain
    if (!c) { *out = nullptr; return E_NOINTERFACE; }
    switch (c->kind) {
    case K_TEX: return QI(c, r, out, {&IID_IDirect3DResource9, &IID_IDirect3DBaseTexture9, &IID_IDirect3DTexture9});
    case K_CUBE: return QI(c, r, out, {&IID_IDirect3DResource9, &IID_IDirect3DBaseTexture9, &IID_IDirect3DCubeTexture9});
    case K_SC: return QI(c, r, out, {&IID_IDirect3DSwapChain9});
    default: return QI(c, r, out, {&IID_IDirect3DDevice9});
    }
}
HRESULT STDMETHODCALLTYPE Surf_GetDesc(IDirect3DSurface9* self, D3DSURFACE_DESC* d) {
    if (!d) return D3DERR_INVALIDCALL;
    *d = reinterpret_cast<NSurf*>(self)->desc; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Surf_LockRect(IDirect3DSurface9* self, D3DLOCKED_RECT* lr, const RECT* rc, DWORD fl) { return SurfLock(reinterpret_cast<NSurf*>(self), lr, rc, fl); }
HRESULT STDMETHODCALLTYPE Surf_UnlockRect(IDirect3DSurface9* self) { reinterpret_cast<NSurf*>(self)->locked = false; return D3D_OK; }
// GDI on a surface: a DIB section with the surface's pixels; ReleaseDC writes them back through LockRect/UnlockRect
// of the (hooked) vtable, so the recorder uploads the result.
HRESULT STDMETHODCALLTYPE Surf_GetDC(IDirect3DSurface9* self, HDC* out) {
    auto* s = reinterpret_cast<NSurf*>(self);
    static int n; if (n++ < 10) Log("r4null: GetDC on a %ux%u surface fmt %u", s->desc.Width, s->desc.Height, s->desc.Format);
    if (!out) return D3DERR_INVALIDCALL;
    const D3DFORMAT f = s->desc.Format;
    if (f != D3DFMT_X8R8G8B8 && f != D3DFMT_A8R8G8B8 && f != D3DFMT_R5G6B5 && f != D3DFMT_X1R5G5B5 && f != D3DFMT_R8G8B8) return D3DERR_INVALIDCALL;
    if (s->dc) return D3DERR_INVALIDCALL;
    struct { BITMAPINFOHEADER h; DWORD masks[3]; } bi{};
    bi.h.biSize = sizeof bi.h; bi.h.biWidth = static_cast<LONG>(s->desc.Width); bi.h.biHeight = -static_cast<LONG>(s->desc.Height); bi.h.biPlanes = 1;
    bi.h.biBitCount = static_cast<WORD>(Fmt(f).bpb * 8); bi.h.biCompression = BI_RGB;
    if (f == D3DFMT_R5G6B5) { bi.h.biCompression = BI_BITFIELDS; bi.masks[0] = 0xF800; bi.masks[1] = 0x07E0; bi.masks[2] = 0x001F; }
    s->bmp = CreateDIBSection(nullptr, reinterpret_cast<BITMAPINFO*>(&bi), DIB_RGB_COLORS, &s->dib, nullptr, 0);
    if (!s->bmp) return E_FAIL;
    s->dc = CreateCompatibleDC(nullptr); s->oldBmp = SelectObject(s->dc, s->bmp);
    D3DLOCKED_RECT lr{};
    if (SUCCEEDED(SurfLock(s, &lr, nullptr))) {
        const uint32_t row = ((s->desc.Width * bi.h.biBitCount + 31) / 32) * 4;
        for (uint32_t y = 0; y < s->desc.Height; ++y) memcpy(static_cast<uint8_t*>(s->dib) + static_cast<size_t>(y) * row, s->mem + static_cast<size_t>(y) * s->lay.pitch, std::min(row, s->lay.pitch));
        s->locked = false;
    }
    GdiFlush();
    *out = s->dc; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Surf_ReleaseDC(IDirect3DSurface9* self, HDC dc) {
    auto* s = reinterpret_cast<NSurf*>(self);
    if (!s->dc || dc != s->dc) return D3DERR_INVALIDCALL;
    GdiFlush();
    D3DLOCKED_RECT lr{};
    if (SUCCEEDED(self->lpVtbl->LockRect(self, &lr, nullptr, 0))) {     // through the hooks: the host gets the pixels
        const uint32_t bits = Fmt(s->desc.Format).bpb * 8, row = ((s->desc.Width * bits + 31) / 32) * 4;
        for (uint32_t y = 0; y < s->desc.Height; ++y) memcpy(static_cast<uint8_t*>(lr.pBits) + static_cast<size_t>(y) * lr.Pitch, static_cast<uint8_t*>(s->dib) + static_cast<size_t>(y) * row, std::min<uint32_t>(row, lr.Pitch));
        self->lpVtbl->UnlockRect(self);
    }
    SelectObject(s->dc, s->oldBmp); DeleteDC(s->dc); DeleteObject(s->bmp);
    s->dc = nullptr; s->bmp = nullptr; s->dib = nullptr; s->oldBmp = nullptr;
    return D3D_OK;
}

// ------------------------------------------------------------------ volumes (levels of volume textures)
HRESULT VolLock(NVol* v, D3DLOCKED_BOX* lb, const D3DBOX* bx, DWORD fl = 0) {
    if (!lb) return D3DERR_INVALIDCALL;
    MemGuard g;
    if (v->owner) { if (!v->mem && v->trap) TexTrapAdopt(v->owner); if (!v->mem) TexLockedAfterFree(v->owner, v->level, fl, bx != nullptr); TexTouched(v->owner); }
    if (!v->mem && g_fence >= 2) v->mem = FenceAlloc(v->lay.bytes, K_TEX_TAG);
    if (!v->mem && !(v->mem = Alloc(v->lay.bytes))) return E_OUTOFMEMORY;
    const FmtInfo fi = Fmt(v->desc.Format);
    size_t off = 0;
    if (bx) off = static_cast<size_t>(bx->Front) * v->lay.slice + static_cast<size_t>(bx->Top / fi.bw) * v->lay.pitch + static_cast<size_t>(bx->Left / fi.bw) * fi.bpb;
    lb->pBits = v->mem + off; lb->RowPitch = static_cast<INT>(v->lay.pitch); lb->SlicePitch = static_cast<INT>(v->lay.slice);
    v->locked = true;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Vol_QueryInterface(IDirect3DVolume9* self, REFIID r, void** out) { return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DVolume9}); }
HRESULT STDMETHODCALLTYPE Vol_GetContainer(IDirect3DVolume9* self, REFIID r, void** out) {
    auto* v = reinterpret_cast<NVol*>(self);
    if (!out) return D3DERR_INVALIDCALL;
    return QI(v->owner, r, out, {&IID_IDirect3DResource9, &IID_IDirect3DBaseTexture9, &IID_IDirect3DVolumeTexture9});
}
HRESULT STDMETHODCALLTYPE Vol_GetDesc(IDirect3DVolume9* self, D3DVOLUME_DESC* d) { if (!d) return D3DERR_INVALIDCALL; *d = reinterpret_cast<NVol*>(self)->desc; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Vol_LockBox(IDirect3DVolume9* self, D3DLOCKED_BOX* lb, const D3DBOX* bx, DWORD fl) { return VolLock(reinterpret_cast<NVol*>(self), lb, bx, fl); }
HRESULT STDMETHODCALLTYPE Vol_UnlockBox(IDirect3DVolume9* self) { reinterpret_cast<NVol*>(self)->locked = false; return D3D_OK; }

// ------------------------------------------------------------------ textures
template <class I> NTex* T(I* self) { return reinterpret_cast<NTex*>(self); }
template <class I> DWORD STDMETHODCALLTYPE Tex_SetLOD(I* self, DWORD lod) { NTex* t = T(self); const DWORD old = t->lod; t->lod = std::min<DWORD>(lod, t->levels ? t->levels - 1 : 0); return old; }
template <class I> DWORD STDMETHODCALLTYPE Tex_GetLOD(I* self) { return T(self)->lod; }
template <class I> DWORD STDMETHODCALLTYPE Tex_GetLevelCount(I* self) { return T(self)->levels; }
template <class I> HRESULT STDMETHODCALLTYPE Tex_SetAutoGenFilterType(I* self, D3DTEXTUREFILTERTYPE f) { T(self)->autoGen = f; return D3D_OK; }
template <class I> D3DTEXTUREFILTERTYPE STDMETHODCALLTYPE Tex_GetAutoGenFilterType(I* self) { return T(self)->autoGen; }
template <class I> void STDMETHODCALLTYPE Tex_GenerateMipSubLevels(I*) {}
D3DRESOURCETYPE STDMETHODCALLTYPE Tex_GetType(IDirect3DTexture9*) { return D3DRTYPE_TEXTURE; }
D3DRESOURCETYPE STDMETHODCALLTYPE Cube_GetType(IDirect3DCubeTexture9*) { return D3DRTYPE_CUBETEXTURE; }
D3DRESOURCETYPE STDMETHODCALLTYPE VolTex_GetType(IDirect3DVolumeTexture9*) { return D3DRTYPE_VOLUMETEXTURE; }
HRESULT STDMETHODCALLTYPE Tex_QueryInterface(IDirect3DTexture9* self, REFIID r, void** out) {
    return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DResource9, &IID_IDirect3DBaseTexture9, &IID_IDirect3DTexture9});
}
HRESULT STDMETHODCALLTYPE Cube_QueryInterface(IDirect3DCubeTexture9* self, REFIID r, void** out) {
    return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DResource9, &IID_IDirect3DBaseTexture9, &IID_IDirect3DCubeTexture9});
}
HRESULT STDMETHODCALLTYPE VolTex_QueryInterface(IDirect3DVolumeTexture9* self, REFIID r, void** out) {
    return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DResource9, &IID_IDirect3DBaseTexture9, &IID_IDirect3DVolumeTexture9});
}
NSurf* Level(NTex* t, UINT face, UINT lv) { return lv < t->levels && face < (t->kind == K_CUBE ? 6u : 1u) ? t->surfs[face * t->levels + lv] : nullptr; }
HRESULT STDMETHODCALLTYPE Tex_GetLevelDesc(IDirect3DTexture9* self, UINT lv, D3DSURFACE_DESC* d) { NSurf* s = Level(T(self), 0, lv); if (!s || !d) return D3DERR_INVALIDCALL; *d = s->desc; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Tex_GetSurfaceLevel(IDirect3DTexture9* self, UINT lv, IDirect3DSurface9** out) {
    NSurf* s = Level(T(self), 0, lv); if (!s || !out) return D3DERR_INVALIDCALL;
    AddRefPub(s); *out = reinterpret_cast<IDirect3DSurface9*>(s); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Tex_LockRect(IDirect3DTexture9* self, UINT lv, D3DLOCKED_RECT* lr, const RECT* rc, DWORD fl) { NSurf* s = Level(T(self), 0, lv); return s ? SurfLock(s, lr, rc, fl) : D3DERR_INVALIDCALL; }
HRESULT STDMETHODCALLTYPE Tex_UnlockRect(IDirect3DTexture9* self, UINT lv) { NSurf* s = Level(T(self), 0, lv); if (!s) return D3DERR_INVALIDCALL; s->locked = false; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Tex_AddDirtyRect(IDirect3DTexture9*, const RECT*) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Cube_GetLevelDesc(IDirect3DCubeTexture9* self, UINT lv, D3DSURFACE_DESC* d) { NSurf* s = Level(T(self), 0, lv); if (!s || !d) return D3DERR_INVALIDCALL; *d = s->desc; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Cube_GetCubeMapSurface(IDirect3DCubeTexture9* self, D3DCUBEMAP_FACES f, UINT lv, IDirect3DSurface9** out) {
    NSurf* s = Level(T(self), static_cast<UINT>(f), lv); if (!s || !out) return D3DERR_INVALIDCALL;
    AddRefPub(s); *out = reinterpret_cast<IDirect3DSurface9*>(s); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Cube_LockRect(IDirect3DCubeTexture9* self, D3DCUBEMAP_FACES f, UINT lv, D3DLOCKED_RECT* lr, const RECT* rc, DWORD fl) {
    NSurf* s = Level(T(self), static_cast<UINT>(f), lv); return s ? SurfLock(s, lr, rc, fl) : D3DERR_INVALIDCALL;
}
HRESULT STDMETHODCALLTYPE Cube_UnlockRect(IDirect3DCubeTexture9* self, D3DCUBEMAP_FACES f, UINT lv) {
    NSurf* s = Level(T(self), static_cast<UINT>(f), lv); if (!s) return D3DERR_INVALIDCALL; s->locked = false; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Cube_AddDirtyRect(IDirect3DCubeTexture9*, D3DCUBEMAP_FACES, const RECT*) { return D3D_OK; }
NVol* VLevel(NTex* t, UINT lv) { return lv < t->vols.size() ? t->vols[lv] : nullptr; }
HRESULT STDMETHODCALLTYPE VolTex_GetLevelDesc(IDirect3DVolumeTexture9* self, UINT lv, D3DVOLUME_DESC* d) { NVol* v = VLevel(T(self), lv); if (!v || !d) return D3DERR_INVALIDCALL; *d = v->desc; return D3D_OK; }
HRESULT STDMETHODCALLTYPE VolTex_GetVolumeLevel(IDirect3DVolumeTexture9* self, UINT lv, IDirect3DVolume9** out) {
    NVol* v = VLevel(T(self), lv); if (!v || !out) return D3DERR_INVALIDCALL;
    AddRefPub(v); *out = reinterpret_cast<IDirect3DVolume9*>(v); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE VolTex_LockBox(IDirect3DVolumeTexture9* self, UINT lv, D3DLOCKED_BOX* lb, const D3DBOX* bx, DWORD fl) { NVol* v = VLevel(T(self), lv); return v ? VolLock(v, lb, bx, fl) : D3DERR_INVALIDCALL; }
HRESULT STDMETHODCALLTYPE VolTex_UnlockBox(IDirect3DVolumeTexture9* self, UINT lv) { NVol* v = VLevel(T(self), lv); if (!v) return D3DERR_INVALIDCALL; v->locked = false; return D3D_OK; }
HRESULT STDMETHODCALLTYPE VolTex_AddDirtyBox(IDirect3DVolumeTexture9*, const D3DBOX*) { return D3D_OK; }

uint32_t LevelCount(uint32_t w, uint32_t h, uint32_t d, uint32_t levels, DWORD usage) {
    uint32_t full = 1; for (uint32_t m = std::max({w, h, d}); m > 1; m >>= 1) ++full;
    if (usage & D3DUSAGE_AUTOGENMIPMAP) return levels == 1 ? 1 : full;    // D3D9: GetLevelCount of an autogen texture is the whole chain
    return levels == 0 ? full : std::min(levels, full);
}
NTex* NewTexture(NDev* d, Kind k, uint32_t w, uint32_t h, uint32_t dp, uint32_t levels, DWORD usage, D3DFORMAT f, D3DPOOL pool) {
    const void* vt = k == K_TEX ? static_cast<const void*>(&vTex) : k == K_CUBE ? static_cast<const void*>(&vCube) : static_cast<const void*>(&vVolTex);
    auto* t = new NTex(vt, k, d); HoldDev(t);
    t->w = w; t->h = h; t->d = dp; t->usage = usage; t->fmt = f; t->pool = pool;
    LiveAdd(t);
    t->levels = LevelCount(w, h, k == K_VOLTEX ? dp : 1, levels, usage);
    const DWORD su = usage & (D3DUSAGE_RENDERTARGET | D3DUSAGE_DEPTHSTENCIL | D3DUSAGE_DYNAMIC);
    if (k == K_VOLTEX) {
        for (uint32_t lv = 0; lv < t->levels; ++lv) {
            auto* v = new NVol(&vVol, K_VOL, d); v->owner = t; v->level = lv;
            v->desc.Format = f; v->desc.Type = D3DRTYPE_VOLUME; v->desc.Usage = su; v->desc.Pool = pool;
            v->desc.Width = std::max(1u, w >> lv); v->desc.Height = std::max(1u, h >> lv); v->desc.Depth = std::max(1u, dp >> lv);
            v->lay = LayoutOf(f, v->desc.Width, v->desc.Height, v->desc.Depth);
            t->vols.push_back(v);
        }
    } else {
        const uint32_t faces = k == K_CUBE ? 6 : 1;
        for (uint32_t fc = 0; fc < faces; ++fc)
            for (uint32_t lv = 0; lv < t->levels; ++lv) {
                NSurf* s = NewSurf(d, t, std::max(1u, w >> lv), std::max(1u, h >> lv), f, su, pool, D3DMULTISAMPLE_NONE, 0);
                s->level = lv; s->face = fc;
                t->surfs.push_back(s);
            }
    }
    return t;
}

// ------------------------------------------------------------------ buffers
// ---- [r4] watch_buf=<r4 id> / watch_panel=1 (DX11 12/12, diagnosis, default 0): USN21 s11 on main showed a full-screen white
// quad: draw guicursor0T3 with the STATIC 96-byte VB 15379 holding a textured 4:3 panel quad (x 0..1.333, UV 0..0.482 /
// 0.505..0.754, colour FFFFFFFF) - the 09/12 white-panel family. These lines name who puts those bytes there:
//   watch_buf=N:    every Lock (offset, size, flags, the 6 nearest code addresses on the stack: lifted DLL code and exe callers)
//                   and Unlock (first 48 bytes) of the buffer with r4 id N, plus "CHANGED OUTSIDE LOCK" when the content at a
//                   Lock differs from the last Unlock (a write through an old pointer).
//   watch_panel=1:  any vertex buffer <= 256 bytes whose Unlock leaves a 24-byte-stride quad with x = 4/3 at vertex 1 (the
//                   panel width in GUI units) and colour FFFFFFFF: logs the buffer id + the Lock's code addresses.
// At most [r4] watch_lines (default 400) lines. Reads only the buffer's own CPU copy; the stack walk is the crash logger's
// checked one.
int g_watchBuf = 0, g_watchPanel = 0, g_watchMax = 400; volatile LONG g_watchLines;
int WalkStack(const uintptr_t* sp, uintptr_t* out, int maxFrames);
void ModOff(uintptr_t a, char* out, size_t n);
uint32_t WatchHash(const uint8_t* p, uint32_t n) { uint32_t h = 2166136261u; for (uint32_t i = 0; i < n; ++i) h = (h ^ p[i]) * 16777619u; return h; }
void WatchSites(const void* retAddrSlot, char* out, size_t cap) {
    uintptr_t fr[10]; const int nf = WalkStack(static_cast<const uintptr_t*>(retAddrSlot), fr, 10);
    size_t len = 0; out[0] = 0;
    for (int i = 0; i < nf && len + 2 < cap; ++i) { char m[160]; ModOff(fr[i], m, sizeof m); const int k = snprintf(out + len, cap - len, " %s", m); if (k > 0) len += static_cast<size_t>(k); }
}
bool WatchPanelQuad(const NBuf* b) {
    if (!b->mem || b->kind != K_VB || b->bytes < 96 || b->bytes > 256) return false;
    float x1; uint32_t c0; memcpy(&x1, b->mem + 24, 4); memcpy(&c0, b->mem + 12, 4);
    return c0 == 0xFFFFFFFFu && x1 > 1.3330f && x1 < 1.3337f;
}
template <class I> NBuf* B(I* self) { return reinterpret_cast<NBuf*>(self); }
bool BufLockedAfterFree(NBuf* b, UINT off, UINT n, DWORD fl);
void BufRestored(NBuf* b, UINT off, UINT n, DWORD fl, bool ok);
// ---- [r4] never_locked=N (DX11 12/12, coordinator's question on the USN21 white box; default 0 = off): does the game really draw
// a vertex buffer it never writes, or does one of our layers lose the write? Logs (at most N buffers) a VB bound as a stream
// before any Lock without D3DLOCK_READONLY: r4 id, size, the code addresses of its creation, and a second line if the first write
// Lock comes later. Join by id with the host's "UNWRITTEN VB" lines of the same run (the host sees the draw; [r4] skip_d3d9 keeps
// draws from this device). This log is at the bind, so (L's review):
//   in both, no "first write Lock" line before the host's draw: the game never wrote it (the host's zero fill is right);
//   in both, WITH that line before the draw: the write was lost or came late = our bug (compare order, the frame counters may differ);
//   only in the host: it was locked before the bind and the upload got lost = our bug. Needs N large enough (2000) that the
//   "line limit" line never shows.
int g_neverLocked = 0; volatile LONG g_neverShown;
void NeverLockedBound(NBuf* b, UINT stream, UINT off, UINT stride) {
    if (b->written || b->nlShown) return;
    const LONG k = InterlockedIncrement(&g_neverShown);
    if (k > g_neverLocked) { if (k == g_neverLocked + 1) Log("r4null: NEVER LOCKED: line limit %d reached, later buffers are not listed", g_neverLocked); return; }
    b->nlShown = true;
    char st[900]; size_t len = 0; st[0] = 0;
    for (int i = 0; i < b->madeN && len + 2 < sizeof st; ++i) { char m[100]; ModOff(b->madeBy[i], m, sizeof m); const int w = snprintf(st + len, sizeof st - len, " %s", m); if (w > 0) len += static_cast<size_t>(w); }
    Log("r4null: NEVER LOCKED VB %u (%u bytes, usage %08lX, pool %d) bound: stream %u off %u stride %u frame %ld; created by:%s",
        ultra::r4shadow::BufId(b), b->bytes, b->usage, static_cast<int>(b->pool), stream, off, stride, g_frame, st);
}
HRESULT BufLock(NBuf* b, UINT off, UINT n, void** pp, DWORD fl) {
    if (!pp) return D3DERR_INVALIDCALL;
    if (g_neverLocked && !(fl & D3DLOCK_READONLY) && !b->written) {
        b->written = true;
        if (b->nlShown) Log("r4null: NEVER LOCKED VB %u: first write Lock now, %u+%u flags %08lX frame %ld", ultra::r4shadow::BufId(b), off, n, fl, g_frame);
    }
    bool restore = false, late = false;
    {
        MemGuard g;
        if (b->trap) {   // WP1012: adopt the kept block (= what the host has + any write made outside Lock), no read-back
            late = TrapCheck(b, "lock", false);
            if (!b->mem) { b->mem = b->trap; b->trap = nullptr; } else FreeMem(b->trap);
            b->freed = false; b->pinned = true;
            InterlockedIncrement(&g_trapAdopted); if (late) InterlockedIncrement(&g_trapAdoptedLate);
        }
        if (b->freed) restore = BufLockedAfterFree(b, off, n, fl);
        if (!b->mem && g_fence) b->mem = FenceAlloc(b->bytes, b->kind == K_VB ? K_VB_TAG : K_IB_TAG);
        if (!b->mem && !(b->mem = Alloc(b->bytes, g_slab != nullptr))) return E_OUTOFMEMORY;
        if (g_fence && g_chunkTag[reinterpret_cast<uintptr_t>(b->mem) >> 16] == kTagFence) {
            uintptr_t site[4] = {};
            ExeCallers(reinterpret_cast<const uintptr_t*>(_AddressOfReturnAddress()), 128, site, 4);
            FenceSite(b->mem, site);
        }
        if (n && (off > b->bytes || n > b->bytes - off)) {   // 11/12: D3D9 never hands out a range past the buffer
            static volatile LONG shown;
            if (InterlockedIncrement(&shown) <= 30) Log("r4null: LOCK OUT OF RANGE: %s buffer %p (%u bytes) lock %u+%u flags %08lX frame %ld",
                                                         b->kind == K_VB ? "vertex" : "index", static_cast<void*>(b), b->bytes, off, n, fl, g_frame);
        }
        if (g_slab && g_chunkTag[reinterpret_cast<uintptr_t>(b->mem) >> 16] == kTagSlab) {   // null_late_catch: who locks this buffer
            uintptr_t site[4] = {};
            if (ExeCallers(reinterpret_cast<const uintptr_t*>(_AddressOfReturnAddress()), 128, site, 4)) memcpy(b->lockSite, site, sizeof site);
        }
        ++b->lockDepth; b->lastLock = static_cast<uint32_t>(g_frame);   // locked: the sweep leaves it alone from here on
        *pp = b->mem + std::min(off, b->bytes);
    }
    if (g_watchBuf && InterlockedCompareExchange(&g_watchLines, 0, 0) < g_watchMax && static_cast<int>(ultra::r4shadow::BufId(b)) == g_watchBuf) {   // outside MemGuard
        char st[1700]; WatchSites(_AddressOfReturnAddress(), st, sizeof st);
        const uint32_t h = b->mem ? WatchHash(b->mem, b->bytes) : 0;
        InterlockedIncrement(&g_watchLines);
        Log("r4null: WATCH buf %d lock %u+%u flags %08lX frame %ld%s; code:%s", g_watchBuf, off, n, fl, g_frame,
            b->watchValid && h != b->watchHash ? " - CHANGED OUTSIDE LOCK since the last Unlock" : "", st);
    }
    // R6: fetch the old contents from the host OUTSIDE the memory lock (the read-back takes the recorder's lock, and the
    // recorder may call into this device while holding it). The game only uses the pointer after this call returns.
    if (restore) BufRestored(b, off, n, fl, ultra::r4shadow::ReadBackBuffer(b, 0, b->bytes, b->mem));
    if (late) {   // outside MemGuard (BufId takes the recorder lock)
        static volatile LONG shown;
        if (InterlockedIncrement(&shown) <= 30)
            Log("r4null: WP1012 late write kept: buffer r4 id %u (%p, %u bytes, usage %08lX) was written outside Lock/Unlock while R6 held it; lock %u+%u flags %08lX frame %ld adopts those bytes",
                ultra::r4shadow::BufId(b), static_cast<void*>(b), b->bytes, b->usage, off, n, fl, g_frame);
    }
    return D3D_OK;
}
HRESULT BufUnlock(NBuf* b) {
    { MemGuard g; if (b->lockDepth) --b->lockDepth; }
    if ((g_watchBuf || g_watchPanel) && InterlockedCompareExchange(&g_watchLines, 0, 0) < g_watchMax && b->mem) {   // DX11 12/12 diagnosis (outside MemGuard)
        const bool panel = g_watchPanel && WatchPanelQuad(b);
        const int id = panel || g_watchBuf ? static_cast<int>(ultra::r4shadow::BufId(b)) : 0;   // BufId takes the recorder lock: only when needed
        const bool mine = g_watchBuf && id == g_watchBuf;
        if (panel || mine) {
            char hex[160]; size_t len = 0; for (uint32_t i = 0; i < std::min<uint32_t>(48, b->bytes) && len + 4 < sizeof hex; i += 4) {
                uint32_t v; memcpy(&v, b->mem + i, 4); len += static_cast<size_t>(snprintf(hex + len, sizeof hex - len, " %08X", v)); }
            char st[1700]; WatchSites(_AddressOfReturnAddress(), st, sizeof st);
            InterlockedIncrement(&g_watchLines);
            Log("r4null: WATCH %s buf %d (%u bytes, usage %08lX) unlock frame %ld:%s; code:%s", panel ? "PANEL QUAD in" : "", id, b->bytes, b->usage, g_frame, hex, st);
        }
        if (mine) { b->watchHash = WatchHash(b->mem, b->bytes); b->watchValid = true; }
    }
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE VB_QueryInterface(IDirect3DVertexBuffer9* self, REFIID r, void** out) { return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DResource9, &IID_IDirect3DVertexBuffer9}); }
D3DRESOURCETYPE STDMETHODCALLTYPE VB_GetType(IDirect3DVertexBuffer9*) { return D3DRTYPE_VERTEXBUFFER; }
HRESULT STDMETHODCALLTYPE VB_Lock(IDirect3DVertexBuffer9* self, UINT off, UINT n, void** pp, DWORD fl) { return BufLock(B(self), off, n, pp, fl); }
HRESULT STDMETHODCALLTYPE VB_Unlock(IDirect3DVertexBuffer9* self) { return BufUnlock(B(self)); }
HRESULT STDMETHODCALLTYPE VB_GetDesc(IDirect3DVertexBuffer9* self, D3DVERTEXBUFFER_DESC* d) {
    if (!d) return D3DERR_INVALIDCALL;
    NBuf* b = B(self); d->Format = D3DFMT_VERTEXDATA; d->Type = D3DRTYPE_VERTEXBUFFER; d->Usage = b->usage; d->Pool = b->pool; d->Size = b->bytes; d->FVF = b->fvf;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE IB_QueryInterface(IDirect3DIndexBuffer9* self, REFIID r, void** out) { return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DResource9, &IID_IDirect3DIndexBuffer9}); }
D3DRESOURCETYPE STDMETHODCALLTYPE IB_GetType(IDirect3DIndexBuffer9*) { return D3DRTYPE_INDEXBUFFER; }
HRESULT STDMETHODCALLTYPE IB_Lock(IDirect3DIndexBuffer9* self, UINT off, UINT n, void** pp, DWORD fl) { return BufLock(B(self), off, n, pp, fl); }
HRESULT STDMETHODCALLTYPE IB_Unlock(IDirect3DIndexBuffer9* self) { return BufUnlock(B(self)); }
HRESULT STDMETHODCALLTYPE IB_GetDesc(IDirect3DIndexBuffer9* self, D3DINDEXBUFFER_DESC* d) {
    if (!d) return D3DERR_INVALIDCALL;
    NBuf* b = B(self); d->Format = b->fmt; d->Type = D3DRTYPE_INDEXBUFFER; d->Usage = b->usage; d->Pool = b->pool; d->Size = b->bytes;
    return D3D_OK;
}

// ------------------------------------------------------------------ declarations, shaders, queries, state blocks, swap chain
HRESULT STDMETHODCALLTYPE Decl_QueryInterface(IDirect3DVertexDeclaration9* self, REFIID r, void** out) { return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DVertexDeclaration9}); }
HRESULT STDMETHODCALLTYPE Decl_GetDeclaration(IDirect3DVertexDeclaration9* self, D3DVERTEXELEMENT9* e, UINT* n) {
    auto* d = reinterpret_cast<NDecl*>(self);
    if (!n) return D3DERR_INVALIDCALL;
    const UINT cnt = static_cast<UINT>(d->el.size());
    if (e) memcpy(e, d->el.data(), cnt * sizeof(D3DVERTEXELEMENT9));
    *n = cnt; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE VS_QueryInterface(IDirect3DVertexShader9* self, REFIID r, void** out) { return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DVertexShader9}); }
HRESULT STDMETHODCALLTYPE PS_QueryInterface(IDirect3DPixelShader9* self, REFIID r, void** out) { return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DPixelShader9}); }
template <class I> HRESULT STDMETHODCALLTYPE Sh_GetFunction(I* self, void* data, UINT* size) {
    auto* s = reinterpret_cast<NShader*>(self);
    if (!size) return D3DERR_INVALIDCALL;
    const UINT n = static_cast<UINT>(s->code.size() * 4);
    if (!data) { *size = n; return D3D_OK; }
    if (*size < n) return D3DERR_INVALIDCALL;
    memcpy(data, s->code.data(), n); *size = n; return D3D_OK;
}
uint32_t g_queryLog;
HRESULT STDMETHODCALLTYPE Q_QueryInterface(IDirect3DQuery9* self, REFIID r, void** out) { return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DQuery9}); }
D3DQUERYTYPE STDMETHODCALLTYPE Q_GetType(IDirect3DQuery9* self) { return reinterpret_cast<NQuery*>(self)->type; }
DWORD QuerySize(D3DQUERYTYPE t) {
    switch (t) {
    case D3DQUERYTYPE_EVENT: return sizeof(BOOL);
    case D3DQUERYTYPE_OCCLUSION: return sizeof(DWORD);
    case D3DQUERYTYPE_TIMESTAMP: return sizeof(UINT64);
    case D3DQUERYTYPE_TIMESTAMPDISJOINT: return sizeof(BOOL);
    case D3DQUERYTYPE_TIMESTAMPFREQ: return sizeof(UINT64);
    case D3DQUERYTYPE_VCACHE: return sizeof(D3DDEVINFO_VCACHE);
    default: return 0;
    }
}
DWORD STDMETHODCALLTYPE Q_GetDataSize(IDirect3DQuery9* self) { return QuerySize(reinterpret_cast<NQuery*>(self)->type); }
HRESULT STDMETHODCALLTYPE Q_Issue(IDirect3DQuery9*, DWORD) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Q_GetData(IDirect3DQuery9* self, void* data, DWORD size, DWORD) {
    auto* q = reinterpret_cast<NQuery*>(self);
    if (g_queryLog < 10) { ++g_queryLog; Log("r4null: query type %d GetData: answered without GPU data", q->type); }
    if (!data || !size) return S_OK;
    memset(data, 0, size);
    switch (q->type) {
    case D3DQUERYTYPE_EVENT: if (size >= sizeof(BOOL)) *static_cast<BOOL*>(data) = TRUE; break;
    case D3DQUERYTYPE_OCCLUSION: if (size >= sizeof(DWORD)) *static_cast<DWORD*>(data) = 1000; break;   // "visible"
    case D3DQUERYTYPE_TIMESTAMP: if (size >= 8) { LARGE_INTEGER c; QueryPerformanceCounter(&c); *static_cast<UINT64*>(data) = static_cast<UINT64>(c.QuadPart); } break;
    case D3DQUERYTYPE_TIMESTAMPFREQ: if (size >= 8) { LARGE_INTEGER f; QueryPerformanceFrequency(&f); *static_cast<UINT64*>(data) = static_cast<UINT64>(f.QuadPart); } break;
    default: break;
    }
    return S_OK;
}
HRESULT STDMETHODCALLTYPE SB_QueryInterface(IDirect3DStateBlock9* self, REFIID r, void** out) { return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DStateBlock9}); }
HRESULT STDMETHODCALLTYPE SB_Capture(IDirect3DStateBlock9*) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE SB_Apply(IDirect3DStateBlock9*) { static int n; if (n++ < 5) Log("r4null: StateBlock::Apply ignored (not emulated)"); return D3D_OK; }

HRESULT STDMETHODCALLTYPE SC_QueryInterface(IDirect3DSwapChain9* self, REFIID r, void** out) { return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DSwapChain9}); }
void FrameDone();
HRESULT STDMETHODCALLTYPE SC_Present(IDirect3DSwapChain9*, const RECT*, const RECT*, HWND, const RGNDATA*, DWORD) { FrameDone(); return D3D_OK; }
HRESULT STDMETHODCALLTYPE SC_GetFrontBufferData(IDirect3DSwapChain9*, IDirect3DSurface9*) { Log("r4null: GetFrontBufferData: no data"); return D3D_OK; }
HRESULT STDMETHODCALLTYPE SC_GetBackBuffer(IDirect3DSwapChain9* self, UINT, D3DBACKBUFFER_TYPE, IDirect3DSurface9** out) {
    if (!out) return D3DERR_INVALIDCALL;
    NDev* d = DevOf(self); AddRefPub(d->bb); *out = reinterpret_cast<IDirect3DSurface9*>(d->bb); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE SC_GetRasterStatus(IDirect3DSwapChain9*, D3DRASTER_STATUS* r) { if (!r) return D3DERR_INVALIDCALL; r->InVBlank = FALSE; r->ScanLine = 0; return D3D_OK; }
HRESULT DisplayMode(NDev* d, D3DDISPLAYMODE* m) {
    if (!m) return D3DERR_INVALIDCALL;
    if (d->pp.Windowed) return d->d3d->lpVtbl->GetAdapterDisplayMode(d->d3d, d->adapter, m);
    m->Width = d->pp.BackBufferWidth; m->Height = d->pp.BackBufferHeight;
    m->RefreshRate = d->pp.FullScreen_RefreshRateInHz ? d->pp.FullScreen_RefreshRateInHz : 60;
    m->Format = d->pp.BackBufferFormat == D3DFMT_A8R8G8B8 ? D3DFMT_X8R8G8B8 : d->pp.BackBufferFormat;
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE SC_GetDisplayMode(IDirect3DSwapChain9* self, D3DDISPLAYMODE* m) { return DisplayMode(DevOf(self), m); }
HRESULT STDMETHODCALLTYPE SC_GetPresentParameters(IDirect3DSwapChain9* self, D3DPRESENT_PARAMETERS* p) { if (!p) return D3DERR_INVALIDCALL; *p = DevOf(self)->pp; return D3D_OK; }

// ------------------------------------------------------------------ device: state defaults (D3D9 documentation)
float F(DWORD v) { float f; memcpy(&f, &v, 4); return f; }
DWORD FD(float f) { DWORD v; memcpy(&v, &f, 4); return v; }
void DefaultState(NDev* d) {
    DWORD* r = d->rs;
    memset(r, 0, sizeof d->rs);
    r[D3DRS_ZENABLE] = d->pp.EnableAutoDepthStencil ? D3DZB_TRUE : D3DZB_FALSE;
    r[D3DRS_FILLMODE] = D3DFILL_SOLID; r[D3DRS_SHADEMODE] = D3DSHADE_GOURAUD; r[D3DRS_ZWRITEENABLE] = TRUE; r[D3DRS_LASTPIXEL] = TRUE;
    r[D3DRS_SRCBLEND] = D3DBLEND_ONE; r[D3DRS_DESTBLEND] = D3DBLEND_ZERO; r[D3DRS_CULLMODE] = D3DCULL_CCW; r[D3DRS_ZFUNC] = D3DCMP_LESSEQUAL;
    r[D3DRS_ALPHAFUNC] = D3DCMP_ALWAYS; r[D3DRS_FOGEND] = FD(1.0f); r[D3DRS_FOGDENSITY] = FD(1.0f);
    r[D3DRS_STENCILFAIL] = D3DSTENCILOP_KEEP; r[D3DRS_STENCILZFAIL] = D3DSTENCILOP_KEEP; r[D3DRS_STENCILPASS] = D3DSTENCILOP_KEEP;
    r[D3DRS_STENCILFUNC] = D3DCMP_ALWAYS; r[D3DRS_STENCILMASK] = 0xFFFFFFFF; r[D3DRS_STENCILWRITEMASK] = 0xFFFFFFFF; r[D3DRS_TEXTUREFACTOR] = 0xFFFFFFFF;
    r[D3DRS_CLIPPING] = TRUE; r[D3DRS_LIGHTING] = TRUE; r[D3DRS_COLORVERTEX] = TRUE; r[D3DRS_LOCALVIEWER] = TRUE;
    r[D3DRS_DIFFUSEMATERIALSOURCE] = D3DMCS_COLOR1; r[D3DRS_SPECULARMATERIALSOURCE] = D3DMCS_COLOR2;
    r[D3DRS_POINTSIZE] = FD(1.0f); r[D3DRS_POINTSIZE_MIN] = FD(1.0f); r[D3DRS_POINTSCALE_A] = FD(1.0f); r[D3DRS_POINTSIZE_MAX] = FD(64.0f);
    r[D3DRS_MULTISAMPLEANTIALIAS] = TRUE; r[D3DRS_MULTISAMPLEMASK] = 0xFFFFFFFF; r[D3DRS_DEBUGMONITORTOKEN] = 0xBAADCAFE;
    r[D3DRS_COLORWRITEENABLE] = 0xF; r[D3DRS_BLENDOP] = D3DBLENDOP_ADD; r[D3DRS_POSITIONDEGREE] = D3DDEGREE_CUBIC; r[D3DRS_NORMALDEGREE] = D3DDEGREE_LINEAR;
    r[D3DRS_MINTESSELLATIONLEVEL] = FD(1.0f); r[D3DRS_MAXTESSELLATIONLEVEL] = FD(1.0f); r[D3DRS_ADAPTIVETESS_W] = FD(1.0f);
    r[D3DRS_CCW_STENCILFAIL] = D3DSTENCILOP_KEEP; r[D3DRS_CCW_STENCILZFAIL] = D3DSTENCILOP_KEEP; r[D3DRS_CCW_STENCILPASS] = D3DSTENCILOP_KEEP;
    r[D3DRS_CCW_STENCILFUNC] = D3DCMP_ALWAYS; r[D3DRS_COLORWRITEENABLE1] = 0xF; r[D3DRS_COLORWRITEENABLE2] = 0xF; r[D3DRS_COLORWRITEENABLE3] = 0xF;
    r[D3DRS_BLENDFACTOR] = 0xFFFFFFFF; r[D3DRS_SRCBLENDALPHA] = D3DBLEND_ONE; r[D3DRS_DESTBLENDALPHA] = D3DBLEND_ZERO; r[D3DRS_BLENDOPALPHA] = D3DBLENDOP_ADD;
    for (auto& s : d->ss) {
        memset(s, 0, sizeof s);
        s[D3DSAMP_ADDRESSU] = s[D3DSAMP_ADDRESSV] = s[D3DSAMP_ADDRESSW] = D3DTADDRESS_WRAP;
        s[D3DSAMP_MAGFILTER] = s[D3DSAMP_MINFILTER] = D3DTEXF_POINT; s[D3DSAMP_MIPFILTER] = D3DTEXF_NONE; s[D3DSAMP_MAXANISOTROPY] = 1;
    }
    for (DWORD i = 0; i < 8; ++i) {
        DWORD* t = d->tss[i]; memset(t, 0, sizeof d->tss[i]);
        t[D3DTSS_COLOROP] = i ? D3DTOP_DISABLE : D3DTOP_MODULATE; t[D3DTSS_ALPHAOP] = i ? D3DTOP_DISABLE : D3DTOP_SELECTARG1;
        t[D3DTSS_COLORARG1] = t[D3DTSS_ALPHAARG1] = D3DTA_TEXTURE; t[D3DTSS_COLORARG2] = t[D3DTSS_ALPHAARG2] = D3DTA_CURRENT;
        t[D3DTSS_TEXCOORDINDEX] = i; t[D3DTSS_COLORARG0] = t[D3DTSS_ALPHAARG0] = t[D3DTSS_RESULTARG] = D3DTA_CURRENT;
    }
    d->xf.clear(); memset(d->clip, 0, sizeof d->clip); d->mat = {}; d->lights.clear(); d->lightOn.clear();
    memset(d->vsF, 0, sizeof d->vsF); memset(d->psF, 0, sizeof d->psF); memset(d->vsI, 0, sizeof d->vsI); memset(d->psI, 0, sizeof d->psI);
    memset(d->vsB, 0, sizeof d->vsB); memset(d->psB, 0, sizeof d->psB);
    for (UINT i = 0; i < 16; ++i) d->freq[i] = 1;
    d->fvf = 0; d->npatch = 0; d->swvp = FALSE;
}
void ReleaseDeviceState(NDev* d) {
    for (auto& t : d->tex) SetBound<NObj>(t, nullptr);
    for (int i = 0; i < 16; ++i) { SetBound(d->vb[i], static_cast<NBuf*>(nullptr)); d->vbOff[i] = d->vbStride[i] = 0; }
    SetBound(d->ib, static_cast<NBuf*>(nullptr)); SetBound(d->decl, static_cast<NDecl*>(nullptr));
    SetBound(d->vs, static_cast<NShader*>(nullptr)); SetBound(d->ps, static_cast<NShader*>(nullptr));
    for (auto& r : d->rt) SetBound(r, static_cast<NSurf*>(nullptr));
    SetBound(d->ds, static_cast<NSurf*>(nullptr));
}
void FullViewport(NDev* d, NSurf* s) {
    if (!s) return;
    d->vp = {0, 0, s->desc.Width, s->desc.Height, 0.0f, 1.0f};
    d->scissor = {0, 0, static_cast<LONG>(s->desc.Width), static_cast<LONG>(s->desc.Height)};
}

// Window of a "fullscreen" device: the game asked for exclusive fullscreen, which nobody performs now (no real D3D9
// device). Make the device window a borderless window over its monitor; the host's child window fills its client area
// and stretches the back buffer to it (no display mode change).
void FitWindow(NDev* d) {
    HWND w = d->pp.hDeviceWindow ? d->pp.hDeviceWindow : d->focus;
    ultra::entry::GameMode(d->pp.BackBufferWidth, d->pp.BackBufferHeight, !d->pp.Windowed);
    if (ultra::entry::OwnHostWindow()) return;                  // x64_s2s3_1312, mode s2: BSP.exe's window shows the picture, ours stays hidden
    if (!w || d->pp.Windowed) return;
    MONITORINFO mi{sizeof mi};
    if (!GetMonitorInfoA(MonitorFromWindow(w, MONITOR_DEFAULTTOPRIMARY), &mi)) return;
    const RECT m = mi.rcMonitor;
    LONG st = GetWindowLongA(w, GWL_STYLE), ex = GetWindowLongA(w, GWL_EXSTYLE);
    const LONG st2 = (st & ~(WS_CAPTION | WS_THICKFRAME | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX)) | WS_POPUP;
    const LONG ex2 = ex & ~(WS_EX_DLGMODALFRAME | WS_EX_WINDOWEDGE | WS_EX_CLIENTEDGE | WS_EX_STATICEDGE);
    if (st2 != st) SetWindowLongA(w, GWL_STYLE, st2);
    if (ex2 != ex) SetWindowLongA(w, GWL_EXSTYLE, ex2);
    SetWindowPos(w, HWND_TOP, m.left, m.top, m.right - m.left, m.bottom - m.top, SWP_FRAMECHANGED | SWP_SHOWWINDOW | SWP_NOACTIVATE);
    Log("r4null: device window %p -> borderless %ldx%ld at %ld,%ld (back buffer %ux%u, style %08lX -> %08lX)", static_cast<void*>(w),
        m.right - m.left, m.bottom - m.top, m.left, m.top, d->pp.BackBufferWidth, d->pp.BackBufferHeight, st, st2);
}

// Present parameters as D3D9 completes them (0x0 windowed = client area, UNKNOWN format = display format).
void CompleteParams(NDev* d, D3DPRESENT_PARAMETERS* pp) {
    HWND w = pp->hDeviceWindow ? pp->hDeviceWindow : d->focus;
    if (!pp->BackBufferWidth || !pp->BackBufferHeight) {
        RECT rc{}; if (w) GetClientRect(w, &rc);
        if (!pp->BackBufferWidth) pp->BackBufferWidth = std::max<LONG>(1, rc.right);
        if (!pp->BackBufferHeight) pp->BackBufferHeight = std::max<LONG>(1, rc.bottom);
    }
    if (pp->BackBufferFormat == D3DFMT_UNKNOWN) {
        D3DDISPLAYMODE m{}; d->d3d->lpVtbl->GetAdapterDisplayMode(d->d3d, d->adapter, &m);
        pp->BackBufferFormat = m.Format != D3DFMT_UNKNOWN ? m.Format : D3DFMT_X8R8G8B8;
    }
    if (!pp->BackBufferCount) pp->BackBufferCount = 1;
}

void ApplyParams(NDev* d, const D3DPRESENT_PARAMETERS* pp) {
    d->pp = *pp;
    ReleaseDeviceState(d);
    // implicit surfaces keep their address (the recorder maps them by address and ids 1 / 2)
    if (!d->bb) { d->bb = NewSurf(d, nullptr, 1, 1, D3DFMT_X8R8G8B8, D3DUSAGE_RENDERTARGET, D3DPOOL_DEFAULT, D3DMULTISAMPLE_NONE, 0); d->bb->owner = d; }
    FreeMem(d->bb->mem);
    d->bb->desc.Width = pp->BackBufferWidth; d->bb->desc.Height = pp->BackBufferHeight; d->bb->desc.Format = pp->BackBufferFormat;
    d->bb->desc.MultiSampleType = pp->MultiSampleType; d->bb->desc.MultiSampleQuality = pp->MultiSampleQuality;
    d->bb->lay = LayoutOf(pp->BackBufferFormat, pp->BackBufferWidth, pp->BackBufferHeight, 1);
    if (pp->EnableAutoDepthStencil) {
        if (!d->autoDS) { d->autoDS = NewSurf(d, nullptr, 1, 1, D3DFMT_D24S8, D3DUSAGE_DEPTHSTENCIL, D3DPOOL_DEFAULT, D3DMULTISAMPLE_NONE, 0); d->autoDS->owner = d; }
        d->autoDS->desc.Width = pp->BackBufferWidth; d->autoDS->desc.Height = pp->BackBufferHeight; d->autoDS->desc.Format = pp->AutoDepthStencilFormat;
        d->autoDS->desc.MultiSampleType = pp->MultiSampleType; d->autoDS->desc.MultiSampleQuality = pp->MultiSampleQuality;
        d->autoDS->lay = LayoutOf(pp->AutoDepthStencilFormat, pp->BackBufferWidth, pp->BackBufferHeight, 1);
    }
    DefaultState(d);
    SetBound(d->rt[0], d->bb);
    if (pp->EnableAutoDepthStencil) SetBound(d->ds, d->autoDS);
    FullViewport(d, d->bb);
    FitWindow(d);
}

// ------------------------------------------------------------------ device methods
NDev* D(IDirect3DDevice9* self) { return reinterpret_cast<NDev*>(self); }
template <class P> P* Obj(void* p) { return static_cast<P*>(p); }

HRESULT STDMETHODCALLTYPE Dev_QueryInterface(IDirect3DDevice9* self, REFIID r, void** out) { return QI(reinterpret_cast<NObj*>(self), r, out, {&IID_IDirect3DDevice9}); }
HRESULT STDMETHODCALLTYPE Dev_TestCooperativeLevel(IDirect3DDevice9*) { return D3D_OK; }
UINT STDMETHODCALLTYPE Dev_GetAvailableTextureMem(IDirect3DDevice9*) { return 0x7FF00000u; }
HRESULT STDMETHODCALLTYPE Dev_EvictManagedResources(IDirect3DDevice9*) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetDirect3D(IDirect3DDevice9* self, IDirect3D9** out) {
    if (!out) return D3DERR_INVALIDCALL;
    IDirect3D9* d3d = D(self)->d3d; d3d->lpVtbl->AddRef(d3d); *out = d3d; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_GetDeviceCaps(IDirect3DDevice9* self, D3DCAPS9* c) { NDev* d = D(self); return d->d3d->lpVtbl->GetDeviceCaps(d->d3d, d->adapter, d->type, c); }
HRESULT STDMETHODCALLTYPE Dev_GetDisplayMode(IDirect3DDevice9* self, UINT, D3DDISPLAYMODE* m) { return DisplayMode(D(self), m); }
HRESULT STDMETHODCALLTYPE Dev_GetCreationParameters(IDirect3DDevice9* self, D3DDEVICE_CREATION_PARAMETERS* p) {
    if (!p) return D3DERR_INVALIDCALL;
    NDev* d = D(self); p->AdapterOrdinal = d->adapter; p->DeviceType = d->type; p->hFocusWindow = d->focus; p->BehaviorFlags = d->flags; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_SetCursorProperties(IDirect3DDevice9*, UINT x, UINT y, IDirect3DSurface9*) { static int n; if (n++ < 5) Log("r4null: SetCursorProperties(%u,%u): hardware cursor not drawn", x, y); return D3D_OK; }
void STDMETHODCALLTYPE Dev_SetCursorPosition(IDirect3DDevice9*, int, int, DWORD) {}
BOOL STDMETHODCALLTYPE Dev_ShowCursor(IDirect3DDevice9* self, BOOL show) { NDev* d = D(self); const BOOL old = d->cursorShown; d->cursorShown = show != FALSE; return old; }
HRESULT STDMETHODCALLTYPE Dev_CreateAdditionalSwapChain(IDirect3DDevice9*, D3DPRESENT_PARAMETERS*, IDirect3DSwapChain9**) { Log("r4null: CreateAdditionalSwapChain not supported"); return D3DERR_NOTAVAILABLE; }
HRESULT STDMETHODCALLTYPE Dev_GetSwapChain(IDirect3DDevice9* self, UINT i, IDirect3DSwapChain9** out) {
    if (!out || i) return D3DERR_INVALIDCALL;
    NDev* d = D(self); AddRefPub(d->sc); *out = reinterpret_cast<IDirect3DSwapChain9*>(d->sc); return D3D_OK;
}
UINT STDMETHODCALLTYPE Dev_GetNumberOfSwapChains(IDirect3DDevice9*) { return 1; }
HRESULT STDMETHODCALLTYPE Dev_Reset(IDirect3DDevice9* self, D3DPRESENT_PARAMETERS* pp) {
    if (!pp) return D3DERR_INVALIDCALL;
    NDev* d = D(self);
    CompleteParams(d, pp);
    ApplyParams(d, pp);
    Log("r4null: Reset %ux%u fmt %u windowed %d interval %08lX", pp->BackBufferWidth, pp->BackBufferHeight, pp->BackBufferFormat, pp->Windowed, pp->PresentationInterval);
    return D3D_OK;
}
void FrameDone();
HRESULT STDMETHODCALLTYPE Dev_Present(IDirect3DDevice9*, const RECT*, const RECT*, HWND, const RGNDATA*) { InterlockedIncrement(&g_dlPresents); ultra::fxguard::OnPresent(); FrameDone(); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetBackBuffer(IDirect3DDevice9* self, UINT sc, UINT, D3DBACKBUFFER_TYPE, IDirect3DSurface9** out) {
    if (!out || sc) return D3DERR_INVALIDCALL;
    NDev* d = D(self); AddRefPub(d->bb); *out = reinterpret_cast<IDirect3DSurface9*>(d->bb); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_GetRasterStatus(IDirect3DDevice9*, UINT, D3DRASTER_STATUS* r) { if (!r) return D3DERR_INVALIDCALL; r->InVBlank = FALSE; r->ScanLine = 0; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetDialogBoxMode(IDirect3DDevice9*, BOOL) { return D3D_OK; }
void STDMETHODCALLTYPE Dev_SetGammaRamp(IDirect3DDevice9* self, UINT, DWORD, const D3DGAMMARAMP* r) {
    static int n; if (n++ < 5) Log("r4null: SetGammaRamp (not applied by the host yet)");
    if (r) D(self)->gamma = *r;
}
void STDMETHODCALLTYPE Dev_GetGammaRamp(IDirect3DDevice9* self, UINT, D3DGAMMARAMP* r) { if (r) *r = D(self)->gamma; }

HRESULT STDMETHODCALLTYPE Dev_CreateTexture(IDirect3DDevice9* self, UINT w, UINT h, UINT lv, DWORD u, D3DFORMAT f, D3DPOOL p, IDirect3DTexture9** out, HANDLE*) {
    if (!out || !w || !h) return D3DERR_INVALIDCALL;
    *out = reinterpret_cast<IDirect3DTexture9*>(NewTexture(D(self), K_TEX, w, h, 1, lv, u, f, p)); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreateVolumeTexture(IDirect3DDevice9* self, UINT w, UINT h, UINT dp, UINT lv, DWORD u, D3DFORMAT f, D3DPOOL p, IDirect3DVolumeTexture9** out, HANDLE*) {
    if (!out || !w || !h || !dp) return D3DERR_INVALIDCALL;
    *out = reinterpret_cast<IDirect3DVolumeTexture9*>(NewTexture(D(self), K_VOLTEX, w, h, dp, lv, u, f, p)); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreateCubeTexture(IDirect3DDevice9* self, UINT e, UINT lv, DWORD u, D3DFORMAT f, D3DPOOL p, IDirect3DCubeTexture9** out, HANDLE*) {
    if (!out || !e) return D3DERR_INVALIDCALL;
    *out = reinterpret_cast<IDirect3DCubeTexture9*>(NewTexture(D(self), K_CUBE, e, e, 1, lv, u, f, p)); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreateVertexBuffer(IDirect3DDevice9* self, UINT n, DWORD u, DWORD fvf, D3DPOOL p, IDirect3DVertexBuffer9** out, HANDLE*) {
    if (!out || !n) return D3DERR_INVALIDCALL;
    auto* b = new NBuf(&vVB, K_VB, D(self)); b->bytes = n; b->usage = u; b->fvf = fvf; b->pool = p; b->fmt = D3DFMT_VERTEXDATA; LiveAdd(b); HoldDev(b);
    if (g_neverLocked) b->madeN = static_cast<uint8_t>(WalkStack(static_cast<const uintptr_t*>(_AddressOfReturnAddress()), b->madeBy, 8));
    *out = reinterpret_cast<IDirect3DVertexBuffer9*>(b); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreateIndexBuffer(IDirect3DDevice9* self, UINT n, DWORD u, D3DFORMAT f, D3DPOOL p, IDirect3DIndexBuffer9** out, HANDLE*) {
    if (!out || !n) return D3DERR_INVALIDCALL;
    auto* b = new NBuf(&vIB, K_IB, D(self)); b->bytes = n; b->usage = u; b->fmt = f; b->pool = p; LiveAdd(b); HoldDev(b);
    *out = reinterpret_cast<IDirect3DIndexBuffer9*>(b); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreateRenderTarget(IDirect3DDevice9* self, UINT w, UINT h, D3DFORMAT f, D3DMULTISAMPLE_TYPE ms, DWORD q, BOOL, IDirect3DSurface9** out, HANDLE*) {
    if (!out || !w || !h) return D3DERR_INVALIDCALL;
    *out = reinterpret_cast<IDirect3DSurface9*>(Held(NewSurf(D(self), nullptr, w, h, f, D3DUSAGE_RENDERTARGET, D3DPOOL_DEFAULT, ms, q))); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreateDepthStencilSurface(IDirect3DDevice9* self, UINT w, UINT h, D3DFORMAT f, D3DMULTISAMPLE_TYPE ms, DWORD q, BOOL, IDirect3DSurface9** out, HANDLE*) {
    if (!out || !w || !h) return D3DERR_INVALIDCALL;
    *out = reinterpret_cast<IDirect3DSurface9*>(Held(NewSurf(D(self), nullptr, w, h, f, D3DUSAGE_DEPTHSTENCIL, D3DPOOL_DEFAULT, ms, q))); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreateOffscreenPlainSurface(IDirect3DDevice9* self, UINT w, UINT h, D3DFORMAT f, D3DPOOL p, IDirect3DSurface9** out, HANDLE*) {
    if (!out || !w || !h) return D3DERR_INVALIDCALL;
    *out = reinterpret_cast<IDirect3DSurface9*>(Held(NewSurf(D(self), nullptr, w, h, f, 0, p, D3DMULTISAMPLE_NONE, 0))); return D3D_OK;
}
// CPU copies where both sides have CPU data (system memory -> anything): keeps later read-back locks consistent.
void CopyRect(NSurf* a, const RECT* ra, NSurf* b, LONG dx, LONG dy) {
    if (!a->mem || a->desc.Format != b->desc.Format) return;
    if (!b->mem && !(b->mem = Alloc(b->lay.bytes))) return;
    const FmtInfo fi = Fmt(a->desc.Format);
    RECT r = ra ? *ra : RECT{0, 0, static_cast<LONG>(a->desc.Width), static_cast<LONG>(a->desc.Height)};
    r.right = std::min<LONG>(r.right, r.left + static_cast<LONG>(b->desc.Width) - dx); r.bottom = std::min<LONG>(r.bottom, r.top + static_cast<LONG>(b->desc.Height) - dy);
    if (r.right <= r.left || r.bottom <= r.top) return;
    const uint32_t rowBytes = static_cast<uint32_t>((r.right - r.left + fi.bw - 1) / fi.bw) * fi.bpb, rows = static_cast<uint32_t>((r.bottom - r.top + fi.bw - 1) / fi.bw);
    for (uint32_t y = 0; y < rows; ++y)
        memcpy(b->mem + static_cast<size_t>(dy / fi.bw + y) * b->lay.pitch + static_cast<size_t>(dx / fi.bw) * fi.bpb,
               a->mem + static_cast<size_t>(r.top / fi.bw + y) * a->lay.pitch + static_cast<size_t>(r.left / fi.bw) * fi.bpb, rowBytes);
}
HRESULT STDMETHODCALLTYPE Dev_UpdateSurface(IDirect3DDevice9*, IDirect3DSurface9* a, const RECT* r, IDirect3DSurface9* b, const POINT* pt) {
    if (!a || !b) return D3DERR_INVALIDCALL;
    CopyRect(Obj<NSurf>(a), r, Obj<NSurf>(b), pt ? pt->x : (r ? r->left : 0), pt ? pt->y : (r ? r->top : 0));
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_UpdateTexture(IDirect3DDevice9*, IDirect3DBaseTexture9* a, IDirect3DBaseTexture9* b) {
    if (!a || !b) return D3DERR_INVALIDCALL;
    auto *ta = Obj<NTex>(a), *tb = Obj<NTex>(b);
    if (ta->kind != tb->kind || ta->kind == K_VOLTEX) return D3D_OK;
    const uint32_t faces = ta->kind == K_CUBE ? 6 : 1;
    for (uint32_t lb = 0; lb < tb->levels; ++lb)                      // match levels by size, as D3D9 does
        for (uint32_t la = 0; la < ta->levels; ++la)
            if (ta->surfs[la]->desc.Width == tb->surfs[lb]->desc.Width && ta->surfs[la]->desc.Height == tb->surfs[lb]->desc.Height) {
                for (uint32_t f = 0; f < faces; ++f) CopyRect(ta->surfs[f * ta->levels + la], nullptr, tb->surfs[f * tb->levels + lb], 0, 0);
                break;
            }
    return D3D_OK;
}
uint32_t g_readbackLog;
HRESULT STDMETHODCALLTYPE Dev_GetRenderTargetData(IDirect3DDevice9*, IDirect3DSurface9*, IDirect3DSurface9*) {
    if (g_readbackLog < 10) { ++g_readbackLog; Log("r4null: GetRenderTargetData: no GPU data (destination unchanged)"); }
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_GetFrontBufferData(IDirect3DDevice9*, UINT, IDirect3DSurface9*) { Log("r4null: GetFrontBufferData: no data"); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_StretchRect(IDirect3DDevice9*, IDirect3DSurface9* a, const RECT* ra, IDirect3DSurface9* b, const RECT* rb, D3DTEXTUREFILTERTYPE) {
    if (!a || !b) return D3DERR_INVALIDCALL;
    // GPU copy (the host performs it). Same size, same format, CPU data on both sides: copy too.
    auto *sa = Obj<NSurf>(a), *sb = Obj<NSurf>(b);
    const LONG wa = ra ? ra->right - ra->left : static_cast<LONG>(sa->desc.Width), wb = rb ? rb->right - rb->left : static_cast<LONG>(sb->desc.Width);
    const LONG ha = ra ? ra->bottom - ra->top : static_cast<LONG>(sa->desc.Height), hb = rb ? rb->bottom - rb->top : static_cast<LONG>(sb->desc.Height);
    if (sa->mem && wa == wb && ha == hb) CopyRect(sa, ra, sb, rb ? rb->left : 0, rb ? rb->top : 0);
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_ColorFill(IDirect3DDevice9*, IDirect3DSurface9* s, const RECT*, D3DCOLOR) { return s ? D3D_OK : D3DERR_INVALIDCALL; }
HRESULT STDMETHODCALLTYPE Dev_SetRenderTarget(IDirect3DDevice9* self, DWORD i, IDirect3DSurface9* s) {
    NDev* d = D(self);
    if (i >= 4 || (i == 0 && !s)) return D3DERR_INVALIDCALL;
    SetBound(d->rt[i], Obj<NSurf>(s));
    if (i == 0) FullViewport(d, d->rt[0]);       // D3D9: setting render target 0 resets viewport and scissor
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_GetRenderTarget(IDirect3DDevice9* self, DWORD i, IDirect3DSurface9** out) {
    NDev* d = D(self);
    if (!out || i >= 4) return D3DERR_INVALIDCALL;
    if (!d->rt[i]) { *out = nullptr; return D3DERR_NOTFOUND; }
    AddRefPub(d->rt[i]); *out = reinterpret_cast<IDirect3DSurface9*>(d->rt[i]); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_SetDepthStencilSurface(IDirect3DDevice9* self, IDirect3DSurface9* s) { SetBound(D(self)->ds, Obj<NSurf>(s)); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetDepthStencilSurface(IDirect3DDevice9* self, IDirect3DSurface9** out) {
    NDev* d = D(self);
    if (!out) return D3DERR_INVALIDCALL;
    if (!d->ds) { *out = nullptr; return D3DERR_NOTFOUND; }
    AddRefPub(d->ds); *out = reinterpret_cast<IDirect3DSurface9*>(d->ds); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_BeginScene(IDirect3DDevice9*) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_EndScene(IDirect3DDevice9*) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_Clear(IDirect3DDevice9*, DWORD, const D3DRECT*, DWORD, D3DCOLOR, float, DWORD) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetTransform(IDirect3DDevice9* self, D3DTRANSFORMSTATETYPE s, const D3DMATRIX* m) { if (!m) return D3DERR_INVALIDCALL; D(self)->xf[s] = *m; return D3D_OK; }
D3DMATRIX Identity() { D3DMATRIX m{}; m._11 = m._22 = m._33 = m._44 = 1.0f; return m; }
HRESULT STDMETHODCALLTYPE Dev_GetTransform(IDirect3DDevice9* self, D3DTRANSFORMSTATETYPE s, D3DMATRIX* m) {
    if (!m) return D3DERR_INVALIDCALL;
    NDev* d = D(self); auto it = d->xf.find(s); *m = it != d->xf.end() ? it->second : Identity(); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_MultiplyTransform(IDirect3DDevice9* self, D3DTRANSFORMSTATETYPE s, const D3DMATRIX* m) {
    if (!m) return D3DERR_INVALIDCALL;
    D3DMATRIX a; Dev_GetTransform(self, s, &a); D3DMATRIX r{};
    for (int i = 0; i < 4; ++i) for (int j = 0; j < 4; ++j) { float v = 0; for (int k = 0; k < 4; ++k) v += m->m[i][k] * a.m[k][j]; r.m[i][j] = v; }
    D(self)->xf[s] = r; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_SetViewport(IDirect3DDevice9* self, const D3DVIEWPORT9* v) { if (!v) return D3DERR_INVALIDCALL; D(self)->vp = *v; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetViewport(IDirect3DDevice9* self, D3DVIEWPORT9* v) { if (!v) return D3DERR_INVALIDCALL; *v = D(self)->vp; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetMaterial(IDirect3DDevice9* self, const D3DMATERIAL9* m) { if (!m) return D3DERR_INVALIDCALL; D(self)->mat = *m; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetMaterial(IDirect3DDevice9* self, D3DMATERIAL9* m) { if (!m) return D3DERR_INVALIDCALL; *m = D(self)->mat; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetLight(IDirect3DDevice9* self, DWORD i, const D3DLIGHT9* l) { if (!l) return D3DERR_INVALIDCALL; D(self)->lights[i] = *l; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetLight(IDirect3DDevice9* self, DWORD i, D3DLIGHT9* l) {
    NDev* d = D(self); auto it = d->lights.find(i); if (!l || it == d->lights.end()) return D3DERR_INVALIDCALL; *l = it->second; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_LightEnable(IDirect3DDevice9* self, DWORD i, BOOL on) {
    NDev* d = D(self);
    if (!d->lights.count(i)) { D3DLIGHT9 l{}; l.Type = D3DLIGHT_DIRECTIONAL; l.Diffuse = {1, 1, 1, 0}; l.Direction = {0, 0, 1}; d->lights[i] = l; }
    d->lightOn[i] = on; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_GetLightEnable(IDirect3DDevice9* self, DWORD i, BOOL* on) {
    NDev* d = D(self); if (!on || !d->lights.count(i)) return D3DERR_INVALIDCALL;
    auto it = d->lightOn.find(i); *on = it != d->lightOn.end() && it->second ? 128 : FALSE; return D3D_OK;   // native returns 128 for "on"
}
HRESULT STDMETHODCALLTYPE Dev_SetClipPlane(IDirect3DDevice9* self, DWORD i, const float* p) { if (i >= 6 || !p) return D3DERR_INVALIDCALL; memcpy(D(self)->clip[i], p, 16); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetClipPlane(IDirect3DDevice9* self, DWORD i, float* p) { if (i >= 6 || !p) return D3DERR_INVALIDCALL; memcpy(p, D(self)->clip[i], 16); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetRenderState(IDirect3DDevice9* self, D3DRENDERSTATETYPE s, DWORD v) { if (static_cast<uint32_t>(s) < 256) D(self)->rs[s] = v; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetRenderState(IDirect3DDevice9* self, D3DRENDERSTATETYPE s, DWORD* v) {
    if (!v || static_cast<uint32_t>(s) >= 256) return D3DERR_INVALIDCALL; *v = D(self)->rs[s]; return D3D_OK;
}
HRESULT NewSB(NDev* d, IDirect3DStateBlock9** out) {
    if (!out) return D3DERR_INVALIDCALL;
    static int n; if (n++ < 5) Log("r4null: state block created: Capture/Apply are NOT emulated");
    *out = reinterpret_cast<IDirect3DStateBlock9*>(Held(new NSB(&vSB, K_SB, d))); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreateStateBlock(IDirect3DDevice9* self, D3DSTATEBLOCKTYPE, IDirect3DStateBlock9** out) { return NewSB(D(self), out); }
HRESULT STDMETHODCALLTYPE Dev_BeginStateBlock(IDirect3DDevice9*) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_EndStateBlock(IDirect3DDevice9* self, IDirect3DStateBlock9** out) { return NewSB(D(self), out); }
HRESULT STDMETHODCALLTYPE Dev_SetClipStatus(IDirect3DDevice9* self, const D3DCLIPSTATUS9* c) { if (!c) return D3DERR_INVALIDCALL; D(self)->clipStatus = *c; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetClipStatus(IDirect3DDevice9* self, D3DCLIPSTATUS9* c) { if (!c) return D3DERR_INVALIDCALL; *c = D(self)->clipStatus; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetTexture(IDirect3DDevice9* self, DWORD st, IDirect3DBaseTexture9** out) {
    const int i = SamplerIndex(st); if (!out || i < 0) return D3DERR_INVALIDCALL;
    NObj* t = D(self)->tex[i]; if (t) AddRefPub(t); *out = reinterpret_cast<IDirect3DBaseTexture9*>(t); return D3D_OK;
}
// R6 step 1 (MIGRATE_MAP 6.11): the render data leaves the game's 32-bit address space. Once the host has a resource (it
// got every byte at Unlock), the null device's CPU copy is only needed if the game reads it back or re-locks it
// without DISCARD. [r4] null_free_cpu=1 frees the CPU copy of
//   - MANAGED textures (not DYNAMIC), and
//   - static vertex/index buffers (not DYNAMIC, not SYSTEMMEM/SCRATCH),
// when they are bound for drawing, are not locked, and were not locked for null_free_age frames (default 120: resources
// the game updates now and then stay resident). A later lock gets zeroed memory. That is harmless for DISCARD locks and
// for locks the game fully rewrites. Any other lock of a freed resource is logged ("lock after free") and PINS the
// resource (never freed again), so a resource can lose content at most once and the log says which.
// Measured 07/12 ("The Final Battle", sweep on): textures 924 MB freed, 0 reads/locks after free; static vertex buffers
// 274 MB freed but the game READ-locks some of them later (collision / hit tests: 20 buffers of 0.2-450 KB within 2 min),
// so buffers stay resident unless null_free_buffers=1 (test only: the game then reads zeros from those buffers).
int g_freeCpu = -1, g_freeAge = 120, g_freeBuf = 0;
int g_freeBufUnsafe = 0;   // [r4] null_free_buffers_unsafe (hunt only, see BufFreeOn)
// 09/12: [r4] null_free_min_bytes (default 65536): static buffers smaller than this keep their CPU copy (R6 frees only big
// ones). Small buffers save almost nothing and were the ones a late game write reached (white panel, see TrapCheck).
int g_freeMinBytes = 65536, g_freeTrap = 0;
// [r4] null_free_tex_trap=1 (hunt only, default 0; DX11 11/12 after A9ECB8): an R6-freed texture level keeps its block
// (hash taken) instead of going back to the heap; lock / Release / MemReport compare the hash and log LATE WRITE tex.
// The next lock adopts the kept blocks (D3D9 keeps the managed copy for the texture's life).
int g_texTrap = 0; volatile LONG g_texLate, g_texTrapped, g_texAdopted;
volatile LONG64 g_freedTexBytes, g_freedBufBytes; volatile LONG g_freedTex, g_freedBuf, g_lockAfterFree, g_readAfterFree;
void FreeConfig() {
    if (g_freeCpu >= 0) return;
    g_freeAge = IniInt("r4", "null_free_age", 120); g_freeBuf = IniInt("r4", "null_free_buffers", -1);
    g_freeCpu = IniInt("r4", "null_free_cpu", 0);
    g_freeMinBytes = IniInt("r4", "null_free_min_bytes", 65536); g_freeTrap = IniInt("r4", "null_free_trap", 0);
    g_smallTrap = IniInt("r4", "null_free_small_trap", 0);
    g_texTrap = IniInt("r4", "null_free_tex_trap", 0);
    g_fence = IniInt("r4", "null_fence", 0);
    g_fenceMb = std::max(16, IniInt("r4", "null_fence_mb", 512));
    g_freeBufUnsafe = IniInt("r4", "null_free_buffers_unsafe", 0);
    if (g_freeBufUnsafe) Log("r4null: null_free_buffers_unsafe=1: OLD R6 buffer freeing back on (hunt only; A9ECB8 reproduction)");
    else if (g_freeBuf != 0)
        Log("r4null: null_free_buffers=%d ignored: static buffers keep their CPU copy for their life (D3D9 lifetime; HEAPREUSE A9ECB8 11/12)", g_freeBuf);
    // HEAPREUSE 11/12: R6 never frees a static buffer below kR6SmallFloor (64 KB): the game may write through any old Lock
    // pointer for the buffer's life (D3D9 guarantee). An ini value below that (out\game had 0) is raised and logged.
    if (g_freeMinBytes < kR6SmallFloor) {
        Log("r4null: null_free_min_bytes=%d raised to %d: static buffers below 64 KB keep their CPU copy for their life (D3D9 lifetime; late writes through old Lock pointers)", g_freeMinBytes, kR6SmallFloor);
        g_freeMinBytes = kR6SmallFloor;
    }
    g_holdFrames = std::clamp(IniInt("r4", "null_release_hold_frames", 600), 0, 1 << 20);
    g_holdKb = std::clamp(IniInt("r4", "null_release_hold_kb", 16384), 0, 256 << 10);
    g_holdMaxBytes = std::clamp(IniInt("r4", "null_release_hold_bytes", 65536), 0, 1 << 24);
    if (IniInt("r4", "null_release_quarantine", 0)) Log("r4null: [r4] null_release_quarantine is replaced by null_release_hold_frames / _kb / _bytes (on by default): ignored");
    g_catchMb = std::clamp(IniInt("r4", "null_late_catch", 0), 0, 512);
    g_watchBuf = IniInt("r4", "watch_buf", 0); g_watchPanel = IniInt("r4", "watch_panel", 0); g_watchMax = std::clamp(IniInt("r4", "watch_lines", 400), 1, 100000);   // DX11 12/12
    g_neverLocked = std::clamp(IniInt("r4", "never_locked", 0), 0, 100000); if (g_neverLocked) Log("r4null: NEVER LOCKED check on, up to %d buffers", g_neverLocked);   // DX11 12/12
    if (g_watchBuf || g_watchPanel) Log("r4null: WATCH on: buf %d, panel quads %d, max %d lines", g_watchBuf, g_watchPanel, g_watchMax);
    Log("r4null: CPU copies in the device's own memory (cells <= 4 KB, private heap above), never in the process heap; released buffers below %d bytes held %d frames (max %d KB)%s",
        g_holdMaxBytes, g_holdFrames, g_holdKb, g_holdFrames ? "" : " - HOLD OFF (null_release_hold_frames=0)");
    CatchInit();
    if (g_freeCpu) Log("r4null: static buffers below %d bytes keep their CPU copy; late-write trap %s; WP1012 small-buffer trap below %d bytes", g_freeMinBytes,
                       g_freeTrap ? "ON (freed buffers keep their block)" : "off", g_smallTrap);
    if (g_freeCpu) Log("r4null: freeing CPU copies of managed textures after %d quiet frames (R6)%s; static buffers: never", g_freeAge,
                       g_texTrap ? " - TEXTURE TRAP ON (freed levels kept + hashed, null_free_tex_trap=1)" : "");
}
// buffers: 1 = always (test), 0 = never, -1 = when the host serves read-backs (07/12 default: the game READ-locks some)
// A9ECB8 11/12 (L dump analysis + DX11 PROPOSED_r6_keep_static_buffers.md): R6 never frees a static buffer's CPU copy,
// at any size. D3D9 keeps a managed/static buffer's system copy for the buffer's life and the game writes through old
// Lock pointers (09/12 white panel, 11/12 a ~1.2 MB VB: freed > VirtualMemoryThreshold -> back to the OS -> reused by the
// CRT heap for lockit nodes -> A9ECB8). The copy goes back only in Release. Textures keep R6 for now.
// [r4] null_free_buffers_unsafe=1 (HUNT ONLY, default 0): the old R6 buffer freeing comes back, to reproduce A9ECB8 under the
// lockit write trap ([heapcheck] write_trap=1). Never in out\game.
bool BufFreeOn() { return g_freeBufUnsafe && (g_freeBuf > 0 || (g_freeBuf < 0 && ultra::r4shadow::ReadBackReady())); }
void TexTouched(NObj* owner) { if (owner->kind == K_TEX || owner->kind == K_CUBE || owner->kind == K_VOLTEX) static_cast<NTex*>(owner)->lastLock = static_cast<uint32_t>(g_frame); }
void TexLockedAfterFree(NObj* owner, uint32_t level, DWORD fl, bool partial) {
    auto* t = static_cast<NTex*>(owner);
    if (!t->freed) return;            // never freed: first lock of this level, nothing lost
    const bool ro = (fl & D3DLOCK_READONLY) != 0;
    ro ? InterlockedIncrement(&g_readAfterFree) : InterlockedIncrement(&g_lockAfterFree);
    static volatile LONG shown;   // own budget: texture events must not hide behind buffer events
    if (InterlockedIncrement(&shown) <= 20) Log("r4null: %s of a freed texture (%ux%u fmt %08X level %u%s): %s; texture pinned", ro ? "READ lock" : "lock after free", t->w, t->h,
                     static_cast<unsigned>(t->fmt), level, partial ? ", sub-rectangle" : "", ro ? "the game reads zeros" : "unwritten texels are sent as zeros");
    t->pinned = true; t->freed = false;
}
// returns true when the old contents must be fetched from the host (anything but DISCARD); the buffer stays resident
// (pinned) afterwards: a buffer the game reads once is likely read again
volatile LONG g_restored;
bool BufLockedAfterFree(NBuf* b, UINT, UINT, DWORD fl) {
    b->freed = false;
    if (fl & D3DLOCK_DISCARD) return false;   // new contents: nothing lost
    b->pinned = true;
    return true;
}
void BufRestored(NBuf* b, UINT off, UINT n, DWORD fl, bool ok) {
    const bool ro = (fl & D3DLOCK_READONLY) != 0;
    if (ok) { InterlockedIncrement(&g_restored); return; }
    const LONG k = ro ? InterlockedIncrement(&g_readAfterFree) : InterlockedIncrement(&g_lockAfterFree);
    if (k <= 20) Log("r4null: %s of a freed %s buffer (%u bytes, lock %u+%u, flags %08lX usage %08lX) and NO read-back from the host: %s; buffer pinned",
                     ro ? "READ lock" : "lock after free", b->kind == K_VB ? "vertex" : "index", b->bytes, off, n, fl, b->usage,
                     ro ? "the game reads zeros" : "unwritten bytes in the range are sent as zeros");
}
bool OldEnough(uint32_t lastLock) { return static_cast<uint32_t>(g_frame) - lastLock >= static_cast<uint32_t>(g_freeAge); }
void TexTrapCheck(NTex* t, const char* where) {   // caller holds MemGuard, or the texture is being destroyed
    if (!t || !t->freed) return;
    auto late = [&](uint32_t level, uint32_t face) {
        const LONG k = InterlockedIncrement(&g_texLate);
        // no r4 id here: BufId takes the recorder lock and this may run under MemGuard (lock order, see BufLock)
        if (k <= 30) Log("r4null: LATE WRITE tex: freed texture %p (%ux%u fmt %08X) level %u face %u written outside Lock (found at %s, frame %ld)",
                         static_cast<void*>(t), t->w, t->h, static_cast<unsigned>(t->fmt), level, face, where, g_frame);
    };
    for (NSurf* s : t->surfs) if (s->trap) { const uint64_t h = Fnv(s->trap, s->lay.bytes); if (h != s->trapHash) { late(s->level, s->face); s->trapHash = h; } }
    for (NVol* v : t->vols) if (v->trap) { const uint64_t h = Fnv(v->trap, v->lay.bytes); if (h != v->trapHash) { late(v->level, 0); v->trapHash = h; } }
}
void TexTrapAdopt(NObj* owner) {   // under MemGuard (SurfLock / VolLock): every kept level goes back into use, texture pinned
    auto* t = static_cast<NTex*>(owner);
    TexTrapCheck(t, "lock");
    for (NSurf* s : t->surfs) if (s->trap) { if (!s->mem) s->mem = s->trap; else FreeMem(s->trap); s->trap = nullptr; }
    for (NVol* v : t->vols) if (v->trap) { if (!v->mem) v->mem = v->trap; else FreeMem(v->trap); v->trap = nullptr; }
    t->freed = false; t->pinned = true;
    InterlockedIncrement(&g_texAdopted);
}
void FreeTexCpu(NTex* t) {
    MemGuard g;
    if (t->freed || t->pinned || t->pool != D3DPOOL_MANAGED || (t->usage & D3DUSAGE_DYNAMIC) || !OldEnough(t->lastLock)) return;
    bool any = false;   // never filled (no level has memory): nothing to free, and its first lock must not count as "after free"
    for (NSurf* s : t->surfs) { if (s->locked || s->dc) return; any |= s->mem != nullptr; }
    for (NVol* v : t->vols) { if (v->locked) return; any |= v->mem != nullptr; }
    if (!any) return;
    t->freed = true;
    InterlockedIncrement(&g_dlTexFrees);
    LONG64 n = 0;
    for (NSurf* s : t->surfs) if (s->mem) {
        n += static_cast<LONG64>(s->lay.bytes);
        if (g_texTrap) { s->trap = s->mem; s->trapHash = Fnv(s->trap, s->lay.bytes); s->mem = nullptr; } else FreeMem(s->mem);
    }
    for (NVol* v : t->vols) if (v->mem) {
        n += static_cast<LONG64>(v->lay.bytes);
        if (g_texTrap) { v->trap = v->mem; v->trapHash = Fnv(v->trap, v->lay.bytes); v->mem = nullptr; } else FreeMem(v->mem);
    }
    if (g_texTrap) InterlockedIncrement(&g_texTrapped);
    InterlockedExchangeAdd64(&g_freedTexBytes, n); InterlockedIncrement(&g_freedTex);
}
void FreeBufCpu(NBuf* b) {
    if (!b || !BufFreeOn()) return;   // A9ECB8 11/12: BufFreeOn() is always false (no-op kept for the cleanup)
    MemGuard g;
    if (!b->mem || b->freed || b->pinned || b->lockDepth || (b->usage & D3DUSAGE_DYNAMIC) || b->pool == D3DPOOL_SYSTEMMEM || b->pool == D3DPOOL_SCRATCH ||
        !OldEnough(b->lastLock) || b->bytes < static_cast<UINT>(std::max(kR6SmallFloor, g_freeMinBytes))) return;   // HEAPREUSE: 64 KB floor
    b->freed = true;
    InterlockedExchangeAdd64(&g_freedBufBytes, static_cast<LONG64>(b->bytes)); InterlockedIncrement(&g_freedBuf);
    const bool smallBuf = b->bytes < static_cast<UINT>(std::max(0, g_smallTrap));   // WP1012: small buffers are never handed back to the heap
    if (g_freeTrap || smallBuf) { b->trap = b->mem; b->mem = nullptr; b->trapHash = Fnv(b->trap, b->bytes); b->trapFrame = static_cast<uint32_t>(g_frame); if (smallBuf) InterlockedIncrement(&g_trappedBuf); }
    else FreeMem(b->mem);
}
// one walk over the 32-bit address space (free bytes, largest free region); values below 4 GB, aligned 32-bit stores
volatile LONG g_vaFree, g_vaLargest;
void VaScan() {
    LARGE_INTEGER f, q0, q1; QueryPerformanceFrequency(&f); QueryPerformanceCounter(&q0);
    size_t freeVa = 0, largest = 0; uint32_t regions = 0; MEMORY_BASIC_INFORMATION mi;
    for (uintptr_t a = 0x10000; a < 0xFFFF0000u && VirtualQuery(reinterpret_cast<void*>(a), &mi, sizeof mi); ) {
        ++regions;
        if (mi.State == MEM_FREE) { freeVa += mi.RegionSize; largest = std::max(largest, static_cast<size_t>(mi.RegionSize)); }
        const uintptr_t next = reinterpret_cast<uintptr_t>(mi.BaseAddress) + mi.RegionSize; if (next <= a) break; a = next;
    }
    InterlockedExchange(&g_vaFree, static_cast<LONG>(freeVa)); InterlockedExchange(&g_vaLargest, static_cast<LONG>(largest));
    QueryPerformanceCounter(&q1);
    Log("r4null va scan: %u regions in %.1f ms (thread %lu)", regions, 1000.0 * static_cast<double>(q1.QuadPart - q0.QuadPart) / static_cast<double>(f.QuadPart), GetCurrentThreadId());
}
DWORD WINAPI VaThread(void* ev) { for (;;) { WaitForSingleObject(static_cast<HANDLE>(ev), INFINITE); VaScan(); } }
// every 600 frames: what the null device holds, what was freed, and how full the 32-bit address space is
void MemReport() {
    PROCESS_MEMORY_COUNTERS_EX pm{}; pm.cb = sizeof pm;
    K32GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pm), sizeof pm);
    // DX11 13/12: the walk over the whole address space ran here, on the game thread, every 600 frames = a 30..57 ms frame every ~10 s.
    // Now a background thread does it; this line shows the previous walk (the first one and the one at device destroy wait for it).
    static HANDLE s_ev;
    static bool s_first = true;
    if (s_first || g_texReportAll) { s_first = false; VaScan(); }
    else {
        if (!s_ev && (s_ev = CreateEventW(nullptr, FALSE, FALSE, nullptr)) != nullptr) {
            HANDLE h = CreateThread(nullptr, 64 * 1024, VaThread, s_ev, STACK_SIZE_PARAM_IS_A_RESERVATION, nullptr);
            if (h) { SetThreadPriority(h, THREAD_PRIORITY_LOWEST); CloseHandle(h); } else { Log("r4null: no VA scan thread (%lu)", GetLastError()); }
        }
        if (s_ev) SetEvent(s_ev);
    }
    const size_t freeVa = static_cast<size_t>(g_vaFree), largest = static_cast<size_t>(g_vaLargest);
    if (g_fence && largest < (static_cast<size_t>(256) << 20) && !InterlockedExchange(&g_fenceStopped, 1))
        Log("r4null: FENCE stopped: largest free VA region %u MB < 256 MB (fence holds %u MB in %ld blocks)",
            static_cast<unsigned>(largest >> 20), static_cast<unsigned>(g_fenceBytes >> 20), g_fenceBlocks);
    Log("r4null mem: CPU copies %u MB | freed tex %ld (%u MB) buf %ld (%u MB) | restored from host %ld | lock-after-free %ld read-after-free %ld | private %u MB, free VA %u MB (largest %u MB)",
        static_cast<unsigned>(g_cpuBytes >> 20), g_freedTex, static_cast<unsigned>(g_freedTexBytes >> 20), g_freedBuf, static_cast<unsigned>(g_freedBufBytes >> 20),
        g_restored, g_lockAfterFree, g_readAfterFree, static_cast<unsigned>(pm.PrivateUsage >> 20), static_cast<unsigned>(freeVa >> 20), static_cast<unsigned>(largest >> 20));
    if (g_texTrap && g_liveInit) {
        // DX11 review D2088D0E: lock order is g_liveCs -> MemGuard (as in Sweep); a few textures per report, round robin,
        // so hashing ~360 MB of kept levels never stalls one frame (lock and Release still check every texture they touch)
        static size_t s_next;
        EnterCriticalSection(&g_liveCs);
        const size_t n = g_live->size();
        size_t k = 0, done = 0;
        const size_t cap = g_texReportAll ? n : 32;
        for (; k < n && done < cap; ++k) {
            NObj* o = (*g_live)[(s_next + k) % n];
            if (o->kind != K_TEX && o->kind != K_CUBE && o->kind != K_VOLTEX) continue;
            if (!static_cast<NTex*>(o)->freed) continue;
            MemGuard g; TexTrapCheck(static_cast<NTex*>(o), "report"); ++done;
        }
        s_next = n ? (s_next + k) % n : 0;
        LeaveCriticalSection(&g_liveCs);
        Log("r4null tex trap: %ld textures kept instead of freed, %ld adopted at lock, %ld late writes", g_texTrapped, g_texAdopted, g_texLate);
    }
    if (g_freeTrap || g_trappedBuf) Log("r4null trap: %ld late writes to freed buffers (%ld checks at lock/release); WP1012 small buffers trapped %ld, adopted at lock %ld (with late bytes %ld)",
                                        g_lateWrites, g_trapChecks, g_trappedBuf, g_trapAdopted, g_trapAdoptedLate);
    uint64_t heldBytes = 0; size_t heldN = 0;
    AcquireSRWLockExclusive(&g_relLock); heldBytes = g_heldBytes; heldN = g_held ? g_held->size() - g_heldHead : 0; ReleaseSRWLockExclusive(&g_relLock);
    Log("r4null release hold: %ld blocks held so far, %u held now (%u KB), %ld left early (byte cap), %ld late writes after Release, %ld writers caught; cells %u MB in chunks",
        g_relQuarIn, static_cast<unsigned>(heldN), static_cast<unsigned>(heldBytes >> 10), g_holdEarly, g_relLate, g_catchN, static_cast<unsigned>(g_cellChunkBytes >> 20));
    Log("BSPCHECK r4_buf_freed=%ld r4_tex_late_write=%ld r4_tex_trapped=%ld r4_fence_blocks=%ld r4_fence_mb=%u r4_fence_hits=%ld", g_freedBuf, g_texLate, g_texTrapped,
        g_fenceBlocks, static_cast<unsigned>(g_fenceBytes >> 20), g_fenceHits);   // A9ECB8 11/12: must be 0
    Log("BSPCHECK r4_late_write=%ld r4_late_write_adopted=%ld r4_late_release=%ld r4_small_trapped=%ld r4_release_quarantined=%ld r4_small_trap_bytes=%d "
        "r4_release_hold_frames=%d r4_release_held_kb=%u r4_release_hold_early=%ld r4_late_caught=%ld r4_late_catch_mb=%d r4_free_min_bytes=%d r4_cpu_cells_mb=%u r4_bad_free=%ld",
        g_lateWrites, g_trapAdoptedLate, g_relLate, g_trappedBuf, g_relQuarIn, g_smallTrap, g_holdFrames, static_cast<unsigned>(heldBytes >> 10), g_holdEarly,
        g_catchN, g_catchMb, g_freeMinBytes, static_cast<unsigned>(g_cellChunkBytes >> 20), g_badFree);   // L 10/12 white panel A/B/C; HEAPREUSE 11/12
    // where the CPU copies are: [0] managed tex used, [1] managed tex never bound, [2] managed tex pinned/dynamic, [3] default-pool tex,
    // [4] systemmem/scratch tex, [5] static buffers, [6] dynamic buffers, [7] pinned buffers, [8] standalone surfaces (MB / objects)
    if (!g_liveInit) return;
    uint64_t by[9] = {}; uint32_t cnt[9] = {};
    EnterCriticalSection(&g_liveCs);
    for (NObj* o : *g_live) {
        uint64_t n = 0; int c = 8;
        if (o->kind == K_VB || o->kind == K_IB) {
            auto* b = static_cast<NBuf*>(o); if (b->mem) n = b->bytes;
            c = b->pinned ? 7 : (b->usage & D3DUSAGE_DYNAMIC) ? 6 : 5;
        } else if (o->kind == K_SURF) { auto* s = static_cast<NSurf*>(o); if (s->mem) n = s->lay.bytes; }
        else {
            auto* t = static_cast<NTex*>(o);
            for (NSurf* s : t->surfs) if (s->mem) n += s->lay.bytes;
            for (NVol* v : t->vols) if (v->mem) n += v->lay.bytes;
            c = t->pool == D3DPOOL_MANAGED ? ((t->pinned || (t->usage & D3DUSAGE_DYNAMIC)) ? 2 : t->bound ? 0 : 1) : t->pool == D3DPOOL_DEFAULT ? 3 : 4;
        }
        by[c] += n; if (n) ++cnt[c];
    }
    LeaveCriticalSection(&g_liveCs);
    auto mb = [&](int i) { return static_cast<unsigned>(by[i] >> 20); };
    Log("r4null mem by kind (MB/objects): managed tex used %u/%u, never bound %u/%u, pinned+dynamic %u/%u | default tex %u/%u | sysmem tex %u/%u | "
        "static buf %u/%u | dynamic buf %u/%u | pinned buf %u/%u | surfaces %u/%u",
        mb(0), cnt[0], mb(1), cnt[1], mb(2), cnt[2], mb(3), cnt[3], mb(4), cnt[4], mb(5), cnt[5], mb(6), cnt[6], mb(7), cnt[7], mb(8), cnt[8]);
}
// sweep every 60 frames: resources the game loaded but has not drawn (yet) are freed too, once old enough. Measured 07/12
// ("The Final Battle"): after bind-time freeing, 565 MB of never-bound managed textures and 206 MB of static buffers remained.
void Sweep() {
    if (!g_liveInit) return;
    InterlockedIncrement(&g_dlSweeps);
    EnterCriticalSection(&g_liveCs);
    for (NObj* o : *g_live) {
        if (o->kind == K_VB || o->kind == K_IB) {
            auto* b = static_cast<NBuf*>(o);
            if (b->trap) { MemGuard g; TrapCheck(b, "sweep", false); }   // late writes to blocks nobody locks again
            FreeBufCpu(b);
        } else if (o->kind != K_SURF) FreeTexCpu(static_cast<NTex*>(o));
    }
    LeaveCriticalSection(&g_liveCs);
}
DWORD g_devThread;   // thread that created the device (x87 set to PC24 there, like D3D9)
void FrameDone() {
    const uint32_t f = static_cast<uint32_t>(InterlockedIncrement(&g_frame));
    FreeConfig();
    {   // x87 check (08/12) + x87_mode_1312 (13/12): the DEVICE thread must stay PC24 + round to nearest as D3D9 left it after
        // CreateDevice (vanilla: Microsoft d3d9 sets it once, the game never changes it). Proven offline (agents\claude2\x87_mode_1312\
        // work\cwtest): GetThreadContext on a WoW64 thread that sits in a syscall loses its x87 control word ([sampler] enabled=1 put the
        // main thread to 037F = PC64 for whole missions, so every PC24/PC53 replace body went back to the exe).
        // [x87] main_thread: 0 = no check, 1 = set PC24/near back on the device thread (default), 2 = compare: check and log only (old).
        // Other presenting threads (loading screen thread, PC53 like in vanilla) are only counted. Old key [r4] null_force_pc24=1 = 1.
        static int s_mode = -1;
        if (s_mode < 0) { s_mode = IniInt("x87", "main_thread", 1); if (s_mode < 0 || s_mode > 2) s_mode = 1; if (s_mode == 2 && IniInt("r4", "null_force_pc24", 0)) s_mode = 1; }
        static uint32_t s_bad, s_logged, s_other, s_fixed;
        if (s_mode) {
            const unsigned cw = _control87(0, 0); const DWORD tid = GetCurrentThreadId();
            const bool dev = tid == g_devThread;
            if ((cw & _MCW_PC) != _PC_24 || (cw & _MCW_RC) != _RC_NEAR) {
                if (!dev) ++s_other;
                else {
                    ++s_bad;
                    if (s_mode == 1) { unsigned t = 0; _controlfp_s(&t, _MCW_EM, _MCW_EM); _controlfp_s(&t, _PC_24, _MCW_PC); _controlfp_s(&t, _RC_NEAR, _MCW_RC); ++s_fixed; }
                }
                if (s_logged < 10 || f % 600 == 0) { ++s_logged; Log("r4null: frame %u thread %lu (device thread %lu): x87 control %08X is not PC24/near (device thread %u frames, other threads %u)%s", f, tid, g_devThread, cw, s_bad, s_other, dev && s_mode == 1 ? " -> set back to PC24 ([x87] main_thread=1)" : dev ? "" : " (not the device thread: left as it is)"); }
            }
            if (f == 1 || f % 3600 == 0) {
                Log("r4null: frame %u x87 check: thread %lu (device thread %lu), control %08X, device thread off PC24 %u frames (set back %u), other threads %u", f, tid, g_devThread, cw, s_bad, s_fixed, s_other);
                Log("BSPCHECK x87_main_mode=%d x87_main_off=%u x87_main_fixed=%u x87_other_thread_frames=%u", s_mode, s_bad, s_fixed, s_other);
            }
        }
    }
    LogCaught();                      // HEAPREUSE: writers LateCatch recorded (null_late_catch)
    if (f % 60 == 0) RelSweep();      // HEAPREUSE: release hold check + expiry every 60 frames (with or without R6)
    if (g_freeCpu && f % 60 == 0) Sweep();
    if (f % 600 == 0) MemReport();
}
HRESULT STDMETHODCALLTYPE Dev_SetTexture(IDirect3DDevice9* self, DWORD st, IDirect3DBaseTexture9* t) {
    const int i = SamplerIndex(st); if (i < 0) return D3DERR_INVALIDCALL;
    NObj* o = Obj<NObj>(t);
    SetBound(D(self)->tex[i], o);
    FreeConfig();
    if (o && (o->kind == K_TEX || o->kind == K_CUBE || o->kind == K_VOLTEX)) { static_cast<NTex*>(o)->bound = true; if (g_freeCpu) FreeTexCpu(static_cast<NTex*>(o)); }
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_GetTextureStageState(IDirect3DDevice9* self, DWORD st, D3DTEXTURESTAGESTATETYPE t, DWORD* v) {
    if (!v || st >= 8 || static_cast<uint32_t>(t) >= 33) return D3DERR_INVALIDCALL; *v = D(self)->tss[st][t]; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_SetTextureStageState(IDirect3DDevice9* self, DWORD st, D3DTEXTURESTAGESTATETYPE t, DWORD v) {
    if (st >= 8 || static_cast<uint32_t>(t) >= 33) return D3DERR_INVALIDCALL; D(self)->tss[st][t] = v; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_GetSamplerState(IDirect3DDevice9* self, DWORD sm, D3DSAMPLERSTATETYPE t, DWORD* v) {
    const int i = SamplerIndex(sm); if (!v || i < 0 || static_cast<uint32_t>(t) >= 14) return D3DERR_INVALIDCALL; *v = D(self)->ss[i][t]; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_SetSamplerState(IDirect3DDevice9* self, DWORD sm, D3DSAMPLERSTATETYPE t, DWORD v) {
    const int i = SamplerIndex(sm); if (i < 0 || static_cast<uint32_t>(t) >= 14) return D3DERR_INVALIDCALL; D(self)->ss[i][t] = v; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_ValidateDevice(IDirect3DDevice9*, DWORD* n) { if (n) *n = 1; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetPaletteEntries(IDirect3DDevice9*, UINT, const PALETTEENTRY*) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetPaletteEntries(IDirect3DDevice9*, UINT, PALETTEENTRY* e) { if (e) memset(e, 0xFF, 256 * sizeof(PALETTEENTRY)); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetCurrentTexturePalette(IDirect3DDevice9* self, UINT p) { D(self)->palette = p; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetCurrentTexturePalette(IDirect3DDevice9* self, UINT* p) { if (!p) return D3DERR_INVALIDCALL; *p = D(self)->palette; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetScissorRect(IDirect3DDevice9* self, const RECT* r) { if (!r) return D3DERR_INVALIDCALL; D(self)->scissor = *r; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetScissorRect(IDirect3DDevice9* self, RECT* r) { if (!r) return D3DERR_INVALIDCALL; *r = D(self)->scissor; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetSoftwareVertexProcessing(IDirect3DDevice9* self, BOOL b) { D(self)->swvp = b; return D3D_OK; }
BOOL STDMETHODCALLTYPE Dev_GetSoftwareVertexProcessing(IDirect3DDevice9* self) { return D(self)->swvp; }
HRESULT STDMETHODCALLTYPE Dev_SetNPatchMode(IDirect3DDevice9* self, float n) { D(self)->npatch = n; return D3D_OK; }
float STDMETHODCALLTYPE Dev_GetNPatchMode(IDirect3DDevice9* self) { return D(self)->npatch; }
HRESULT STDMETHODCALLTYPE Dev_DrawPrimitive(IDirect3DDevice9*, D3DPRIMITIVETYPE, UINT, UINT) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_DrawIndexedPrimitive(IDirect3DDevice9*, D3DPRIMITIVETYPE, INT, UINT, UINT, UINT, UINT) { return D3D_OK; }
// D3D9: the UP draws leave stream 0 (and the index buffer) unset
HRESULT STDMETHODCALLTYPE Dev_DrawPrimitiveUP(IDirect3DDevice9* self, D3DPRIMITIVETYPE, UINT, const void*, UINT) {
    NDev* d = D(self); SetBound(d->vb[0], static_cast<NBuf*>(nullptr)); d->vbOff[0] = d->vbStride[0] = 0; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_DrawIndexedPrimitiveUP(IDirect3DDevice9* self, D3DPRIMITIVETYPE, UINT, UINT, UINT, const void*, D3DFORMAT, const void*, UINT) {
    NDev* d = D(self); SetBound(d->vb[0], static_cast<NBuf*>(nullptr)); d->vbOff[0] = d->vbStride[0] = 0; SetBound(d->ib, static_cast<NBuf*>(nullptr)); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_ProcessVertices(IDirect3DDevice9*, UINT, UINT, UINT, IDirect3DVertexBuffer9*, IDirect3DVertexDeclaration9*, DWORD) {
    static int n; if (n++ < 5) Log("r4null: ProcessVertices not emulated"); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreateVertexDeclaration(IDirect3DDevice9* self, const D3DVERTEXELEMENT9* e, IDirect3DVertexDeclaration9** out) {
    if (!e || !out) return D3DERR_INVALIDCALL;
    auto* d = Held(new NDecl(&vDecl, K_DECL, D(self)));
    for (int i = 0; i < 64; ++i) { d->el.push_back(e[i]); if (e[i].Stream == 0xFF) break; }
    *out = reinterpret_cast<IDirect3DVertexDeclaration9*>(d); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_SetVertexDeclaration(IDirect3DDevice9* self, IDirect3DVertexDeclaration9* x) { SetBound(D(self)->decl, Obj<NDecl>(x)); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetVertexDeclaration(IDirect3DDevice9* self, IDirect3DVertexDeclaration9** out) {
    if (!out) return D3DERR_INVALIDCALL; NDecl* x = D(self)->decl; if (x) AddRefPub(x); *out = reinterpret_cast<IDirect3DVertexDeclaration9*>(x); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_SetFVF(IDirect3DDevice9* self, DWORD f) { NDev* d = D(self); d->fvf = f; if (f) SetBound(d->decl, static_cast<NDecl*>(nullptr)); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetFVF(IDirect3DDevice9* self, DWORD* f) { if (!f) return D3DERR_INVALIDCALL; *f = D(self)->fvf; return D3D_OK; }
uint32_t CodeBytes(const DWORD* f) {
    const DWORD* p = f + 1;
    for (int guard = 0; guard < 262144; ++guard) {
        const DWORD t = *p;
        if (t == 0x0000FFFF) return static_cast<uint32_t>((p - f + 1) * 4);
        if ((t & 0xFFFF) == 0xFFFE) p += 1 + ((t >> 16) & 0x7FFF); else p += 1 + ((t >> 24) & 0x0F);
    }
    return 0;
}
HRESULT NewShader(NDev* dev, Kind k, const DWORD* fn, void** out) {
    if (!fn || !out) return D3DERR_INVALIDCALL;
    const uint32_t n = CodeBytes(fn); if (!n) return D3DERR_INVALIDCALL;
    auto* s = new NShader(k == K_VS ? static_cast<const void*>(&vVS) : static_cast<const void*>(&vPS), k, dev); HoldDev(s);
    s->code.assign(fn, fn + n / 4);
    *out = s; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreateVertexShader(IDirect3DDevice9* self, const DWORD* fn, IDirect3DVertexShader9** out) { return NewShader(D(self), K_VS, fn, reinterpret_cast<void**>(out)); }
HRESULT STDMETHODCALLTYPE Dev_SetVertexShader(IDirect3DDevice9* self, IDirect3DVertexShader9* s) { SetBound(D(self)->vs, Obj<NShader>(s)); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetVertexShader(IDirect3DDevice9* self, IDirect3DVertexShader9** out) {
    if (!out) return D3DERR_INVALIDCALL; NShader* s = D(self)->vs; if (s) AddRefPub(s); *out = reinterpret_cast<IDirect3DVertexShader9*>(s); return D3D_OK;
}
template <class T, size_t N> HRESULT SetC(T (*dst)[N], UINT start, const T* src, UINT n, UINT limit) {
    if (!src || start + n > limit) return D3DERR_INVALIDCALL; memcpy(dst[start], src, n * sizeof(T) * N); return D3D_OK;
}
template <class T, size_t N> HRESULT GetC(T (*src)[N], UINT start, T* dst, UINT n, UINT limit) {
    if (!dst || start + n > limit) return D3DERR_INVALIDCALL; memcpy(dst, src[start], n * sizeof(T) * N); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_SetVertexShaderConstantF(IDirect3DDevice9* self, UINT s, const float* c, UINT n) { return SetC(D(self)->vsF, s, c, n, 256); }
HRESULT STDMETHODCALLTYPE Dev_GetVertexShaderConstantF(IDirect3DDevice9* self, UINT s, float* c, UINT n) { return GetC(D(self)->vsF, s, c, n, 256); }
HRESULT STDMETHODCALLTYPE Dev_SetVertexShaderConstantI(IDirect3DDevice9* self, UINT s, const int* c, UINT n) { return SetC(D(self)->vsI, s, c, n, 16); }
HRESULT STDMETHODCALLTYPE Dev_GetVertexShaderConstantI(IDirect3DDevice9* self, UINT s, int* c, UINT n) { return GetC(D(self)->vsI, s, c, n, 16); }
HRESULT STDMETHODCALLTYPE Dev_SetVertexShaderConstantB(IDirect3DDevice9* self, UINT s, const BOOL* c, UINT n) { if (!c || s + n > 16) return D3DERR_INVALIDCALL; memcpy(D(self)->vsB + s, c, n * sizeof(BOOL)); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetVertexShaderConstantB(IDirect3DDevice9* self, UINT s, BOOL* c, UINT n) { if (!c || s + n > 16) return D3DERR_INVALIDCALL; memcpy(c, D(self)->vsB + s, n * sizeof(BOOL)); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetStreamSource(IDirect3DDevice9* self, UINT i, IDirect3DVertexBuffer9* b, UINT off, UINT stride) {
    if (i >= 16) return D3DERR_INVALIDCALL;
    NDev* d = D(self); SetBound(d->vb[i], Obj<NBuf>(b)); d->vbOff[i] = off; d->vbStride[i] = stride;
    if (NBuf* nb = Obj<NBuf>(b)) { nb->bound = true; if (g_neverLocked) NeverLockedBound(nb, i, off, stride); }
    FreeConfig(); if (g_freeCpu) FreeBufCpu(Obj<NBuf>(b));
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_GetStreamSource(IDirect3DDevice9* self, UINT i, IDirect3DVertexBuffer9** out, UINT* off, UINT* stride) {
    if (i >= 16 || !out || !off || !stride) return D3DERR_INVALIDCALL;
    NDev* d = D(self); if (d->vb[i]) AddRefPub(d->vb[i]); *out = reinterpret_cast<IDirect3DVertexBuffer9*>(d->vb[i]); *off = d->vbOff[i]; *stride = d->vbStride[i]; return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_SetStreamSourceFreq(IDirect3DDevice9* self, UINT i, UINT v) { if (i >= 16) return D3DERR_INVALIDCALL; D(self)->freq[i] = v; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetStreamSourceFreq(IDirect3DDevice9* self, UINT i, UINT* v) { if (i >= 16 || !v) return D3DERR_INVALIDCALL; *v = D(self)->freq[i]; return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_SetIndices(IDirect3DDevice9* self, IDirect3DIndexBuffer9* b) {
    SetBound(D(self)->ib, Obj<NBuf>(b));
    if (NBuf* nb = Obj<NBuf>(b)) nb->bound = true;
    FreeConfig(); if (g_freeCpu) FreeBufCpu(Obj<NBuf>(b));
    return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_GetIndices(IDirect3DDevice9* self, IDirect3DIndexBuffer9** out) {
    if (!out) return D3DERR_INVALIDCALL; NBuf* b = D(self)->ib; if (b) AddRefPub(b); *out = reinterpret_cast<IDirect3DIndexBuffer9*>(b); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_CreatePixelShader(IDirect3DDevice9* self, const DWORD* fn, IDirect3DPixelShader9** out) { return NewShader(D(self), K_PS, fn, reinterpret_cast<void**>(out)); }
HRESULT STDMETHODCALLTYPE Dev_SetPixelShader(IDirect3DDevice9* self, IDirect3DPixelShader9* s) { SetBound(D(self)->ps, Obj<NShader>(s)); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetPixelShader(IDirect3DDevice9* self, IDirect3DPixelShader9** out) {
    if (!out) return D3DERR_INVALIDCALL; NShader* s = D(self)->ps; if (s) AddRefPub(s); *out = reinterpret_cast<IDirect3DPixelShader9*>(s); return D3D_OK;
}
HRESULT STDMETHODCALLTYPE Dev_SetPixelShaderConstantF(IDirect3DDevice9* self, UINT s, const float* c, UINT n) { return SetC(D(self)->psF, s, c, n, 256); }
HRESULT STDMETHODCALLTYPE Dev_GetPixelShaderConstantF(IDirect3DDevice9* self, UINT s, float* c, UINT n) { return GetC(D(self)->psF, s, c, n, 256); }
HRESULT STDMETHODCALLTYPE Dev_SetPixelShaderConstantI(IDirect3DDevice9* self, UINT s, const int* c, UINT n) { return SetC(D(self)->psI, s, c, n, 16); }
HRESULT STDMETHODCALLTYPE Dev_GetPixelShaderConstantI(IDirect3DDevice9* self, UINT s, int* c, UINT n) { return GetC(D(self)->psI, s, c, n, 16); }
HRESULT STDMETHODCALLTYPE Dev_SetPixelShaderConstantB(IDirect3DDevice9* self, UINT s, const BOOL* c, UINT n) { if (!c || s + n > 16) return D3DERR_INVALIDCALL; memcpy(D(self)->psB + s, c, n * sizeof(BOOL)); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_GetPixelShaderConstantB(IDirect3DDevice9* self, UINT s, BOOL* c, UINT n) { if (!c || s + n > 16) return D3DERR_INVALIDCALL; memcpy(c, D(self)->psB + s, n * sizeof(BOOL)); return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_DrawRectPatch(IDirect3DDevice9*, UINT, const float*, const D3DRECTPATCH_INFO*) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_DrawTriPatch(IDirect3DDevice9*, UINT, const float*, const D3DTRIPATCH_INFO*) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_DeletePatch(IDirect3DDevice9*, UINT) { return D3D_OK; }
HRESULT STDMETHODCALLTYPE Dev_CreateQuery(IDirect3DDevice9* self, D3DQUERYTYPE t, IDirect3DQuery9** out) {
    static int n; if (n++ < 10) Log("r4null: CreateQuery(type %d%s)", t, out ? "" : ", support check");
    if (!QuerySize(t)) return D3DERR_NOTAVAILABLE;
    if (!out) return D3D_OK;
    auto* q = Held(new NQuery(&vQuery, K_QUERY, D(self))); q->type = t;
    *out = reinterpret_cast<IDirect3DQuery9*>(q); return D3D_OK;
}

// ------------------------------------------------------------------ vtables
#define RES_COMMON(v, I)                                                                                                     \
    v.AddRef = &M_AddRef<I>; v.Release = &M_Release<I>; v.GetDevice = &M_GetDevice<I>; v.SetPrivateData = &M_SetPrivateData<I>; \
    v.GetPrivateData = &M_GetPrivateData<I>; v.FreePrivateData = &M_FreePrivateData<I>
#define RES_PRIO(v, I) v.SetPriority = &M_SetPriority<I>; v.GetPriority = &M_GetPriority<I>; v.PreLoad = &M_PreLoad<I>
#define TEX_BASE(v, I)                                                                                                       \
    v.SetLOD = &Tex_SetLOD<I>; v.GetLOD = &Tex_GetLOD<I>; v.GetLevelCount = &Tex_GetLevelCount<I>;                           \
    v.SetAutoGenFilterType = &Tex_SetAutoGenFilterType<I>; v.GetAutoGenFilterType = &Tex_GetAutoGenFilterType<I>;            \
    v.GenerateMipSubLevels = &Tex_GenerateMipSubLevels<I>

void InitVtables() {
    static bool done; if (done) return; done = true;
    vSurf.QueryInterface = &Surf_QueryInterface; RES_COMMON(vSurf, IDirect3DSurface9); RES_PRIO(vSurf, IDirect3DSurface9);
    vSurf.GetType = &Surf_GetType; vSurf.GetContainer = &Surf_GetContainer; vSurf.GetDesc = &Surf_GetDesc; vSurf.LockRect = &Surf_LockRect;
    vSurf.UnlockRect = &Surf_UnlockRect; vSurf.GetDC = &Surf_GetDC; vSurf.ReleaseDC = &Surf_ReleaseDC;

    vVol.QueryInterface = &Vol_QueryInterface; RES_COMMON(vVol, IDirect3DVolume9);
    vVol.GetContainer = &Vol_GetContainer; vVol.GetDesc = &Vol_GetDesc; vVol.LockBox = &Vol_LockBox; vVol.UnlockBox = &Vol_UnlockBox;

    vTex.QueryInterface = &Tex_QueryInterface; RES_COMMON(vTex, IDirect3DTexture9); RES_PRIO(vTex, IDirect3DTexture9); TEX_BASE(vTex, IDirect3DTexture9);
    vTex.GetType = &Tex_GetType; vTex.GetLevelDesc = &Tex_GetLevelDesc; vTex.GetSurfaceLevel = &Tex_GetSurfaceLevel; vTex.LockRect = &Tex_LockRect;
    vTex.UnlockRect = &Tex_UnlockRect; vTex.AddDirtyRect = &Tex_AddDirtyRect;

    vCube.QueryInterface = &Cube_QueryInterface; RES_COMMON(vCube, IDirect3DCubeTexture9); RES_PRIO(vCube, IDirect3DCubeTexture9); TEX_BASE(vCube, IDirect3DCubeTexture9);
    vCube.GetType = &Cube_GetType; vCube.GetLevelDesc = &Cube_GetLevelDesc; vCube.GetCubeMapSurface = &Cube_GetCubeMapSurface; vCube.LockRect = &Cube_LockRect;
    vCube.UnlockRect = &Cube_UnlockRect; vCube.AddDirtyRect = &Cube_AddDirtyRect;

    vVolTex.QueryInterface = &VolTex_QueryInterface; RES_COMMON(vVolTex, IDirect3DVolumeTexture9); RES_PRIO(vVolTex, IDirect3DVolumeTexture9); TEX_BASE(vVolTex, IDirect3DVolumeTexture9);
    vVolTex.GetType = &VolTex_GetType; vVolTex.GetLevelDesc = &VolTex_GetLevelDesc; vVolTex.GetVolumeLevel = &VolTex_GetVolumeLevel; vVolTex.LockBox = &VolTex_LockBox;
    vVolTex.UnlockBox = &VolTex_UnlockBox; vVolTex.AddDirtyBox = &VolTex_AddDirtyBox;

    vVB.QueryInterface = &VB_QueryInterface; RES_COMMON(vVB, IDirect3DVertexBuffer9); RES_PRIO(vVB, IDirect3DVertexBuffer9);
    vVB.GetType = &VB_GetType; vVB.Lock = &VB_Lock; vVB.Unlock = &VB_Unlock; vVB.GetDesc = &VB_GetDesc;
    vIB.QueryInterface = &IB_QueryInterface; RES_COMMON(vIB, IDirect3DIndexBuffer9); RES_PRIO(vIB, IDirect3DIndexBuffer9);
    vIB.GetType = &IB_GetType; vIB.Lock = &IB_Lock; vIB.Unlock = &IB_Unlock; vIB.GetDesc = &IB_GetDesc;

    vDecl.QueryInterface = &Decl_QueryInterface; vDecl.AddRef = &M_AddRef<IDirect3DVertexDeclaration9>; vDecl.Release = &M_Release<IDirect3DVertexDeclaration9>;
    vDecl.GetDevice = &M_GetDevice<IDirect3DVertexDeclaration9>; vDecl.GetDeclaration = &Decl_GetDeclaration;
    vVS.QueryInterface = &VS_QueryInterface; vVS.AddRef = &M_AddRef<IDirect3DVertexShader9>; vVS.Release = &M_Release<IDirect3DVertexShader9>;
    vVS.GetDevice = &M_GetDevice<IDirect3DVertexShader9>; vVS.GetFunction = &Sh_GetFunction<IDirect3DVertexShader9>;
    vPS.QueryInterface = &PS_QueryInterface; vPS.AddRef = &M_AddRef<IDirect3DPixelShader9>; vPS.Release = &M_Release<IDirect3DPixelShader9>;
    vPS.GetDevice = &M_GetDevice<IDirect3DPixelShader9>; vPS.GetFunction = &Sh_GetFunction<IDirect3DPixelShader9>;
    vQuery.QueryInterface = &Q_QueryInterface; vQuery.AddRef = &M_AddRef<IDirect3DQuery9>; vQuery.Release = &M_Release<IDirect3DQuery9>;
    vQuery.GetDevice = &M_GetDevice<IDirect3DQuery9>; vQuery.GetType = &Q_GetType; vQuery.GetDataSize = &Q_GetDataSize; vQuery.Issue = &Q_Issue; vQuery.GetData = &Q_GetData;
    vSB.QueryInterface = &SB_QueryInterface; vSB.AddRef = &M_AddRef<IDirect3DStateBlock9>; vSB.Release = &M_Release<IDirect3DStateBlock9>;
    vSB.GetDevice = &M_GetDevice<IDirect3DStateBlock9>; vSB.Capture = &SB_Capture; vSB.Apply = &SB_Apply;
    vSC.QueryInterface = &SC_QueryInterface; vSC.AddRef = &M_AddRef<IDirect3DSwapChain9>; vSC.Release = &M_Release<IDirect3DSwapChain9>;
    vSC.Present = &SC_Present; vSC.GetFrontBufferData = &SC_GetFrontBufferData; vSC.GetBackBuffer = &SC_GetBackBuffer; vSC.GetRasterStatus = &SC_GetRasterStatus;
    vSC.GetDisplayMode = &SC_GetDisplayMode; vSC.GetDevice = &M_GetDevice<IDirect3DSwapChain9>; vSC.GetPresentParameters = &SC_GetPresentParameters;

    IDirect3DDevice9Vtbl& v = vDev;
    v.QueryInterface = &Dev_QueryInterface; v.AddRef = &M_AddRef<IDirect3DDevice9>; v.Release = &M_Release<IDirect3DDevice9>;
    v.TestCooperativeLevel = &Dev_TestCooperativeLevel; v.GetAvailableTextureMem = &Dev_GetAvailableTextureMem; v.EvictManagedResources = &Dev_EvictManagedResources;
    v.GetDirect3D = &Dev_GetDirect3D; v.GetDeviceCaps = &Dev_GetDeviceCaps; v.GetDisplayMode = &Dev_GetDisplayMode; v.GetCreationParameters = &Dev_GetCreationParameters;
    v.SetCursorProperties = &Dev_SetCursorProperties; v.SetCursorPosition = &Dev_SetCursorPosition; v.ShowCursor = &Dev_ShowCursor;
    v.CreateAdditionalSwapChain = &Dev_CreateAdditionalSwapChain; v.GetSwapChain = &Dev_GetSwapChain; v.GetNumberOfSwapChains = &Dev_GetNumberOfSwapChains;
    v.Reset = &Dev_Reset; v.Present = &Dev_Present; v.GetBackBuffer = &Dev_GetBackBuffer; v.GetRasterStatus = &Dev_GetRasterStatus;
    v.SetDialogBoxMode = &Dev_SetDialogBoxMode; v.SetGammaRamp = &Dev_SetGammaRamp; v.GetGammaRamp = &Dev_GetGammaRamp;
    v.CreateTexture = &Dev_CreateTexture; v.CreateVolumeTexture = &Dev_CreateVolumeTexture; v.CreateCubeTexture = &Dev_CreateCubeTexture;
    v.CreateVertexBuffer = &Dev_CreateVertexBuffer; v.CreateIndexBuffer = &Dev_CreateIndexBuffer; v.CreateRenderTarget = &Dev_CreateRenderTarget;
    v.CreateDepthStencilSurface = &Dev_CreateDepthStencilSurface; v.UpdateSurface = &Dev_UpdateSurface; v.UpdateTexture = &Dev_UpdateTexture;
    v.GetRenderTargetData = &Dev_GetRenderTargetData; v.GetFrontBufferData = &Dev_GetFrontBufferData; v.StretchRect = &Dev_StretchRect;
    v.ColorFill = &Dev_ColorFill; v.CreateOffscreenPlainSurface = &Dev_CreateOffscreenPlainSurface; v.SetRenderTarget = &Dev_SetRenderTarget;
    v.GetRenderTarget = &Dev_GetRenderTarget; v.SetDepthStencilSurface = &Dev_SetDepthStencilSurface; v.GetDepthStencilSurface = &Dev_GetDepthStencilSurface;
    v.BeginScene = &Dev_BeginScene; v.EndScene = &Dev_EndScene; v.Clear = &Dev_Clear; v.SetTransform = &Dev_SetTransform; v.GetTransform = &Dev_GetTransform;
    v.MultiplyTransform = &Dev_MultiplyTransform; v.SetViewport = &Dev_SetViewport; v.GetViewport = &Dev_GetViewport; v.SetMaterial = &Dev_SetMaterial;
    v.GetMaterial = &Dev_GetMaterial; v.SetLight = &Dev_SetLight; v.GetLight = &Dev_GetLight; v.LightEnable = &Dev_LightEnable; v.GetLightEnable = &Dev_GetLightEnable;
    v.SetClipPlane = &Dev_SetClipPlane; v.GetClipPlane = &Dev_GetClipPlane; v.SetRenderState = &Dev_SetRenderState; v.GetRenderState = &Dev_GetRenderState;
    v.CreateStateBlock = &Dev_CreateStateBlock; v.BeginStateBlock = &Dev_BeginStateBlock; v.EndStateBlock = &Dev_EndStateBlock;
    v.SetClipStatus = &Dev_SetClipStatus; v.GetClipStatus = &Dev_GetClipStatus; v.GetTexture = &Dev_GetTexture; v.SetTexture = &Dev_SetTexture;
    v.GetTextureStageState = &Dev_GetTextureStageState; v.SetTextureStageState = &Dev_SetTextureStageState; v.GetSamplerState = &Dev_GetSamplerState;
    v.SetSamplerState = &Dev_SetSamplerState; v.ValidateDevice = &Dev_ValidateDevice; v.SetPaletteEntries = &Dev_SetPaletteEntries;
    v.GetPaletteEntries = &Dev_GetPaletteEntries; v.SetCurrentTexturePalette = &Dev_SetCurrentTexturePalette; v.GetCurrentTexturePalette = &Dev_GetCurrentTexturePalette;
    v.SetScissorRect = &Dev_SetScissorRect; v.GetScissorRect = &Dev_GetScissorRect; v.SetSoftwareVertexProcessing = &Dev_SetSoftwareVertexProcessing;
    v.GetSoftwareVertexProcessing = &Dev_GetSoftwareVertexProcessing; v.SetNPatchMode = &Dev_SetNPatchMode; v.GetNPatchMode = &Dev_GetNPatchMode;
    v.DrawPrimitive = &Dev_DrawPrimitive; v.DrawIndexedPrimitive = &Dev_DrawIndexedPrimitive; v.DrawPrimitiveUP = &Dev_DrawPrimitiveUP;
    v.DrawIndexedPrimitiveUP = &Dev_DrawIndexedPrimitiveUP; v.ProcessVertices = &Dev_ProcessVertices; v.CreateVertexDeclaration = &Dev_CreateVertexDeclaration;
    v.SetVertexDeclaration = &Dev_SetVertexDeclaration; v.GetVertexDeclaration = &Dev_GetVertexDeclaration; v.SetFVF = &Dev_SetFVF; v.GetFVF = &Dev_GetFVF;
    v.CreateVertexShader = &Dev_CreateVertexShader; v.SetVertexShader = &Dev_SetVertexShader; v.GetVertexShader = &Dev_GetVertexShader;
    v.SetVertexShaderConstantF = &Dev_SetVertexShaderConstantF; v.GetVertexShaderConstantF = &Dev_GetVertexShaderConstantF;
    v.SetVertexShaderConstantI = &Dev_SetVertexShaderConstantI; v.GetVertexShaderConstantI = &Dev_GetVertexShaderConstantI;
    v.SetVertexShaderConstantB = &Dev_SetVertexShaderConstantB; v.GetVertexShaderConstantB = &Dev_GetVertexShaderConstantB;
    v.SetStreamSource = &Dev_SetStreamSource; v.GetStreamSource = &Dev_GetStreamSource; v.SetStreamSourceFreq = &Dev_SetStreamSourceFreq;
    v.GetStreamSourceFreq = &Dev_GetStreamSourceFreq; v.SetIndices = &Dev_SetIndices; v.GetIndices = &Dev_GetIndices;
    v.CreatePixelShader = &Dev_CreatePixelShader; v.SetPixelShader = &Dev_SetPixelShader; v.GetPixelShader = &Dev_GetPixelShader;
    v.SetPixelShaderConstantF = &Dev_SetPixelShaderConstantF; v.GetPixelShaderConstantF = &Dev_GetPixelShaderConstantF;
    v.SetPixelShaderConstantI = &Dev_SetPixelShaderConstantI; v.GetPixelShaderConstantI = &Dev_GetPixelShaderConstantI;
    v.SetPixelShaderConstantB = &Dev_SetPixelShaderConstantB; v.GetPixelShaderConstantB = &Dev_GetPixelShaderConstantB;
    v.DrawRectPatch = &Dev_DrawRectPatch; v.DrawTriPatch = &Dev_DrawTriPatch; v.DeletePatch = &Dev_DeletePatch; v.CreateQuery = &Dev_CreateQuery;
    // every slot must be set: a null slot would be a call to address 0
    const void* const* p = reinterpret_cast<const void* const*>(&vDev);
    for (size_t i = 0; i < sizeof vDev / sizeof(void*); ++i) if (!p[i]) Log("r4null: device vtable slot %u not set", static_cast<unsigned>(i));
}
// 07/12 debug: the game exits with 0xC0000005 in ntdll right after "r4null: device destroyed" (also with null_free_cpu=0).
// Log the first access violations: address, module+offset, and return addresses found on the stack (module+offset).
void ModOff(uintptr_t a, char* out, size_t n) {
    HMODULE m = nullptr; char path[MAX_PATH] = "?";
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(a), &m) && m) {
        GetModuleFileNameA(m, path, MAX_PATH);
        const char* b = strrchr(path, '\\'); snprintf(out, n, "%s+%X", b ? b + 1 : path, static_cast<unsigned>(a - reinterpret_cast<uintptr_t>(m)));
    } else snprintf(out, n, "%08X", static_cast<unsigned>(a));
}
// 08/12 (native-logic, AV at 0x1D4 in a WndProc from autostart.cpp:818): [r4] crash_dump=1 (default) also writes a minidump
// of the FIRST access violation to <game>\_ultra_tools\dumps\crash_<pid>_<tick>.dmp (dbghelp loaded on demand)
int g_crashDump = 1;
int g_stackFrames = 14;   // L 12/12: [crash] stack_frames (4..48) for the CRASH line
int g_crashFull = 0;   // L 11/12 (crash_a9ecb8): [r4] crash_dump_full=1 = MiniDumpWithFullMemory (whole heap, ~1-3 GB)
// 08/12 22:5x (coordinator: the handler itself raised an AV while writing on the laptop): dbghelp is loaded at device creation
// (no LoadLibrary inside the exception handler), the dump is written by its own thread while the faulting thread waits, only
// once per process (g_dumpState), and AVs raised on the dump thread (dbghelp probing memory) are ignored by CrashLog.
typedef BOOL(WINAPI* MiniDumpFn)(HANDLE, DWORD, HANDLE, int, void*, void*, void*);
MiniDumpFn g_miniDump; volatile LONG g_dumpState; volatile DWORD g_dumpThread;
struct DumpJob { DWORD tid; EXCEPTION_POINTERS* ep; char path[MAX_PATH]; BOOL ok; bool smallDump; bool exitJob; };   // exitJob: static, owner logs it
void CrashDumpInit(bool force = false) {
    if (!g_crashDump && !force) return;
    static SRWLOCK initLock = SRWLOCK_INIT;
    AcquireSRWLockExclusive(&initLock);
    if (g_miniDump) { ReleaseSRWLockExclusive(&initLock); return; }
    if (HMODULE dh = LoadLibraryA("dbghelp.dll")) g_miniDump = reinterpret_cast<MiniDumpFn>(GetProcAddress(dh, "MiniDumpWriteDump"));
    ReleaseSRWLockExclusive(&initLock);
    if (!g_miniDump) Log("r4null: crash_dump: dbghelp MiniDumpWriteDump not available");
}
DWORD WINAPI DumpThread(void* p) {
    static SRWLOCK writer = SRWLOCK_INIT;
    AcquireSRWLockExclusive(&writer);
    auto* j = static_cast<DumpJob*>(p); g_dumpThread = GetCurrentThreadId();
    HANDLE f = CreateFileA(j->path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (f == INVALID_HANDLE_VALUE) {   // game folder not writable (Program Files): fall back to %TEMP%
        char tmp[MAX_PATH]; GetTempPathA(MAX_PATH, tmp); const char* b = strrchr(j->path, '\\');
        char name[MAX_PATH]; snprintf(name, sizeof name, "%s", b ? b + 1 : "bsp_crash.dmp");
        snprintf(j->path, sizeof j->path, "%s%s", tmp, name);
        f = CreateFileA(j->path, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    }
    if (f != INVALID_HANDLE_VALUE) {
        struct { DWORD tid; EXCEPTION_POINTERS* ep; BOOL client; } info{j->tid, j->ep, FALSE};   // MINIDUMP_EXCEPTION_INFORMATION
        int type = !j->ep ? (0x2 | 0x1000 | 0x4) : g_crashFull ? (0x2 | 0x1000) : (0x1 | 0x40 | 0x1000);
        if (j->smallDump) type = 0x1 | 0x40 | 0x1000;   // L 12/12: [crash] max_full_dumps reached or disk short: stacks + data segments + referenced memory only   // full: WithFullMemory | WithThreadInfo; else WithDataSegs | WithIndirectlyReferencedMemory | WithThreadInfo
        j->ok = g_miniDump(GetCurrentProcess(), GetCurrentProcessId(), f, type, j->ep ? &info : nullptr, nullptr, nullptr);
        CloseHandle(f);
    }
    if (!j->ep && !j->exitJob) {
        Log("HEAPCHECK full dump %s: %s", j->ok ? "written" : "FAILED", j->path);
        VirtualFree(j, 0, MEM_RELEASE);
    }
    g_dumpThread = 0;
    ReleaseSRWLockExclusive(&writer);
    return 0;
}
void WriteCrashDump(EXCEPTION_POINTERS* e, DWORD tid = 0) {   // tid: the faulting thread when called from a helper thread
    // L 13/12: one dump for the first access violation AND one for the crash that ends the game (last = true), unless both are the same fault: a fault somebody
    // handled (fade_watch 13/12 17:00:41) had used up the only dump 9 s before the real crash.
    static volatile LONG lastState; static const void* volatile firstAt;
    if (!g_crashDump || !g_miniDump) return;
    const DWORD who = tid ? tid : GetCurrentThreadId();
    const void* const at = e->ExceptionRecord->ExceptionAddress;
    const bool last = tid != 0;
    if (InterlockedCompareExchange(&g_dumpState, 1, 0) == 0) firstAt = at;
    else if (!last || firstAt == at || InterlockedCompareExchange(&lastState, 1, 0) != 0) return;
    static DumpJob jobs[2]; DumpJob& j = jobs[firstAt == at ? 0 : 1]; j.tid = who; j.ep = e; j.ok = FALSE;
    char name[64]; snprintf(name, sizeof name, "crash_%lu_%lu.dmp", GetCurrentProcessId(), GetTickCount());
    j.smallDump = ultra::DumpPath(name, j.path, sizeof j.path);   // L 12/12: [crash] dump_dir / max_full_dumps / min_free_gb
    HANDLE h = CreateThread(nullptr, 0, &DumpThread, &j, 0, nullptr);
    if (!h) { Log("CRASH dump: CreateThread failed (%lu)", GetLastError()); return; }
    const DWORD w = WaitForSingleObject(h, g_crashFull ? 180000 : 30000); CloseHandle(h);
    Log("CRASH dump %s: %s", w != WAIT_OBJECT_0 ? "TIMED OUT" : j.ok ? "written" : "FAILED", j.path);
    g_dumpState = 2;
}
// One crash line: kind, thread, module+offset, (AV: read/write address), DLL build stamp, executable addresses on the stack.
// DX11 12/12 (coordinator: A19i "game gone, no CRASH line"; the logger itself faulted): hardened at the root.
//  1. A MINIMAL line is written first ("CRASH-MIN ..."): kind, code, address, AV read/write + target, thread, DLL md5. Built by
//     hand (no printf), written by CrashWrite (WriteFile on a handle opened at install: no lock, no CRT stream, no heap).
//  2. Only then the optional parts: buffered log lines (LogSync), fault-region description (VirtualQuery only), the stack walk.
//  3. Every read of foreign memory is checked first (VirtualQuery: committed, readable, not PAGE_GUARD / NOACCESS; IsBadReadPtr
//     is gone: it faults on purpose, re-enters this handler and clears stack guard pages) and the walk runs inside __try, so
//     memory decommitted meanwhile by another thread ends the walk instead of the process.
//  4. A fault raised while this thread is already logging a fault is ignored (t_inCrash), no recursion.
//  5. No heap anywhere: stack buffers, snprintf into them, CrashWrite.
thread_local int t_inCrash;
char* PutS(char* p, char* e, const char* s) { while (*s && p < e) *p++ = *s++; return p; }
char* PutH(char* p, char* e, unsigned v) { for (int s = 28; s >= 0 && p < e; s -= 4) *p++ = "0123456789ABCDEF"[(v >> s) & 15]; return p; }
char* PutU(char* p, char* e, unsigned v) { char t[12]; int n = 0; do { t[n++] = char('0' + v % 10); v /= 10; } while (v); while (n && p < e) *p++ = t[--n]; return p; }
bool Readable(const void* a, MEMORY_BASIC_INFORMATION& m) {   // VirtualQuery never faults
    if (!VirtualQuery(a, &m, sizeof m) || m.State != MEM_COMMIT || (m.Protect & (PAGE_GUARD | PAGE_NOACCESS))) return false;
    return (m.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)) != 0;
}
// "[hh:mm:ss.mmm] " + body + CRLF in one WriteFile (same format as Log lines: crash_symbolize / judges parse them)
void CrashOut(const char* body, int n) {
    char line[1600]; SYSTEMTIME t; GetLocalTime(&t);
    char* p = line; char* e = line + sizeof line - 2;
    p = PutS(p, e, "["); if (t.wHour < 10) *p++ = '0'; p = PutU(p, e, t.wHour); p = PutS(p, e, ":"); if (t.wMinute < 10) *p++ = '0'; p = PutU(p, e, t.wMinute);
    p = PutS(p, e, ":"); if (t.wSecond < 10) *p++ = '0'; p = PutU(p, e, t.wSecond); p = PutS(p, e, ".");
    if (t.wMilliseconds < 100) *p++ = '0'; if (t.wMilliseconds < 10) *p++ = '0'; p = PutU(p, e, t.wMilliseconds); p = PutS(p, e, "] ");
    for (int i = 0; i < n && p < e; ++i) *p++ = body[i];
    *p++ = '\r'; *p++ = '\n';
    ultra::CrashWrite(line, static_cast<size_t>(p - line));
}
// executable addresses on the faulting stack -> out[], at most maxFrames. Checked reads, region cached, inside __try.
int WalkStack(const uintptr_t* sp, uintptr_t* out, int maxFrames) {
    int found = 0;
    __try {
        MEMORY_BASIC_INFORMATION rm{}; const uint8_t* rEnd = nullptr;
        for (int i = 0; i < 1200 && found < maxFrames; ++i) {
            const uint8_t* a = reinterpret_cast<const uint8_t*>(sp + i);
            if (!rEnd || a + sizeof(uintptr_t) > rEnd) {
                if (!Readable(a, rm)) break;
                rEnd = static_cast<const uint8_t*>(rm.BaseAddress) + rm.RegionSize;
                if (a + sizeof(uintptr_t) > rEnd) break;
            }
            const uintptr_t v = sp[i];
            MEMORY_BASIC_INFORMATION mi;
            if (!VirtualQuery(reinterpret_cast<void*>(v), &mi, sizeof mi) || mi.State != MEM_COMMIT || !(mi.Protect & (PAGE_EXECUTE_READ | PAGE_EXECUTE | PAGE_EXECUTE_READWRITE))) continue;
            out[found++] = v;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    return found;
}
void LogCrashLine(const char* kind, EXCEPTION_POINTERS* e) {
    if (t_inCrash) return;
    t_inCrash = 1;
    const DWORD code = e->ExceptionRecord->ExceptionCode;
    const bool av = code == EXCEPTION_ACCESS_VIOLATION && e->ExceptionRecord->NumberParameters >= 2;
    const unsigned faultAt = static_cast<unsigned>(reinterpret_cast<uintptr_t>(e->ExceptionRecord->ExceptionAddress));
    const uintptr_t target = av ? e->ExceptionRecord->ExceptionInformation[1] : 0;
    {   // 1. minimal line, before anything that can fail
        char m[200]; char* p = m; char* q = m + sizeof m;
        p = PutS(p, q, "CRASH-MIN "); p = PutS(p, q, kind); p = PutS(p, q, " code "); p = PutH(p, q, code); p = PutS(p, q, " at "); p = PutH(p, q, faultAt);
        if (av) { p = PutS(p, q, e->ExceptionRecord->ExceptionInformation[0] ? " write " : " read "); p = PutH(p, q, static_cast<unsigned>(target)); }
        p = PutS(p, q, " thread "); p = PutU(p, q, GetCurrentThreadId()); p = PutS(p, q, " md5 "); p = PutH(p, q, ultra::g_self_md5);
        CrashOut(m, static_cast<int>(p - m));
    }
    ultra::LogSync();   // 2. older buffered lines ([log] async=1) before the detailed line
    char at[160], buf[1400]; ModOff(faultAt, at, sizeof at);
    unsigned stamp = 0; HMODULE self = nullptr;   // build stamp of this DLL (own image: always readable)
    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(&LogCrashLine), &self) && self) {
        auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(self);
        stamp = reinterpret_cast<const IMAGE_NT_HEADERS*>(reinterpret_cast<const uint8_t*>(self) + dos->e_lfanew)->FileHeader.TimeDateStamp;
    }
    int len;
    if (av)
        len = snprintf(buf, sizeof buf, "CRASH %s thread %lu at %s (%s %08X) build %08X stack:", kind, GetCurrentThreadId(), at,
                       e->ExceptionRecord->ExceptionInformation[0] ? "write" : "read", static_cast<unsigned>(target), stamp);
    else
        len = snprintf(buf, sizeof buf, "CRASH %s code %08lX thread %lu at %s build %08X eax=%08lX ecx=%08lX edx=%08lX esp=%08lX ebp=%08lX stack:", kind, code,
                       GetCurrentThreadId(), at, stamp, e->ContextRecord->Eax, e->ContextRecord->Ecx, e->ContextRecord->Edx, e->ContextRecord->Esp, e->ContextRecord->Ebp);
    if (len < 0) len = 0;
    if (av) {   // L 12/12: which region the faulting address is in (VirtualQuery only, no reads)
        MEMORY_BASIC_INFORMATION fm{};
        if (VirtualQuery(reinterpret_cast<const void*>(target), &fm, sizeof fm)) {
            MEMORY_BASIC_INFORMATION am{}; SIZE_T total = 0;
            for (const uint8_t* r = static_cast<const uint8_t*>(fm.AllocationBase); r && VirtualQuery(r, &am, sizeof am) && am.AllocationBase == fm.AllocationBase && total < (1u << 30); r += am.RegionSize)
                total += am.RegionSize;
            const int k = snprintf(buf + len, sizeof buf - len, " fault-region alloc %p size %lX (region %p size %lX prot %lX state %lX type %lX)",
                                   fm.AllocationBase, static_cast<unsigned long>(total), fm.BaseAddress, static_cast<unsigned long>(fm.RegionSize), fm.Protect, fm.State, fm.Type);
            if (k > 0) len += k;
        }
    }
    uintptr_t frames[48]; const int nf = WalkStack(reinterpret_cast<const uintptr_t*>(e->ContextRecord->Esp), frames, g_stackFrames);
    for (int i = 0; i < nf; ++i) {
        if (len >= static_cast<int>(sizeof buf) - 200) {   // full line -> write it, continue on the next
            CrashOut(buf, len);
            len = snprintf(buf, sizeof buf, "CRASH stack (cont) thread %lu:", GetCurrentThreadId()); if (len < 0) len = 0;
        }
        char m[160]; ModOff(frames[i], m, sizeof m);
        const int k = snprintf(buf + len, sizeof buf - len, " %s", m); if (k > 0) len += k;
    }
    // DX11 12/12: the DLL's MD5 id at the END (crash_symbolize's regex ends at "stack:(.*)"); a lone CRASH line names its DLL
    if (len < static_cast<int>(sizeof buf) - 16) { const int k = snprintf(buf + len, sizeof buf - len, " md5 %08X", ultra::g_self_md5); if (k > 0) len += k; }
    CrashOut(buf, len);
    t_inCrash = 0;
}
// DX11 11/12 (user game exited silently 13:46 after Alt+Tab): stack overflow, /GS, illegal instruction and FP faults were not
// logged (AV only). First chance: logged, own quota of 3 each kind; the dump is written by the unhandled filter below.
bool OtherFatal(DWORD c) {
    return c == EXCEPTION_STACK_OVERFLOW || c == 0xC0000409 || c == EXCEPTION_ILLEGAL_INSTRUCTION || c == EXCEPTION_PRIV_INSTRUCTION ||
           c == EXCEPTION_INT_DIVIDE_BY_ZERO || (c >= EXCEPTION_FLT_DENORMAL_OPERAND && c <= EXCEPTION_FLT_UNDERFLOW) ||
           c == 0xC00002B4 || c == 0xC00002B5;   // STATUS_FLOAT_MULTIPLE_FAULTS / _TRAPS
}
void RawExitLine(const char* what, unsigned code, void* caller);
LONG CALLBACK CrashLog(EXCEPTION_POINTERS* e) {
    static volatile LONG n, nOther;
    if (g_dumpThread && GetCurrentThreadId() == g_dumpThread) return EXCEPTION_CONTINUE_SEARCH;   // dbghelp probing memory
    const DWORD code = e->ExceptionRecord->ExceptionCode;
    if (ultra::t_safeProbe > 0 && code == EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;   // SafeCopy / port run: handled by its own __except
    if (t_inCrash) return EXCEPTION_CONTINUE_SEARCH;   // DX11 12/12: a fault inside the crash logger itself (its own __try handles it)
    // L 13/12 (LG 04:04, TRN9: game gone without any line): out of stack, the normal log line (4 KB+ of locals) kills the process silently.
    // One raw line first: "EXIT STACK_OVERFLOW code <esp> caller <address>" in crash_unhandled.txt; needs < 1 KB, see ReserveCrashStack.
    if (code == EXCEPTION_STACK_OVERFLOW) RawExitLine("STACK_OVERFLOW", e->ContextRecord->Esp, e->ExceptionRecord->ExceptionAddress);
    if (code == EXCEPTION_ACCESS_VIOLATION) {
        if (InterlockedIncrement(&n) > 3) return EXCEPTION_CONTINUE_SEARCH;
        LogCrashLine("AV", e);
        ckpt::Dump("crash-av");
        if (g_crashDump && n == 1) WriteCrashDump(e);
    } else if (OtherFatal(code) && InterlockedIncrement(&nOther) <= 3) {
        LogCrashLine("EXC (first chance)", e);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
// DX11 11/12: the exe installs its own unhandled filter at init (0x4259D0 -> 0x4255C0: SetUnhandledExceptionFilter(0);
// TerminateProcess(self, 1)), so an exception nobody handles kills the game with no log, no WER and no atexit. The exe's
// import of SetUnhandledExceptionFilter is redirected: whatever filter the exe sets, ours runs first (log + minidump +
// FlushReports("crash")), then calls the exe's filter as before.
using SetUefFn = LPTOP_LEVEL_EXCEPTION_FILTER(WINAPI*)(LPTOP_LEVEL_EXCEPTION_FILTER);
SetUefFn g_realSetUef;
LPTOP_LEVEL_EXCEPTION_FILTER volatile g_exeFilter;
// [crash] no_gpf_box=1 (test copies only, default 0): no Windows error box and no game crash box; after our
// UNHANDLED line + dump the process ends itself, so an unattended run never hangs on a dialog (LG 17:32, 11/12).
volatile LONG g_noGpfBox;
volatile LONG g_uhDone;   // the first crashing thread's line + helper (CRASH line, dump) are finished
// DX11 11/12 review: the faulting thread may be out of stack (C00000FD) or hold the Log / heap / report locks, so it does only
// (a) one minimal line with a static buffer, hex by hand and a raw WriteFile to crash_unhandled.txt next to the exe; the stack
// walk, minidump and FlushReports run on (b) a helper thread with its own stack, waited for at most 10 s; then (c) the exe's
// filter runs whether or not the helper finished.
char g_uhPath[MAX_PATH];
char g_uhBuf[96];
DWORD g_uhTid;
char* Hex8(char* p, unsigned v) { for (int s = 28; s >= 0; s -= 4) *p++ = "0123456789ABCDEF"[(v >> s) & 15]; return p; }
DWORD WINAPI UnhandledHelper(void* arg) {
    auto* e = static_cast<EXCEPTION_POINTERS*>(arg);
    ckpt::Dump("unhandled");
    LogCrashLine("UNHANDLED", e);   // reads the faulting thread's stack memory from here; does not use that stack
    Log("CRASH UNHANDLED thread %lu: exe filter %08X runs next (exe 0x4255C0 = TerminateProcess(self, 1))", g_uhTid,
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(g_exeFilter)));
    if (g_crashDump) WriteCrashDump(e, g_uhTid);   // once per process: skipped when an AV already wrote one
    FlushReports("crash");
    return 0;
}
LONG WINAPI OurUnhandled(EXCEPTION_POINTERS* e) {
    static volatile LONG once;
    if (InterlockedIncrement(&once) == 1) {
        g_uhTid = GetCurrentThreadId();
        char* p = g_uhBuf;   // "UNHANDLED code XXXXXXXX at XXXXXXXX tid XXXXXXXX\r\n" - no CRT, no locks
        for (const char* s = "UNHANDLED code "; *s; ) *p++ = *s++;
        p = Hex8(p, e->ExceptionRecord->ExceptionCode);
        for (const char* s = " at "; *s; ) *p++ = *s++;
        p = Hex8(p, static_cast<unsigned>(reinterpret_cast<uintptr_t>(e->ExceptionRecord->ExceptionAddress)));
        for (const char* s = " tid "; *s; ) *p++ = *s++;
        p = Hex8(p, g_uhTid); *p++ = '\r'; *p++ = '\n';
        ultra::entry::OnCrash(e->ExceptionRecord->ExceptionCode, static_cast<unsigned>(reinterpret_cast<uintptr_t>(e->ExceptionRecord->ExceptionAddress)), g_uhBuf);
        HANDLE h = CreateFileA(g_uhPath, FILE_APPEND_DATA, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (h != INVALID_HANDLE_VALUE) { DWORD w; WriteFile(h, g_uhBuf, static_cast<DWORD>(p - g_uhBuf), &w, nullptr); CloseHandle(h); }
        if (HANDLE t = CreateThread(nullptr, 256 * 1024, &UnhandledHelper, e, 0, nullptr)) { WaitForSingleObject(t, 10000); CloseHandle(t); }
        InterlockedExchange(&g_uhDone, 1);
    } else if (g_noGpfBox) {
        // DX11 review 71A744C5: a second thread crashing at the same time must not end the process while the first
        // thread's helper is still writing its dump; wait for it (at most ~10 s, as the first thread does).
        for (int i = 0; i < 200 && !g_uhDone; ++i) Sleep(50);
    }
    if (g_noGpfBox) TerminateProcess(GetCurrentProcess(), e->ExceptionRecord->ExceptionCode);
    const LPTOP_LEVEL_EXCEPTION_FILTER f = g_exeFilter;
    return f ? f(e) : EXCEPTION_CONTINUE_SEARCH;
}
LPTOP_LEVEL_EXCEPTION_FILTER WINAPI HookedSetUef(LPTOP_LEVEL_EXCEPTION_FILTER f) {
    const LPTOP_LEVEL_EXCEPTION_FILTER prev = g_exeFilter;
    g_exeFilter = f;
    g_realSetUef(f ? &OurUnhandled : nullptr);   // the exe's SetUnhandledExceptionFilter(0) in its own filter still clears it
    return prev;
}
// 11/12 (auto-test: game_cm_base silent exit 15:40:16, exit code 0xFFFFFFFF, no CRASH line, no logged kill): record every
// exit the exe asks for itself, so a silent exit is either an "EXIT ..." line in crash_unhandled.txt (in-process: code +
// caller) or nothing (external kill). Same raw write as OurUnhandled: static buffer, no CRT, no locks.
using ExitProcessFn = void (WINAPI*)(UINT);
using TerminateProcessFn = BOOL (WINAPI*)(HANDLE, UINT);
ExitProcessFn g_realExitProcess;
TerminateProcessFn g_realTerminateProcess;
char g_exBuf[96];
void RawExitLine(const char* what, unsigned code, void* caller) {
    static volatile LONG busy;
    if (InterlockedExchange(&busy, 1)) return;
    char* p = g_exBuf;   // "EXIT <what> code XXXXXXXX caller XXXXXXXX tid XXXXXXXX\r\n"
    for (const char* s = "EXIT "; *s; ) *p++ = *s++;
    for (const char* s = what; *s && p < g_exBuf + 40; ) *p++ = *s++;
    for (const char* s = " code "; *s; ) *p++ = *s++;
    p = Hex8(p, code);
    for (const char* s = " caller "; *s; ) *p++ = *s++;
    p = Hex8(p, static_cast<unsigned>(reinterpret_cast<uintptr_t>(caller)));
    for (const char* s = " tid "; *s; ) *p++ = *s++;
    p = Hex8(p, GetCurrentThreadId()); *p++ = 13; *p++ = 10;
    HANDLE h = CreateFileA(g_uhPath, FILE_APPEND_DATA, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) { DWORD w; WriteFile(h, g_exBuf, static_cast<DWORD>(p - g_exBuf), &w, nullptr); CloseHandle(h); }
    InterlockedExchange(&busy, 0);
}
void WINAPI HookedExitProcess(UINT code) {
    ultra::entry::Quitting();
    ultra::entryinput::Report();
    ultra::entrypad::Report();   // finish8
    RawExitLine("ExitProcess", code, _ReturnAddress());
    BSP_CKPT(kExitProcess, code, 0);
    ckpt::Dump("exitprocess");
    g_realExitProcess(code);
}
BOOL WINAPI HookedTerminateProcess(HANDLE proc, UINT code) {
    if (proc == GetCurrentProcess() || GetProcessId(proc) == GetCurrentProcessId())
        { RawExitLine("TerminateProcess(self)", code, _ReturnAddress()); BSP_CKPT(kTermSelf, code, 0); ckpt::Dump("terminateprocess"); }
    return g_realTerminateProcess(proc, code);
}
void InstallExitTrace() {
    HMODULE k = GetModuleHandleA("kernel32.dll");
    g_realExitProcess = reinterpret_cast<ExitProcessFn>(GetProcAddress(k, "ExitProcess"));
    g_realTerminateProcess = reinterpret_cast<TerminateProcessFn>(GetProcAddress(k, "TerminateProcess"));
    if (!g_realExitProcess || !g_realTerminateProcess) { Log("crash: exit trace: kernel32 exports not found"); return; }
    const bool e1 = PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realExitProcess), reinterpret_cast<void*>(&HookedExitProcess));
    const bool e2 = PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realTerminateProcess), reinterpret_cast<void*>(&HookedTerminateProcess));
    Log("crash: exit trace (exe imports ExitProcess %s, TerminateProcess %s) -> EXIT lines in crash_unhandled.txt",
        e1 ? "redirected" : "NOT FOUND", e2 ? "redirected" : "NOT FOUND");
}
void InstallUnhandledHook() {
    g_realSetUef = reinterpret_cast<SetUefFn>(GetProcAddress(GetModuleHandleA("kernel32.dll"), "SetUnhandledExceptionFilter"));
    if (!g_realSetUef) { Log("crash: SetUnhandledExceptionFilter not found"); return; }
    GetModuleFileNameA(nullptr, g_uhPath, MAX_PATH);
    if (char* sl = strrchr(g_uhPath, '\\')) strcpy_s(sl + 1, MAX_PATH - (sl + 1 - g_uhPath), "crash_unhandled.txt");
    const bool iat = PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realSetUef), reinterpret_cast<void*>(&HookedSetUef));
    g_exeFilter = g_realSetUef(&OurUnhandled);   // the filter set so far (the exe's, if its init already ran)
    Log("crash: unhandled filter wrapped (exe import %s, current exe filter %08X)", iat ? "redirected" : "NOT FOUND",
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(g_exeFilter)));
    InstallExitTrace();
}
}  // namespace

// 11/12 (auto-test: 3 silent exits 0xFFFFFFFF on main, each with the DLL's atexit summaries = an in-process ExitProcess):
// ExitProcess runs DLL_PROCESS_DETACH on the thread that called it, so the stack here names the caller whatever route it
// took (exe, CRT exit, another DLL, ntdll). One raw line "EXITSTACK tid T: mod+off mod+off ..." to crash_unhandled.txt;
// loader lock is held by this same thread, GetModuleHandleExA / GetModuleFileNameA are safe here; no CRT, no Log.
void OnProcessDetach() {
    ckpt::Dump("detach");
    if (!g_uhPath[0]) return;
    static char line[1400];
    void* frames[40];
    const USHORT n = RtlCaptureStackBackTrace(1, 40, frames, nullptr);
    char* p = line;
    for (const char* s = "EXITSTACK tid "; *s; ) *p++ = *s++;
    p = Hex8(p, GetCurrentThreadId()); *p++ = ':';
    for (USHORT i = 0; i < n && p < line + sizeof line - 64; ++i) {
        *p++ = ' ';
        HMODULE m = nullptr; char path[MAX_PATH]; const char* name = "?";
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               static_cast<LPCSTR>(frames[i]), &m) && m && GetModuleFileNameA(m, path, MAX_PATH)) {
            name = path; for (const char* q = path; *q; ++q) if (*q == 92 || *q == 47) name = q + 1;
        }
        for (const char* s = name; *s && p < line + sizeof line - 24; ) *p++ = *s++;
        *p++ = '+';
        p = Hex8(p, static_cast<unsigned>(reinterpret_cast<uintptr_t>(frames[i]) - reinterpret_cast<uintptr_t>(m)));
    }
    *p++ = 13; *p++ = 10;
    HANDLE h = CreateFileA(g_uhPath, FILE_APPEND_DATA, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h != INVALID_HANDLE_VALUE) { DWORD w; WriteFile(h, line, static_cast<DWORD>(p - line), &w, nullptr); CloseHandle(h); }
}

void WriteFullDump(const char* tag) {
    CrashDumpInit(true);
    if (!g_miniDump) return;
    auto* job = static_cast<DumpJob*>(VirtualAlloc(nullptr, sizeof(DumpJob), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!job) { Log("HEAPCHECK dump job allocation failed"); return; }
    static SRWLOCK pathLock = SRWLOCK_INIT;
    static ULONGLONG lastTick;
    AcquireSRWLockExclusive(&pathLock);
    const auto tick = (std::max)(GetTickCount64(), lastTick + 1);
    lastTick = tick;
    ReleaseSRWLockExclusive(&pathLock);
    char name[64]; snprintf(name, sizeof name, "heapcheck_%lu_%llu.dmp", GetCurrentProcessId(), tick);
    job->smallDump = ultra::DumpPath(name, job->path, sizeof job->path);   // L 12/12: [crash] dump_dir / max_full_dumps / min_free_gb
    HANDLE thread = CreateThread(nullptr, 0, DumpThread, job, 0, nullptr);
    if (thread) CloseHandle(thread);
    else { Log("%s dump thread creation failed (%lu)", tag, GetLastError()); VirtualFree(job, 0, MEM_RELEASE); }
}

// 11/12 (game_allon died 5 s into startup with no CRASH line: the logger was installed in CreateDevice, after the fault)
// now called first in UltraInit, so startup crashes get a CRASH line + dump too. Idempotent.
// At init only the unhandled-exception wrapper (fires only when nothing handles the fault: no false CRASH lines from
// startup code that catches its own AVs). The first-chance VEH logger and dbghelp come in CreateDevice, as before.
// ---- [crash] exit_log (default 1; L 12/12, user crash Midway 01:34): the engine ends some fatal errors with exit(1)
// (e.g. an effect template created mid-mission): no exception, so no CRASH line and no dump. Hook the exe's ExitProcess
// import: a NON-ZERO code logs "EXIT code N" + the caller's stack and writes a small dump (stacks + data, [crash] dump_dir),
// then exits exactly as before. Exit code 0 (normal quit) is untouched.
using ExitFn = VOID(WINAPI*)(UINT);
ExitFn g_realExit;
VOID WINAPI ExitHook(UINT code) {
    static volatile LONG once;
    if (code != 0 && !InterlockedExchange(&once, 1)) {
        char buf[1400]; int len = snprintf(buf, sizeof buf, "EXIT code %u (non-zero: the game ended itself) tid %lu stack:", code, GetCurrentThreadId());
        void* fr[40]; const USHORT n = RtlCaptureStackBackTrace(1, 40, fr, nullptr);
        for (USHORT i = 0; i < n && len < static_cast<int>(sizeof buf) - 48; ++i) {
            char m[160]; ModOff(reinterpret_cast<uintptr_t>(fr[i]), m, sizeof m); len += snprintf(buf + len, sizeof buf - len, " %s", m);
        }
        Log("%s", buf);
        ultra::LogSync();
        CrashDumpInit(true);
        if (g_miniDump) {
            static DumpJob j; j.tid = GetCurrentThreadId(); j.ep = nullptr; j.ok = FALSE;
            char name[64]; snprintf(name, sizeof name, "exit%u_%lu_%lu.dmp", code, GetCurrentProcessId(), GetTickCount());
            ultra::DumpPath(name, j.path, sizeof j.path);
            j.exitJob = true;
            j.smallDump = true;   // stacks + data segments + referenced memory: who called exit, and why
            if (HANDLE h = CreateThread(nullptr, 0, &DumpThread, &j, 0, nullptr)) { WaitForSingleObject(h, 30000); CloseHandle(h); }
            Log("EXIT dump %s: %s", j.ok ? "written" : "FAILED", j.path);
            ultra::LogSync();
        }
    }
    g_realExit(code);
}

void InstallCrashLog() {
    static volatile LONG once; if (InterlockedExchange(&once, 1)) return;
    ultra::CrashFileOpen();   // DX11 12/12: the crash logger's own handle (no file open / lock / heap inside the handler)
    { const int v = IniInt("crash", "stack_frames", 14); g_stackFrames = v < 4 ? 4 : v > 48 ? 48 : v; }
    g_crashDump = IniInt("r4", "crash_dump", 1); g_crashFull = IniInt("r4", "crash_dump_full", 0);
    if (IniInt("crash", "exit_log", 1)) {   // L 12/12: non-zero exit(N) -> "EXIT code" line + stack + small dump
        g_realExit = reinterpret_cast<ExitFn>(GetProcAddress(GetModuleHandleA("kernel32.dll"), "ExitProcess"));
        const bool ok = g_realExit && PatchIat("KERNEL32.dll", reinterpret_cast<void*>(g_realExit), reinterpret_cast<void*>(&ExitHook), nullptr);
        Log("crash: exit_log %s (non-zero ExitProcess from the exe -> EXIT line + stack + dump)", ok ? "on" : "NOT installed");
    }
    if (IniInt("crash", "no_gpf_box", 0)) {
        g_noGpfBox = 1;
        SetErrorMode(GetErrorMode() | SEM_NOGPFAULTERRORBOX | SEM_FAILCRITICALERRORS);
        Log("crash: no_gpf_box=1: no error boxes; an unhandled crash is logged + dumped, then the process exits with the exception code");
    }
    InstallUnhandledHook();
    Log("crash: unhandled-exception logger installed at init (first-chance logger + dumps from CreateDevice)");
}
void ReserveCrashStack() {   // stack the kernel keeps free for the handlers above when this thread runs out (default is about 4 KB)
    thread_local bool done = false;
    if (done) return;
    done = true;
    ULONG want = 64 * 1024;
    const BOOL ok = SetThreadStackGuarantee(&want);
    Log("crash: thread %lu keeps 64 KB stack for the crash handler: %s", GetCurrentThreadId(), ok ? "yes" : "FAILED");
}
void InstallFirstChanceLog() {
    ReserveCrashStack();
    static volatile LONG once; if (InterlockedExchange(&once, 1)) return;
    CrashDumpInit(); AddVectoredExceptionHandler(1, &CrashLog);
}

// [fast_particles]: the block of a DYNAMIC vertex buffer. It is allocated at the first Lock and stays until Release (FreeBufCpu leaves dynamic buffers alone). nullptr = not
// allocated yet, not dynamic, or one of the Lock diagnoses is on: use Lock.
uint8_t* DynMem(const void* vb, uint32_t* bytes) {
    const NBuf* b = reinterpret_cast<const NBuf*>(vb);
    if (b->kind != K_VB || !(b->usage & D3DUSAGE_DYNAMIC) || b->freed || b->trap || g_fence || g_slab || g_watchBuf || g_neverLocked) return nullptr;
    *bytes = b->bytes;
    return b->mem;
}
HRESULT CreateDevice(IDirect3D9* d3d, UINT adapter, D3DDEVTYPE type, HWND focus, DWORD flags, D3DPRESENT_PARAMETERS* pp, IDirect3DDevice9** out) {
    if (!d3d || !pp || !out) return D3DERR_INVALIDCALL;
    InitVtables();
    InstallCrashLog();   // normally already done in UltraInit (11/12); idempotent
    ReserveCrashStack();
    InstallFirstChanceLog();   // VEH + dbghelp here (outside the loader lock), as before
    // Like D3D9 and DXVK (D3D9DeviceEx::SetupFPU): without D3DCREATE_FPU_PRESERVE the creating thread's x87 unit is set to
    // 24-bit precision, round-to-nearest, all exceptions masked. The game (flags 0x44) always ran that way; before 07/12
    // 22:45 the null device left it at the CRT default (53-bit), so the game's x87 maths differed from the original.
    g_devThread = GetCurrentThreadId();
    if (!(flags & D3DCREATE_FPU_PRESERVE)) {
        unsigned cw = 0;
        _clearfp();
        _controlfp_s(&cw, _MCW_EM, _MCW_EM);
        _controlfp_s(&cw, _PC_24, _MCW_PC);
        _controlfp_s(&cw, _RC_NEAR, _MCW_RC);
        Log("r4null: x87 set to 24-bit precision, round to nearest (no D3DCREATE_FPU_PRESERVE, as D3D9 does); control word %08X", cw);
    }
    auto* d = new NDev(&vDev, K_DEV, nullptr);
    d->dev = d;
    d->d3d = d3d; d3d->lpVtbl->AddRef(d3d);
    d->adapter = adapter; d->type = type; d->focus = focus; d->flags = flags;
    d->sc = new NSc(&vSC, K_SC, d); d->sc->owner = d;
    CompleteParams(d, pp);
    ApplyParams(d, pp);
    Log("r4null: device %p created %ux%u fmt %u windowed %d msaa %u interval %08lX flags %08lX", static_cast<void*>(d), pp->BackBufferWidth,
        pp->BackBufferHeight, pp->BackBufferFormat, pp->Windowed, pp->MultiSampleType, pp->PresentationInterval, flags);
    *out = reinterpret_cast<IDirect3DDevice9*>(d);
    return D3D_OK;
}
}  // namespace ultra::r4null

// ---- L 12/12: dump location + size policy (declared in ultra.h), used by every dump writer of the DLL ----------------
namespace ultra {
bool DumpPath(const char* name, char* out, unsigned size) {
    char dir[MAX_PATH]{};
    IniString("crash", "dump_dir", "", dir, sizeof dir);
    if (!dir[0]) { GetModuleFileNameA(nullptr, dir, MAX_PATH); if (char* s = strrchr(dir, '\\')) *s = 0; strcat_s(dir, "\\_ultra_tools\\dumps"); }
    for (char* p = dir; *p; ++p)   // create every level ([crash] dump_dir may not exist yet)
        if ((*p == '\\' || *p == '/') && p > dir + 2) { const char c = *p; *p = 0; CreateDirectoryA(dir, nullptr); *p = c; }
    CreateDirectoryA(dir, nullptr);
    snprintf(out, size, "%s\\%s", dir, name);
    const int maxFull = IniInt("crash", "max_full_dumps", 0), minFreeGb = IniInt("crash", "min_free_gb", 15);
    int full = 0;
    if (maxFull > 0) {   // count dumps over 64 MB already in the folder (small dumps do not count)
        char pat[MAX_PATH]; snprintf(pat, sizeof pat, "%s\\*.dmp", dir);
        WIN32_FIND_DATAA fd; HANDLE h = FindFirstFileA(pat, &fd);
        if (h != INVALID_HANDLE_VALUE) { do { if (fd.nFileSizeHigh || fd.nFileSizeLow > 64u << 20) ++full; } while (FindNextFileA(h, &fd)); FindClose(h); }
    }
    ULARGE_INTEGER freeBytes{};
    const bool spaceKnown = GetDiskFreeSpaceExA(dir, &freeBytes, nullptr, nullptr) != 0;
    const bool shortOfSpace = spaceKnown && minFreeGb > 0 && freeBytes.QuadPart < (static_cast<ULONGLONG>(minFreeGb) << 30);
    const bool smallDump = (maxFull > 0 && full >= maxFull) || shortOfSpace;
    if (smallDump) Log("dump: %s will be SMALL (no full memory): %d full dumps in the folder (max_full_dumps=%d), %llu MB free (min_free_gb=%d)",
                   out, full, maxFull, spaceKnown ? freeBytes.QuadPart >> 20 : 0ull, minFreeGb);
    return smallDump;
}
}  // namespace ultra
