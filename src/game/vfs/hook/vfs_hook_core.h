// vfs_hook_core.h (S2/B12 VFSHOOK, 09/12/2026, claude2): the part of the PhysicalStream shadow hook that runs on the
// game's call path. Freestanding (no CRT, no Windows API, no TLS): the same source is compiled
//   * into bsp_ultra.dll by ..\hook\vfs_hook.cpp (namespace ultra::vfshook::vhcore), and
//   * into emu\vfshook_emu.dll (VH_EMU: extern "C" exports, fixed base 0x10000000), which the Unicorn selftest
//     (emu\vfshook_emu_test.py) maps next to the real exe bytes and runs instruction by instruction.
// Everything that needs the OS or the bspvfs library goes through VhOps (filled by the glue, or by Python stubs).
//
// Hooked: vtable of BSP_PhysicalStream 0xD691B0 (FORMAT.md 3, exe bytes equal in bsp_vanilla.exe and the installed exe):
//   slot +0x24 0xD691D4 Read  0xBF5030  thiscall(this, void* dst, u32 n, u32* got) ret 0Ch
//       ReadFile([this+8], dst, n, &local, 0); on failure 0xBD9E30 (error callback); [this+10h] (u64) += local;
//       if (got) *got = local. Leaves EAX = local, ECX = local too (pop ecx at 0xBF5080), EDX = whatever ReadFile (or the error path) left.
//   slot +0x04 0xD691B4 deleting destructor 0xBF5090  thiscall(this, flags) ret 4: CloseHandle([this+8]), vptr ->
//       0xD5C104, flags & 1 -> free. Every close of a stream goes through this slot (slot +0 0xBF55A0 calls it via the
//       vtable; 0xBF4F00/0xBF4FC0 have no callers). Used to drop the library context before the game's handle closes.
// Both functions have exactly one pointer in the exe (the slot) and no direct call: swapping the slot catches every call
// and the original stays callable at its own address (no trampoline, no code bytes patched).
// Note: 0xBDEF80 (TASK.md "VfsManager 0xBDEF80") is BSP_VfsManager_RegisterLuaScriptSuffix = "add ecx, 48h; jmp
// 0x4CDC20" (no file read): not hooked. The read path of every loose file is the slot above (the mod has no mpak).
//
// REGISTERS: the game gets exactly what the exe function leaves. VhReadEntry / VhDtorEntry are naked thunks: they build a
// VhFrame on the caller's stack (EAX/ECX/EDX + XMM0-7 of the caller, return address, stack args), call the C++ body, then
// reload EAX/ECX/EDX/XMM0-7 from the frame and "ret N" with the exe's own N. The body runs the exe original through
// VhCallExe (asm: re-pushes the args, loads the caller's EAX/ECX/EDX/XMM0-7, calls, stores what the exe left back into
// the frame). ST0..ST7 / x87 control: never touched (no float code in this file; the PC class is read with fnstcw only).
// EBX/ESI/EDI/EBP: callee-saved by the exe function and by the body. Flags: not kept (no caller reads them after a call).
// Temporaries: the frame (caller's stack) + locals; per-thread scratch comes from VhOps::scratch (thread_local in the
// glue). No global is written except the Interlocked counters.
// x87 rule (bsp-x87-worker-threads): nothing here is precision dependent (byte compare, integer counters); every call
// counts its x87 precision class (PC24 device thread, PC53 worker) so the log shows which threads read files.
//
// REPLACE MODE (B12 vfs_replace, 09/12/2026, claude2; VhCfg::replace = [vfshook] replace=1). CHUA THU trong game.
//   Read slot: the library reads [pos, pos + n) of the stream's file (block cache, VhOps::lib_read) straight into dst,
//     the core advances [this+10h] (u64) and writes *got, like 0xBF5030 minus the ReadFile syscall. The game gets
//     EAX = ECX = bytes read (what 0xBF5030 leaves: it ends with "pop ecx" of its local count, 0xBF5080); EDX / XMM0-7 =
//     the caller's own values (0xBF5030 leaves whatever kernel32 left there: volatile in every x86 convention, no
//     caller can read them). ST0-7 / FPCW: untouched. (The ECX rule was caught by emu\vfsreplace_emu_test.py.)
//   Seek slot +1Ch 0xD691CC (0xBF4F20 = SetFilePointerEx(h, dist, &[this+10h], method), ret 0Ch): must be hooked too,
//     because the exe Seek is relative to the OS file pointer of the game's handle and replaced Reads no longer move
//     it. For a stream the library serves, Seek is computed from [this+10h] / the file size without the OS; a result
//     < 0 fails like SetFilePointerEx (EAX 0, [this+10h] unchanged, last error ERROR_NEGATIVE_SEEK).
//   Per stream (VhCtxHead, first member of the glue's context): `stale` = the OS file pointer is not at [this+10h].
//     Every exe call on a stale stream (fallback Read, check, odd Seek method, replace switched off) is preceded by
//     VhOps::os_seek(handle, [this+10h]), so the exe always runs on a consistent handle.
//   Fallback to the exe (counted): no context (open failed: write handle / not a file), library read shorter than the
//     file allows (I/O error: the exe does that Read, with its own error path 0xBD9E30), stream marked bad.
//   check_every=N: every N-th library Read the exe also reads the same window into the per-thread scratch (after
//     os_seek) and the bytes + count are compared; on a difference the game gets the EXE bytes/count and replace is
//     switched off for the rest of the process (g_vhOff, same rule as [actuator]/[subai] check_every).
//   Other slots: GetPosition (+20h) reads [this+10h], GetSize (+30h) [this+18h]: unchanged. Write (+28h): a stream
//     the library serves has a read-only game handle (the library's GENERIC_READ/FILE_SHARE_READ reopen fails
//     otherwise), so WriteFile fails there whatever the pointer. No other exe code uses the stream handle with
//     ReadFile / SetFilePointerEx (all call sites listed in HOOK_NOTES.md).
// TRACE (VhCfg::trace): every Read / Seek / dtor through the slots goes to VhOps::trace (the glue writes a binary file
//   that MOD\migrate\vfs\hook\replay replays offline: load time before/after).
#pragma once
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#ifdef VH_EMU
#define VH_BEGIN extern "C" {
#define VH_END }
#define VH_X __declspec(dllexport)
#else
#define VH_BEGIN namespace vhcore {
#define VH_END }
#define VH_X
#endif

VH_BEGIN

static_assert(sizeof(void*) == 4, "vfs_hook_core: 32-bit only (hooks exe code)");

// Caller state + stack args. Layout is used by the asm below: keep the offsets.
struct VhFrame {
    uint32_t eax, ecx, edx;   // +0   caller's in; after VhCallExe: what the exe left (= what the game gets)
    uint8_t xmm[8][16];       // +12  XMM0-7, same rule
    uint32_t ret;             // +140 return address into the exe caller
    uint32_t a[3];            // +144 stack args (Read: dst, n, got; dtor: flags)
};
static_assert(offsetof(VhFrame, xmm) == 12 && offsetof(VhFrame, ret) == 140 && offsetof(VhFrame, a) == 144,
              "VhReadEntry / VhDtorEntry / VhCallExe use these offsets");

// Everything outside the call path. All cdecl. ctx = opaque library context of one stream object (glue pointer).
struct VhOps {
    uint64_t(__cdecl* now)();                                                     // ticks (rdtsc in game)
    // 0 ok, 1 skip / none, 2 open failed. create = 0: look up only (Seek, replace switched off). ctx -> VhCtxHead.
    int(__cdecl* prepare)(uint32_t self, uint32_t handle, uint32_t* ctx, int create);
    uint32_t(__cdecl* lib_read)(uint32_t ctx, uint64_t pos, uint8_t* dst, uint32_t n);   // bytes the library read
    void(__cdecl* drop)(uint32_t self);                                             // stream object destroyed
    uint8_t*(__cdecl* scratch)(uint32_t want, uint32_t* cap);                       // per-thread buffer
    int(__cdecl* os_pos)(uint32_t handle, uint64_t* pos);                           // OS file pointer, 0 ok
    void(__cdecl* diff)(uint32_t self, uint64_t pos, uint32_t n, uint32_t got, uint32_t libGot, uint32_t firstBad,
                        uint32_t exeByte, uint32_t libByte, int pc);                // first DIFFs, for the log
    // ---- replace mode / trace (appended 09/12 vfs_replace; the shadow path never calls them)
    int(__cdecl* os_seek)(uint32_t handle, uint64_t pos);                           // SetFilePointerEx FILE_BEGIN, 0 ok
    void(__cdecl* set_err)(uint32_t code);                                          // SetLastError
    void(__cdecl* trace)(uint32_t kind, uint32_t self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e);
};

// Head of the glue's per-stream context (replace mode reads/writes it on the call path).
struct VhCtxHead {
    volatile long stale;   // 1: the OS file pointer of the game's handle is not at [this+10h]
    volatile long bad;     // 1: this stream goes to the exe for good (library error / check DIFF)
    uint64_t size;         // file size (the game handle is read-only with FILE_SHARE_READ: the size cannot change)
};

struct VhCfg {
    long every;          // compare 1 Read in N (1 = all)
    long posEvery;       // every N-th sampled Read: also check [this+10h] against the OS file pointer (0 = never)
    uint32_t origRead;   // 0xBF5030
    uint32_t origDtor;   // 0xBF5090
    long logDiff;        // how many DIFFs go to VhOps::diff
    // ---- appended 09/12 vfs_replace
    long replace;        // 1: the library serves Reads + Seeks (the Seek slot must be hooked before this is set)
    long checkEvery;     // replace: every N-th library Read the exe reads too and the bytes are compared (0 = never)
    uint32_t origSeek;   // 0xBF4F20
    long trace;          // 1: VhOps::trace for every Read / Seek / dtor
};

// Trace kinds (VhOps::trace): a..e per kind
//   1 Read: a, b = pos before (lo, hi), c = n, d = got, e = (gotp != 0) | pc << 1 | (served by the library) << 4
//   2 Seek: a, b = distance (lo, hi), c = method, d = EAX, e = pc << 1 | (computed without the OS) << 4
//   3 dtor: a = flags
enum { kVhTrRead = 1, kVhTrSeek = 2, kVhTrDtor = 3 };

// Size classes of n (bytes asked): <=4, <=16, <=256, <=4K, <=64K, <=1M, >1M
constexpr int kVhBuckets = 7;
struct VhBucket {
    volatile long reads;      // sampled Reads in this class (replace: every Read)
    volatile long compared;   // shadow: compared; replace: served by the library
    volatile int64_t bytes;   // bytes the game got
    volatile int64_t exeT;    // ticks inside the exe Read (ReadFile included)
    volatile int64_t libT;    // ticks inside VhOps::lib_read
    volatile long exeN;       // exe Reads timed in exeT (appended 09/12)
    long pad;
};

// Replace-mode counters (09/12 vfs_replace)
struct VhRepl {
    volatile long reads;        // Reads served by the library
    volatile long exeReads;     // Reads that went to the exe (no context / bad stream / replace off)
    volatile long noCtx;        // part of exeReads: prepare gave no context (skip / open failed)
    volatile long libErr;       // library got less than the file allows: that Read went to the exe, stream -> bad
    volatile long checked;      // check_every: exe read the same window, compared
    volatile long checkDiff;    // ... and differed (game got the exe bytes; replace switched off)
    volatile long checkSkip;    // os_seek failed before a check
    volatile long seeks;        // Seeks computed without the OS
    volatile long seekFail;     // part of seeks: negative result, failed like SetFilePointerEx
    volatile long exeSeeks;     // Seeks that went to the exe
    volatile long resync;       // os_seek before an exe call on a stale stream
    volatile long resyncFail;
    volatile long seq;          // library Reads (check_every counter)
    volatile long traced;
};
struct VhStats {
    volatile long calls;        // every Read through the slot
    volatile long pc[4];        // by x87 precision class at entry: 0 = PC24, 2 = PC53, 3 = PC64
    volatile long seq;
    volatile long sampled;
    volatile long compared;     // library read done and compared
    volatile long diff;         // compared, bytes or count differ
    volatile long diffCount;    // part of diff: same bytes but the library got a different count
    volatile long skip;         // prepare: skip (outside the library's view / not ready / too many contexts)
    volatile long openFail;     // prepare: the library could not open the stream's file
    volatile long noScratch;
    volatile long posSeq, posChecked, posBad;   // [this+10h] vs OS file pointer before the exe Read
    volatile long dtor;         // destructor calls through the slot
    volatile long chunked;      // compared Reads longer than one scratch buffer
    volatile long logged;
    VhBucket b[kVhBuckets];
};

VH_X VhOps g_vhOps;
VH_X VhCfg g_vhCfg = {1, 64, 0xBF5030u, 0xBF5090u, 10, 0, 0, 0xBF4F20u, 0};
VH_X VhStats g_vhStats;
VH_X VhRepl g_vhRepl;
VH_X volatile long g_vhOff;   // replace switched off for good (check DIFF): every stream goes back to the exe

inline uint64_t VhPos(uint32_t self) {
    return uint64_t(*reinterpret_cast<volatile const uint32_t*>(self + 0x10)) |
           (uint64_t(*reinterpret_cast<volatile const uint32_t*>(self + 0x14)) << 32);
}
inline void VhSetPos(uint32_t self, uint64_t p) {   // same two dword stores as the exe's add/adc
    *reinterpret_cast<volatile uint32_t*>(self + 0x10) = uint32_t(p);
    *reinterpret_cast<volatile uint32_t*>(self + 0x14) = uint32_t(p >> 32);
}
inline uint32_t VhHandle(uint32_t self) { return *reinterpret_cast<volatile const uint32_t*>(self + 8); }
inline void VhCopy(uint32_t dst, const uint8_t* src, uint32_t n) {   // no CRT memcpy in the emu build
    __movsb(reinterpret_cast<unsigned char*>(dst), src, n);
}

inline int VhPcClass() {   // 0 = PC24, 2 = PC53, 3 = PC64 (1 reserved)
    unsigned short cw;
    __asm fnstcw cw
    return (cw >> 8) & 3;
}
inline void VhAdd64(volatile int64_t* p, int64_t v) {   // cmpxchg8b loop (no CRT helper on x86)
    int64_t o = *p;
    for (;;) {
        const int64_t r = _InterlockedCompareExchange64(reinterpret_cast<volatile long long*>(p), o + v, o);
        if (r == o) return;
        o = r;
    }
}
inline uint32_t VhFirstDiff(const uint8_t* a, const uint8_t* b, uint32_t m) {   // index of the first differing byte, m = none
    uint32_t i = 0;
    for (; i + 4 <= m; i += 4)   // dword steps (unaligned loads are fine on x86), then the byte
        if (*reinterpret_cast<const uint32_t*>(a + i) != *reinterpret_cast<const uint32_t*>(b + i)) break;
    for (; i < m; ++i)
        if (a[i] != b[i]) return i;
    return m;
}
inline int VhBucketOf(uint32_t n) {
    return n <= 4 ? 0 : n <= 16 ? 1 : n <= 256 ? 2 : n <= 4096 ? 3 : n <= 65536 ? 4 : n <= 1048576 ? 5 : 6;
}

// Calls `target` with the frame's EAX/ECX/EDX/XMM0-7 and its first nargs stack args, stores what the exe left.
// ESP is restored from EBP, so the callee's ret N does not matter here (the thunk does the caller's ret N).
VH_X __declspec(naked) void __cdecl VhCallExe(VhFrame* /*f*/, uint32_t /*target*/, int /*nargs*/) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        mov esi, [ebp + 8]
        mov ecx, [ebp + 16]
    args:
        test ecx, ecx
        jz go
        push dword ptr [esi + ecx * 4 + 140]   ; a[ecx - 1] (a at +144)
        dec ecx
        jmp args
    go:
        movups xmm0, xmmword ptr [esi + 12]
        movups xmm1, xmmword ptr [esi + 28]
        movups xmm2, xmmword ptr [esi + 44]
        movups xmm3, xmmword ptr [esi + 60]
        movups xmm4, xmmword ptr [esi + 76]
        movups xmm5, xmmword ptr [esi + 92]
        movups xmm6, xmmword ptr [esi + 108]
        movups xmm7, xmmword ptr [esi + 124]
        mov eax, [esi]
        mov ecx, [esi + 4]
        mov edx, [esi + 8]
        call dword ptr [ebp + 12]
        mov [esi], eax
        mov [esi + 4], ecx
        mov [esi + 8], edx
        movups xmmword ptr [esi + 12], xmm0
        movups xmmword ptr [esi + 28], xmm1
        movups xmmword ptr [esi + 44], xmm2
        movups xmmword ptr [esi + 60], xmm3
        movups xmmword ptr [esi + 76], xmm4
        movups xmmword ptr [esi + 92], xmm5
        movups xmmword ptr [esi + 108], xmm6
        movups xmmword ptr [esi + 124], xmm7
        lea esp, [ebp - 12]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

// ---- Read body: the exe Read runs for the game (its result and registers are what the game gets); on a sampled call
// the library reads the same window [pos0, pos0 + n) of the same file and the bytes + count are compared.
static void VhShadowRead(VhFrame* f, int pc, uint64_t pos0) {
    const long seq = _InterlockedIncrement(&g_vhStats.seq);
    const VhOps& o = g_vhOps;
    const long every = g_vhCfg.every;
    if (!o.now || !o.prepare || !o.lib_read || !o.scratch || (every > 1 && seq % every != 0)) {
        VhCallExe(f, g_vhCfg.origRead, 3);
        return;
    }
    _InterlockedIncrement(&g_vhStats.sampled);
    const uint32_t self = f->ecx, dst = f->a[0], n = f->a[1];
    const uint32_t handle = VhHandle(self);
    const long pe = g_vhCfg.posEvery;
    if (pe > 0 && o.os_pos && (_InterlockedIncrement(&g_vhStats.posSeq) - 1) % pe == 0) {
        uint64_t osPos = 0;
        if (o.os_pos(handle, &osPos) == 0) {
            _InterlockedIncrement(&g_vhStats.posChecked);
            if (osPos != pos0) _InterlockedIncrement(&g_vhStats.posBad);
        }
    }
    uint32_t ctx = 0;
    const int prep = o.prepare(self, handle, &ctx, 1);   // before the exe call: a first open is not counted as read time

    const uint64_t t0 = o.now();
    VhCallExe(f, g_vhCfg.origRead, 3);
    const uint64_t t1 = o.now();
    const uint32_t got = f->eax;
    VhBucket& bk = g_vhStats.b[VhBucketOf(n)];
    _InterlockedIncrement(&bk.reads);
    _InterlockedIncrement(&bk.exeN);
    VhAdd64(&bk.bytes, got);
    VhAdd64(&bk.exeT, int64_t(t1 - t0));
    if (prep != 0) {
        _InterlockedIncrement(prep == 2 ? &g_vhStats.openFail : &g_vhStats.skip);
        return;
    }

    uint32_t off = 0, libTotal = 0, firstBad = 0xFFFFFFFFu, eb = 0, lb = 0;
    int chunks = 0;
    uint64_t lt = 0;
    while (off < n) {
        uint32_t cap = 0;
        uint8_t* buf = o.scratch(n - off, &cap);
        if (!buf || !cap) { _InterlockedIncrement(&g_vhStats.noScratch); return; }
        const uint32_t want = n - off < cap ? n - off : cap;
        const uint64_t a = o.now();
        const uint32_t lg = o.lib_read(ctx, pos0 + off, buf, want);
        lt += o.now() - a;
        ++chunks;
        const uint32_t exeHere = got > off ? (got - off < want ? got - off : want) : 0;
        const uint32_t m = lg < exeHere ? lg : exeHere;
        const uint8_t* e = reinterpret_cast<const uint8_t*>(dst + off);
        const uint32_t i = VhFirstDiff(e, buf, m);
        if (i < m) { firstBad = off + i; eb = e[i]; lb = buf[i]; }
        libTotal += lg;
        if (firstBad != 0xFFFFFFFFu || lg < want) break;   // DIFF, or end of file on the library side
        off += want;
    }
    _InterlockedIncrement(&g_vhStats.compared);
    _InterlockedIncrement(&bk.compared);
    VhAdd64(&bk.libT, int64_t(lt));
    if (chunks > 1) _InterlockedIncrement(&g_vhStats.chunked);
    if (firstBad == 0xFFFFFFFFu && libTotal == got) return;
    _InterlockedIncrement(&g_vhStats.diff);
    if (firstBad == 0xFFFFFFFFu) _InterlockedIncrement(&g_vhStats.diffCount);
    if (o.diff && _InterlockedIncrement(&g_vhStats.logged) <= g_vhCfg.logDiff)
        o.diff(self, pos0, n, got, libTotal, firstBad, eb, lb, pc);
}

// ================================================================ replace mode
// Put the OS file pointer of a stale stream back at [this+10h] before the exe touches the handle.
static void VhResync(VhCtxHead* h, uint32_t handle, uint64_t pos) {
    if (!h || !h->stale) return;
    _InterlockedIncrement(&g_vhRepl.resync);
    if (g_vhOps.os_seek && g_vhOps.os_seek(handle, pos) == 0) h->stale = 0;
    else _InterlockedIncrement(&g_vhRepl.resyncFail);
}

// exe Read for the game (replace mode fallback), timed in the size class.
static void VhExeRead(VhFrame* f, VhBucket& bk) {
    const uint64_t t0 = g_vhOps.now ? g_vhOps.now() : 0;
    VhCallExe(f, g_vhCfg.origRead, 3);
    const uint64_t t1 = g_vhOps.now ? g_vhOps.now() : 0;
    _InterlockedIncrement(&g_vhRepl.exeReads);
    _InterlockedIncrement(&bk.exeN);
    VhAdd64(&bk.exeT, int64_t(t1 - t0));
    VhAdd64(&bk.bytes, f->eax);
}

// check_every: the exe reads [pos0, pos0 + n) into the scratch (after os_seek) and is compared with what the library
// put in dst (lg bytes). Returns the count the game gets: lg when equal; on a difference the exe bytes are copied
// over dst from the first differing chunk on, the exe count is returned and replace goes off for good.
static uint32_t VhCheck(VhFrame* f, VhCtxHead* h, uint32_t self, uint32_t handle, uint64_t pos0, uint32_t lg, int pc,
                        VhBucket& bk) {
    const VhOps& o = g_vhOps;
    const uint32_t dst = f->a[0], n = f->a[1];
    if (!o.os_seek || !o.scratch || o.os_seek(handle, pos0) != 0) {
        _InterlockedIncrement(&g_vhRepl.checkSkip);
        h->stale = 1;
        return lg;
    }
    VhFrame g;   // same caller registers, args = (scratch chunk, chunk size, got = NULL)
    uint32_t off = 0, exeTot = 0, firstBad = 0xFFFFFFFFu, eb = 0, lb = 0;
    uint64_t et = 0;
    for (;;) {
        uint32_t cap = 0;
        uint8_t* buf = o.scratch(n - off, &cap);
        if (!buf || !cap) {   // cannot compare: the OS pointer is wherever the chunks left it
            _InterlockedIncrement(&g_vhStats.noScratch);
            h->stale = 1;
            return firstBad == 0xFFFFFFFFu ? lg : exeTot;
        }
        const uint32_t want = n - off < cap ? n - off : cap;
        // fresh copy per chunk: VhCallExe stores what the exe left (EAX = ECX = count) back into g
        __movsb(reinterpret_cast<unsigned char*>(&g), reinterpret_cast<const unsigned char*>(f), sizeof g);
        g.a[0] = uint32_t(uintptr_t(buf));
        g.a[1] = want;
        g.a[2] = 0;
        const uint64_t t0 = o.now();
        VhCallExe(&g, g_vhCfg.origRead, 3);
        et += o.now() - t0;
        const uint32_t eg = g.eax;
        const uint32_t libHere = lg > off ? (lg - off < want ? lg - off : want) : 0;
        if (firstBad == 0xFFFFFFFFu) {
            const uint32_t m = eg < libHere ? eg : libHere;
            const uint32_t i = VhFirstDiff(reinterpret_cast<const uint8_t*>(dst + off), buf, m);
            if (i < m) { firstBad = off + i; eb = buf[i]; lb = reinterpret_cast<const uint8_t*>(dst)[off + i]; }
            else if (eg != libHere) firstBad = off + m;   // count differs (no byte to show: eb = lb = 0)
        }
        if (firstBad != 0xFFFFFFFFu && eg) VhCopy(dst + off, buf, eg);   // game gets the exe bytes from here on
        exeTot += eg;
        off += want;
        if (eg < want || off >= n) break;
    }
    _InterlockedIncrement(&g_vhRepl.checked);
    _InterlockedIncrement(&bk.exeN);
    VhAdd64(&bk.exeT, int64_t(et));
    if (firstBad == 0xFFFFFFFFu && exeTot == lg) {
        h->stale = 0;   // the exe chunks left the OS pointer at pos0 + lg = the new [this+10h]
        return lg;
    }
    _InterlockedIncrement(&g_vhRepl.checkDiff);
    _InterlockedIncrement(&g_vhStats.diff);
    if (exeTot != lg && firstBad >= (exeTot < lg ? exeTot : lg)) _InterlockedIncrement(&g_vhStats.diffCount);
    h->bad = 1;
    h->stale = 0;          // OS pointer at pos0 + exeTot = what [this+10h] becomes
    _InterlockedExchange(&g_vhOff, 1);
    if (o.diff && _InterlockedIncrement(&g_vhStats.logged) <= g_vhCfg.logDiff)
        o.diff(self, pos0, n, exeTot, lg, firstBad, eb, lb, pc);
    return exeTot;
}

static int VhReplaceRead(VhFrame* f, int pc, uint64_t pos0) {   // 1 = served by the library
    const VhOps& o = g_vhOps;
    const uint32_t self = f->ecx, dst = f->a[0], n = f->a[1], gotp = f->a[2];
    const uint32_t handle = VhHandle(self);
    VhBucket& bk = g_vhStats.b[VhBucketOf(n)];
    _InterlockedIncrement(&bk.reads);
    uint32_t ctx = 0;
    const int off = g_vhOff;
    const int prep = o.prepare ? o.prepare(self, handle, &ctx, off ? 0 : 1) : 1;
    VhCtxHead* h = prep == 0 ? reinterpret_cast<VhCtxHead*>(uintptr_t(ctx)) : nullptr;
    if (!h || h->bad || off || !o.lib_read || !o.now) {
        if (!h) {
            _InterlockedIncrement(&g_vhRepl.noCtx);
            _InterlockedIncrement(prep == 2 ? &g_vhStats.openFail : &g_vhStats.skip);
        }
        VhResync(h, handle, pos0);
        VhExeRead(f, bk);
        return 0;
    }
    const uint64_t t0 = o.now();
    const uint32_t lg = o.lib_read(ctx, pos0, reinterpret_cast<uint8_t*>(uintptr_t(dst)), n);
    const uint64_t t1 = o.now();
    const uint64_t avail = pos0 < h->size ? h->size - pos0 : 0;
    const uint32_t want = uint64_t(n) < avail ? n : uint32_t(avail);
    if (lg != want) {   // I/O error on the library side (not end of file): the exe does this Read, stream -> exe
        _InterlockedIncrement(&g_vhRepl.libErr);
        h->bad = 1;
        VhResync(h, handle, pos0);
        VhExeRead(f, bk);
        return 0;
    }
    _InterlockedIncrement(&g_vhRepl.reads);
    _InterlockedIncrement(&bk.compared);
    VhAdd64(&bk.libT, int64_t(t1 - t0));
    uint32_t got = lg;
    const long ce = g_vhCfg.checkEvery;
    if (ce > 0 && _InterlockedIncrement(&g_vhRepl.seq) % ce == 0) got = VhCheck(f, h, self, handle, pos0, lg, pc, bk);
    else h->stale = 1;
    VhSetPos(self, pos0 + got);
    if (gotp) *reinterpret_cast<volatile uint32_t*>(gotp) = got;
    VhAdd64(&bk.bytes, got);
    f->eax = got;    // 0xBF5030: EAX = bytes read, ECX = bytes read too ("pop ecx" of its local, 0xBF5080)
    f->ecx = got;    // EDX / XMM: the caller's (see top)
    return 1;
}

VH_X void __cdecl VhReadBody(VhFrame* f) {
    const int pc = VhPcClass();
    _InterlockedIncrement(&g_vhStats.calls);
    _InterlockedIncrement(&g_vhStats.pc[pc]);
    const uint32_t self = f->ecx, n = f->a[1], gotp = f->a[2];
    const uint64_t pos0 = VhPos(self);
    int served = 0;
    if (g_vhCfg.replace) served = VhReplaceRead(f, pc, pos0);
    else VhShadowRead(f, pc, pos0);
    if (g_vhCfg.trace && g_vhOps.trace) {
        _InterlockedIncrement(&g_vhRepl.traced);
        g_vhOps.trace(kVhTrRead, self, uint32_t(pos0), uint32_t(pos0 >> 32), n, f->eax,
                      (gotp ? 1u : 0u) | uint32_t(pc) << 1 | (served ? 0x10u : 0u));
    }
}

// ---- Seek (slot +1Ch, installed with replace or trace): computed from [this+10h] for a stream the library serves.
VH_X void __cdecl VhSeekBody(VhFrame* f) {
    const int pc = VhPcClass();
    const uint32_t self = f->ecx, lo = f->a[0], hi = f->a[1], method = f->a[2];
    const uint32_t handle = VhHandle(self);
    const uint64_t pos = VhPos(self);
    const VhOps& o = g_vhOps;
    uint32_t ctx = 0;
    const int prep = g_vhCfg.replace && o.prepare ? o.prepare(self, handle, &ctx, 0) : 1;
    VhCtxHead* h = prep == 0 ? reinterpret_cast<VhCtxHead*>(uintptr_t(ctx)) : nullptr;
    uint32_t mine = 0;
    if (!h || h->bad || g_vhOff || method > 2) {
        VhResync(h, handle, pos);
        VhCallExe(f, g_vhCfg.origSeek, 3);
        _InterlockedIncrement(&g_vhRepl.exeSeeks);
    } else {
        const int64_t dist = int64_t(uint64_t(lo) | uint64_t(hi) << 32);
        const uint64_t base = method == 0 ? 0 : method == 1 ? pos : h->size;
        const int64_t np = int64_t(base + uint64_t(dist));
        _InterlockedIncrement(&g_vhRepl.seeks);
        if (np < 0) {   // SetFilePointerEx: ERROR_NEGATIVE_SEEK, *lpNewFilePointer not written, returns FALSE
            _InterlockedIncrement(&g_vhRepl.seekFail);
            if (o.set_err) o.set_err(131);
            f->eax = 0;
        } else {
            VhSetPos(self, uint64_t(np));
            h->stale = 1;
            f->eax = 1;
        }
        mine = 0x10;   // ECX / EDX / XMM: the caller's (SetFilePointerEx leaves volatile garbage there)
    }
    if (g_vhCfg.trace && o.trace) {
        _InterlockedIncrement(&g_vhRepl.traced);
        o.trace(kVhTrSeek, self, lo, hi, method, f->eax, uint32_t(pc) << 1 | mine);
    }
}

// ---- deleting destructor body: drop the library context first (its file handle closes before the game's), then exe.
VH_X void __cdecl VhDtorBody(VhFrame* f) {
    _InterlockedIncrement(&g_vhStats.dtor);
    if (g_vhCfg.trace && g_vhOps.trace) g_vhOps.trace(kVhTrDtor, f->ecx, f->a[0], 0, 0, 0, uint32_t(VhPcClass()) << 1);
    if (g_vhOps.drop) g_vhOps.drop(f->ecx);
    VhCallExe(f, g_vhCfg.origDtor, 1);
}

// ---- naked entries (the vtable slots point here). 128 = XMM area; frame = [esp] after the three pushes.
#define VH_ENTRY(NAME, BODY, RETN)                                                                                    \
    VH_X __declspec(naked) void NAME() {                                                                          \
        __asm sub esp, 128                                                                                        \
        __asm push edx                                                                                            \
        __asm push ecx                                                                                            \
        __asm push eax                                                                                            \
        __asm movups xmmword ptr [esp + 12], xmm0                                                                 \
        __asm movups xmmword ptr [esp + 28], xmm1                                                                 \
        __asm movups xmmword ptr [esp + 44], xmm2                                                                 \
        __asm movups xmmword ptr [esp + 60], xmm3                                                                 \
        __asm movups xmmword ptr [esp + 76], xmm4                                                                 \
        __asm movups xmmword ptr [esp + 92], xmm5                                                                 \
        __asm movups xmmword ptr [esp + 108], xmm6                                                                \
        __asm movups xmmword ptr [esp + 124], xmm7                                                                \
        __asm push esp                                                                                            \
        __asm call BODY                                                                                           \
        __asm add esp, 4                                                                                          \
        __asm movups xmm0, xmmword ptr [esp + 12]                                                                 \
        __asm movups xmm1, xmmword ptr [esp + 28]                                                                 \
        __asm movups xmm2, xmmword ptr [esp + 44]                                                                 \
        __asm movups xmm3, xmmword ptr [esp + 60]                                                                 \
        __asm movups xmm4, xmmword ptr [esp + 76]                                                                 \
        __asm movups xmm5, xmmword ptr [esp + 92]                                                                 \
        __asm movups xmm6, xmmword ptr [esp + 108]                                                                \
        __asm movups xmm7, xmmword ptr [esp + 124]                                                                \
        __asm pop eax                                                                                             \
        __asm pop ecx                                                                                             \
        __asm pop edx                                                                                             \
        __asm lea esp, [esp + 128]                                                                                \
        __asm ret RETN                                                                                            \
    }
VH_ENTRY(VhReadEntry, VhReadBody, 12)
VH_ENTRY(VhDtorEntry, VhDtorBody, 4)
VH_ENTRY(VhSeekEntry, VhSeekBody, 12)

VH_END
