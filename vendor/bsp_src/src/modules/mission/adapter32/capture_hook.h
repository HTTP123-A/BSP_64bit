// capture_hook.h - entry + exit observation of an exe function for load-time capture (claude2 shadow_ai_load_new,
// 09/12/2026). Used by missionload.cpp (B13) and vdclass.cpp (B10). x86 only, header-only; everything has internal
// linkage (anonymous namespace), so each includer has its own hook table and thunks.
//
// Entry: the first `plen` bytes of the function (position independent: checked against `orig`) are replaced by
// "jmp stub"; stub = "push slot; jmp EntryCommon". EntryCommon saves EFLAGS, all GPR, XMM0-7 and the x87 state
// (fnsave), calls OnEntry(slot, regs, stack) and continues in the trampoline (copied prologue + jmp back). The
// callee therefore sees exactly the caller's registers, stack and x87 state.
// Exit (optional, per call: OnEntry returns true): the return address on the stack is swapped with ExitThunk and the
// real one kept in a thread_local frame stack (ESP-matched, stale frames of an exception unwind are dropped).
// ExitThunk saves everything again, calls OnExit(slot, regs) and returns to the real address with the callee's
// EAX/ECX/EDX/EFLAGS/x87 (ST0) unchanged. Never writes game memory (the hook bytes aside).
#pragma once
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "../../../shared/safe_probe.h"   // ultra::t_safeProbe (L 09/12)

namespace caphook {
namespace {   // internal linkage: every includer (one per feature) gets its own hook table

struct Regs {                           // pushad image (EDI lowest) + pushfd + slot/return words
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t eflags;
    uint32_t word;                      // entry: slot number in, trampoline address out; exit: real return address out
    // entry only: [ret][arg0][arg1]... follow
};
struct Save { uint8_t xmm[128]; uint8_t fpu[108]; };   // below Regs on the stack (fnsave image: cw at fpu+0)
uint16_t SavedCw(const Regs* r) {
    const Save* s = reinterpret_cast<const Save*>(reinterpret_cast<const uint8_t*>(r) - sizeof(Save));
    uint16_t cw;
    memcpy(&cw, s->fpu, 2);
    return cw;
}
uint32_t* EntryStack(Regs* r) { return reinterpret_cast<uint32_t*>(r + 1); }   // [0] = return address, [1..] args

using EntryFn = bool (*)(int slot, Regs* r);     // true = call OnExit for this call
using ExitFn = void (*)(int slot, Regs* r);

constexpr int kMaxHooks = 16, kMaxFrames = 64;
struct Hook { uintptr_t at; uint32_t pop; EntryFn entry; ExitFn exit; uint8_t* tramp; bool on; };
struct Frame { uint32_t slotAddr, realRet; int slot; uint32_t user[3]; };
struct TFrames { int n; Frame f[kMaxFrames]; };

Hook* Hooks() { static Hook h[kMaxHooks]; return h; }
volatile long& Lost() { static volatile long n; return n; }          // exits not observed (frame stack full / unmatched)
TFrames& Frames() { thread_local TFrames t; return t; }
// three words an entry callback hands to its own exit callback (e.g. the out pointer in ECX at entry)
struct TUser { uint32_t pending[3]; uint32_t cur[3]; };
TUser& UserTls() { thread_local TUser u; return u; }
void SetUser(uint32_t a, uint32_t b, uint32_t c = 0) { TUser& u = UserTls(); u.pending[0] = a; u.pending[1] = b; u.pending[2] = c; }   // in OnEntry
uint32_t User(int i) { return (i >= 0 && i < 3) ? UserTls().cur[i] : 0; }                                             // read in OnExit

void caphook_ExitThunk();

void __cdecl caphook_EntryC(Regs* r) {
    const int slot = int(r->word);
    Hook& h = Hooks()[slot];
    r->word = uint32_t(uintptr_t(h.tramp));
    uint32_t* st = EntryStack(r);
    TFrames& T = Frames();
    const uint32_t slotAddr = uint32_t(uintptr_t(st));
    while (T.n > 0 && T.f[T.n - 1].slotAddr <= slotAddr) --T.n;   // dead frames (an exception unwound past them)
    bool wantExit = false;
    UserTls().pending[0] = UserTls().pending[1] = UserTls().pending[2] = 0;
    __try { wantExit = h.entry(slot, r); } __except (EXCEPTION_EXECUTE_HANDLER) { wantExit = false; }
    if (!wantExit || !h.exit) return;
    if (T.n >= kMaxFrames) { _InterlockedIncrement(&Lost()); return; }
    T.f[T.n++] = Frame{slotAddr, st[0], slot, {UserTls().pending[0], UserTls().pending[1], UserTls().pending[2]}};
    st[0] = uint32_t(uintptr_t(&caphook_ExitThunk));
}

void __cdecl caphook_ExitC(Regs* r) {
    // r->word is the placeholder pushed by ExitThunk; the function returned with ESP = &placeholder + 4
    const uint32_t espRet = uint32_t(uintptr_t(&r->word)) + 4;
    TFrames& T = Frames();
    int i = T.n - 1;
    for (; i >= 0; --i)
        if (T.f[i].slotAddr + 4 + Hooks()[T.f[i].slot].pop == espRet) break;
    if (i < 0) {                       // cannot happen with correct pop values; keep the process alive: top frame
        _InterlockedIncrement(&Lost());
        i = T.n - 1;
        if (i < 0) { r->word = 0; return; }   // no frame at all: nothing sane to return to (would crash anyway)
    }
    const Frame f = T.f[i];
    T.n = i;
    r->word = f.realRet;
    UserTls().cur[0] = f.user[0];
    UserTls().cur[1] = f.user[1];
    UserTls().cur[2] = f.user[2];
    __try { Hooks()[f.slot].exit(f.slot, r); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

#define CAPHOOK_SAVE                                   \
    __asm pushfd                                       \
    __asm pushad                                       \
    __asm sub esp, 236                                 \
    __asm movups xmmword ptr [esp], xmm0               \
    __asm movups xmmword ptr [esp + 16], xmm1          \
    __asm movups xmmword ptr [esp + 32], xmm2          \
    __asm movups xmmword ptr [esp + 48], xmm3          \
    __asm movups xmmword ptr [esp + 64], xmm4          \
    __asm movups xmmword ptr [esp + 80], xmm5          \
    __asm movups xmmword ptr [esp + 96], xmm6          \
    __asm movups xmmword ptr [esp + 112], xmm7         \
    __asm fnsave [esp + 128]                           \
    __asm lea eax, [esp + 236]                         \
    __asm push eax
#define CAPHOOK_RESTORE                                \
    __asm add esp, 4                                   \
    __asm frstor [esp + 128]                           \
    __asm movups xmm0, xmmword ptr [esp]               \
    __asm movups xmm1, xmmword ptr [esp + 16]          \
    __asm movups xmm2, xmmword ptr [esp + 32]          \
    __asm movups xmm3, xmmword ptr [esp + 48]          \
    __asm movups xmm4, xmmword ptr [esp + 64]          \
    __asm movups xmm5, xmmword ptr [esp + 80]          \
    __asm movups xmm6, xmmword ptr [esp + 96]          \
    __asm movups xmm7, xmmword ptr [esp + 112]         \
    __asm add esp, 236                                 \
    __asm popad                                        \
    __asm popfd

// entry: [esp] = slot (pushed by the per-hook stub), [esp+4] = return address of the hooked function
__declspec(naked) void caphook_EntryCommon() {
    __asm {
        CAPHOOK_SAVE
        call caphook_EntryC
        CAPHOOK_RESTORE
        ret                     // pops the slot word = trampoline address
    }
}
__declspec(naked) void caphook_ExitThunk() {
    __asm {
        push eax                // placeholder for the real return address
        CAPHOOK_SAVE
        call caphook_ExitC
        CAPHOOK_RESTORE
        ret
    }
}

// Install: `orig` = the expected first plen bytes (position independent instructions, plen >= 5), except one
// optional call/jmp rel32 at offset relAt (E8/E9 xx xx xx xx, relAt = -1: none) which is relocated in the trampoline.
bool Install(int slot, uintptr_t at, const uint8_t* orig, uint32_t plen, uint32_t pop, EntryFn entry, ExitFn exit,
                    char* why, size_t whyCap, int relAt = -1) {
    if (slot < 0 || slot >= kMaxHooks || plen < 5 || plen > 16) { _snprintf_s(why, whyCap, _TRUNCATE, "bad hook args"); return false; }
    if (memcmp(reinterpret_cast<const void*>(at), orig, plen) != 0) {
        _snprintf_s(why, whyCap, _TRUNCATE, "bytes at %08X differ (another patch?)", unsigned(at));
        return false;
    }
    uint8_t* mem = static_cast<uint8_t*>(VirtualAlloc(nullptr, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!mem) { _snprintf_s(why, whyCap, _TRUNCATE, "VirtualAlloc failed"); return false; }
    uint8_t* stub = mem;                         // push slot; jmp EntryCommon
    stub[0] = 0x68;
    const uint32_t s = uint32_t(slot);
    memcpy(stub + 1, &s, 4);
    stub[5] = 0xE9;
    const int32_t r1 = int32_t(uintptr_t(&caphook_EntryCommon) - (uintptr_t(stub) + 10));
    memcpy(stub + 6, &r1, 4);
    uint8_t* tramp = mem + 16;                   // prologue copy; jmp at+plen
    memcpy(tramp, orig, plen);
    if (relAt >= 0) {
        if (uint32_t(relAt) + 5 > plen || (orig[relAt] != 0xE8 && orig[relAt] != 0xE9)) { _snprintf_s(why, whyCap, _TRUNCATE, "bad rel32 offset"); return false; }
        int32_t rel;
        memcpy(&rel, orig + relAt + 1, 4);
        const uintptr_t target = at + uint32_t(relAt) + 5 + uintptr_t(intptr_t(rel));
        const int32_t nrel = int32_t(target - (uintptr_t(tramp) + uint32_t(relAt) + 5));
        memcpy(tramp + relAt + 1, &nrel, 4);
    }
    tramp[plen] = 0xE9;
    const int32_t r2 = int32_t((at + plen) - (uintptr_t(tramp) + plen + 5));
    memcpy(tramp + plen + 1, &r2, 4);
    Hook& h = Hooks()[slot];
    h = Hook{at, pop, entry, exit, tramp, true};
    DWORD old;
    if (!VirtualProtect(reinterpret_cast<void*>(at), plen, PAGE_EXECUTE_READWRITE, &old)) { _snprintf_s(why, whyCap, _TRUNCATE, "VirtualProtect failed"); return false; }
    uint8_t patch[16];
    patch[0] = 0xE9;
    const int32_t r3 = int32_t(uintptr_t(stub) - (at + 5));
    memcpy(patch + 1, &r3, 4);
    for (uint32_t i = 5; i < plen; ++i) patch[i] = 0x90;
    memcpy(reinterpret_cast<void*>(at), patch, plen);
    VirtualProtect(reinterpret_cast<void*>(at), plen, old, &old);
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(at), plen);
    return true;
}

// readable range check (no game memory is written; the capture copies through SafeCopy or after this check)
bool Readable(uint32_t a, uint32_t n) {
    if (a < 0x10000 || uint64_t(a) + n > 0x7FFF0000ull) return false;
    uint32_t p = a;
    const uint32_t end = a + n;
    while (p < end) {
        MEMORY_BASIC_INFORMATION mi;
        if (!VirtualQuery(reinterpret_cast<void*>(uintptr_t(p)), &mi, sizeof mi) || mi.State != MEM_COMMIT) return false;
        if (mi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return false;
        if (!(mi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE |
                            PAGE_EXECUTE_WRITECOPY))) return false;
        p = uint32_t(uintptr_t(mi.BaseAddress) + mi.RegionSize);
        if (p == 0) break;
    }
    return true;
}
bool SafeCopy(void* dst, uint32_t src, uint32_t n) {
    if (!src || !n) return n == 0;
    bool ok;
    ++ultra::t_safeProbe;   // L 09/12: an AV here is expected, the DLL's VEH loggers must not call it a crash
    __try { memcpy(dst, reinterpret_cast<const void*>(uintptr_t(src)), n); ok = true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    --ultra::t_safeProbe;
    return ok;
}
uint32_t RU(uint32_t a, bool* ok) { uint32_t v = 0; if (!SafeCopy(&v, a, 4)) *ok = false; return v; }

// name -> name.prev before a new capture file is opened with "wb" (every game start truncates it)
void KeepPrevious(const char* name) {
    char prev[MAX_PATH + 8];
    _snprintf_s(prev, sizeof prev, _TRUNCATE, "%s.prev", name);
    MoveFileExA(name, prev, MOVEFILE_REPLACE_EXISTING);   // fails quietly when there is no earlier file
}

}  // namespace
}  // namespace caphook
