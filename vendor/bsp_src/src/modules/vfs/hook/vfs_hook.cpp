// VFSHOOK: the game's file Reads (BSP_PhysicalStream_Read 0xBF5030, vtable slot 0xD691D4) and Seeks are served by this DLL from memory:
// BSP.exe's published copy (vfs=host) or a read-only mapping of the game's own open file. Register rules: vfs_hook_core.h (top).
//   [vfshook] enabled=1
//   host_direct_mb=64   ; address space for the direct views of BSP.exe's section, all files together (32-bit process)
//   host_window_kb=1024 host_windows=4 host_crc=0   ; window size / count of the section views, CRC once per file
//   host_map_kb=1024    ; window of the mapped game file, one per stream; a bigger Read maps up to 16 MB at a time
//   open_check=16       ; every N-th open whose name / size / time came from BSP.exe's file table is compared with Windows (0 = never)
//   check_every=0       ; N: every N-th Read is also done by the exe and compared (a difference: the game gets the exe's bytes, hook off)
//   max_ctx=128         ; open streams served at once (more: the exe reads them itself)
//   report_s=10 log_diff=10   ; log lines "VFSHOOK" in bsp_ultra.log
//   trace=0 trace_file=vfshook_trace.bin trace_mb=512   ; 1 = write every Read / Seek / close for the offline replay
// No C++ exception may leave a VhOps function: the caller is exe code behind a naked thunk. An allocation failure (32-bit process)
// gives "no context" / "0 bytes", so the exe does that Read; counted, logged. One TU: includes vfs_hook_core.h.
// Started without BSP.exe, or vfs=worker there: no link; every Read comes from the mapped game file.
// The old ways are removed (finish4_files_1412 REMOVE_OLD; DRAFT_1 flew on the laptop 14/12/2026): shadow mode (replace=0), source=file|vfs,
// open=wrap|reopen, BlockFile and every ReadFile of file data in this DLL. The keys replace, source, open, host_direct, host_map, block_kb
// and blocks are ignored. If a mapping fails the EXE does that Read itself (counted old_path / map_fail, stream -> exe). Streams opened for
// writing (saves, profile) never get a context: the exe writes them as it always did.
// Every miss of the link is counted by reason (vfslink::Why) and the first 40 streams that miss are logged with name and reason.
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "ultra.h"
#include "vfs_hook.h"
#include "vfs_link_client.h"
#include "ftab_client.h"   // finish4_files_1412: BSP.exe's file table (name / size / time of a stream)

namespace ultra::vfshook {
#include "vfs_hook_core.h"   // namespace ultra::vfshook::vhcore

namespace {
using namespace vhcore;

constexpr uintptr_t kSlotDtor = 0xD691B4, kSlotSeek = 0xD691CC, kSlotRead = 0xD691D4;
constexpr uint32_t kRead = 0xBF5030, kDtor = 0xBF5090, kSeek = 0xBF4F20;
// first bytes of the functions (bsp_vanilla.exe = installed exe, 09/12): proves the slot still holds the stock function
const uint8_t kReadHead[8] = {0x51, 0x8B, 0x54, 0x24, 0x08, 0x56, 0x6A, 0x00};
const uint8_t kDtorHead[8] = {0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x08, 0x50, 0xC7};
const uint8_t kSeekHead[8] = {0x8B, 0x44, 0x24, 0x0C, 0x50, 0x8B, 0x44, 0x24};

struct Ctx {
    VhCtxHead head{};                               // FIRST member: the core gets &head (= this) as the context
    uint32_t handle = 0;
    bool ok = false;                                // false: open failed (no retry until the handle changes)
    uint64_t tableSize = 0;                         // size from BSP.exe's file table (fromTable)
    bool linkOn = false;                            // B2: BSP.exe was told about this file (vfs=host)
    vfslink::File link;
    const uint8_t* view = nullptr;                  // host_direct: the file's bytes (vfslink::MapDirect), viewBytes of them
    uint64_t viewBytes = 0;
    uint32_t viewTries = 0;                         // MapDirect misses (tried again at most every 16th Read, max 64 times)
    HANDLE fmap = nullptr;                          // host_map: read-only mapping of the game's handle (created at the first mapped Read)
    const uint8_t* mview = nullptr;                 // its current window [mOff, mOff + mLen)
    uint64_t mOff = 0;
    uint32_t mLen = 0;
    uint8_t mapBad = 0, missLogged = 0, fromTable = 0;
    ~Ctx() {
        if (view || link.view) vfslink::UnmapDirect(&link);
        if (mview) UnmapViewOfFile(mview);
        if (fmap) CloseHandle(fmap);
    }
};
inline uint32_t CtxId(Ctx* c) { return uint32_t(uintptr_t(c)); }   // head is at offset 0
inline Ctx* CtxOf(uint32_t id) { return reinterpret_cast<Ctx*>(uintptr_t(id)); }

SRWLOCK g_mapLk = SRWLOCK_INIT;
std::unordered_map<uint32_t, Ctx*>* g_ctx;          // by stream object (this)
volatile long g_gen;                                // +1 whenever a context is deleted (thread caches below)
bool g_replace;                                      // REMOVE_OLD: always true once installed
uint32_t g_maxCtx = 128, g_chunk = 256 * 1024;
int g_reportS = 10;
std::wstring g_root;                                // resolved game folder (\\?\C:\...), source=vfs / trace

// glue counters (the core's are in g_vhStats / g_vhRepl)
volatile long g_opens, g_openFail, g_vfsMiss, g_outside, g_full, g_live, g_liveMax, g_drops, g_cacheHit;
volatile int64_t g_openT;
volatile long g_oom;   // C++ exceptions (std::bad_alloc) caught inside the VhOps functions
volatile long g_link;  // B2: the VFS link to BSP.exe is attached (replace mode + BSP_VFS)
int g_direct = 1;      // vfs_direct_1312: direct views (REMOVE_OLD: always on when the link is attached)
volatile long g_dirReads, g_dirMaps, g_dirMiss, g_dirBeyond, g_dirCmp, g_dirDiff;
volatile int64_t g_dirBytes;
// finish4_files_1412
int g_map = 1;         // REMOVE_OLD: the mapped file is THE path for whatever the section does not serve
uint32_t g_mapWin = 1u << 20;
long g_openCheck = 16;
constexpr uint32_t kWhyNoLink = vfslink::kWhyCount, kWhyNoLinkOpen = vfslink::kWhyCount + 1, kWhySlots = vfslink::kWhyCount + 2;
volatile long g_why[kWhySlots], g_missLogs;
volatile long g_mapReads, g_mapViews, g_mapFail, g_mapOld, g_mapCmp, g_mapDiff, g_mapZero;
volatile int64_t g_mapBytes;
volatile long g_openTable, g_openOld, g_openCmp, g_openDiff;
struct SrwShared {
    SRWLOCK& l;
    explicit SrwShared(SRWLOCK& k) : l(k) { AcquireSRWLockShared(&l); }
    ~SrwShared() { ReleaseSRWLockShared(&l); }
};
struct SrwExclusive {   // released by unwinding too
    SRWLOCK& l;
    explicit SrwExclusive(SRWLOCK& k) : l(k) { AcquireSRWLockExclusive(&l); }
    ~SrwExclusive() { ReleaseSRWLockExclusive(&l); }
};
uint64_t g_tsc0;
bool g_installed, g_seekHooked;
LARGE_INTEGER g_qpc0;

thread_local uint8_t* t_buf;   // per-thread scratch (never freed: one per reading thread)
thread_local uint32_t t_cap;
thread_local uint32_t t_self, t_handle;   // last context this thread used (valid while g_gen is unchanged)
thread_local Ctx* t_ctx;
thread_local long t_gen = -1;

bool PathOfHandle(HANDLE h, std::wstring& out) {
    wchar_t tmp[512];
    DWORD n = GetFinalPathNameByHandleW(h, tmp, 512, FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
    if (n == 0) return false;
    if (n < 512) { out.assign(tmp, n); return true; }
    out.resize(n);
    n = GetFinalPathNameByHandleW(h, &out[0], n, FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
    if (n == 0 || n >= out.size()) return false;
    out.resize(n);
    return true;
}

// ---- trace writer (trace=1). File: 32-byte header ("VFTR", version 1, 32, root length, replace, check_every, 0, 0)
// + root (UTF-8, padded to 8), then records of 40 bytes; kind 0 (stream seen) is followed by the UTF-8 path relative
// to the root (padded to 8). Reader: native_test/vfshook_native_test.cpp Replay() (same struct).
#pragma pack(push, 1)
struct TraceRec {
    uint8_t kind;    // 0 stream seen, 1 Read, 2 Seek, 3 close (dtor), 14 clock
    uint8_t pc;      // x87 class at the call: 0 PC24, 2 PC53, 3 PC64
    uint8_t flags;   // Read: bit0 got pointer != NULL, bit4 served by the library; Seek: bit4 computed without the OS
    uint8_t pad;
    uint32_t sid;    // stream id (1, 2, ... in the order the hook saw them)
    uint64_t tsc;
    uint64_t v;      // Read: position before; Seek: distance (signed); clock: QPC; stream seen: game handle
    uint32_t a, b;   // Read: n, got; Seek: method, EAX; clock: QPC frequency lo, hi; seen: path bytes, object; close: flags
    uint32_t tid, c;
};
#pragma pack(pop)
static_assert(sizeof(TraceRec) == 40, "trace record");
struct TraceStream { uint32_t sid, handle; };
SRWLOCK g_trLk = SRWLOCK_INIT;
HANDLE g_trFile = INVALID_HANDLE_VALUE;
std::vector<uint8_t>* g_trBuf;
std::unordered_map<uint32_t, TraceStream>* g_trMap;
uint32_t g_trNextSid = 1;
uint64_t g_trBytes, g_trMax;
bool g_trFull;
long g_trRecs, g_trStreams;

void TraceFlushLocked() {
    if (g_trBuf->empty() || g_trFile == INVALID_HANDLE_VALUE) { g_trBuf->clear(); return; }
    DWORD w = 0;
    WriteFile(g_trFile, g_trBuf->data(), DWORD(g_trBuf->size()), &w, nullptr);
    g_trBytes += w;
    g_trBuf->clear();
}
void TracePut(const TraceRec& r, const void* tail = nullptr, uint32_t tailLen = 0) {
    const size_t at = g_trBuf->size();
    const uint32_t pad = (tailLen + 7u) & ~7u;
    g_trBuf->resize(at + sizeof r + pad);
    memcpy(g_trBuf->data() + at, &r, sizeof r);
    if (tailLen) memcpy(g_trBuf->data() + at + sizeof r, tail, tailLen);
    ++g_trRecs;
}
void TraceClockLocked() {
    LARGE_INTEGER q, f;
    QueryPerformanceCounter(&q);
    QueryPerformanceFrequency(&f);
    TraceRec r{};
    r.kind = 14;
    r.tsc = __rdtsc();
    r.v = uint64_t(q.QuadPart);
    r.a = uint32_t(f.QuadPart);
    r.b = uint32_t(uint64_t(f.QuadPart) >> 32);
    TracePut(r);
}
void TraceFlush() {
    if (!g_trBuf) return;
    AcquireSRWLockExclusive(&g_trLk);
    if (!g_trFull) TraceClockLocked();
    TraceFlushLocked();
    ReleaseSRWLockExclusive(&g_trLk);
}

// path of the stream relative to the game folder ("models/x.mmod"), or the full path when outside it
std::string TracePath(uint32_t handle) {
    std::wstring p;
    if (!PathOfHandle(reinterpret_cast<HANDLE>(uintptr_t(handle)), p)) return "?";
    if (!g_root.empty() && p.size() > g_root.size() + 1 && _wcsnicmp(p.c_str(), g_root.c_str(), g_root.size()) == 0 &&
        p[g_root.size()] == L'\\')
        p = p.substr(g_root.size() + 1);
    char u8[1024];
    const int n = WideCharToMultiByte(CP_UTF8, 0, p.c_str(), int(p.size()), u8, sizeof u8, nullptr, nullptr);
    return n > 0 ? std::string(u8, size_t(n)) : std::string("?");
}

void TraceOne(uint32_t kind, uint32_t self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    const uint64_t tsc = __rdtsc();
    const uint32_t handle = kind == kVhTrDtor ? 0 : *reinterpret_cast<const uint32_t*>(uintptr_t(self) + 8);
    std::string path;
    bool known;
    {
        SrwShared g(g_trLk);
        const auto it0 = g_trMap->find(self);
        known = it0 != g_trMap->end() && (kind == kVhTrDtor || it0->second.handle == handle);
    }
    if (!known && kind != kVhTrDtor) path = TracePath(handle);   // outside the lock (syscall)
    SrwExclusive g(g_trLk);
    if (!g_trFull) {
        const uint32_t tid = GetCurrentThreadId();
        const uint8_t pc = uint8_t((e >> 1) & 3);
        auto it = g_trMap->find(self);
        uint32_t sid = 0;
        if (kind == kVhTrDtor) {
            if (it != g_trMap->end()) { sid = it->second.sid; g_trMap->erase(it); }
        } else if (it != g_trMap->end() && it->second.handle == handle) {
            sid = it->second.sid;
        } else {
            sid = g_trNextSid++;
            (*g_trMap)[self] = TraceStream{sid, handle};
            ++g_trStreams;
            TraceRec o{};
            o.kind = 0, o.pc = pc, o.sid = sid, o.tsc = tsc, o.v = handle, o.a = uint32_t(path.size()), o.b = self;
            o.tid = tid;
            TracePut(o, path.data(), uint32_t(path.size()));
        }
        if (sid) {   // a close of a stream the trace never saw is not written
            TraceRec r{};
            r.kind = uint8_t(kind), r.pc = pc, r.flags = uint8_t(e & 0x11u), r.sid = sid, r.tsc = tsc, r.tid = tid;
            if (kind == kVhTrRead) r.v = uint64_t(a) | uint64_t(b) << 32, r.a = c, r.b = d;
            else if (kind == kVhTrSeek) r.v = uint64_t(a) | uint64_t(b) << 32, r.a = c, r.b = d;
            else r.a = a;
            TracePut(r);
        }
        if (g_trBuf->size() >= (4u << 20)) TraceFlushLocked();
        if (g_trMax && g_trBytes + g_trBuf->size() >= g_trMax) {
            TraceClockLocked();
            TraceFlushLocked();
            g_trFull = true;
        }
    }
}
void __cdecl OpTrace(uint32_t kind, uint32_t self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    try {
        TraceOne(kind, self, a, b, c, d, e);
    } catch (...) {   // the trace loses this record; the game call is not affected
        _InterlockedIncrement(&g_oom);
    }
}

// ---- VhOps (cdecl, called from the core on the game's thread)
uint64_t __cdecl OpNow() { return __rdtsc(); }

// B2: tell BSP.exe about a file this stream reads (one-way hint; waits at most [entry] vfs_wait_ms, load time only).
// Fixed buffer: nothing here allocates or throws.
void OpenCheck(Ctx& c, HANDLE h, const char* rel, uint64_t size, uint64_t writeTime) {   // table answer vs Windows, every N-th open
    const long n = _InterlockedIncrement(&g_openTable);
    if (g_openCheck <= 0 || n % g_openCheck) return;
    BY_HANDLE_FILE_INFORMATION fi;
    if (!GetFileInformationByHandle(h, &fi)) return;
    _InterlockedIncrement(&g_openCmp);
    const uint64_t s = (uint64_t(fi.nFileSizeHigh) << 32) | fi.nFileSizeLow;
    const uint64_t t = (uint64_t(fi.ftLastWriteTime.dwHighDateTime) << 32) | fi.ftLastWriteTime.dwLowDateTime;
    (void)c;
    if (s != size || t != writeTime)
        if (_InterlockedIncrement(&g_openDiff) <= 40)
            Log("BSPCHECK vfs_open diff: %s table size %llu time %llu, Windows size %llu time %llu", rel, size, writeTime, s, t);
}

void LinkOpen(Ctx& c, HANDLE h) {
    {   // finish4_files_1412: the exe's CreateFileA noted this handle (load_cache.cpp): name + size + time from BSP.exe's table
        char rel[ftab::kRelMax + 1];
        uint32_t relBytes = 0;
        uint64_t size = 0, writeTime = 0;
        if (ftabc::TakeOpen(h, rel, &relBytes, &size, &writeTime)) {
            c.fromTable = 1;
            c.tableSize = size;
            OpenCheck(c, h, rel, size, writeTime);
            if (!g_link || !vfslink::Active()) return;
            c.linkOn = vfslink::OpenRel(&c.link, rel, relBytes, size, writeTime);
            return;
        }
        if (ftabc::g_base) _InterlockedIncrement(&g_openOld);
    }
    if (!g_link || !vfslink::Active()) return;
    wchar_t path[520];
    const DWORD n = GetFinalPathNameByHandleW(h, path, 520, FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
    if (n == 0 || n >= 520) return;
    c.linkOn = vfslink::OpenFile(&c.link, h, path);
}

void Open(Ctx& c, HANDLE h) {
    // the game's own handle, not owned (the exe closes it after our drop in the dtor slot). 0xBF52A0 opens either GENERIC_READ +
    // FILE_SHARE_READ (read mode) or GENERIC_WRITE + share 0 (write mode, saves / profile), never both. A write-mode stream must NEVER
    // get a context (saves are written by the exe exactly as before): a 0-byte ReadFile asks the OS for read access without moving the
    // pointer or reading data; it fails on the GENERIC_WRITE handle -> no context, the exe does everything.
    char probe;
    DWORD probeGot = 0;
    if (!ReadFile(h, &probe, 0, &probeGot, nullptr)) return;
    LinkOpen(c, h);   // name / size / time from BSP.exe's file table when it noted this handle
    // The length is always the open handle's own (as in DRAFT_1, which flew): BSP.exe's table is a snapshot of the start. A file that
    // another program changed since then is read through the mapping, not from what BSP.exe published under the old size.
    LARGE_INTEGER sz;
    if (!GetFileSizeEx(h, &sz)) { c.linkOn = false; return; }
    c.head.size = uint64_t(sz.QuadPart);
    if (c.fromTable && c.tableSize != c.head.size) {
        c.linkOn = false;
        if (_InterlockedIncrement(&g_openDiff) <= 40)
            Log("BSPCHECK vfs_open diff: %s table size %llu, open file %llu: not taken from BSP.exe", c.link.path, c.tableSize, c.head.size);
    }
    c.ok = true;
}

int Prepare(uint32_t self, uint32_t handle, uint32_t* out, int create) {
    if (t_ctx && t_self == self && t_handle == handle && t_gen == g_gen) {   // same stream as this thread's last call
        _InterlockedIncrement(&g_cacheHit);
        *out = CtxId(t_ctx);
        return t_ctx->ok ? 0 : 2;
    }
    const long gen = g_gen;
    AcquireSRWLockShared(&g_mapLk);
    auto it = g_ctx->find(self);
    Ctx* c = it != g_ctx->end() ? it->second : nullptr;
    ReleaseSRWLockShared(&g_mapLk);
    if (c && c->handle == handle) {
        t_self = self, t_handle = handle, t_ctx = c, t_gen = gen;
        *out = CtxId(c);
        return c->ok ? 0 : 2;
    }
    if (!create) return 1;
    // new stream object, or the object was opened again (new handle): build outside the lock
    if (!c && g_live >= long(g_maxCtx)) { _InterlockedIncrement(&g_full); return 1; }
    const uint64_t t = __rdtsc();
    std::unique_ptr<Ctx> n(new Ctx());   // owned here until it is in the map
    n->handle = handle;
    Open(*n, reinterpret_cast<HANDLE>(uintptr_t(handle)));
    VhAdd64(&g_openT, int64_t(__rdtsc() - t));
    _InterlockedIncrement(n->ok ? &g_opens : &g_openFail);
    Ctx* old;
    Ctx* const made = n.get();
    {
        SrwExclusive g(g_mapLk);
        Ctx*& slot = (*g_ctx)[self];   // may throw: nothing changed then
        old = slot;
        slot = n.release();
        if (old) _InterlockedIncrement(&g_gen);
    }
    if (old) delete old;   // same stream object = same game thread: nobody else reads through it now
    else {
        const long live = _InterlockedIncrement(&g_live);
        for (long m = g_liveMax; live > m; m = g_liveMax) _InterlockedCompareExchange(&g_liveMax, live, m);
    }
    *out = CtxId(made);
    return made->ok ? 0 : 2;
}
int __cdecl OpPrepare(uint32_t self, uint32_t handle, uint32_t* out, int create) {
    try {
        return Prepare(self, handle, out, create);
    } catch (...) {   // only a new context allocates: no context yet for this handle, so nothing is stale -> exe
        _InterlockedIncrement(&g_oom);
        return 1;
    }
}

// finish4_files_1412: copy / compare out of a mapped view; false = in-page error (the file could not be read: old path)
bool SafeCopy(uint8_t* dst, const uint8_t* src, size_t n) {
    __try { memcpy(dst, src, n); return true; } __except (GetExceptionCode() == EXCEPTION_IN_PAGE_ERROR ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) { return false; }
}
int SafeCmp(const uint8_t* a, const uint8_t* b, size_t n) {   // 0 same, 1 different, -1 in-page error
    __try { return memcmp(a, b, n) ? 1 : 0; } __except (GetExceptionCode() == EXCEPTION_IN_PAGE_ERROR ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) { return -1; }
}

constexpr uint32_t kNoMap = 0xFFFFFFFFu;
// host_map: [pos, pos + n) of the stream's file through a mapping of the game's handle. cmp == null: copy to dst; else compare dst with
// the file (returns kNoMap on a difference too, *diff = 1). Returns bytes (clipped at the end of the file) or kNoMap.
uint32_t MapRead(Ctx* c, uint64_t pos, uint8_t* dst, uint32_t n, bool compare, int* diff) {
    const uint64_t size = c->head.size;
    if (pos >= size || !n) return 0;
    const uint64_t want = pos + n > size ? size - pos : n;
    if (!c->fmap) {
        if (c->mapBad) return kNoMap;
        c->fmap = CreateFileMappingW(reinterpret_cast<HANDLE>(uintptr_t(c->handle)), nullptr, PAGE_READONLY, 0, 0, nullptr);
        if (!c->fmap) { c->mapBad = 1; _InterlockedIncrement(&g_mapFail); return kNoMap; }
    }
    uint64_t done = 0;
    while (done < want) {
        const uint64_t at = pos + done;
        if (!c->mview || at < c->mOff || at >= c->mOff + c->mLen) {
            if (c->mview) { UnmapViewOfFile(c->mview); c->mview = nullptr; }
            const uint64_t base = at & ~uint64_t(0xFFFF);
            uint64_t len = (at - base) + (want - done);
            if (len < g_mapWin) len = g_mapWin;
            if (len > (16u << 20)) len = 16u << 20;
            if (base + len > size) len = size - base;
            c->mview = static_cast<const uint8_t*>(MapViewOfFile(c->fmap, FILE_MAP_READ, DWORD(base >> 32), DWORD(base), SIZE_T(len)));
            if (!c->mview) { _InterlockedIncrement(&g_mapFail); return kNoMap; }
            c->mOff = base;
            c->mLen = uint32_t(len);
            _InterlockedIncrement(&g_mapViews);
        }
        const uint64_t inView = c->mOff + c->mLen - at;
        const size_t k = size_t(want - done < inView ? want - done : inView);
        const uint8_t* src = c->mview + (at - c->mOff);
        if (compare) {
            const int r = SafeCmp(dst + done, src, k);
            if (r < 0) { _InterlockedIncrement(&g_mapFail); return kNoMap; }
            if (r) { *diff = 1; return kNoMap; }
        } else if (!SafeCopy(dst + done, src, k)) {
            _InterlockedIncrement(&g_mapFail);
            return kNoMap;
        }
        done += k;
    }
    return uint32_t(want);
}

// finish4_files_1412: a Read the section did not serve: count its reason, log the first 40 streams (name + reason)
void NoteMiss(Ctx* c, uint64_t pos, uint32_t n) {
    const uint32_t why = !g_link ? kWhyNoLink : !c->linkOn ? kWhyNoLinkOpen : (c->link.why ? c->link.why : uint32_t(vfslink::kWhyAbsent));
    _InterlockedIncrement(&g_why[why]);
    if (c->missLogged) return;
    c->missLogged = 1;
    const long k = _InterlockedIncrement(&g_missLogs);
    if (k > 40) return;
    char name[600] = "?";
    if (c->linkOn) strncpy_s(name, c->link.path, _TRUNCATE);
    else {
        wchar_t w[520];
        const DWORD m = GetFinalPathNameByHandleW(reinterpret_cast<HANDLE>(uintptr_t(c->handle)), w, 520, FILE_NAME_NORMALIZED | VOLUME_NAME_DOS);
        if (m && m < 520) WideCharToMultiByte(CP_UTF8, 0, w, -1, name, sizeof name, nullptr, nullptr);
    }
    const char* wn = why == kWhyNoLink ? "no_link(vfs=worker)" : why == kWhyNoLinkOpen ? "link_open_failed" : vfslink::WhyName(why);
    Log("VFSHOOK miss #%ld: %s why=%s fail=%u size=%llu pos=%llu n=%u table=%u -> %s", k, name, wn, unsigned(c->link.whyFail), c->head.size, pos, n,
        unsigned(c->fromTable), "mapped file");
}

uint32_t __cdecl OpLibRead(uint32_t ctx, uint64_t pos, uint8_t* dst, uint32_t n) {
    struct AfterRead { ~AfterRead() { ultra::heapcheck::Check("VFSHOOK"); } } afterRead;
    Ctx* c = CtxOf(ctx);
    if (g_direct && c->linkOn) {   // vfs_direct: one view per file, then plain copies (one thread per stream: the exe's Read)
        if (!c->view && c->viewTries < 1024 && (c->viewTries++ & 15) == 0) {   // a miss is tried again every 16th Read
            const uint8_t* b = nullptr;
            uint64_t nb = 0;
            if (vfslink::MapDirect(&c->link, &b, &nb)) { c->view = b; c->viewBytes = nb; _InterlockedIncrement(&g_dirMaps); }
            else _InterlockedIncrement(&g_dirMiss);
        }
        if (c->view) {
            if (pos >= c->head.size) return 0;
            const uint64_t want = (pos + n > c->head.size) ? c->head.size - pos : n;
            if (pos + want <= c->viewBytes) {
                memcpy(dst, c->view + pos, size_t(want));
                _InterlockedIncrement(&g_dirReads);
                VhAdd64(&g_dirBytes, int64_t(want));
                return uint32_t(want);
            }
            _InterlockedIncrement(&g_dirBeyond);   // beyond a published prefix: old path
        }
    }
    uint32_t linkGot = 0;   // B2: BSP.exe's published copy first (never waits); not there -> the BlockFile path as before
    if (c->linkOn && vfslink::Read(&c->link, pos, dst, n, &linkGot)) return linkGot;
    NoteMiss(c, pos, n);
    const uint32_t got = MapRead(c, pos, dst, n, false, nullptr);   // the mapped game file
    if (got != kNoMap) {
        _InterlockedIncrement(got ? &g_mapReads : &g_mapZero);
        VhAdd64(&g_mapBytes, int64_t(got));
        return got;
    }
    _InterlockedIncrement(&g_mapOld);   // mapping failed: 0 bytes = "lib error" in the core -> the EXE does this Read (stream -> exe)
    return 0;
}

void __cdecl OpDrop(uint32_t self) {
    AcquireSRWLockExclusive(&g_mapLk);
    auto it = g_ctx->find(self);
    Ctx* c = nullptr;
    if (it != g_ctx->end()) { c = it->second; g_ctx->erase(it); _InterlockedIncrement(&g_gen); }
    ReleaseSRWLockExclusive(&g_mapLk);
    if (!c) return;
    delete c;
    _InterlockedDecrement(&g_live);
    _InterlockedIncrement(&g_drops);
}

uint8_t* __cdecl OpScratch(uint32_t, uint32_t* cap) {
    if (!t_buf) {
        t_buf = static_cast<uint8_t*>(VirtualAlloc(nullptr, g_chunk, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
        t_cap = t_buf ? g_chunk : 0;
    }
    *cap = t_cap;
    return t_buf;
}

int __cdecl OpOsPos(uint32_t handle, uint64_t* pos) {
    LARGE_INTEGER z{}, cur{};
    if (!SetFilePointerEx(reinterpret_cast<HANDLE>(uintptr_t(handle)), z, &cur, FILE_CURRENT)) return 1;
    *pos = uint64_t(cur.QuadPart);
    return 0;
}

int __cdecl OpOsSeek(uint32_t handle, uint64_t pos) {
    LARGE_INTEGER d;
    d.QuadPart = int64_t(pos);
    return SetFilePointerEx(reinterpret_cast<HANDLE>(uintptr_t(handle)), d, nullptr, FILE_BEGIN) ? 0 : 1;
}

void __cdecl OpSetErr(uint32_t code) { SetLastError(code); }

void __cdecl OpDiff(uint32_t self, uint64_t pos, uint32_t n, uint32_t got, uint32_t libGot, uint32_t firstBad,
                    uint32_t exeByte, uint32_t libByte, int pc) {
    std::wstring path;
    const HANDLE h = reinterpret_cast<HANDLE>(uintptr_t(*reinterpret_cast<const uint32_t*>(uintptr_t(self) + 8)));
    char p8[300] = "?";
    if (PathOfHandle(h, path)) WideCharToMultiByte(CP_ACP, 0, path.c_str(), -1, p8, sizeof p8, nullptr, nullptr);
    if (g_replace)
        Log("VFSHOOK CHECK DIFF stream=%08X pos=%I64u n=%u exe got=%u lib got=%u first at +%u exe=%02X lib=%02X pc=%d "
            "file=%s: game got the exe bytes, replace OFF for the rest of the process",
            self, pos, n, got, libGot, firstBad, exeByte, libByte, pc, p8);
    else if (firstBad == 0xFFFFFFFFu)
        Log("VFSHOOK DIFF count stream=%08X pos=%I64u n=%u exe got=%u lib got=%u pc=%d file=%s", self, pos, n, got, libGot,
            pc, p8);
    else
        Log("VFSHOOK DIFF bytes stream=%08X pos=%I64u n=%u got=%u/%u first at +%u exe=%02X lib=%02X pc=%d file=%s", self,
            pos, n, got, libGot, firstBad, exeByte, libByte, pc, p8);
}


double TscPerNs() {
    LARGE_INTEGER q, f;
    QueryPerformanceCounter(&q);
    QueryPerformanceFrequency(&f);
    const double s = double(q.QuadPart - g_qpc0.QuadPart) / double(f.QuadPart);
    return s > 0.01 ? double(__rdtsc() - g_tsc0) / (s * 1e9) : 0.0;
}

DWORD WINAPI ReportThread(void*) {
    for (;;) {
        Sleep(DWORD(g_reportS) * 1000);
        Report();
    }
}

bool SetSlot(uintptr_t slot, uint32_t want, const void* to) {
    DWORD old;
    if (!VirtualProtect(reinterpret_cast<void*>(slot), 4, PAGE_READWRITE, &old)) return false;
    const bool ok = _InterlockedCompareExchange(reinterpret_cast<volatile long*>(slot), long(uintptr_t(to)), long(want)) ==
                    long(want);
    VirtualProtect(reinterpret_cast<void*>(slot), 4, old, &old);
    FlushInstructionCache(GetCurrentProcess(), nullptr, 0);
    return ok;
}

void CutPath(char* s) {   // a path may contain blanks: cut at ';' only, then trim the end
    for (char* p = s; *p; ++p)
        if (*p == ';') { *p = 0; break; }
    for (size_t n = strlen(s); n && (s[n - 1] == ' ' || s[n - 1] == '\t'); --n) s[n - 1] = 0;
}

void ResolveRoot() {   // game folder (or [vfshook] vfs_root), resolved through the junction like the stream paths
    wchar_t exe[MAX_PATH];
    char rootA[MAX_PATH] = {};
    IniString("vfshook", "vfs_root", "", rootA, sizeof rootA);   // empty = the exe's folder (the game)
    for (char* p = rootA; *p; ++p)
        if (*p == ';') { *p = 0; break; }
    for (size_t n = strlen(rootA); n && (rootA[n - 1] == ' ' || rootA[n - 1] == '\t' || rootA[n - 1] == '\\'); --n)
        rootA[n - 1] = 0;
    if (rootA[0]) {
        MultiByteToWideChar(CP_ACP, 0, rootA, -1, exe, MAX_PATH);
    } else {
        GetModuleFileNameW(nullptr, exe, MAX_PATH);
        wchar_t* slash = wcsrchr(exe, L'\\');
        if (slash) *slash = 0;
    }
    HANDLE dir = CreateFileW(exe, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING,
                             FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (dir == INVALID_HANDLE_VALUE || !PathOfHandle(dir, g_root)) g_root = exe;
    if (dir != INVALID_HANDLE_VALUE) CloseHandle(dir);
}

void CutValue(char* s) {   // GetPrivateProfileString keeps "x   ; comment": cut at the first blank or ';'
    for (char* p = s; *p; ++p)
        if (*p == ' ' || *p == '\t' || *p == ';') { *p = 0; break; }
}

bool TraceOpen() {
    char name[MAX_PATH] = {};
    IniString("vfshook", "trace_file", "vfshook_trace.bin", name, sizeof name);
    CutPath(name);
    wchar_t w[MAX_PATH], full[MAX_PATH];
    MultiByteToWideChar(CP_ACP, 0, name, -1, w, MAX_PATH);
    if (!(w[0] && (w[1] == L':' || (w[0] == L'\\' && w[1] == L'\\')))) {   // relative: next to the exe
        GetModuleFileNameW(nullptr, full, MAX_PATH);
        wchar_t* slash = wcsrchr(full, L'\\');
        if (slash) slash[1] = 0;
        wcsncat_s(full, w, _TRUNCATE);
    } else {
        wcsncpy_s(full, w, _TRUNCATE);
    }
    g_trFile = CreateFileW(full, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (g_trFile == INVALID_HANDLE_VALUE) {
        Log("VFSHOOK trace: cannot create %S (error %lu): trace off", full, GetLastError());
        return false;
    }
    g_trMax = uint64_t(IniInt("vfshook", "trace_mb", 512)) << 20;
    g_trBuf = new std::vector<uint8_t>();
    g_trBuf->reserve(5u << 20);
    g_trMap = new std::unordered_map<uint32_t, TraceStream>();
    // file header: "VFTR", version 1, header size 32, then the root (UTF-8, padded)
    char root8[1024];
    const int rn = WideCharToMultiByte(CP_UTF8, 0, g_root.c_str(), int(g_root.size()), root8, sizeof root8, nullptr, nullptr);
    const uint32_t rlen = rn > 0 ? uint32_t(rn) : 0;
    uint32_t hdr[8] = {0x52544656u /* VFTR */, 1, 32, rlen, uint32_t(g_replace), uint32_t(g_vhCfg.checkEvery), 0, 0};
    AcquireSRWLockExclusive(&g_trLk);
    g_trBuf->resize(32 + ((rlen + 7u) & ~7u));
    memcpy(g_trBuf->data(), hdr, 32);
    if (rlen) memcpy(g_trBuf->data() + 32, root8, rlen);
    TraceClockLocked();
    ReleaseSRWLockExclusive(&g_trLk);
    Log("VFSHOOK trace: writing %S (max %I64u MB)", full, g_trMax >> 20);
    return true;
}

// B2 VFS link: BSPCHECK line at process exit
void LinkFlush() {
    char line[600];
    vfslink::FormatCheckLine(line, sizeof line);
    Log("%s", line);
    Log("BSPCHECK vfs_direct mode=%d maps=%ld miss=%ld reads=%ld mb=%.1f beyond=%ld cmp=%ld diff=%ld", g_direct, g_dirMaps, g_dirMiss,
        g_dirReads, double(g_dirBytes) / 1048576.0, g_dirBeyond, g_dirCmp, g_dirDiff);
}

// finish4_files_1412: misses by reason + the mapped-file path + table opens
void MissLine(char* buf, size_t n) {
    size_t at = 0;
    for (uint32_t i = 1; i < kWhySlots && at < n; ++i) {
        if (!g_why[i]) continue;
        const char* wn = i == kWhyNoLink ? "no_link" : i == kWhyNoLinkOpen ? "link_open_failed" : vfslink::WhyName(i);
        const int k = _snprintf_s(buf + at, n - at, _TRUNCATE, " %s=%ld", wn, g_why[i]);
        if (k < 0) break;
        at += size_t(k);
    }
    if (!at && n) buf[0] = 0;
}
void MapFlush() {
    char why[400];
    MissLine(why, sizeof why);
    Log("BSPCHECK vfs_map mode=%d reads=%ld zero=%ld mb=%.1f views=%ld map_fail=%ld old_path=%ld cmp=%ld diff=%ld; misses by reason:%s", g_map, g_mapReads,
        g_mapZero, double(g_mapBytes) / 1048576.0, g_mapViews, g_mapFail, g_mapOld, g_mapCmp, g_mapDiff, why[0] ? why : " none");
    Log("BSPCHECK vfs_open table=%ld old=%ld cmp=%ld diff=%ld (file table %s)", g_openTable, g_openOld, g_openCmp, g_openDiff,
        ftabc::g_base ? "of BSP.exe" : "absent");
}

// B2 VFS link: only when BSP.exe set BSP_VFS ([entry] vfs=host) and the library serves the Reads (replace mode).
void LinkAttach() {
    char probe[8];
    if (!GetEnvironmentVariableA(vlink::kEnvName, probe, sizeof probe) && GetLastError() == ERROR_ENVVAR_NOT_FOUND) return;   // vfs=worker
    vfslink::Options o;
    o.windowKb = uint32_t(IniInt("vfshook", "host_window_kb", 1024));
    o.windows = uint32_t(IniInt("vfshook", "host_windows", 4));
    o.crcCheck = IniInt("vfshook", "host_crc", 0) ? 1u : 0u;
    o.directMb = uint32_t(IniInt("vfshook", "host_direct_mb", 64));
    if (o.directMb > 256) o.directMb = 256;   // 32-bit address space (limit 300 MB for all of the vfs work)
    if (g_root.empty()) ResolveRoot();       // v2 keys: files below the game folder are named relative to it (same as BSP.exe's list)
    o.root = g_root.c_str();
    if (!vfslink::AttachFromEnv(o, &Log)) return;   // logged by the client; every Read takes the old path
    Log("VFSHOOK link: direct views on (%d), host_direct_mb=%u, root %S", g_direct, o.directMb, g_root.c_str());
    _InterlockedExchange(&g_link, 1);
    AddFlush(&LinkFlush);
}
}  // namespace

void Report() {
    const VhStats& s = g_vhStats;
    const VhRepl& r = g_vhRepl;
    const double k = TscPerNs();
    if (g_replace)
        Log("VFSHOOK replace%s: calls=%ld (pc24 %ld pc53 %ld pc64 %ld) lib=%ld exe=%ld (no ctx %ld, lib error %ld) checked=%ld "
            "DIFF=%ld (skip %ld) seeks lib=%ld (fail %ld) exe=%ld resync=%ld (fail %ld) dtor=%ld",
            g_vhOff ? " OFF (check DIFF)" : "", s.calls, s.pc[0], s.pc[2], s.pc[3], r.reads, r.exeReads, r.noCtx, r.libErr,
            r.checked, r.checkDiff, r.checkSkip, r.seeks, r.seekFail, r.exeSeeks, r.resync, r.resyncFail, s.dtor);
    else
        Log("VFSHOOK calls=%ld (pc24 %ld pc53 %ld pc64 %ld) sampled=%ld compared=%ld DIFF=%ld (count %ld) skip=%ld openFail=%ld "
            "noScratch=%ld pos checked=%ld bad=%ld chunked=%ld dtor=%ld",
            s.calls, s.pc[0], s.pc[2], s.pc[3], s.sampled, s.compared, s.diff, s.diffCount, s.skip, s.openFail, s.noScratch,
            s.posChecked, s.posBad, s.chunked, s.dtor);
    static const char* kName[kVhBuckets] = {"<=4", "<=16", "<=256", "<=4K", "<=64K", "<=1M", ">1M"};
    for (int i = 0; i < kVhBuckets; ++i) {
        const VhBucket& b = s.b[i];
        if (!b.reads || k <= 0) continue;
        const double e = b.exeN ? double(b.exeT) / k / b.exeN : 0.0, l = b.compared ? double(b.libT) / k / b.compared : 0.0;
        Log("VFSHOOK n%-6s reads=%ld %s=%ld exe=%ld bytes=%I64d exe %.0f ns/read, lib %.0f ns/read%s%.1fx", kName[i], b.reads,
            g_replace ? "lib" : "compared", b.compared, b.exeN, b.bytes, e, l, l > 0 && e > 0 ? ", exe/lib " : "",
            l > 0 && e > 0 ? e / l : 0.0);
    }
    Log("VFSHOOK source=map ctx: opened %ld failed %ld (avg %.1f us) live %ld max %ld full %ld dropped %ld cache hits %ld",
        g_opens, g_openFail, (g_opens + g_openFail) && k > 0 ? double(g_openT) / k / 1000.0 / double(g_opens + g_openFail) : 0.0, g_live,
        g_liveMax, g_full, g_drops, g_cacheHit);
    if (g_oom) Log("VFSHOOK caught C++ exceptions (out of memory): %ld; those calls went to the exe", g_oom);
    if (g_link) {
        char line[600];
        vfslink::FormatCheckLine(line, sizeof line);
        Log("VFSHOOK link: %s", line + 9);   // without "BSPCHECK ": the BSPCHECK line is written once, at exit (LinkFlush)
        if (g_direct) Log("VFSHOOK direct: maps %ld miss %ld reads %ld (%.1f MB) beyond %ld cmp %ld diff %ld", g_dirMaps, g_dirMiss, g_dirReads,
                          double(g_dirBytes) / 1048576.0, g_dirBeyond, g_dirCmp, g_dirDiff);
    }
    if (g_map || g_link || ftabc::g_base) {
        char why[400];
        MissLine(why, sizeof why);
        Log("VFSHOOK map: mode %d reads %ld zero %ld (%.1f MB) views %ld fail %ld old %ld cmp %ld diff %ld; open table %ld old %ld cmp %ld diff %ld; misses:%s", g_map,
            g_mapReads, g_mapZero, double(g_mapBytes) / 1048576.0, g_mapViews, g_mapFail, g_mapOld, g_mapCmp, g_mapDiff, g_openTable, g_openOld, g_openCmp,
            g_openDiff, why[0] ? why : " none");
    }
    if (g_trBuf) {
        TraceFlush();
        Log("VFSHOOK trace: %ld records, %ld streams, %I64u bytes written%s", g_trRecs, g_trStreams, g_trBytes,
            g_trFull ? " (FULL, stopped)" : "");
    }
}

Totals GetTotals() {
    const VhStats& s = g_vhStats;
    const VhRepl& r = g_vhRepl;
    Totals t{};
    t.calls = s.calls, t.pc24 = s.pc[0], t.pc53 = s.pc[2], t.pc64 = s.pc[3], t.sampled = s.sampled, t.compared = s.compared;
    t.diff = s.diff, t.diffCount = s.diffCount, t.skip = s.skip, t.openFail = s.openFail, t.posChecked = s.posChecked;
    t.posBad = s.posBad, t.dtor = s.dtor, t.chunked = s.chunked, t.opens = g_opens, t.drops = g_drops, t.live = g_live;
    t.installed = g_installed, t.vfsReady = false;
    t.replace = g_replace, t.seekHooked = g_seekHooked, t.off = g_vhOff != 0;
    t.libReads = r.reads, t.exeReads = r.exeReads, t.noCtx = r.noCtx, t.libErr = r.libErr, t.checked = r.checked;
    t.checkDiff = r.checkDiff, t.checkSkip = r.checkSkip, t.seeks = r.seeks, t.seekFail = r.seekFail;
    t.exeSeeks = r.exeSeeks, t.resync = r.resync, t.resyncFail = r.resyncFail, t.traced = r.traced;
    t.cacheHits = g_cacheHit;
    return t;
}

void TraceClose() {
    if (!g_trBuf) return;
    TraceFlush();
    AcquireSRWLockExclusive(&g_trLk);
    g_trFull = true;
    if (g_trFile != INVALID_HANDLE_VALUE) CloseHandle(g_trFile);
    g_trFile = INVALID_HANDLE_VALUE;
    ReleaseSRWLockExclusive(&g_trLk);
}

void Install() {
    static bool done;
    if (done) return;
    done = true;
    g_replace = true;   // REMOVE_OLD: replace is the only mode
    const bool trace = IniInt("vfshook", "trace", 0) != 0;
    g_vhCfg.every = IniInt("vfshook", "every", 1);
    g_vhCfg.posEvery = IniInt("vfshook", "pos_every", 64);
    g_vhCfg.logDiff = IniInt("vfshook", "log_diff", 10);
    g_vhCfg.checkEvery = IniInt("vfshook", "check_every", 0);   // diagnosis only: N-th Read also done by the exe and compared (0 = never)
    {
        int kb = IniInt("vfshook", "host_map_kb", 1024);
        kb = kb < 64 ? 64 : kb > 16384 ? 16384 : kb;
        g_mapWin = uint32_t(kb) << 10;
    }
    g_openCheck = IniInt("vfshook", "open_check", 16);
    g_chunk = uint32_t(IniInt("vfshook", "chunk_kb", 256)) * 1024u;
    g_maxCtx = uint32_t(IniInt("vfshook", "max_ctx", 128));
    g_reportS = IniInt("vfshook", "report_s", 10);
    if (g_reportS < 1) g_reportS = 1;
    if (g_chunk < 4096) g_chunk = 4096;
    if (g_vhCfg.checkEvery < 0) g_vhCfg.checkEvery = 0;

    const uint32_t r = At<uint32_t>(kSlotRead), d = At<uint32_t>(kSlotDtor), sk = At<uint32_t>(kSlotSeek);
    if (r != kRead || d != kDtor || memcmp(reinterpret_cast<const void*>(uintptr_t(kRead)), kReadHead, 8) != 0 ||
        memcmp(reinterpret_cast<const void*>(uintptr_t(kDtor)), kDtorHead, 8) != 0) {
        Log("VFSHOOK: not installed: slot %08X = %08X (want %08X), slot %08X = %08X (want %08X) or function bytes differ",
            unsigned(kSlotRead), r, kRead, unsigned(kSlotDtor), d, kDtor);
        return;
    }
    const bool seekOk = sk == kSeek && memcmp(reinterpret_cast<const void*>(uintptr_t(kSeek)), kSeekHead, 8) == 0;
    if (!seekOk) {
        Log("VFSHOOK: not installed: Seek slot %08X = %08X (want %08X) or its bytes differ (the exe reads its files itself)",
            unsigned(kSlotSeek), sk, kSeek);
        return;
    }
    const bool hookSeek = true;
    g_ctx = new std::unordered_map<uint32_t, Ctx*>();
    g_ctx->reserve(256);
    g_tsc0 = __rdtsc();
    QueryPerformanceCounter(&g_qpc0);
    if (trace) ResolveRoot();
    g_vhCfg.origRead = kRead;
    g_vhCfg.origDtor = kDtor;
    g_vhCfg.origSeek = kSeek;
    VhOps o{};
    o.now = &OpNow;
    o.prepare = &OpPrepare;
    o.lib_read = &OpLibRead;
    o.drop = &OpDrop;
    o.scratch = &OpScratch;
    o.os_pos = &OpOsPos;
    o.diff = &OpDiff;
    o.os_seek = &OpOsSeek;
    o.set_err = &OpSetErr;
    o.trace = &OpTrace;
    g_vhOps = o;
    if (hookSeek && trace && TraceOpen()) g_vhCfg.trace = 1;
    // destructor first: every context created after the Read slot goes live has its drop hook already in place;
    // then Seek (replace: must see every Seek before the first library Read); then Read.
    if (!SetSlot(kSlotDtor, kDtor, reinterpret_cast<const void*>(&VhDtorEntry))) {
        Log("VFSHOOK: not installed: cannot write slot %08X", unsigned(kSlotDtor));
        return;
    }
    if (hookSeek) {
        g_seekHooked = SetSlot(kSlotSeek, kSeek, reinterpret_cast<const void*>(&VhSeekEntry));
        if (!g_seekHooked) {   // dtor hook only: no context is ever made without the Seek hook
            Log("VFSHOOK: cannot write Seek slot %08X: not installed (the exe reads its files itself)", unsigned(kSlotSeek));
            g_replace = false;
            g_vhCfg.trace = 0;
            return;
        }
    }
    g_vhCfg.replace = g_replace ? 1 : 0;
    if (!SetSlot(kSlotRead, kRead, reinterpret_cast<const void*>(&VhReadEntry))) {
        Log("VFSHOOK: Read slot %08X not written: dtor hook only (no effect)", unsigned(kSlotRead));
        g_vhCfg.replace = 0;
        g_replace = false;
        return;
    }
    g_installed = true;
    LinkAttach();
    {
        ftabc::Ready();
        AddFlush(&MapFlush);
        Log("VFSHOOK map: the mapped game file serves what the section does not (old way removed), host_map_kb=%u open_check=%ld; file table %s (CHUA THU)",
            g_mapWin >> 10, g_openCheck, ftabc::g_base ? "of BSP.exe: names / sizes / times of streams from it" : "absent ([entry] file_table=0)");
    }
    CloseHandle(CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr));
    Log("VFSHOOK: installed (slots %08X Read, %08X dtor%s), mode=REPLACE (mapped file, no BlockFile) check_every=%ld trace=%ld "
        "max_ctx=%u report=%d s", unsigned(kSlotRead), unsigned(kSlotDtor), g_seekHooked ? ", 0xD691CC Seek" : "", g_vhCfg.checkEvery,
        g_vhCfg.trace, g_maxCtx, g_reportS);
}
}  // namespace ultra::vfshook
