// vfs_link.h - B2 "VFS service in BSP.exe" (ROADMAP step B2, claude2 x64_rest_1312, 13/12/2026). CHUA THU in game.
// Shared by BOTH sides: x64 BSP.exe (host\vfs_service.cpp, the service) and the x86 DLL / tests (modules\vfs\hook\vfs_link_client.cpp).
//
// What it is: BSP.exe reads (and for archive entries inflates) game files in its own threads into a pagefile-backed shared
// section and publishes each file in a directory table. The DLL's file Read hook (vfs_hook.cpp, replace mode) looks the file up
// in that table WITHOUT waiting and copies the bytes through a small mapped window; anything not published (yet) is read the
// way it is read today. The 32-bit process never maps the whole section and never waits for BSP.exe per frame.
//
// Two mappings, names made by BSP.exe; the worker learns the first one from the environment variable BSP_VFS (kEnvName):
//   "Local\bsp_vfs_<launcherPid>"       LinkBlock: header 4096 B + hint ring + directory (sizes below, all static_asserted)
//   "Local\bsp_vfs_data_<launcherPid>"  data section: pageCount * kPageBytes (budget [entry] vfs_mb), name in LinkHeader.dataName
//
// Direction of every field:
//   hint ring  worker -> BSP.exe, one-way: "this file was opened, please publish it" (kOpHintOpen) or "this archive entry"
//              (kOpHintEntry). The worker never waits for an answer; a full ring drops the hint (counted).
//   directory  BSP.exe -> worker: per slot a seqlock (seq odd while BSP.exe changes it) + generation (gen +1 per publish).
//              Readers copy the slot, check it, copy the data, then check that seq did not move (eviction mid-copy).
//   header     BSP.exe: constants, hostState, hostBeatMs (GetTickCount every <= 50 ms), host counters.
//              worker: workerPid, workerState and its own counters (only for BSP.exe's end-of-run log).
//
// Wire format of a hint = lg_ipc v3 record: LgRec {u16 op, u16 flags, u32 size, u32 tick, u32 count} + HintBody, one record per
// 512-byte ring slot. Ops 0x400..0x40F belong to this link (shared\ipc\ops.h).
//
// Rules of the 32/64 border (as entry_ipc.h): fixed-width integers only, no pointers / size_t / bool / enum members, positions are
// free-running u32, capacities powers of two, store-release / load-acquire through volatile + _ReadWriteBarrier (x86 / x64 are
// TSO). No names that are windows.h macros (small, near, far, min, max, interface, IN, OUT, ERROR).
//
// Protocol v2 (claude2 vfs_direct_1312 part 2, 13/12/2026; BSP.exe and the DLL are always built together, v1 <-> v2 is refused). CHUA THU in game.
//   * The worker never waits (LinkHeader.waitMs is written as 0 and ignored by the client).
//   * Files below the game folder are named RELATIVE to it (lower case, '\', no "." / ".." parts: PlainRelName): the hint path is that
//     name and the key is MakeKey over it, so BSP.exe can publish a mission's files from its list (loading_lists, S6) before the game
//     opens them, and the DLL finds them by the name the exe gave CreateFileA, without asking Windows for the final path.
//   * Partial files: an open-file slot may hold only a prefix (DirSlot.dataBytes < fileSize, flag kSlotFlagPartial); reads beyond it
//     take the old path.
//   * Holds: LinkBlock.holds[slot] (worker -> BSP.exe) = direct views of that slot in the worker. BSP.exe never evicts or rewrites a held
//     slot: Dekker order with full barriers, HoldTake / SlotBeginUnheld below.
//   * kDirMax 8192 (a mission list has up to ~2000 files plus the files of the last mission).
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "../../shared/ipc/lg_ipc.h"   // lg::LgRec (16 B record header, lg_ipc v3)
#include "../../shared/ipc/ops.h"      // op range registry

#if !defined(_M_IX86) && !defined(_M_X64)
#error "vfs_link.h: x86 / x64 only (TSO memory order is assumed)"
#endif

namespace vlink {

constexpr uint32_t kMagic = 0x56505342;           // 'BSPV'
constexpr uint32_t kVersion = 2;              // v2: relative names, partial slots, holds[], kDirMax 8192 (vfs_direct_1312)
constexpr const char* kEnvName = "BSP_VFS";       // environment variable with the link mapping name (set by BSP.exe only for vfs=host)
constexpr uint32_t kHeaderBytes = 4096;
constexpr uint32_t kHintCap = 256;                // hint ring slots (power of two)
constexpr uint32_t kHintSlotBytes = 512;
constexpr uint32_t kHintPathMax = 448;            // UTF-8 bytes of a path in one hint (longer paths are not hinted)
constexpr uint32_t kDirMax = 8192;                // directory slots in the block (the header's dirCap may be smaller: tests)
constexpr uint32_t kDirSlotBytes = 64;
constexpr uint32_t kProbe = 32;                   // linear probe length; readers always scan all of it (no tombstones needed)
constexpr uint32_t kPageBytes = 65536;            // data page = MapViewOfFile allocation granularity: a window starts on any page

// Ops (LgRec.op). 0x400..0x40F reserved for this link in shared\ipc\ops.h.
constexpr uint16_t kOpHintOpen = 0x400;           // a loose file: path, size, last write time
constexpr uint16_t kOpHintEntry = 0x401;          // an archive entry: archive path + entryOffset + packedBytes + entrySize (+ flag deflate)
constexpr uint16_t kOpFirst = 0x400, kOpLast = 0x40F;
static_assert(kOpFirst == bspops::kVfsLinkFirst && kOpLast == bspops::kVfsLinkLast, "ops.h registry");
// LgRec.flags of kOpHintEntry
constexpr uint16_t kHintFlagDeflate = 1;          // the stored bytes are raw deflate (inflateInit2 -15), else stored as is

// LinkHeader.hostState (BSP.exe)
constexpr uint32_t kHostStarting = 0, kHostRunning = 1, kHostStopping = 2, kHostFailed = 3;
// LinkHeader.workerState (DLL)
constexpr uint32_t kWorkerNone = 0, kWorkerAttached = 1, kWorkerOff = 2;
// DirSlot.state
constexpr uint32_t kSlotFree = 0, kSlotLoading = 1, kSlotReady = 2, kSlotFailed = 3;
// DirSlot.failCode
constexpr uint32_t kFailNone = 0, kFailOpen = 1, kFailRead = 2, kFailChanged = 3, kFailInflate = 4, kFailTooBig = 5;
// DirSlot.flags (v2)
constexpr uint16_t kSlotFlagPartial = 1;          // dataBytes < fileSize: only a prefix (the part the game read last time) is published
constexpr uint16_t kSlotFlagList = 2;             // published from the mission list (prefetch), not from a hint

#pragma pack(push, 8)
struct LinkHeader {                       // 4096 B
    uint32_t magic;                       // 0    kMagic (written last by BSP.exe)
    uint32_t version;                     // 4    kVersion
    uint32_t headerBytes;                 // 8    kHeaderBytes
    uint32_t totalBytes;                  // 12   sizeof(LinkBlock)
    uint32_t hostPid;                     // 16   BSP.exe
    volatile uint32_t workerPid;          // 20   DLL at attach
    uint32_t hintOffset;                  // 24   offsetof(LinkBlock, hints)
    uint32_t hintCap;                     // 28   kHintCap
    uint32_t hintSlotBytes;               // 32   kHintSlotBytes
    uint32_t dirOffset;                   // 36   offsetof(LinkBlock, dir)
    uint32_t dirCap;                      // 40   slots in use (power of two, <= kDirMax)
    uint32_t dirSlotBytes;                // 44   kDirSlotBytes
    uint32_t pageBytes;                   // 48   kPageBytes
    uint32_t pageCount;                   // 52   data section = pageCount * pageBytes ([entry] vfs_mb)
    uint32_t maxFileBytes;                // 56   bigger files / entries are never published ([entry] vfs_file_mb)
    uint32_t waitMs;                      // 60   v1: wait at open. v2: always 0, ignored (the worker never waits)
    uint32_t staleMs;                     // 64   hostBeatMs older than this = BSP.exe gone: today's path
    uint32_t maxFails;                    // 68   after this many hard failures the DLL stops using the link for the process
    volatile uint32_t hostState;          // 72   kHost*
    volatile uint32_t hostBeatMs;         // 76   GetTickCount() of BSP.exe's service thread
    volatile uint32_t workerState;        // 80   kWorker*
    uint32_t pad0;                        // 84
    char dataName[64];                    // 88   name of the data mapping (zero terminated)
    // ---- BSP.exe counters (152..)
    volatile uint32_t hintsTaken;         // 152  records read from the ring
    volatile uint32_t hintsBad;           // 156  corrupt records (wrong op / size / key / path): ignored
    volatile uint32_t published;          // 160  files / entries made ready
    volatile uint32_t evicted;            // 164  ready entries removed to make room
    volatile uint32_t full;               // 168  hints dropped: no room even after eviction (section or directory full)
    volatile uint32_t tooBig;             // 172  hints dropped: bigger than maxFileBytes
    volatile uint32_t readErrors;         // 176  open / read / changed file
    volatile uint32_t inflateErrors;      // 180
    volatile uint32_t already;            // 184  hint for a file that is ready or loading already
    volatile uint32_t publishedKb;        // 188  KB published in total
    volatile uint32_t residentKb;         // 192  KB ready now
    uint32_t pad1;                        // 196
    // ---- worker counters (DLL, informational; 200..)
    volatile uint32_t hintsPosted;        // 200
    volatile uint32_t hintsDropped;       // 204  ring full / path too long
    volatile uint32_t served;             // 208  reads answered from the section
    volatile uint32_t fallbacks;          // 212  reads that took today's path (miss / stale / changed / failure)
    volatile uint32_t failures;           // 216  hard failures (stale heartbeat, map failure, mismatch, CRC)
    // ---- v2 BSP.exe counters / constants (220..)
    volatile uint32_t prefetched;         // 220  files published from the mission list (read before the game opened them)
    volatile uint32_t pinned;             // 224  list entries pinned now (never evicted until the mission is loaded)
    volatile uint32_t prefetchFull;       // 228  list ends early: the section is full of pinned / held entries, or too little free RAM
    volatile uint32_t partialPublished;   // 232  slots published with a prefix only
    volatile uint32_t bigSkipped;         // 236  hints for files above partBytes that are not in the list: not published (old path)
    volatile uint32_t heldSkips;          // 240  evictions given up because the worker held the slot (direct view)
    volatile uint32_t fileReads;          // 244  files / entries BSP.exe opened and read (one per publish attempt)
    volatile uint32_t prefetchSkipped;    // 248  list entries left out (missing, too big, bad name, no contiguous room)
    uint32_t partBytes;                   // 252  files above this many bytes: prefix only (0 = whole files only)
    volatile uint32_t committedMb;        // 256  pages of the data section ever committed (SEC_RESERVE high water), MB
    // ---- v2 worker counters (260..)
    volatile uint32_t directViews;        // 260  direct views mapped now
    volatile uint32_t directKb;           // 264  their size, KB (address space of the 32-bit process)
    uint32_t reserved[(4096 - 268) / 4];  // 268..4095
};

struct HintBody {                         // 496 B after the LgRec
    uint64_t fileSize;                    // 16   size of the file the worker opened (open), of the archive (entry); 0 = unknown
    uint64_t writeTime;                   // 24   FILETIME of the last write of that file; 0 = unknown
    uint64_t entryOffset;                 // 32   entry: offset of the stored bytes in the archive; open: 0
    uint32_t packedBytes;                 // 40   entry: bytes on disk; open: 0
    uint32_t entrySize;                   // 44   entry: bytes after inflate; open: 0
    uint32_t keyLo, keyHi;                // 48   Key() of this hint as the worker computed it (BSP.exe checks it)
    uint32_t pathBytes;                   // 56   UTF-8 bytes in path
    uint32_t reserved;                    // 60
    char path[kHintPathMax];              // 64   full path, UTF-8, not zero terminated
};

struct HintSlot {                         // 512 B
    lg::LgRec rec;                        // 0    op kOpHint*, flags, size = 16 + 48 + pathBytes rounded up to 8, tick = hint seq, count = 1
    HintBody body;                        // 16
};

struct HintRing {                         // 135168 B: SPSC, producer = worker (the DLL serializes its threads), consumer = BSP.exe
    volatile uint32_t writePos;           // +0
    uint32_t pad0[15];
    volatile uint32_t readPos;            // +64
    uint32_t pad1[15];
    HintSlot items[kHintCap];             // +128
    uint8_t tail[135168 - 128 - kHintSlotBytes * kHintCap];
};

struct DirSlot {                          // 64 B
    volatile uint32_t seq;                // 0    seqlock: odd while BSP.exe changes the slot
    volatile uint32_t state;              // 4    kSlot*
    uint32_t gen;                         // 8    +1 every publish into this slot
    uint32_t keyLo, keyHi;                // 12   Key()
    uint32_t firstPage;                   // 20   data pages [firstPage, firstPage + pageCount)
    uint32_t pageCount;                   // 24
    uint32_t crc;                         // 28   Crc32 of the dataBytes bytes
    uint64_t dataBytes;                   // 32   bytes of the file / entry
    uint64_t writeTime;                   // 40   FILETIME of the file when BSP.exe read it (entry: of the archive)
    uint64_t fileSize;                    // 48   open: size of the file (dataBytes < fileSize: prefix only); entry: size of the archive
    uint16_t failCode;                    // 56   kFail* (state kSlotFailed)
    uint16_t flags;                       // 58   kSlotFlag* (v2)
    volatile uint32_t lastUseMs;          // 60   worker: GetTickCount() of the last hit (LRU hint only, never trusted)
};

struct LinkBlock {
    LinkHeader h;                         // 0
    HintRing hints;                       // 4096
    DirSlot dir[kDirMax];                 // 139264
    volatile uint32_t holds[kDirMax];     // 663552  v2, worker -> BSP.exe: direct views of each slot (interlocked +1 / -1)
};
#pragma pack(pop)

// ---- layout checks (identical for x86 and x64; the tests print them for both builds and compare)
static_assert(sizeof(LinkHeader) == 4096, "LinkHeader size");
static_assert(offsetof(LinkHeader, magic) == 0 && offsetof(LinkHeader, version) == 4 && offsetof(LinkHeader, headerBytes) == 8 &&
              offsetof(LinkHeader, totalBytes) == 12 && offsetof(LinkHeader, hostPid) == 16 && offsetof(LinkHeader, workerPid) == 20 &&
              offsetof(LinkHeader, hintOffset) == 24 && offsetof(LinkHeader, hintCap) == 28 && offsetof(LinkHeader, hintSlotBytes) == 32 &&
              offsetof(LinkHeader, dirOffset) == 36 && offsetof(LinkHeader, dirCap) == 40 && offsetof(LinkHeader, dirSlotBytes) == 44 &&
              offsetof(LinkHeader, pageBytes) == 48 && offsetof(LinkHeader, pageCount) == 52 && offsetof(LinkHeader, maxFileBytes) == 56 &&
              offsetof(LinkHeader, waitMs) == 60 && offsetof(LinkHeader, staleMs) == 64 && offsetof(LinkHeader, maxFails) == 68 &&
              offsetof(LinkHeader, hostState) == 72 && offsetof(LinkHeader, hostBeatMs) == 76 && offsetof(LinkHeader, workerState) == 80 &&
              offsetof(LinkHeader, dataName) == 88, "LinkHeader constants");
static_assert(offsetof(LinkHeader, hintsTaken) == 152 && offsetof(LinkHeader, hintsBad) == 156 && offsetof(LinkHeader, published) == 160 &&
              offsetof(LinkHeader, evicted) == 164 && offsetof(LinkHeader, full) == 168 && offsetof(LinkHeader, tooBig) == 172 &&
              offsetof(LinkHeader, readErrors) == 176 && offsetof(LinkHeader, inflateErrors) == 180 && offsetof(LinkHeader, already) == 184 &&
              offsetof(LinkHeader, publishedKb) == 188 && offsetof(LinkHeader, residentKb) == 192 && offsetof(LinkHeader, hintsPosted) == 200 &&
              offsetof(LinkHeader, hintsDropped) == 204 && offsetof(LinkHeader, served) == 208 && offsetof(LinkHeader, fallbacks) == 212 &&
              offsetof(LinkHeader, failures) == 216, "LinkHeader counters");
static_assert(offsetof(LinkHeader, prefetched) == 220 && offsetof(LinkHeader, pinned) == 224 && offsetof(LinkHeader, prefetchFull) == 228 &&
              offsetof(LinkHeader, partialPublished) == 232 && offsetof(LinkHeader, bigSkipped) == 236 && offsetof(LinkHeader, heldSkips) == 240 &&
              offsetof(LinkHeader, fileReads) == 244 && offsetof(LinkHeader, prefetchSkipped) == 248 && offsetof(LinkHeader, partBytes) == 252 &&
              offsetof(LinkHeader, committedMb) == 256 && offsetof(LinkHeader, directViews) == 260 && offsetof(LinkHeader, directKb) == 264 &&
              offsetof(LinkHeader, reserved) == 268, "LinkHeader v2 counters");
static_assert(sizeof(HintBody) == 496 && offsetof(HintBody, fileSize) == 0 && offsetof(HintBody, writeTime) == 8 &&
              offsetof(HintBody, entryOffset) == 16 && offsetof(HintBody, packedBytes) == 24 && offsetof(HintBody, entrySize) == 28 &&
              offsetof(HintBody, keyLo) == 32 && offsetof(HintBody, keyHi) == 36 && offsetof(HintBody, pathBytes) == 40 &&
              offsetof(HintBody, path) == 48, "HintBody");
static_assert(sizeof(HintSlot) == kHintSlotBytes && offsetof(HintSlot, body) == 16, "HintSlot");
static_assert(sizeof(HintRing) == 135168 && offsetof(HintRing, readPos) == 64 && offsetof(HintRing, items) == 128, "HintRing");
static_assert(sizeof(DirSlot) == kDirSlotBytes && offsetof(DirSlot, state) == 4 && offsetof(DirSlot, gen) == 8 && offsetof(DirSlot, keyLo) == 12 &&
              offsetof(DirSlot, keyHi) == 16 && offsetof(DirSlot, firstPage) == 20 && offsetof(DirSlot, pageCount) == 24 &&
              offsetof(DirSlot, crc) == 28 && offsetof(DirSlot, dataBytes) == 32 && offsetof(DirSlot, writeTime) == 40 &&
              offsetof(DirSlot, fileSize) == 48 && offsetof(DirSlot, failCode) == 56 && offsetof(DirSlot, flags) == 58 &&
              offsetof(DirSlot, lastUseMs) == 60, "DirSlot");
static_assert(sizeof(LinkBlock) == 696320 && offsetof(LinkBlock, hints) == 4096 && offsetof(LinkBlock, dir) == 139264 &&
              offsetof(LinkBlock, holds) == 663552, "LinkBlock");
static_assert((kHintCap & (kHintCap - 1)) == 0 && (kDirMax & (kDirMax - 1)) == 0, "capacities are powers of two");
static_assert(kProbe <= kDirMax, "probe length");

// ---- memory order helpers (x86 / x64: plain loads are acquire, plain stores are release; only the compiler must not reorder)
inline uint32_t LoadAcquire(const volatile uint32_t* p) { const uint32_t v = *p; _ReadWriteBarrier(); return v; }
inline void StoreRelease(volatile uint32_t* p, uint32_t v) { _ReadWriteBarrier(); *p = v; }

// ---- key of a file / entry: FNV-1a 64 over the path (ASCII letters lower case, '/' as '\') + for an entry its offset.
// The same function on both sides; BSP.exe rejects a hint whose key does not match its path (corrupt record).
struct Key { uint32_t lo, hi; };
inline Key MakeKey(const char* path, uint32_t pathBytes, uint16_t op, uint64_t entryOffset) {
    uint64_t h = 0xCBF29CE484222325ull;
    auto mix = [&h](uint8_t b) { h ^= b; h *= 0x100000001B3ull; };
    mix(static_cast<uint8_t>(op & 0xFF));
    for (uint32_t i = 0; i < pathBytes; ++i) {
        uint8_t c = static_cast<uint8_t>(path[i]);
        if (c >= 'A' && c <= 'Z') c = static_cast<uint8_t>(c + 32);
        if (c == '/') c = '\\';
        mix(c);
    }
    if (op == kOpHintEntry)
        for (int i = 0; i < 8; ++i) mix(static_cast<uint8_t>(entryOffset >> (8 * i)));
    if (h == 0) h = 1;                    // 0 never names a file
    Key k; k.lo = static_cast<uint32_t>(h); k.hi = static_cast<uint32_t>(h >> 32);
    return k;
}

// ---- v2: names of files below the game folder. A hint path that is not absolute is such a name; BSP.exe joins it to its game folder.
inline bool AbsolutePath(const char* p, uint32_t n) {
    return n >= 2 && (p[1] == ':' || p[0] == '\\' || p[0] == '/');
}
// "models\ships\x.mmod": printable ASCII, no drive / root / "." / ".." parts, no wildcard or device-ish characters. Both sides check it.
inline bool PlainRelName(const char* p, uint32_t n) {
    if (!n || n > kHintPathMax || AbsolutePath(p, n) || p[0] == '\\' || p[0] == '/') return false;
    uint32_t partStart = 0;
    for (uint32_t i = 0; i <= n; ++i) {
        const char c = i < n ? p[i] : '\\';
        const unsigned char u = static_cast<unsigned char>(c);
        if (c == '\\' || c == '/') {
            const uint32_t len = i - partStart;
            if (!len) return false;                                         // "a\\b", trailing '\'
            const char last = p[i - 1];
            if (last == '.' || last == ' ') return false;                   // ".", "..", names Windows would change
            partStart = i + 1;
            continue;
        }
        if (u < 0x20 || u >= 0x7F) return false;
        if (c == ':' || c == '*' || c == '?' || c == '"' || c == '<' || c == '>' || c == '|') return false;
    }
    return true;
}

// ---- v2 holds (direct views). Dekker with full barriers (locked instructions on x86 / x64):
//   worker  HoldTake:        holds[slot] += 1 (locked), then seq must still be the even seq of its SlotRead (else -1, no view)
//   BSP.exe SlotBeginUnheld: seq = odd (locked xchg), then holds[slot] must be 0 (else seq restored: the slot is left as it was)
// Either the worker sees the odd seq or BSP.exe sees the hold; a slot with holds > 0 is never evicted, rewritten or given new pages.
inline bool HoldTake(LinkBlock* b, uint32_t slot, uint32_t seq);
inline void HoldDrop(LinkBlock* b, uint32_t slot);
inline bool SlotBeginUnheld(LinkBlock* b, uint32_t slot);

// ---- CRC-32 (IEEE, reflected 0xEDB88320), table made at compile time (same bytes as zlib's crc32)
struct CrcTable {
    uint32_t t[256];
    constexpr CrcTable() : t() {
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            t[i] = c;
        }
    }
};
inline uint32_t Crc32(const void* data, size_t n, uint32_t crc = 0) {
    static constexpr CrcTable kTable;
    const uint8_t* p = static_cast<const uint8_t*>(data);
    crc = ~crc;
    for (size_t i = 0; i < n; ++i) crc = kTable.t[(crc ^ p[i]) & 0xFF] ^ (crc >> 8);
    return ~crc;
}

// ---- hint ring (worker -> BSP.exe)
inline bool HintPush(HintRing* r, const HintSlot& s) {
    const uint32_t w = r->writePos;
    const uint32_t rd = LoadAcquire(&r->readPos);
    if (w - rd >= kHintCap) return false;            // full: the hint is dropped, the worker never waits
    memcpy(&r->items[w & (kHintCap - 1)], &s, sizeof s);
    StoreRelease(&r->writePos, w + 1);
    return true;
}
inline bool HintPop(HintRing* r, HintSlot* out) {
    const uint32_t rd = r->readPos;
    const uint32_t w = LoadAcquire(&r->writePos);
    if (w == rd) return false;
    memcpy(out, const_cast<const HintSlot*>(&r->items[rd & (kHintCap - 1)]), sizeof *out);
    StoreRelease(&r->readPos, rd + 1);
    return true;
}
// Fills a hint record. Returns false when the path does not fit (the caller counts hintsDropped).
inline bool MakeHint(HintSlot* s, uint16_t op, uint16_t flags, uint32_t seq, const char* path, uint32_t pathBytes, uint64_t fileSize,
                     uint64_t writeTime, uint64_t entryOffset, uint32_t packedBytes, uint32_t entrySize) {
    if (!pathBytes || pathBytes > kHintPathMax) return false;
    memset(s, 0, sizeof *s);
    s->rec.op = op; s->rec.flags = flags; s->rec.tick = seq; s->rec.count = 1;
    s->rec.size = static_cast<uint32_t>((16 + offsetof(HintBody, path) + pathBytes + 7) & ~size_t(7));
    s->body.fileSize = fileSize; s->body.writeTime = writeTime; s->body.entryOffset = entryOffset;
    s->body.packedBytes = packedBytes; s->body.entrySize = entrySize; s->body.pathBytes = pathBytes;
    memcpy(s->body.path, path, pathBytes);
    const Key k = MakeKey(path, pathBytes, op, entryOffset);
    s->body.keyLo = k.lo; s->body.keyHi = k.hi;
    return true;
}
// BSP.exe: a record is used only when all of this holds (else hintsBad).
inline bool HintValid(const HintSlot& s) {
    if (s.rec.op != kOpHintOpen && s.rec.op != kOpHintEntry) return false;
    if (s.rec.count != 1 || s.body.pathBytes == 0 || s.body.pathBytes > kHintPathMax) return false;
    if (s.rec.size != ((16 + offsetof(HintBody, path) + s.body.pathBytes + 7) & ~size_t(7))) return false;
    if (s.rec.op == kOpHintEntry && (s.body.entrySize == 0 || s.body.packedBytes == 0)) return false;
    const Key k = MakeKey(s.body.path, s.body.pathBytes, s.rec.op, s.body.entryOffset);
    return k.lo == s.body.keyLo && k.hi == s.body.keyHi;
}

// ---- directory slot seqlock. Writer (BSP.exe, one lock on its side): SlotBegin, change fields, SlotEnd.
inline void SlotBegin(DirSlot* d) { StoreRelease(&d->seq, d->seq + 1); _ReadWriteBarrier(); }   // odd
inline void SlotEnd(DirSlot* d) { _ReadWriteBarrier(); StoreRelease(&d->seq, d->seq + 1); }     // even
// Reader: false when a change was in progress (try again later or take today's path). *seqOut = the even seq of the copy.
inline bool SlotRead(const DirSlot* d, DirSlot* out, uint32_t* seqOut) {
    const uint32_t s1 = LoadAcquire(&d->seq);
    if (s1 & 1) return false;
    memcpy(out, const_cast<const DirSlot*>(d), sizeof *out);
    _ReadWriteBarrier();
    const uint32_t s2 = LoadAcquire(&d->seq);
    if (s1 != s2) return false;
    *seqOut = s1;
    return true;
}
// After the data was copied: true when the slot did not change since SlotRead (else the copy may hold another file's bytes).
inline bool SlotStill(const DirSlot* d, uint32_t seq) { _ReadWriteBarrier(); return LoadAcquire(&d->seq) == seq; }

inline bool HoldTake(LinkBlock* b, uint32_t slot, uint32_t seq) {
    volatile long* h = reinterpret_cast<volatile long*>(&b->holds[slot]);
    _InterlockedIncrement(h);                                        // full barrier: the load below is not done before it
    if (LoadAcquire(&b->dir[slot].seq) == seq) return true;          // BSP.exe has not begun to change the slot: it will see the hold
    _InterlockedDecrement(h);
    return false;
}
inline void HoldDrop(LinkBlock* b, uint32_t slot) { _InterlockedDecrement(reinterpret_cast<volatile long*>(&b->holds[slot])); }
// BSP.exe (under its lock): begins a change of a slot that has pages. false = held by the worker, nothing changed (seq as before).
inline bool SlotBeginUnheld(LinkBlock* b, uint32_t slot) {
    DirSlot* d = &b->dir[slot];
    const uint32_t s = d->seq;
    _InterlockedExchange(reinterpret_cast<volatile long*>(&d->seq), static_cast<long>(s + 1));   // odd, full barrier
    if (LoadAcquire(&b->holds[slot]) == 0) return true;
    StoreRelease(&d->seq, s);                                        // restore: readers that saw the odd seq simply try again
    return false;
}

// Fills a fresh header (BSP.exe). The mapping memory is zero from CreateFileMapping.
inline void InitHeader(LinkBlock* b, uint32_t hostPid, uint32_t dirCap, uint32_t pageCount, uint32_t maxFileBytes, uint32_t waitMs,
                       uint32_t staleMs, uint32_t maxFails, const char* dataName) {
    LinkHeader& h = b->h;
    h.version = kVersion; h.headerBytes = kHeaderBytes; h.totalBytes = static_cast<uint32_t>(sizeof(LinkBlock));
    h.hostPid = hostPid;
    h.hintOffset = static_cast<uint32_t>(offsetof(LinkBlock, hints)); h.hintCap = kHintCap; h.hintSlotBytes = kHintSlotBytes;
    h.dirOffset = static_cast<uint32_t>(offsetof(LinkBlock, dir)); h.dirCap = dirCap; h.dirSlotBytes = kDirSlotBytes;
    h.pageBytes = kPageBytes; h.pageCount = pageCount; h.maxFileBytes = maxFileBytes;
    h.waitMs = waitMs; h.staleMs = staleMs; h.maxFails = maxFails;
    h.partBytes = 0;
    size_t i = 0;
    for (; dataName && dataName[i] && i + 1 < sizeof h.dataName; ++i) h.dataName[i] = dataName[i];
    h.dataName[i] = 0;
    _ReadWriteBarrier();
    h.magic = kMagic;                                // last: a reader that sees the magic sees the rest
}
// Worker side check after MapViewOfFile (every field the reader relies on).
inline bool HeaderValid(const LinkBlock* b) {
    if (!b) return false;
    const LinkHeader& h = b->h;
    return h.magic == kMagic && h.version == kVersion && h.headerBytes == kHeaderBytes && h.totalBytes == sizeof(LinkBlock) &&
           h.hintOffset == offsetof(LinkBlock, hints) && h.hintCap == kHintCap && h.hintSlotBytes == kHintSlotBytes &&
           h.dirOffset == offsetof(LinkBlock, dir) && h.dirCap >= 1 && h.dirCap <= kDirMax && (h.dirCap & (h.dirCap - 1)) == 0 &&
           h.dirSlotBytes == kDirSlotBytes && h.pageBytes == kPageBytes && h.pageCount >= 1 && h.pageCount <= (1u << 20) &&
           memchr(h.dataName, 0, sizeof h.dataName) != nullptr && h.dataName[0] != 0;
}

// "Local\bsp_vfs_<pid>" / "Local\bsp_vfs_data_<pid>" without printf
inline void MapName(char* buf, size_t n, const char* prefix, uint32_t pid) {
    size_t i = 0; while (prefix[i] && i + 1 < n) { buf[i] = prefix[i]; ++i; }
    char d[12]; int k = 0; uint32_t v = pid; do { d[k++] = static_cast<char>('0' + v % 10); v /= 10; } while (v && k < 11);
    while (k > 0 && i + 1 < n) buf[i++] = d[--k];
    if (n) buf[i < n ? i : n - 1] = 0;
}
constexpr const char* kLinkPrefix = "Local\\bsp_vfs_";
constexpr const char* kDataPrefix = "Local\\bsp_vfs_data_";
// auto-reset event "<link name>_ev": the worker sets it after a hint (never waits on it); BSP.exe's service thread sleeps on it
inline void EventName(char* buf, size_t n, const char* linkName) {
    size_t i = 0; while (linkName[i] && i + 1 < n) { buf[i] = linkName[i]; ++i; }
    const char* s = "_ev"; for (size_t k = 0; s[k] && i + 1 < n; ++k) buf[i++] = s[k];
    if (n) buf[i < n ? i : n - 1] = 0;
}

}  // namespace vlink
