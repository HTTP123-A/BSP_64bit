// replace_hook.h - entry hook with three outcomes for exe functions (claude2 b13_mission_replace, 09/12/2026).
// Derived from MOD\migrate\mission\adapter32\capture_hook.h (same entry / exit thunks, same register rules); adds SKIP.
// x86 only, header-only, internal linkage (each includer has its own table).
//
// Entry: the first `plen` bytes of the function (whole, position independent instructions, checked against `orig`)
// become "jmp stub"; stub = "push slot; jmp EntryCommon". EntryCommon saves EFLAGS, all GPR, XMM0-7, the x87 state
// (fnsave: the callback then runs with a fresh FPU, cw 037F - restore the caller's cw with SetCw before any exe
// call or x87 math), calls the entry callback, restores everything and continues with one of:
//   Act::Exe       the exe function runs (trampoline = copied prologue + jmp back): callee sees the caller's state;
//   Act::ExeExit   same, and the exit callback runs when it returns (return address swapped with ExitThunk, real
//                  one kept in a thread_local frame stack, ESP-matched; frames of an exception unwind are dropped);
//                  the caller then gets the exe function's EAX/ECX/EDX/EFLAGS/x87 unchanged;
//   Act::Skip      the exe function does NOT run: "ret pop" straight back to the caller. EBX ESI EDI EBP ESP, EFLAGS,
//                  XMM, x87 = the caller's; EAX ECX EDX = the caller's too unless the callback set r->eax/ecx/edx.
// Never writes game memory itself (the hook bytes aside).
#pragma once
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace rhook {
namespace {

enum class Act { Exe, ExeExit, Skip };

struct Regs {                           // pushad image (EDI lowest) + pushfd + slot/return words
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t eflags;
    uint32_t word;                      // entry: slot in, continuation out; exit: real return address out
};
struct Save { uint8_t xmm[128]; uint8_t fpu[108]; };   // below Regs on the stack (fnsave image: cw at fpu+0)
uint16_t SavedCw(const Regs* r) {
    const Save* s = reinterpret_cast<const Save*>(reinterpret_cast<const uint8_t*>(r) - sizeof(Save));
    uint16_t cw;
    memcpy(&cw, s->fpu, 2);
    return cw;
}
uint32_t* EntryStack(Regs* r) { return reinterpret_cast<uint32_t*>(r + 1); }   // [0] = return address, [1..] args
void SetCw(uint16_t cw) {                       // x87 cw of the caller, before exe calls from a callback
    __asm fldcw cw
}
uint16_t GetCw() {
    uint16_t cw;
    __asm fnstcw cw
    return cw;
}

using EntryFn = Act (*)(int slot, Regs* r);
using ExitFn = void (*)(int slot, Regs* r);

constexpr int kMaxHooks = 16, kMaxFrames = 64;
struct Hook { uintptr_t at; uint32_t pop; EntryFn entry; ExitFn exit; uint8_t* tramp; uint8_t* skip; bool on; };
struct Frame { uint32_t slotAddr, realRet; int slot; };
struct TFrames { int n; Frame f[kMaxFrames]; };

Hook* Hooks() { static Hook h[kMaxHooks]; return h; }
volatile long& Lost() { static volatile long n; return n; }          // exits not observed (frame stack full / unmatched)
volatile long& Faults() { static volatile long n; return n; }        // entry callbacks that raised (-> Act::Exe)
TFrames& Frames() { thread_local TFrames t; return t; }

void rhook_ExitThunk();

void __cdecl rhook_EntryC(Regs* r) {
    const int slot = int(r->word);
    Hook& h = Hooks()[slot];
    uint32_t* st = EntryStack(r);
    TFrames& T = Frames();
    const uint32_t slotAddr = uint32_t(uintptr_t(st));
    while (T.n > 0 && T.f[T.n - 1].slotAddr <= slotAddr) --T.n;   // dead frames (an exception unwound past them)
    const Regs keep = *r;
    Act a = Act::Exe;
    __try { a = h.entry(slot, r); } __except (EXCEPTION_EXECUTE_HANDLER) { a = Act::Exe; _InterlockedIncrement(&Faults()); }
    if (a != Act::Skip) {               // the exe runs with the caller's registers, whatever the callback did
        const uint32_t w = r->word;
        *r = keep;
        r->word = w;
    }
    if (a == Act::Skip) { r->word = uint32_t(uintptr_t(h.skip)); return; }
    r->word = uint32_t(uintptr_t(h.tramp));
    if (a != Act::ExeExit || !h.exit) return;
    if (T.n >= kMaxFrames) { _InterlockedIncrement(&Lost()); return; }
    T.f[T.n++] = Frame{slotAddr, st[0], slot};
    st[0] = uint32_t(uintptr_t(&rhook_ExitThunk));
}

void __cdecl rhook_ExitC(Regs* r) {
    const uint32_t espRet = uint32_t(uintptr_t(&r->word)) + 4;
    TFrames& T = Frames();
    int i = T.n - 1;
    for (; i >= 0; --i)
        if (T.f[i].slotAddr + 4 + Hooks()[T.f[i].slot].pop == espRet) break;
    if (i < 0) {
        _InterlockedIncrement(&Lost());
        i = T.n - 1;
        if (i < 0) { r->word = 0; return; }
    }
    const Frame f = T.f[i];
    T.n = i;
    r->word = f.realRet;
    const Regs keep = *r;
    __try { Hooks()[f.slot].exit(f.slot, r); } __except (EXCEPTION_EXECUTE_HANDLER) { _InterlockedIncrement(&Faults()); }
    *r = keep;                          // the caller gets the exe function's registers
}

#define RHOOK_SAVE                                     \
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
#define RHOOK_RESTORE                                  \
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
__declspec(naked) void rhook_EntryCommon() {
    __asm {
        RHOOK_SAVE
        call rhook_EntryC
        RHOOK_RESTORE
        ret                     // pops the slot word = trampoline (Exe) or the "ret pop" gadget (Skip)
    }
}
__declspec(naked) void rhook_ExitThunk() {
    __asm {
        push eax                // placeholder for the real return address
        RHOOK_SAVE
        call rhook_ExitC
        RHOOK_RESTORE
        ret
    }
}

// Install: `orig` = the expected first plen bytes (position independent instructions, 5 <= plen <= 16).
// `pop` = bytes of stack arguments the function removes (ret N), used by Skip and by the exit matching.
bool Install(int slot, uintptr_t at, const uint8_t* orig, uint32_t plen, uint32_t pop, EntryFn entry, ExitFn exit,
             char* why, size_t whyCap) {
    if (slot < 0 || slot >= kMaxHooks || plen < 5 || plen > 16 || pop > 0xFFFC) { _snprintf_s(why, whyCap, _TRUNCATE, "bad hook args"); return false; }
    if (IsBadReadPtr(reinterpret_cast<const void*>(at), plen) || memcmp(reinterpret_cast<const void*>(at), orig, plen) != 0) {
        _snprintf_s(why, whyCap, _TRUNCATE, "bytes at %08X differ (another patch / capture hook?)", unsigned(at));
        return false;
    }
    uint8_t* mem = static_cast<uint8_t*>(VirtualAlloc(nullptr, 64, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!mem) { _snprintf_s(why, whyCap, _TRUNCATE, "VirtualAlloc failed"); return false; }
    uint8_t* stub = mem;                         // push slot; jmp EntryCommon
    stub[0] = 0x68;
    const uint32_t s = uint32_t(slot);
    memcpy(stub + 1, &s, 4);
    stub[5] = 0xE9;
    const int32_t r1 = int32_t(uintptr_t(&rhook_EntryCommon) - (uintptr_t(stub) + 10));
    memcpy(stub + 6, &r1, 4);
    uint8_t* skip = mem + 10;                    // ret pop / ret
    if (pop) { skip[0] = 0xC2; skip[1] = uint8_t(pop); skip[2] = uint8_t(pop >> 8); } else skip[0] = 0xC3;
    uint8_t* tramp = mem + 16;                   // prologue copy; jmp at+plen
    memcpy(tramp, orig, plen);
    tramp[plen] = 0xE9;
    const int32_t r2 = int32_t((at + plen) - (uintptr_t(tramp) + plen + 5));
    memcpy(tramp + plen + 1, &r2, 4);
    Hook& h = Hooks()[slot];
    h = Hook{at, pop, entry, exit, tramp, skip, true};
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
// Undo (selftest only; the DLL never unhooks).
void Uninstall(int slot, const uint8_t* orig, uint32_t plen) {
    Hook& h = Hooks()[slot];
    if (!h.on) return;
    DWORD old;
    VirtualProtect(reinterpret_cast<void*>(h.at), plen, PAGE_EXECUTE_READWRITE, &old);
    memcpy(reinterpret_cast<void*>(h.at), orig, plen);
    VirtualProtect(reinterpret_cast<void*>(h.at), plen, old, &old);
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(h.at), plen);
    h.on = false;
}

// memory range state (no access): committed, readable / writable, no guard
bool RangeOk(uint32_t a, uint32_t n, bool write) {
    if (a < 0x10000 || uint64_t(a) + n > 0x7FFF0000ull) return false;
    uint32_t p = a;
    const uint32_t end = a + n;
    while (p < end) {
        MEMORY_BASIC_INFORMATION mi;
        if (!VirtualQuery(reinterpret_cast<void*>(uintptr_t(p)), &mi, sizeof mi) || mi.State != MEM_COMMIT) return false;
        if (mi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return false;
        const DWORD rw = PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
        const DWORD rd = rw | PAGE_READONLY | PAGE_EXECUTE_READ;
        if (!(mi.Protect & (write ? rw : rd))) return false;
        p = uint32_t(uintptr_t(mi.BaseAddress) + mi.RegionSize);
        if (p == 0) break;
    }
    return true;
}

}  // namespace
}  // namespace rhook
