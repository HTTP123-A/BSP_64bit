// vfs_link_client.h - worker side (x86 bsp_ultra.dll, offline tests) of the B2 VFS link to BSP.exe (src\entry_x64\common\vfs_link.h).
// claude2 x64_rest_1312, 13/12/2026; protocol v2 + direct views: claude2 vfs_direct_1312 part 2, 13/12/2026. CHUA THU in game.
//
// Used by vfs_hook.cpp (replace mode) only when BSP.exe runs with [entry] vfs=host (it then sets the environment variable BSP_VFS).
// Without it Attach() finds nothing and none of this runs: the game reads exactly as before.
// Rules: NO call waits for BSP.exe (v2: not even at open; LinkHeader.waitMs is ignored). Every function returns "not served" on any doubt
// (BSP.exe gone / stale heartbeat, slot changing, generation or size not matching, CRC, map failure) and the caller reads the old way;
// after LinkHeader.maxFails hard failures the link is off for the rest of the process. Nothing throws, nothing allocates.
// Address space: `windows` views of at most window_kb + 64 KB each for Read(), plus the direct views of MapDirect (at most
// Options::directMb together); the data section itself is never mapped as a whole in the 32-bit process.
#pragma once
#include <windows.h>
#include <stdint.h>
#include "../../../entry_x64/common/vfs_link.h"

namespace vfslink {

using LogFn = void (*)(const char* fmt, ...);

struct Options {
    uint32_t windowKb = 1024;       // size of one mapped window of the data section
    uint32_t windows = 4;           // windows kept mapped (1..8)
    uint32_t crcCheck = 0;          // 1: check the CRC of an entry once per file before its first served read / when it is mapped direct
    uint32_t rehint = 1;            // hints again per file when its published entry went away (evicted)
    uint32_t directMb = 64;         // address space for MapDirect views together ([vfshook] host_direct_mb); 0 = MapDirect always fails
    const wchar_t* root = nullptr;  // game folder as GetFinalPathNameByHandleW names it: OpenFile names files below it relative (v2 key)
};

// Per stream (file / archive entry). Zero-initialised by the constructor; used by one thread at a time.
// finish4_files_1412: why the last Read / MapDirect of a File was not served from BSP.exe's section (File::why)
enum Why : uint8_t { kWhyNone = 0, kWhyAbsent, kWhyLoading, kWhyFailed, kWhySameMs, kWhyEvicted, kWhyBeyond, kWhyBudget, kWhyMapFail,
                     kWhyMismatch, kWhyHoldRace, kWhyStale, kWhyOff, kWhyCount };
const char* WhyName(uint32_t why);

struct File {
    uint32_t keyLo = 0, keyHi = 0;
    uint64_t size = 0;              // bytes of the file / entry (what a read may return)
    uint64_t fileSize = 0;          // size of the file on disk (entry: of the archive)
    uint64_t writeTime = 0;         // FILETIME of the last write (open by relative name: 0 = not known, the slot's is taken)
    uint32_t slot = 0xFFFFFFFFu;    // directory slot of the last hit (0xFFFFFFFF = none yet)
    uint32_t gen = 0;               // its generation then
    uint32_t lastLookupMs = 0;      // a miss looks the slot up again at most once per GetTickCount step
    uint32_t rehints = 0;
    uint16_t op = 0, flags = 0;
    uint64_t entryOffset = 0;
    uint32_t packedBytes = 0;
    uint8_t valid = 0;              // OpenFile / OpenRel / OpenEntry succeeded
    uint8_t crcOk = 0;              // crcCheck done for (slot, gen)
    uint8_t bad = 0;                // CRC / size failure: this file always takes the old path
    uint8_t relName = 0;            // v2: path is the name relative to the game folder
    uint8_t why = 0;                // finish4_files_1412: Why of the last miss
    uint16_t whyFail = 0;           // DirSlot.failCode when why == kWhyFailed (5 = too big)
    // ---- direct view (MapDirect); owned by this File until UnmapDirect
    const uint8_t* view = nullptr;  // first byte of the file in this process
    uint64_t viewData = 0;          // bytes of the file in the view (whole file, or the published prefix)
    uint32_t viewLen = 0;           // mapped bytes (pages)
    uint32_t heldSlot = 0;          // slot whose hold this view keeps
    uint32_t epoch = 0;             // Attach epoch of the hold (a Detach in between released it already)
    uint32_t pathBytes = 0;
    char path[vlink::kHintPathMax] = {};   // UTF-8, for the hint (and a re-hint after eviction)
};

// Maps the link named by BSP_VFS (and clears the variable, so helper processes do not see it). false = vfs=worker or unusable.
bool AttachFromEnv(const Options& o, LogFn log);
bool Attach(const char* linkName, const Options& o, LogFn log);
void Detach();                      // tests: releases this process's holds (views stay mapped until UnmapDirect)
bool Active();                      // attached and not switched off

// A file the game opened (its own handle, read mode) at fullPath: key + size + last write time from Windows, one hint unless it is
// published already. Below Options::root the name is relative (v2 key). Never waits. ([vfshook] host_table=0)
bool OpenFile(File* f, HANDLE gameHandle, const wchar_t* fullPath);
// v2: a file below the game folder by the name the exe gave CreateFileA, relative and normalised ("models\\x.mmod"; lower case and '\\'
// are applied here too), size of the game's handle; writeTime 0 = not known (the slot's is trusted). No Windows call. ([vfshook] host_table=1)
bool OpenRel(File* f, const char* rel, uint32_t relBytes, uint64_t size, uint64_t writeTime);
// An archive entry (no hook uses this yet: the modded game has no MPAK; tests and a later vfs64 hook-up).
bool OpenEntry(File* f, const wchar_t* archivePath, uint64_t entryOffset, uint32_t packedBytes, uint32_t entrySize, bool deflate);
// Looks the file up now, never waits: 1 published (whole or prefix), 0 not (yet), 2 failed on BSP.exe's side, -1 published but its size /
// time do not match (that File reads the old way).
int Probe(File* f);

// Copies [pos, pos + n) of the file into dst when BSP.exe published it. true: *got = min(n, size - pos) bytes were copied.
// false: nothing usable was copied (dst may hold garbage): the caller reads the old way. A read that reaches beyond a published prefix
// is false too (counted `beyond`, not a failure).
bool Read(File* f, uint64_t pos, void* dst, uint32_t n, uint32_t* got);

// ---- Direct view (v2; the stable API for vfs_hook.cpp and the part-3 read path) ----------------------------------------------------
// MapDirect: maps the slot's pages [firstPage * 64 KB, + pageCount * 64 KB) as ONE read-only view in this process and takes a HOLD on the
// slot (LinkBlock.holds[slot] + 1, Dekker order with BSP.exe, vlink::HoldTake). While held, BSP.exe never evicts, rewrites or reuses the
// slot or its pages, so the bytes under *base never change and need no seqlock check per read; they stay valid even if BSP.exe dies
// (the view keeps the section alive).
//   true:  *base = byte 0 of the file, *bytes = published bytes (== f->size for a whole file, < f->size for a prefix: reads of
//          [pos, pos + n) with pos + n <= *bytes come from the view, the rest the old way). Valid until UnmapDirect(f).
//          Calling it again on a mapped File returns the same view.
//   false: not published (yet), mismatch, over the address budget (Options::directMb), hold race with an eviction, map failure,
//          link off. Nothing is held then; the caller may try again later (a miss costs one Probe; no Windows call unless published).
// UnmapDirect: unmaps the view and drops the hold (no-op without a view). Must be called before the File goes away (vfs_hook: in the
// stream's delete, OpDrop). Thread rules: like Read, one thread at a time per File; different Files on any threads.
// Cost: one MapViewOfFile + one UnmapViewOfFile per file; address space = pageCount * 64 KB per mapped file (counted in directKb).
bool MapDirect(File* f, const uint8_t** base, uint64_t* bytes);
void UnmapDirect(File* f);

struct Stats {
    bool attached, off;
    long served, fallback, miss, stale, changed, mismatch, crcBad, mapFail, failures, hints, hintDrop, waits, waitHits, rehints, maps;
    double waitMs, servedMb;
    // v2
    long readyAtOpen, opensRel, beyond, direct, directNow, directKb, directBudget, holdRace;
};
Stats GetStats();
// "BSPCHECK vfs_link mode=host attached=1 off=0 served=... prefilled=... pinned=... partial=... direct=..." (no trailing newline)
void FormatCheckLine(char* buf, size_t n);
// Raw access for the offline tests (corrupt record test): the mapped link block or nullptr.
vlink::LinkBlock* TestBlock();
bool TestPushRaw(const vlink::HintSlot& s);

}  // namespace vfslink
