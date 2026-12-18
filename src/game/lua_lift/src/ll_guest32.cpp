// ll_guest32.cpp - y_lua_lift_unlock (claude3, 12/12/2026). Entry / exit of the lifted functions with an EH frame, see ll_guest32.h. CHUA THU in game.
#if defined(_M_IX86)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <cstring>
#include "ll_guest32.h"
using namespace lua_lift;

extern "C" {
extern void* ll32_orig[];
extern volatile long ll32_calls[], ll32_pc53[], ll32_esp_bad[], ll32_fallback[], ll32_left[], ll32_break_on_fail;
extern void(__cdecl* ll32_fail_hook)(int site, u32 va, u32 got, u32 want);
volatile long ll32_guest_max = 0;      // deepest use of a private stack in bytes (log)
#if defined(LL32_TEST)
__declspec(thread) Ll32Dbg ll32_dbg = {};
#endif
}

namespace lua_lift {
const u32 kHost = 512u * 1024u;        // private stack per thread: host frames only (no guest data)
const u32 kGuard = 64u * 1024u;        // reserved, never committed, on both sides
const u32 kRoom = 48u * 1024u;         // least free space for one more host frame

// registers as pushed by ll32_guest_enter; right above: stub return address, Ll32GuestSite*, [entry ESP] = the exe's return address
struct GSave { u8 xmm[128]; u32 eax, ecx, edx, ebx, esi, edi, ebp, stub_ret; const Ll32GuestSite* s; u32 ret; };
static_assert(offsetof(GSave, eax) == 128 && offsetof(GSave, stub_ret) == 156 && offsetof(GSave, ret) == 164, "GSave");

struct HFrame {                        // on the private stack, above the host frames of this call
    u8 xmm[128];                       // +0   XMM0-7 at entry
    u32 eax, edx;                      // +80  result
    u32 ebx, esi, edi, ebp;            // +88  at entry
    u32 stub_ret;                      // +98
    u32 entry;                         // +9C  real ESP at entry (-> return address)
    double st0;                        // +A0
    u32 has_st0;                       // +A8
    u32 hesp;                          // +AC  host ESP for ll32_guest_body
    HFrame* prev;                      // +B0
    u32 top;                           // +B4  GTls::hesp before this frame
    u32 sbase;                         // +B8  NT_TIB StackBase at entry
    u32 eax_in, ecx_in, edx_in;
    int pc53;
    const Ll32GuestSite* s;
    GTls* tls;
};
static_assert(offsetof(HFrame, eax) == 0x80 && offsetof(HFrame, ebx) == 0x88 && offsetof(HFrame, stub_ret) == 0x98, "HFrame");
static_assert(offsetof(HFrame, entry) == 0x9C && offsetof(HFrame, st0) == 0xA0 && offsetof(HFrame, has_st0) == 0xA8, "HFrame");
static_assert(offsetof(HFrame, hesp) == 0xAC, "HFrame");

static_assert(offsetof(GTls, hesp) == 0 && offsetof(GTls, top) == 8, "GTls");
static __declspec(thread) GTls t_g = {};

static void Fail(const Ll32GuestSite* s, u32 got, u32 want) {
    _InterlockedIncrement(&ll32_esp_bad[s->site]);
    if (ll32_fail_hook) ll32_fail_hook(s->site, s->va, got, want);
    if (ll32_break_on_fail) __debugbreak();
}
static bool Alloc(GTls* t) {
    u8* r = (u8*)VirtualAlloc(nullptr, kHost + 2u * kGuard, MEM_RESERVE, PAGE_NOACCESS);
    if (!r || !VirtualAlloc(r + kGuard, kHost, MEM_COMMIT, PAGE_READWRITE)) return false;
    t->base = r + kGuard;
    t->hesp = (u32)(uintptr_t)(t->base + kHost) - 64u;
    t->top = nullptr;
    return true;
}
// Records whose entry ESP is at or below the new entry are frames a Lua error / throw left behind (a live outer frame always has a higher ESP than everything it calls).
static void DropDead(GTls* t, u32 entry) {
    const u32 sb = (u32)__readfsdword(4), lo = (u32)__readfsdword(0xE0C);
    if (!(entry >= lo && entry < sb)) return;
    while (t->top && t->top->sbase == sb && t->top->entry <= entry) {
        _InterlockedIncrement(&ll32_left[t->top->s->site]);
        t->hesp = t->top->top;
        t->top = t->top->prev;
    }
}
}  // namespace lua_lift

extern "C" {
// On the real stack, below the entry ESP (= inside the area the guest frame will use: nothing here is needed after the switch). Returns null: run the exe's original instead.
HFrame* __cdecl ll32_guest_prep(GSave* g) {
    const Ll32GuestSite* const s = g->s;
    GTls* const t = &t_g;
    const u32 entry = (u32)(uintptr_t)&g->ret;
    const unsigned pcb = pc_bits_now();
    _InterlockedIncrement(&ll32_calls[s->site]);
    if (pcb & 2u) _InterlockedIncrement(&ll32_pc53[s->site]);
    if (t->base) DropDead(t, entry);
    if ((!t->base && !Alloc(t)) || t->hesp < (u32)(uintptr_t)t->base + kRoom) {
        _InterlockedIncrement(&ll32_fallback[s->site]);
        if (ll32_orig[s->site]) return nullptr;
        Fail(s, 0, 0);
        __ud2();
    }
    // the guest frame is written from the private stack: commit it page by page while this is still an ordinary downward probe
    for (u32 a = entry & ~0xFFFu, e = entry - s->frame - 0x1000u; a > e; a -= 0x1000u) (void)*(volatile u8*)(uintptr_t)a;
    HFrame* const f = (HFrame*)(uintptr_t)((t->hesp - (u32)sizeof(HFrame)) & ~15u);
    std::memcpy(f->xmm, g->xmm, 128);
    f->ebx = g->ebx; f->esi = g->esi; f->edi = g->edi; f->ebp = g->ebp;
    f->eax_in = g->eax; f->ecx_in = g->ecx; f->edx_in = g->edx;
    f->stub_ret = g->stub_ret;
    f->entry = entry;
    f->has_st0 = s->st0;
    f->st0 = 0.0;
    f->pc53 = (pcb & 2u) ? 1 : 0;
    f->s = s;
    f->tls = t;
    f->sbase = (u32)__readfsdword(4);
    f->prev = t->top;
    f->top = t->hesp;
    f->hesp = (u32)(uintptr_t)f - 32u;
    t->top = f;
    t->hesp = f->hesp;
    const long used = (long)((u32)(uintptr_t)(t->base + kHost) - f->hesp);
    if (used > ll32_guest_max) ll32_guest_max = used;
#if defined(LL32_TEST)
    ll32_dbg.glo = entry - s->frame - 256u; ll32_dbg.ghi = entry + 4u + s->pop; ll32_dbg.delta = 0;
#endif
    return f;
}
// On the private stack.
void __cdecl ll32_guest_body(HFrame* f) {
    const Ll32GuestSite* const s = f->s;
    Guest32Env e;
    e.rin_[0] = f->eax_in; e.rin_[1] = f->ebx; e.rin_[2] = f->esi; e.rin_[3] = f->edi; e.rin_[4] = f->ebp;
    e.esp_out = 0;
    e.tls = f->tls;
    e.self = f;
    const CallRet r = (f->pc53 ? s->f53 : s->f24)(e, f->ecx_in, f->edx_in, f->entry);
    f->eax = r.eax;
    f->edx = r.edx;
    f->st0 = r.st0;
    GTls* const t = f->tls;
    t->top = f->prev;
    t->hesp = f->top;
    const u32 want = f->entry + 4u + s->pop;
    if (e.esp_out != want) Fail(s, e.esp_out, want);
}
__declspec(naked) void ll32_guest_enter(void) {
    __asm {
        push ebp
        push edi
        push esi
        push ebx
        push edx
        push ecx
        push eax
        sub esp, 128
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        mov eax, esp
        push eax
        call ll32_guest_prep
        test eax, eax
        jz fb
        mov esi, eax
        mov esp, [eax + 0xAC]          // private stack
        push eax
        call ll32_guest_body
        cmp dword ptr [esi + 0xA8], 0
        je nost
        fld qword ptr [esi + 0xA0]
    nost:
        movups xmm0, xmmword ptr [esi]
        movups xmm1, xmmword ptr [esi + 16]
        movups xmm2, xmmword ptr [esi + 32]
        movups xmm3, xmmword ptr [esi + 48]
        movups xmm4, xmmword ptr [esi + 64]
        movups xmm5, xmmword ptr [esi + 80]
        movups xmm6, xmmword ptr [esi + 96]
        movups xmm7, xmmword ptr [esi + 112]
        mov ecx, [esi + 0x9C]          // entry ESP
        mov eax, [esi + 0x98]
        mov [ecx - 4], eax             // the stub's `ret N`, in the dead frame just below the return address
        lea esp, [ecx - 4]
        mov eax, [esi + 0x80]
        mov edx, [esi + 0x84]
        mov ebx, [esi + 0x88]
        mov edi, [esi + 0x90]
        mov ebp, [esi + 0x94]
        mov esi, [esi + 0x8C]
        ret
    fb:                                // private stack exhausted: the exe's own code
        add esp, 4
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        mov eax, [esp + 160]           // Ll32GuestSite*
        mov eax, [eax]                 // site
        mov eax, dword ptr [ll32_orig + eax * 4]
        mov [esp + 160], eax           // -> jump target, right below the return address
        add esp, 128
        pop eax
        pop ecx
        pop edx
        pop ebx
        pop esi
        pop edi
        pop ebp
        add esp, 4                     // stub return address
        ret                            // -> original, esp = entry ESP
    }
}
}  // extern "C"
#endif
