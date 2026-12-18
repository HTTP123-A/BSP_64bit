// vfs_link_client.cpp - worker side of the B2 VFS link (vfs_link_client.h). claude2 x64_rest_1312, 13/12/2026; v2 (no wait, relative
// names, partial slots, direct views with holds) claude2 vfs_direct_1312 part 2. CHUA THU in game.
// No std containers, no allocation, no C++ exceptions: this code runs under the naked Read thunk of vfs_hook_core.h.
#include "vfs_link_client.h"
#include <cstdlib>   // _countof
#include <stdio.h>
#include <string.h>

namespace vfslink {
namespace {

constexpr uint32_t kMaxWindows = 8;

struct Window {
    uint8_t* view = nullptr;
    uint64_t base = 0;            // section offset of view[0] (multiple of 64 KB)
    uint32_t len = 0;
    long refs = 0;                // copies running out of this view (under g_winLk)
    uint32_t stamp = 0;
};

LogFn g_log;
Options g_opt;
HANDLE g_linkMap, g_dataMap, g_event;
vlink::LinkBlock* g_blk;
uint64_t g_dataBytes;             // pageCount * 64 KB
uint32_t g_windowBytes = 1u << 20, g_windowCount = 4;
uint32_t g_staleMs, g_maxFails;
volatile long g_attached, g_off, g_offLogged, g_epoch;
SRWLOCK g_pushLk = SRWLOCK_INIT;  // the hint ring is single-producer: the game's threads take turns
SRWLOCK g_winLk = SRWLOCK_INIT;
Window g_win[kMaxWindows];
uint32_t g_winClock, g_hintSeq;
wchar_t g_root[520];              // Options::root (copied)
size_t g_rootLen;
volatile long g_myHolds[vlink::kDirMax];   // holds this process put on each slot (Detach gives them back)
volatile long g_directBytes;               // address space of the direct views now
long g_directBudget;                       // Options::directMb in bytes (<= 1 GB)

volatile long g_served, g_fallback, g_miss, g_stale, g_changed, g_mismatch, g_crcBad, g_mapFail, g_failures, g_hints, g_hintDrop,
    g_rehints, g_maps, g_readyAtOpen, g_opensRel, g_beyond, g_direct, g_directNow, g_directOverBudget, g_holdRace;
volatile LONG64 g_servedBytes;

void Count(volatile long* c) { _InterlockedIncrement(c); }
void Shared(volatile uint32_t* c) { _InterlockedIncrement(reinterpret_cast<volatile long*>(c)); }   // header counters (informational)
void SharedAdd(volatile uint32_t* c, long v) { _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(c), v); }

void Failure(const char* why) {   // hard failure: after maxFails the link is off for the rest of the process
    const long n = _InterlockedIncrement(&g_failures);
    if (g_blk) Shared(&g_blk->h.failures);
    if (g_maxFails && n >= long(g_maxFails) && !_InterlockedExchange(&g_off, 1)) {
        if (g_blk) g_blk->h.workerState = vlink::kWorkerOff;
        if (g_log && !_InterlockedExchange(&g_offLogged, 1))
            g_log("vfs_link: OFF for the rest of the process after %ld failures (last: %s): every read takes the old path", n, why);
    }
}

bool HostHealthy() {
    if (vlink::LoadAcquire(&g_blk->h.hostState) != vlink::kHostRunning) return false;
    const uint32_t beat = vlink::LoadAcquire(&g_blk->h.hostBeatMs);   // first the beat, then the clock: a beat newer than
    const int32_t age = int32_t(GetTickCount() - beat);                // "now" (tick moved in between) is age <= 0, not stale
    return age <= int32_t(g_staleMs);
}

uint64_t FileTimeOf(const FILETIME& f) { return (uint64_t(f.dwHighDateTime) << 32) | f.dwLowDateTime; }

// UTF-8 name for the hint: below the game folder the relative name (lower case ASCII, '\\'), else the full path
bool NameOf(const wchar_t* w, File* f) {
    f->relName = 0;
    if (g_rootLen && _wcsnicmp(w, g_root, g_rootLen) == 0 && w[g_rootLen] == L'\\' && w[g_rootLen + 1]) {
        const int n = WideCharToMultiByte(CP_UTF8, 0, w + g_rootLen + 1, -1, f->path, int(sizeof f->path), nullptr, nullptr);
        if (n > 1) {
            for (int i = 0; i < n - 1; ++i) {
                char& c = f->path[i];
                if (c >= 'A' && c <= 'Z') c = char(c + 32);
                if (c == '/') c = '\\';
            }
            if (vlink::PlainRelName(f->path, uint32_t(n - 1))) {
                f->pathBytes = uint32_t(n - 1);
                f->relName = 1;
                return true;
            }
        }
    }
    const int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, f->path, int(sizeof f->path), nullptr, nullptr);
    if (n <= 1) { f->pathBytes = 0; return false; }   // empty, or longer than kHintPathMax (fails with ERROR_INSUFFICIENT_BUFFER)
    f->pathBytes = uint32_t(n - 1);
    return true;
}

bool PostHint(const File* f) {
    vlink::HintSlot s;
    AcquireSRWLockExclusive(&g_pushLk);
    const bool made = vlink::MakeHint(&s, f->op, f->flags, ++g_hintSeq, f->path, f->pathBytes, f->fileSize, f->writeTime, f->entryOffset,
                                      f->packedBytes, f->op == vlink::kOpHintEntry ? uint32_t(f->size) : 0u);
    const bool ok = made && vlink::HintPush(&g_blk->hints, s);
    ReleaseSRWLockExclusive(&g_pushLk);
    if (!ok) {
        Count(&g_hintDrop);
        Shared(&g_blk->h.hintsDropped);
        return false;
    }
    Count(&g_hints);
    Shared(&g_blk->h.hintsPosted);
    if (g_event) SetEvent(g_event);
    return true;
}

// the slot holds this file (or, for an open file, a prefix of it)
bool Matches(const File* f, const vlink::DirSlot& d) {
    if (f->op == vlink::kOpHintEntry) return d.dataBytes == f->size && d.writeTime == f->writeTime && d.fileSize == f->fileSize;
    if (d.fileSize != f->fileSize || (f->writeTime && d.writeTime != f->writeTime) || d.dataBytes > d.fileSize) return false;
    return d.dataBytes == d.fileSize || (d.flags & vlink::kSlotFlagPartial);
}

// Finds the published slot of f (state ready, same key). Result: 1 found (f->slot / gen set), 0 none, -1 found but its size /
// time do not match (corrupt or a different version of the file), 2 failed on BSP.exe's side.
int Lookup(File* f) {
    const uint32_t cap = g_blk->h.dirCap;
    for (uint32_t i = 0; i < vlink::kProbe && i < cap; ++i) {
        const uint32_t idx = (f->keyLo + i) & (cap - 1);
        vlink::DirSlot d;
        uint32_t seq;
        if (!vlink::SlotRead(&g_blk->dir[idx], &d, &seq)) continue;   // being changed: not now
        if (d.keyLo != f->keyLo || d.keyHi != f->keyHi) continue;
        if (d.state == vlink::kSlotFailed) { f->why = kWhyFailed; f->whyFail = d.failCode; return 2; }
        if (d.state != vlink::kSlotReady) { f->why = kWhyLoading; return 0; }
        if (!Matches(f, d)) { f->why = kWhyMismatch; return -1; }
        f->slot = idx;
        f->gen = d.gen;
        f->crcOk = 0;
        return 1;
    }
    f->why = kWhyAbsent;
    return 0;
}

// ---- windows of the data section
void ReleaseWindow(int idx, uint8_t* tempView) {
    if (idx < 0) { if (tempView) UnmapViewOfFile(tempView); return; }
    AcquireSRWLockExclusive(&g_winLk);
    --g_win[idx].refs;
    ReleaseSRWLockExclusive(&g_winLk);
}
// Pointer to section bytes [off, off + need) (need <= window size). *idx = window index, or -1 for a short-lived view (*tempView).
uint8_t* AcquireWindow(uint64_t off, uint32_t need, int* idx, uint8_t** tempView) {
    *idx = -1;
    *tempView = nullptr;
    AcquireSRWLockExclusive(&g_winLk);
    int lru = -1;
    for (uint32_t i = 0; i < g_windowCount; ++i) {
        Window& w = g_win[i];
        if (w.view && off >= w.base && off + need <= w.base + w.len) {
            ++w.refs;
            w.stamp = ++g_winClock;
            *idx = int(i);
            uint8_t* p = w.view + (off - w.base);
            ReleaseSRWLockExclusive(&g_winLk);
            return p;
        }
        if (w.refs == 0 && (lru < 0 || !w.view || (g_win[lru].view && w.stamp < g_win[lru].stamp))) lru = int(i);
    }
    const uint64_t base = off & ~uint64_t(vlink::kPageBytes - 1);
    uint64_t len = (off - base) + need;
    if (len < g_windowBytes) len = g_windowBytes;
    len = (len + vlink::kPageBytes - 1) & ~uint64_t(vlink::kPageBytes - 1);
    if (base + len > g_dataBytes) len = g_dataBytes - base;
    if (lru >= 0 && g_win[lru].view) { UnmapViewOfFile(g_win[lru].view); g_win[lru].view = nullptr; }
    uint8_t* v = static_cast<uint8_t*>(MapViewOfFile(g_dataMap, FILE_MAP_READ, DWORD(base >> 32), DWORD(base), SIZE_T(len)));
    if (!v) {
        ReleaseSRWLockExclusive(&g_winLk);
        return nullptr;
    }
    Count(&g_maps);
    if (lru < 0) {   // every window is in use by another thread: this view lives only for this copy
        ReleaseSRWLockExclusive(&g_winLk);
        *tempView = v;
        return v + (off - base);
    }
    Window& w = g_win[lru];
    w.view = v; w.base = base; w.len = uint32_t(len); w.refs = 1; w.stamp = ++g_winClock;
    *idx = lru;
    ReleaseSRWLockExclusive(&g_winLk);
    return v + (off - base);
}

// Copies section bytes [off, off + n) to dst (or only feeds them to the CRC when dst is null). false: a view could not be mapped.
bool CopyOut(uint64_t off, uint8_t* dst, uint64_t n, uint32_t* crc) {
    while (n) {
        const uint32_t chunk = n > g_windowBytes ? g_windowBytes : uint32_t(n);
        int idx;
        uint8_t* temp;
        const uint8_t* src = AcquireWindow(off, chunk, &idx, &temp);
        if (!src) return false;
        if (dst) { memcpy(dst, src, chunk); dst += chunk; }
        if (crc) *crc = vlink::Crc32(src, chunk, *crc);
        ReleaseWindow(idx, temp);
        off += chunk;
        n -= chunk;
    }
    return true;
}

// common part of OpenFile / OpenRel / OpenEntry after the fields are set. v2: never waits. A file BSP.exe published already (from the
// mission list) needs no hint.
bool Begin(File* f) {
    f->valid = 1;
    f->slot = 0xFFFFFFFFu;
    f->lastLookupMs = GetTickCount();
    if (Lookup(f) == 1) { Count(&g_readyAtOpen); return true; }
    f->slot = 0xFFFFFFFFu;
    PostHint(f);
    return true;
}

}  // namespace

bool Attach(const char* linkName, const Options& o, LogFn log) {
    if (g_attached) return true;
    g_log = log;
    g_opt = o;
    HANDLE m = OpenFileMappingA(FILE_MAP_READ | FILE_MAP_WRITE, FALSE, linkName);
    vlink::LinkBlock* b = m ? static_cast<vlink::LinkBlock*>(MapViewOfFile(m, FILE_MAP_READ | FILE_MAP_WRITE, 0, 0, sizeof(vlink::LinkBlock)))
                            : nullptr;
    if (!b || !vlink::HeaderValid(b)) {
        if (log) log("vfs_link: %s not usable (mapping %s, error %lu, magic %08X version %u, this DLL speaks v%u): vfs=host asked, the old "
                     "path is used", linkName, m ? "found" : "missing", GetLastError(), b ? b->h.magic : 0u, b ? b->h.version : 0u,
                     vlink::kVersion);
        if (b) UnmapViewOfFile(b);
        if (m) CloseHandle(m);
        return false;
    }
    HANDLE dm = OpenFileMappingA(FILE_MAP_READ, FALSE, b->h.dataName);
    char evName[80];
    vlink::EventName(evName, sizeof evName, linkName);
    HANDLE ev = OpenEventA(EVENT_MODIFY_STATE, FALSE, evName);
    if (!dm) {
        if (log) log("vfs_link: data section %s missing (error %lu): the old path is used", b->h.dataName, GetLastError());
        if (ev) CloseHandle(ev);
        UnmapViewOfFile(b);
        CloseHandle(m);
        return false;
    }
    g_linkMap = m; g_dataMap = dm; g_event = ev; g_blk = b;
    g_dataBytes = uint64_t(b->h.pageCount) * vlink::kPageBytes;
    uint32_t kb = o.windowKb < 64 ? 64 : o.windowKb > 16384 ? 16384 : o.windowKb;
    g_windowBytes = (kb << 10) & ~(vlink::kPageBytes - 1);
    g_windowCount = o.windows < 1 ? 1 : o.windows > kMaxWindows ? kMaxWindows : o.windows;
    g_staleMs = b->h.staleMs ? b->h.staleMs : 2000;
    g_maxFails = b->h.maxFails;
    g_directBudget = long((o.directMb > 1024 ? 1024u : o.directMb) << 20);
    g_rootLen = 0;
    if (o.root) {
        const size_t n = wcslen(o.root);
        if (n && n < _countof(g_root)) {
            wcscpy_s(g_root, o.root);
            g_rootLen = n;
            while (g_rootLen && g_root[g_rootLen - 1] == L'\\') g_root[--g_rootLen] = 0;
        }
    }
    g_opt.root = nullptr;
    b->h.workerPid = GetCurrentProcessId();
    vlink::StoreRelease(&b->h.workerState, vlink::kWorkerAttached);
    _InterlockedExchange(&g_attached, 1);
    if (log)
        log("vfs_link: attached %s (BSP.exe pid %u, protocol v%u, data %s %u MB, files up to %u MB, prefix only above %u MB, stale %u ms, "
            "max fails %u), %u windows of %u KB, direct views up to %u MB, crc %u, never waits (header wait %u ms ignored), root %ls",
            linkName, b->h.hostPid, b->h.version, b->h.dataName, unsigned(g_dataBytes >> 20), b->h.maxFileBytes >> 20, b->h.partBytes >> 20,
            g_staleMs, g_maxFails, g_windowCount, g_windowBytes >> 10, unsigned(g_directBudget >> 20), o.crcCheck, b->h.waitMs,
            g_rootLen ? g_root : L"(none)");
    return true;
}

bool AttachFromEnv(const Options& o, LogFn log) {
    char name[96];
    const DWORD n = GetEnvironmentVariableA(vlink::kEnvName, name, sizeof name);
    if (!n || n >= sizeof name) return false;                 // vfs=worker: nothing new runs
    SetEnvironmentVariableA(vlink::kEnvName, nullptr);        // bsp_r4host / logic64 / au64 must not see it
    return Attach(name, o, log);
}

void Detach() {
    AcquireSRWLockExclusive(&g_winLk);
    for (auto& w : g_win) {
        if (w.view) UnmapViewOfFile(w.view);
        w = Window{};
    }
    ReleaseSRWLockExclusive(&g_winLk);
    _InterlockedIncrement(&g_epoch);   // views still mapped keep their bytes; UnmapDirect then only unmaps
    if (g_blk)
        for (uint32_t s = 0; s < vlink::kDirMax; ++s) {
            const long mine = _InterlockedExchange(&g_myHolds[s], 0);
            if (mine) _InterlockedExchangeAdd(reinterpret_cast<volatile long*>(&g_blk->holds[s]), -mine);
        }
    if (g_blk) UnmapViewOfFile(g_blk);
    if (g_dataMap) CloseHandle(g_dataMap);
    if (g_linkMap) CloseHandle(g_linkMap);
    if (g_event) CloseHandle(g_event);
    g_blk = nullptr; g_dataMap = g_linkMap = g_event = nullptr;
    _InterlockedExchange(&g_attached, 0);
}

bool Active() { return g_attached && !g_off; }

bool OpenFile(File* f, HANDLE gameHandle, const wchar_t* fullPath) {
    if (!Active() || !f || !fullPath) return false;
    BY_HANDLE_FILE_INFORMATION fi;
    if (!GetFileInformationByHandle(gameHandle, &fi)) return false;
    if (!NameOf(fullPath, f)) { Count(&g_hintDrop); return false; }
    f->op = vlink::kOpHintOpen;
    f->flags = 0;
    f->fileSize = f->size = (uint64_t(fi.nFileSizeHigh) << 32) | fi.nFileSizeLow;
    f->writeTime = FileTimeOf(fi.ftLastWriteTime);
    f->entryOffset = 0;
    f->packedBytes = 0;
    const vlink::Key k = vlink::MakeKey(f->path, f->pathBytes, f->op, 0);
    f->keyLo = k.lo; f->keyHi = k.hi;
    return Begin(f);
}

bool OpenRel(File* f, const char* rel, uint32_t relBytes, uint64_t size, uint64_t writeTime) {
    if (!Active() || !f || !rel || relBytes >= sizeof f->path) return false;
    for (uint32_t i = 0; i < relBytes; ++i) {
        char c = rel[i];
        if (c >= 'A' && c <= 'Z') c = char(c + 32);
        if (c == '/') c = '\\';
        f->path[i] = c;
    }
    f->path[relBytes] = 0;
    if (!vlink::PlainRelName(f->path, relBytes)) { f->pathBytes = 0; return false; }
    f->pathBytes = relBytes;
    f->relName = 1;
    f->op = vlink::kOpHintOpen;
    f->flags = 0;
    f->fileSize = f->size = size;
    f->writeTime = writeTime;
    f->entryOffset = 0;
    f->packedBytes = 0;
    const vlink::Key k = vlink::MakeKey(f->path, f->pathBytes, f->op, 0);
    f->keyLo = k.lo; f->keyHi = k.hi;
    Count(&g_opensRel);
    return Begin(f);
}

bool OpenEntry(File* f, const wchar_t* archivePath, uint64_t entryOffset, uint32_t packedBytes, uint32_t entrySize, bool deflate) {
    if (!Active() || !f || !archivePath || !entrySize || !packedBytes) return false;
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!GetFileAttributesExW(archivePath, GetFileExInfoStandard, &a)) return false;
    if (!NameOf(archivePath, f)) { Count(&g_hintDrop); return false; }
    f->op = vlink::kOpHintEntry;
    f->flags = deflate ? vlink::kHintFlagDeflate : 0;
    f->fileSize = (uint64_t(a.nFileSizeHigh) << 32) | a.nFileSizeLow;
    f->writeTime = FileTimeOf(a.ftLastWriteTime);
    f->size = entrySize;
    f->entryOffset = entryOffset;
    f->packedBytes = packedBytes;
    const vlink::Key k = vlink::MakeKey(f->path, f->pathBytes, f->op, entryOffset);
    f->keyLo = k.lo; f->keyHi = k.hi;
    if (f->size > g_blk->h.maxFileBytes) return false;
    return Begin(f);
}

int Probe(File* f) {
    if (!f || !f->valid || f->bad || !Active()) return 0;
    const int r = Lookup(f);
    if (r != 1) f->slot = 0xFFFFFFFFu;
    return r;
}

bool Read(File* f, uint64_t pos, void* dst, uint32_t n, uint32_t* got) {
    if (!f || !f->valid || f->bad || !Active()) { if (f) f->why = f->bad ? kWhyMismatch : kWhyOff; return false; }
    auto fallback = [](volatile long* why) {
        Count(why);
        Count(&g_fallback);
        Shared(&g_blk->h.fallbacks);
        return false;
    };
    if (!HostHealthy()) {
        Failure("BSP.exe heartbeat stale or service stopped");
        f->why = kWhyStale;
        return fallback(&g_stale);
    }
    const uint32_t now = GetTickCount();
    if (f->slot == 0xFFFFFFFFu) {
        if (now == f->lastLookupMs) { if (f->why == kWhyNone) f->why = kWhySameMs; return fallback(&g_miss); }
        f->lastLookupMs = now;
        const int r = Lookup(f);
        if (r < 0) { f->bad = 1; Failure("size or time of a published file do not match"); return fallback(&g_mismatch); }
        if (r != 1) { f->slot = 0xFFFFFFFFu; return fallback(&g_miss); }
    }
    vlink::DirSlot d;
    uint32_t seq;
    vlink::DirSlot* live = &g_blk->dir[f->slot];
    if (!vlink::SlotRead(live, &d, &seq)) { f->why = kWhyEvicted; return fallback(&g_changed); }
    if (d.state != vlink::kSlotReady || d.keyLo != f->keyLo || d.keyHi != f->keyHi) {
        f->why = kWhyEvicted;
        // evicted (and maybe the slot reused by another file): look again later, hint again once
        f->slot = 0xFFFFFFFFu;
        if (f->rehints < g_opt.rehint) { ++f->rehints; Count(&g_rehints); PostHint(f); }
        return fallback(&g_changed);
    }
    if (!Matches(f, d)) {
        f->bad = 1;
        Failure("size or time of a published file do not match");
        return fallback(&g_mismatch);
    }
    if (d.gen != f->gen) { f->gen = d.gen; f->crcOk = 0; }   // the same file published again (after eviction): new generation
    const uint64_t sectionOff = uint64_t(d.firstPage) * vlink::kPageBytes;
    if (uint64_t(d.pageCount) * vlink::kPageBytes < d.dataBytes || sectionOff + d.dataBytes > g_dataBytes) {
        f->bad = 1;
        Failure("slot outside the data section");
        return fallback(&g_mismatch);
    }
    const uint64_t left = pos < f->size ? f->size - pos : 0;
    const uint32_t m = left < n ? uint32_t(left) : n;
    if (pos + m > d.dataBytes && m) { f->why = kWhyBeyond; return fallback(&g_beyond); }   // beyond the published prefix: the old path (not a failure)
    if (g_opt.crcCheck && !f->crcOk) {
        uint32_t crc = 0;
        if (!CopyOut(sectionOff, nullptr, d.dataBytes, &crc)) { Failure("MapViewOfFile"); return fallback(&g_mapFail); }
        if (!vlink::SlotStill(live, seq)) return fallback(&g_changed);
        if (crc != d.crc) { f->bad = 1; Failure("CRC"); return fallback(&g_crcBad); }
        f->crcOk = 1;
    }
    if (m && !CopyOut(sectionOff + pos, static_cast<uint8_t*>(dst), m, nullptr)) { Failure("MapViewOfFile"); f->why = kWhyMapFail; return fallback(&g_mapFail); }
    if (!vlink::SlotStill(live, seq)) { f->why = kWhyEvicted; return fallback(&g_changed); }   // evicted while copying: the copy may hold another file's bytes
    live->lastUseMs = now;
    Count(&g_served);
    Shared(&g_blk->h.served);
    InterlockedExchangeAdd64(&g_servedBytes, m);
    *got = m;
    return true;
}

bool MapDirect(File* f, const uint8_t** base, uint64_t* bytes) {
    if (!f || !base || !bytes) return false;
    if (f->view) { *base = f->view; *bytes = f->viewData; return true; }
    if (!f->valid || f->bad || !Active() || g_directBudget <= 0) { f->why = f->bad ? kWhyMismatch : g_directBudget <= 0 ? kWhyBudget : kWhyOff; return false; }
    if (f->slot == 0xFFFFFFFFu) {
        const int r = Lookup(f);
        if (r < 0) { f->bad = 1; Failure("size or time of a published file do not match"); Count(&g_mismatch); return false; }
        if (r != 1) { f->slot = 0xFFFFFFFFu; return false; }
    }
    const uint32_t slot = f->slot;
    vlink::DirSlot d;
    uint32_t seq;
    if (!vlink::SlotRead(&g_blk->dir[slot], &d, &seq)) { f->why = kWhyEvicted; return false; }
    if (d.state != vlink::kSlotReady || d.keyLo != f->keyLo || d.keyHi != f->keyHi) { f->slot = 0xFFFFFFFFu; f->why = kWhyEvicted; return false; }
    if (!Matches(f, d)) { f->bad = 1; Failure("size or time of a published file do not match"); Count(&g_mismatch); return false; }
    const uint64_t off = uint64_t(d.firstPage) * vlink::kPageBytes, len64 = uint64_t(d.pageCount) * vlink::kPageBytes;
    if (len64 < d.dataBytes || off + len64 > g_dataBytes || len64 > 0x40000000u) {
        f->bad = 1;
        Failure("slot outside the data section");
        return false;
    }
    if (len64 == 0) {   // an empty file: nothing to map, nothing to hold
        static const uint8_t kNone[1] = {0};
        f->view = kNone; f->viewData = 0; f->viewLen = 0; f->heldSlot = 0xFFFFFFFFu;
        *base = f->view; *bytes = 0;
        return true;
    }
    const long len = long(len64);
    if (len64 > uint64_t(g_directBudget)) { Count(&g_directOverBudget); f->why = kWhyBudget; return false; }
    if (_InterlockedExchangeAdd(&g_directBytes, len) + len > g_directBudget) {   // over the address budget: no view
        _InterlockedExchangeAdd(&g_directBytes, -len);
        Count(&g_directOverBudget);
        f->why = kWhyBudget;
        return false;
    }
    if (!vlink::HoldTake(g_blk, slot, seq)) {   // BSP.exe began to change the slot just now
        _InterlockedExchangeAdd(&g_directBytes, -len);
        Count(&g_holdRace);
        f->slot = 0xFFFFFFFFu;
        f->why = kWhyHoldRace;
        return false;
    }
    const uint8_t* v = static_cast<const uint8_t*>(MapViewOfFile(g_dataMap, FILE_MAP_READ, DWORD(off >> 32), DWORD(off), SIZE_T(len64)));
    if (!v) {
        vlink::HoldDrop(g_blk, slot);
        _InterlockedExchangeAdd(&g_directBytes, -len);
        Count(&g_mapFail);   // address space fragmented: normal in a 32-bit process, not a link failure
        f->why = kWhyMapFail;
        return false;
    }
    if (g_opt.crcCheck && vlink::Crc32(v, size_t(d.dataBytes)) != d.crc) {
        UnmapViewOfFile(v);
        vlink::HoldDrop(g_blk, slot);
        _InterlockedExchangeAdd(&g_directBytes, -len);
        f->bad = 1;
        Count(&g_crcBad);
        Failure("CRC (direct)");
        return false;
    }
    _InterlockedIncrement(&g_myHolds[slot]);
    f->view = v;
    f->viewData = d.dataBytes;
    f->viewLen = uint32_t(len64);
    f->heldSlot = slot;
    f->epoch = uint32_t(g_epoch);
    Count(&g_direct);
    Count(&g_directNow);
    Shared(&g_blk->h.directViews);
    SharedAdd(&g_blk->h.directKb, long(len64 >> 10));
    g_blk->dir[slot].lastUseMs = GetTickCount();
    *base = v;
    *bytes = d.dataBytes;
    return true;
}

void UnmapDirect(File* f) {
    if (!f || !f->view) return;
    if (f->viewLen) {
        UnmapViewOfFile(f->view);
        _InterlockedExchangeAdd(&g_directBytes, -long(f->viewLen));
        _InterlockedDecrement(&g_directNow);
        if (g_blk && f->epoch == uint32_t(g_epoch)) {   // after a Detach the hold was given back already
            _InterlockedDecrement(&g_myHolds[f->heldSlot]);
            vlink::HoldDrop(g_blk, f->heldSlot);
            SharedAdd(&g_blk->h.directViews, -1);
            SharedAdd(&g_blk->h.directKb, -long(f->viewLen >> 10));
        }
    }
    f->view = nullptr;
    f->viewData = 0;
    f->viewLen = 0;
}

const char* WhyName(uint32_t why) {
    static const char* const kName[kWhyCount] = {"none", "not_published", "loading", "failed_on_bsp_exe", "same_ms", "evicted", "beyond_prefix",
                                                 "over_direct_budget", "map_fail", "mismatch", "hold_race", "bsp_exe_stale", "link_off"};
    return why < kWhyCount ? kName[why] : "?";
}

Stats GetStats() {
    Stats s{};
    s.attached = g_attached != 0;
    s.off = g_off != 0;
    s.served = g_served; s.fallback = g_fallback; s.miss = g_miss; s.stale = g_stale; s.changed = g_changed; s.mismatch = g_mismatch;
    s.crcBad = g_crcBad; s.mapFail = g_mapFail; s.failures = g_failures; s.hints = g_hints; s.hintDrop = g_hintDrop; s.waits = 0;
    s.waitHits = 0; s.rehints = g_rehints; s.maps = g_maps;
    s.waitMs = 0.0;
    s.servedMb = double(g_servedBytes) / 1048576.0;
    s.readyAtOpen = g_readyAtOpen; s.opensRel = g_opensRel; s.beyond = g_beyond; s.direct = g_direct; s.directNow = g_directNow;
    s.directKb = long(g_directBytes >> 10); s.directBudget = g_directOverBudget; s.holdRace = g_holdRace;
    return s;
}

void FormatCheckLine(char* buf, size_t n) {
    const Stats s = GetStats();
    const vlink::LinkHeader* h = g_blk ? &g_blk->h : nullptr;
    _snprintf_s(buf, n, _TRUNCATE,
                "BSPCHECK vfs_link mode=host attached=%d off=%d served=%ld fallback=%ld miss=%ld stale=%ld changed=%ld mismatch=%ld "
                "crc_bad=%ld map_fail=%ld failures=%ld hints=%ld hint_drop=%ld rehints=%ld waits=0 wait_ms=0.0 served_mb=%.1f maps=%ld "
                "ready_at_open=%ld opens_rel=%ld prefilled=%u pinned=%u prefetch_full=%u partial=%u beyond=%ld big_skipped=%u direct=%ld "
                "direct_now=%ld direct_kb=%ld direct_budget=%ld hold_race=%ld held_skips=%u host_file_reads=%u committed_mb=%u",
                s.attached ? 1 : 0, s.off ? 1 : 0, s.served, s.fallback, s.miss, s.stale, s.changed, s.mismatch, s.crcBad, s.mapFail,
                s.failures, s.hints, s.hintDrop, s.rehints, s.servedMb, s.maps, s.readyAtOpen, s.opensRel, h ? h->prefetched : 0u,
                h ? h->pinned : 0u, h ? h->prefetchFull : 0u, h ? h->partialPublished : 0u, s.beyond, h ? h->bigSkipped : 0u, s.direct,
                s.directNow, s.directKb, s.directBudget, s.holdRace, h ? h->heldSkips : 0u, h ? h->fileReads : 0u, h ? h->committedMb : 0u);
}

vlink::LinkBlock* TestBlock() { return g_blk; }

bool TestPushRaw(const vlink::HintSlot& s) {
    if (!g_blk) return false;
    AcquireSRWLockExclusive(&g_pushLk);
    const bool ok = vlink::HintPush(&g_blk->hints, s);
    ReleaseSRWLockExclusive(&g_pushLk);
    if (ok && g_event) SetEvent(g_event);
    return ok;
}

}  // namespace vfslink
