// shadow_rec.h (claude2 shadow_phys_new, 09/12/2026): record / replay of exe child calls for in-game shadows whose exe
// function calls other exe functions (anim_shadow.cpp [animdrive] drive, ..\..\ballistic\adapter32\bal_shadow.cpp
// [ballistic]). Header only, everything in an unnamed namespace (one copy per TU, no ODR link between the two TUs).
//
// Method (one shadowed call, thread-safe: all state is thread_local, no heap):
//   1. pre: the regions the port reads AND writes (plane, actuator block, projectile record, unit window) are copied into
//      the thread's Ctx (img). The port only ever runs on these copies (Region list), other addresses are read from game
//      memory. Game memory is never written by the shadow.
//   2. the exe function runs (CallExe, caller's registers). Every child call made from the function body goes through a
//      call-site recorder (rel32 of the E8 retargeted to a register-exact naked thunk, BSPSH_ENTRY). While a Ctx of the
//      matching kind is active on this thread the recorder stores: target, ECX, EDX, stack args, EAX / ST0 (80-bit) the
//      child left, an out block (bytes behind a pointer arg), and the bytes the child changed inside the watched regions
//      (delta, byte mask). The child itself runs exactly once (the exe's own call). Nested calls inside the child are not
//      recorded (inCall). Without an active Ctx the thunk only forwards (CallExe), the game sees the same registers.
//   3. the C++ port runs on the copies. Its host calls are answered from the records in order: target / ECX / EDX / args
//      are checked (mismatch = a difference), deltas are applied to the copies, the recorded result is returned. No exe
//      function with side effects runs a second time. Pure functions (fsin/fcos instructions, asin 0x42CF10, CRT atan2,
//      getter vcalls) are called for real at the thread's current x87 control word (they are not recorded).
//   4. the output fields of the copies are compared with game memory (what the exe left), DIFF lines for the first 10.
// 0x414DB0 (RefreshWorld) on an object outside the copies: its +C8 dirty byte gets a 1-byte overlay (value before the
// exe's first refresh of it, set to the value after when the port consumes the record), so the port takes the same
// refresh decisions as the exe did.
#pragma once
#pragma warning(push)
#pragma warning(disable : 4505)   // shadow_env.h helpers this TU does not use
#include "../../camera/hook/shadow_env.h"   // Frame, BSPSH_ENTRY, CallExe, X87Used (b15b16_regs)
#pragma warning(pop)
#include <cstdint>
#include <cstring>
#include "../../../shared/safe_probe.h"   // ::ultra::t_safeProbe (L 09/12): expected faults below are not "CRASH AV" / fatal

namespace bsprec {
namespace {
using u32 = uint32_t;
using bspshadow::Frame;
using bspshadow::CallExe;

constexpr int kMaxRegion = 16;
constexpr int kMaxRec = 56;
constexpr int kMaxDelta = 1024;
constexpr u32 kImgMax = 0x2400;    // copies of all regions (each 16-byte aligned, +16 slack)
constexpr u32 kBeforeMax = 0x2000; // watched region bytes (pre-child snapshot)

// abort codes raised from replay callbacks (RunPort catches them)
constexpr DWORD kAbortSeq = 0xE0B5D001;    // port asks a child the exe did not call (or other args): difference
constexpr DWORD kAbortSkip = 0xE0B5D002;   // port needs something the record cannot answer: skipped

struct Region { u32 lo, hi; uint8_t* copy; };
struct Delta { u32 addr, val, mask; };     // dword at addr: bytes whose mask byte is FF take val
struct Rec {
    u32 site, target, ecx, edx, eax, nargs;
    u32 a[12];
    uint8_t st0[10];
    uint8_t fpu, nout;
    uint8_t out[16];
    u32 d0, dn;
    uint8_t flagPre, flagPost;   // 0x414DB0: [ecx+C8h] before / after
    uint8_t blIn, blOut;         // has_2f (WINGSWEEP2 stub writes the caller's BL)
};
#pragma warning(push)
#pragma warning(disable : 4324)   // padding before the 16-byte aligned buffers is intended
struct Ctx {
    int kind;                    // which site set records (bit in SiteDef::owners)
    Region reg[kMaxRegion];
    int nreg, nwatch;            // reg[0..nwatch) are watched for deltas
    alignas(16) uint8_t img[kImgMax];
    u32 imgUsed;
    alignas(16) uint8_t before[kBeforeMax];
    uint8_t flags[kMaxRegion];   // foreign +C8 overlays
    Rec rec[kMaxRec];
    int nrec;
    Delta d[kMaxDelta];
    int nd;
    bool overflow, inCall;
    int next;                    // replay cursor
    char why[96];                // first mismatch text (replay)
};
#pragma warning(pop)
thread_local Ctx t_ctx;
thread_local Ctx* t_active;      // set only while the exe function of a sampled shadowed call runs

// ------------------------------------------------------------------ regions
inline uint8_t* AddRegion(Ctx& c, u32 lo, u32 len, bool watch) {
    if (c.nreg >= kMaxRegion || c.imgUsed + len + 16 > kImgMax) return nullptr;
    uint8_t* p = c.img + c.imgUsed;
    // L 09/12: REPLACE_ALL_B3 laptop 7x first-chance AV here (ballistic sweep region crossing an unmapped page, read 3DD95000)
    bool ok = true;
    ++::ultra::t_safeProbe;
    __try { memcpy(p, reinterpret_cast<const void*>(static_cast<uintptr_t>(lo)), len); }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    --::ultra::t_safeProbe;
    if (!ok) return nullptr;
    memset(p + len, 0, 16);
    c.imgUsed += (len + 31) & ~15u;
    c.reg[c.nreg++] = Region{lo, lo + len, p};
    if (watch) c.nwatch = c.nreg;
    return p;
}
inline void ResetCtx(Ctx& c, int kind) {
    c.kind = kind; c.nreg = c.nwatch = 0; c.imgUsed = 0; c.nrec = 0; c.nd = 0; c.overflow = false; c.inCall = false;
    c.next = 0; c.why[0] = 0;
}
inline const Region* Find(const Ctx& c, u32 a, int n) {
    for (int i = 0; i < n; ++i) if (a - c.reg[i].lo < c.reg[i].hi - c.reg[i].lo) return &c.reg[i];
    return nullptr;
}
inline u32 WatchBytes(const Ctx& c) { u32 n = 0; for (int i = 0; i < c.nwatch; ++i) n += c.reg[i].hi - c.reg[i].lo; return n; }

// game memory read, SEH guarded (0 when unreadable)
inline u32 Rd32(u32 a) { u32 v = 0; ++::ultra::t_safeProbe; __try { v = *reinterpret_cast<volatile const u32*>(static_cast<uintptr_t>(a)); } __except (EXCEPTION_EXECUTE_HANDLER) {} --::ultra::t_safeProbe; return v; }
inline uint8_t Rd8(u32 a) { uint8_t v = 0; ++::ultra::t_safeProbe; __try { v = *reinterpret_cast<volatile const uint8_t*>(static_cast<uintptr_t>(a)); } __except (EXCEPTION_EXECUTE_HANDLER) {} --::ultra::t_safeProbe; return v; }

// ------------------------------------------------------------------ recording
inline void SnapBefore(Ctx& c) {
    u32 o = 0;
    ++::ultra::t_safeProbe;
    for (int i = 0; i < c.nwatch; ++i) {
        const u32 n = c.reg[i].hi - c.reg[i].lo;
        __try { memcpy(c.before + o, reinterpret_cast<const void*>(static_cast<uintptr_t>(c.reg[i].lo)), n); }
        __except (EXCEPTION_EXECUTE_HANDLER) { c.overflow = true; }
        o += n;
    }
    --::ultra::t_safeProbe;
}
// bytes of the watched regions that differ from the pre-child snapshot -> c.d
inline void TakeDelta(Ctx& c, Rec& r) {
    r.d0 = u32(c.nd);
    u32 o = 0;
    ++::ultra::t_safeProbe;
    for (int i = 0; i < c.nwatch; ++i) {
        const u32 lo = c.reg[i].lo, n = c.reg[i].hi - lo;
        const uint8_t* now = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(lo));
        const uint8_t* was = c.before + o;
        __try {
            for (u32 k = 0; k < n; k += 4) {
                const u32 m = n - k < 4 ? n - k : 4;
                u32 mask = 0, val = 0;
                for (u32 j = 0; j < m; ++j)
                    if (now[k + j] != was[k + j]) { mask |= 0xFFu << (8 * j); }
                if (!mask) continue;
                memcpy(&val, now + k, m);
                if (c.nd >= kMaxDelta) { c.overflow = true; break; }
                c.d[c.nd++] = Delta{lo + k, val, mask};
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) { c.overflow = true; }
        o += n;
    }
    --::ultra::t_safeProbe;
    r.dn = u32(c.nd) - r.d0;
}
// Rec slot for a recorded child call (nullptr: pass through). Fills site/regs/args, snapshot before.
inline Rec* BeginRec(Ctx* c, const Frame* f, u32 site, u32 target, int nargs, int fpu) {
    if (c->nrec >= kMaxRec) { c->overflow = true; return nullptr; }
    Rec& r = c->rec[c->nrec];
    memset(&r, 0, sizeof r);
    r.site = site; r.target = target; r.ecx = f->ecx; r.edx = f->edx; r.nargs = u32(nargs); r.fpu = uint8_t(fpu);
    const u32* stk = &f->ret + 1;              // the caller's stack args (beyond Frame::a[8] for 11-arg calls)
    for (int i = 0; i < nargs && i < 12; ++i) r.a[i] = stk[i];
    if (target == 0x414DB0) r.flagPre = Rd8(f->ecx + 0xC8);
    SnapBefore(*c);
    c->inCall = true;
    return &r;
}
inline void EndRec(Ctx* c, Rec& r, const Frame* f, u32 outPtr, int nout) {
    c->inCall = false;
    r.eax = f->eax;
    if (r.fpu) memcpy(r.st0, f->st, 10);
    if (nout > 0 && nout <= 16) {
        r.nout = uint8_t(nout);
        ++::ultra::t_safeProbe;
        __try { memcpy(r.out, reinterpret_cast<const void*>(static_cast<uintptr_t>(outPtr)), size_t(nout)); }
        __except (EXCEPTION_EXECUTE_HANDLER) { c->overflow = true; }
        --::ultra::t_safeProbe;
    }
    if (r.target == 0x414DB0) r.flagPost = Rd8(r.ecx + 0xC8);
    TakeDelta(*c, r);
    ++c->nrec;
}

// Call-site table entry. push = stack dwords the callee reads (re-pushed by CallExe), nargs = args recorded/compared,
// out: 0 none, 1 = [ECX], 2 + i = [arg i] (nout bytes, read after the call), owners = Ctx kinds that record it.
struct SiteDef {
    u32 site;
    u32 target;         // expected call target (checked at install)
    uint8_t push, nargs, fpu, out, nout, retn;
    uint32_t owners;
    const char* name;
};
// Each TU defines: const SiteDef* SiteFor(u32 site)  (lookup by call address = return address - 5).
const SiteDef* SiteFor(u32 site);

// one body for every generic recorder thunk (the thunk's RETN / FLD come from SiteDef::retn / fpu)
void __cdecl RecBody(Frame* f) {
    const u32 site = f->ret - 5;
    const SiteDef* d = SiteFor(site);
    if (!d) { __debugbreak(); return; }   // only retargeted sites reach here (install checks the table)
    Ctx* c = t_active;
    Rec* r = (c && !c->inCall && ((d->owners >> c->kind) & 1u) && !c->overflow) ? BeginRec(c, f, site, d->target, d->nargs, d->fpu)
                                                                               : nullptr;
    CallExe(f, reinterpret_cast<const void*>(static_cast<uintptr_t>(d->target)), d->push, d->fpu);
    if (!r) return;
    const u32 outPtr = d->out == 1 ? r->ecx : d->out >= 2 ? r->a[d->out - 2] : 0;
    EndRec(c, *r, f, outPtr, d->out ? d->nout : 0);
}
BSPSH_ENTRY(RecR0, RecBody, 0, BSPSH_NOFLD)
BSPSH_ENTRY(RecR4, RecBody, 4, BSPSH_NOFLD)
BSPSH_ENTRY(RecR8, RecBody, 8, BSPSH_NOFLD)
BSPSH_ENTRY(RecR8F, RecBody, 8, BSPSH_FLD)
BSPSH_ENTRY(RecRC, RecBody, 12, BSPSH_NOFLD)
BSPSH_ENTRY(RecR10, RecBody, 16, BSPSH_NOFLD)
BSPSH_ENTRY(RecR1C, RecBody, 28, BSPSH_NOFLD)
BSPSH_ENTRY(RecR2C, RecBody, 44, BSPSH_NOFLD)
inline const void* ThunkFor(int retn, int fpu) {
    if (fpu) return retn == 8 ? reinterpret_cast<const void*>(&RecR8F) : nullptr;
    switch (retn) {
    case 0: return reinterpret_cast<const void*>(&RecR0);
    case 4: return reinterpret_cast<const void*>(&RecR4);
    case 8: return reinterpret_cast<const void*>(&RecR8);
    case 12: return reinterpret_cast<const void*>(&RecRC);
    case 16: return reinterpret_cast<const void*>(&RecR10);
    case 28: return reinterpret_cast<const void*>(&RecR1C);
    case 44: return reinterpret_cast<const void*>(&RecR2C);
    default: return nullptr;
    }
}

// patch n bytes at `at` (expects `orig` there); returns false and logs when the bytes differ
inline bool Patch(const char* what, u32 at, const uint8_t* orig, const uint8_t* now, int n) {
    uint8_t* p = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(at));
    if (memcmp(p, orig, size_t(n)) != 0) { ultra::Log("%s: bytes at %08X are not the original - not hooked", what, at); return false; }
    DWORD old;
    if (!VirtualProtect(p, size_t(n), PAGE_EXECUTE_READWRITE, &old)) return false;
    memcpy(p, now, size_t(n));
    VirtualProtect(p, size_t(n), old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, size_t(n));
    return true;
}
// call rel32 at `site` -> `thunk`, only if it is "E8 rel32" to `expect` now
inline bool Retarget(const char* what, u32 site, u32 expect, const void* thunk) {
    const uint8_t* c = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(site));
    int32_t rel;
    memcpy(&rel, c + 1, 4);
    if (c[0] != 0xE8 || site + 5 + u32(rel) != expect) {
        ultra::Log("%s: %08X is not call %08X - not hooked", what, site, expect);
        return false;
    }
    uint8_t now[5] = {0xE8};
    const int32_t nrel = int32_t(reinterpret_cast<uintptr_t>(thunk) - (site + 5));
    memcpy(now + 1, &nrel, 4);
    return Patch(what, site, c, now, 5);
}
inline u32 CallTarget(u32 site) {
    int32_t rel;
    memcpy(&rel, reinterpret_cast<const void*>(static_cast<uintptr_t>(site + 1)), 4);
    return site + 5 + u32(rel);
}

// ------------------------------------------------------------------ replay
inline void Abort(Ctx& c, DWORD code, const char* fmt, u32 a, u32 b, u32 x) {
    if (!c.why[0]) snprintf(c.why, sizeof c.why, fmt, a, b, x);
    RaiseException(code, 0, 0, nullptr);
}
// next record; must be `target`. ecxMask / edxMask / argMask (bit i = compare arg i) select what is compared.
inline const Rec& Take(Ctx& c, u32 target, u32 ecx, u32 ecxMask, u32 edx, u32 edxMask, const u32* args, u32 nargs, u32 argMask) {
    if (c.next >= c.nrec) Abort(c, kAbortSeq, "port calls %08X, exe made no more calls (%u/%u)", target, u32(c.next), u32(c.nrec));
    const Rec& r = c.rec[c.next];
    if (r.target != target) Abort(c, kAbortSeq, "call #%u: port %08X, exe %08X", u32(c.next), target, r.target);
    if (((r.ecx ^ ecx) & ecxMask) || ((r.edx ^ edx) & edxMask)) Abort(c, kAbortSeq, "%08X ecx/edx: exe %08X port %08X", target, r.ecx, ecx);
    for (u32 i = 0; i < nargs && i < 12; ++i)
        if (((argMask >> i) & 1u) && r.a[i] != args[i]) Abort(c, kAbortSeq, "%08X arg: exe %08X port %08X", target, r.a[i], args[i]);
    ++c.next;
    for (u32 k = 0; k < r.dn; ++k) {           // the child's memory effect on the copies
        const Delta& d = c.d[r.d0 + k];
        const Region* g = Find(c, d.addr, c.nwatch);
        if (!g) continue;
        uint8_t* p = g->copy + (d.addr - g->lo);
        for (int j = 0; j < 4; ++j)
            if ((d.mask >> (8 * j)) & 0xFF) p[j] = uint8_t(d.val >> (8 * j));
    }
    if (target == 0x414DB0) {                  // foreign dirty flag overlay
        const Region* g = Find(c, r.ecx + 0xC8, c.nreg);
        if (g && g - c.reg >= c.nwatch) g->copy[0] = r.flagPost;
    }
    return r;
}
// before the port: 1-byte overlays for +C8 of objects the exe refreshed outside the copies
inline void AddRefreshOverlays(Ctx& c) {
    for (int i = 0; i < c.nrec; ++i) {
        const Rec& r = c.rec[i];
        if (r.target != 0x414DB0 || Find(c, r.ecx + 0xC8, c.nreg) || c.nreg >= kMaxRegion) continue;
        c.flags[c.nreg] = r.flagPre;
        c.reg[c.nreg] = Region{r.ecx + 0xC8, r.ecx + 0xC9, &c.flags[c.nreg]};
        ++c.nreg;
    }
}
inline float RecSt0F(const Rec& r) {
    float v;
    const uint8_t* p = r.st0;
    __asm {
        mov eax, p
        fld tbyte ptr [eax]
        fstp v
    }
    return v;
}

// ------------------------------------------------------------------ live pure calls (at the thread's x87 CW)
// ECX, EDX, n stack dwords; any cleanup (ESP restored). EAX / ST0 (fstp dword) returned.
__declspec(noinline) u32 CallGuest(u32 target, u32 ecxv, u32 edxv, const u32* args, u32 n) {
    u32 r, saved;
    __asm {
        mov saved, esp
        mov esi, args
        mov edi, n
    next:
        test edi, edi
        jz go
        dec edi
        push dword ptr [esi + edi * 4]
        jmp next
    go:
        mov eax, target
        mov ecx, ecxv
        mov edx, edxv
        call eax
        mov esp, saved
        mov r, eax
    }
    return r;
}
__declspec(noinline) float CallGuestF(u32 target, u32 ecxv, u32 edxv, const u32* args, u32 n) {
    float r;
    u32 saved;
    __asm {
        mov saved, esp
        mov esi, args
        mov edi, n
    next:
        test edi, edi
        jz go
        dec edi
        push dword ptr [esi + edi * 4]
        jmp next
    go:
        mov eax, target
        mov ecx, ecxv
        mov edx, edxv
        call eax
        mov esp, saved
        fstp r
    }
    return r;
}
inline float X87Sin(float x) { float r; __asm { fld x
                                                 fsin
                                                 fstp r } return r; }
inline float X87Cos(float x) { float r; __asm { fld x
                                                 fcos
                                                 fstp r } return r; }
// CRT _CIatan2 0xBF701A: fld y; fld x; call; fstp dword (as at 0x5213AC / 0x857081)
inline float CrtAtan2(float y, float x) {
    float r;
    __asm {
        fld y
        fld x
        mov eax, 0BF701Ah
        call eax
        fstp r
    }
    return r;
}
// asin with clamp 0x42CF10: stdcall(float) -> ST0
inline float ExeAsin(float x) { u32 a; memcpy(&a, &x, 4); return CallGuestF(0x42CF10, 0, 0, &a, 1); }

// ------------------------------------------------------------------ stats + log
struct FnStat {
    const char* name;
    long every;
    volatile long calls, pc24, pc53, other, sampled, cmp, diff, skipped, fault, logged, seq;
    volatile long sk[8];          // skip reasons
};
const char* const kSkipName[8] = {"nested", "x87", "overflow", "vcall", "region", "record", "unreadable", "other"};
enum { SK_NESTED, SK_X87, SK_OVERFLOW, SK_VCALL, SK_REGION, SK_RECORD, SK_UNREAD, SK_OTHER };
inline void Skip(FnStat& s, int why) { _InterlockedIncrement(&s.skipped); _InterlockedIncrement(&s.sk[why & 7]); }
// Every call: precision class; returns 0 = PC24, 2 = PC53, -1 = other CW (exe only); sampled = compare this call.
inline int BeginCall(FnStat& s, bool& sampled) {
    const int pc = bspshadow::PcClass();
    _InterlockedIncrement(&s.calls);
    sampled = false;
    if (pc == 0) _InterlockedIncrement(&s.pc24);
    else if (pc == 2) _InterlockedIncrement(&s.pc53);
    else { _InterlockedIncrement(&s.other); return -1; }
    const long n = _InterlockedIncrement(&s.seq);
    sampled = s.every <= 1 || (n % s.every) == 0;
    if (sampled) _InterlockedIncrement(&s.sampled);
    return pc;
}
inline void LogStat(const char* tag, const FnStat& s) {
    ultra::Log("%s %s: %ld calls, %ld differences, %ld skipped, pc53 %ld, other cw %ld (compared %ld, every %ld, faults %ld; "
               "skipped: nested %ld x87 %ld overflow %ld vcall %ld region %ld record %ld unreadable %ld other %ld)",
               tag, s.name, s.calls, s.diff, s.skipped, s.pc53, s.other, s.cmp, s.every, s.fault, s.sk[0], s.sk[1], s.sk[2], s.sk[3],
               s.sk[4], s.sk[5], s.sk[6], s.sk[7]);
}
inline void Diff(const char* tag, FnStat& s, int pc, const char* in, const char* out) {
    _InterlockedIncrement(&s.diff);
    if (_InterlockedIncrement(&s.logged) <= 10) ultra::Log("%s %s DIFF #%ld %s in=%s out=%s", tag, s.name, s.diff, pc == 2 ? "pc53" : "pc24", in, out);
}
// hex dump n dwords at a (SEH guarded)
inline size_t Hex(char* t, size_t cap, u32 a, int n) {
    size_t u = 0;
    for (int i = 0; i < n && u + 10 < cap; ++i) u += size_t(snprintf(t + u, cap - u, "%s%08X", i ? "," : "", Rd32(a + 4u * u32(i))));
    return u;
}

// compare `n` bytes of the copy of [addr, addr+n) with game memory; appends "addr:exe/cpp" (up to cap)
inline int CmpField(const Ctx& c, u32 addr, u32 n, char* t, size_t cap, size_t& used) {
    const Region* g = Find(c, addr, c.nreg);
    if (!g || addr + n > g->hi) return 0;
    const uint8_t* cp = g->copy + (addr - g->lo);
    uint8_t real[16] = {};
    bool ok = true;
    ++::ultra::t_safeProbe;
    __try { memcpy(real, reinterpret_cast<const void*>(static_cast<uintptr_t>(addr)), n); }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    --::ultra::t_safeProbe;
    if (!ok) return 0;
    if (memcmp(real, cp, n) == 0) return 0;
    u32 e = 0, p = 0;
    memcpy(&e, real, n < 4 ? n : 4);
    memcpy(&p, cp, n < 4 ? n : 4);
    if (used + 32 < cap) used += size_t(snprintf(t + used, cap - used, " %08X:%08X/%08X", addr, e, p));
    return 1;
}

// The port under SEH. 0 = ran, 1 = replay mismatch (difference), 2 = replay cannot answer (skip), 3 = fault.
template <class F>
int RunPort(F& f) {
    DWORD code = 0;
    __try { f(); return 0; }
    __except (code = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER) {
        return code == kAbortSeq ? 1 : code == kAbortSkip ? 2 : 3;
    }
}

}  // namespace
}  // namespace bsprec
