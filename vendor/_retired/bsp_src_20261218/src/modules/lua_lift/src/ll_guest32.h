// ll_guest32.h - y_lua_lift_unlock (claude3, 12/12/2026). CHUA THU in game.
// Runtime for the lifted functions that own an EH frame (164 of 251 sites): the GUEST frame is the exe's frame.
//   * The lifted body gets esp = the real ESP at entry, so its frame lies on the thread's stack at the exe's addresses: arguments, by-value objects, locals, the EH registration record
//     [next, __ehhandler$f, state] and the saved ESP are where the exe function would have them. fs:[0] is written for real (e.fs_w32).
//   * The host C++ (the lifted body itself) runs on a private per-thread stack; every callee is called with ESP = the guest esp, the arguments are already there. Nothing is copied.
//   * A Lua error (longjmp -> RtlUnwind), a C++ throw or a structured exception leaving a callee therefore finds an ordinary exe frame: __CxxFrameHandler3 of the exe walks the function's
//     own UnwindMap from the live state and runs the exe's funclets (destructors, catch blocks, lock releases) with ebp = record + 0xC. One mechanism for all sites, no table of ours.
//     The host frame of the lifted body has nothing to clean; its private stack is taken back by DropDead at the next entry (same rule as LiftRec in ll_game32.cpp: a record whose real ESP is
//     at or below the new entry's ESP is dead).
//   * A catch block that ends in a normal return executes the exe's own epilogue and `ret N`: the frame is the exe's, so this needs no landing pad.
//   * No fault may be raised by the host body itself while an exe frame further out wants to catch it: RtlUnwind would see ESP outside the TEB stack (STATUS_BAD_STACK). The exe's C++ frames are
//     /EHs (they never catch an access violation), so this only turns one kind of process death into another.
#pragma once
#if defined(_M_IX86)
#include <intrin.h>
#include "ll_lift.h"

namespace lua_lift {

struct GTls {            // per thread
    u32 hesp;            // +0 first free byte (top) of the private stack for the next frame
    u8* base;            // +4 lowest usable byte
    struct HFrame* top;  // +8 innermost frame record (may be dead)
};
#if defined(LL32_TEST)
#define LL_DBG_RA(v) (ll32_dbg.ra = (v))
#else
#define LL_DBG_RA(v) ((void)0)
#endif

struct Guest32Env : Game32Env {
    GTls* tls = nullptr;
    struct HFrame* self = nullptr;
    u32 csp = 0;         // guest slot of the return address of the call being made (set by retslot)

    void retslot(u32 a, u32 ret) {
        csp = a;
        (void)ret;
        LL_DBG_RA(ret);
    }
    u32 fs_r32(u32 off) { _ReadWriteBarrier(); const u32 v = __readfsdword(off); _ReadWriteBarrier(); return v; }
#pragma warning(push)
#pragma warning(disable : 4733)   // fs:[0]: the exe's own registration record and handler
    void fs_w32(u32 off, u32 v) { _ReadWriteBarrier(); __writefsdword(off, v); _ReadWriteBarrier(); }
#pragma warning(pop)
    CallRet trap(u32 a) { esp_out = a; __ud2(); return CallRet{0, 0.0}; }

    // The callee runs on the real stack: ESP = csp + 4, `call` stores the return address at csp. args / n are not used: they were read from csp + 4... .
    CallRet callx(u32 target, u32 ecx_, const u32*, int, int kind, u32 edx_, u32 eax_in, u32 ebx_in, u32 esi_in, u32 edi_in) {
        struct { u32 eax, ebx, esi, edi, ecx, edx, tgt, gsp; } R = {eax_in, ebx_in, esi_in, edi_in, ecx_, edx_, target, csp + 4u};
        u8 xs[128];
        GTls* const h = tls;
        struct HFrame* const me = self;
        u32 saved = 0, eax_ = 0, edxr_ = 0;
        double st0v = 0.0;
        __asm {
            lea eax, xs
            movups xmmword ptr [eax], xmm0
            movups xmmword ptr [eax + 16], xmm1
            movups xmmword ptr [eax + 32], xmm2
            movups xmmword ptr [eax + 48], xmm3
            movups xmmword ptr [eax + 64], xmm4
            movups xmmword ptr [eax + 80], xmm5
            movups xmmword ptr [eax + 96], xmm6
            movups xmmword ptr [eax + 112], xmm7
            push ebx
            push esi
            push edi
            mov saved, esp
            mov ecx, h
            mov [ecx], esp            // private stack top for a lifted function entered from inside the callee
            mov eax, me
            mov [ecx + 8], eax        // this frame runs, so every record below it is dead: their memory may be used again
            lea eax, R
            mov ebx, [eax + 4]
            mov esi, [eax + 8]
            mov edi, [eax + 12]
            mov ecx, [eax + 16]
            mov edx, [eax + 20]
            mov esp, [eax + 28]       // -> the guest frame on the real stack
            mov eax, [eax]
            call R.tgt
            mov esp, saved            // back to the private stack (ebp is preserved by every callee, as Game32Env relies on)
            mov edxr_, edx
            pop edi
            pop esi
            pop ebx
            mov eax_, eax
            cmp kind, 2
            jne nostx
            fstp qword ptr [st0v]
        nostx:
            lea eax, xs
            movups xmm0, xmmword ptr [eax]
            movups xmm1, xmmword ptr [eax + 16]
            movups xmm2, xmmword ptr [eax + 32]
            movups xmm3, xmmword ptr [eax + 48]
            movups xmm4, xmmword ptr [eax + 64]
            movups xmm5, xmmword ptr [eax + 80]
            movups xmm6, xmmword ptr [eax + 96]
            movups xmm7, xmmword ptr [eax + 112]
        }
        return CallRet{eax_, st0v, edxr_};
    }
    CallRet call(u32 target, u32 ecx_, const u32* args, int n, int kind, u32 edx_ = 0) {
        return callx(target, ecx_, args, n, kind, edx_, 0u, 0u, 0u, 0u);
    }
    // fused LuaObject pair: copy constructor into the outgoing block, then the consumer. Here the block already is the outgoing argument area: two ordinary calls at the exe's addresses.
    CallRet call_inplace(u32, u32 block, u32 ctor_ret, u32 target_ret, u32 target, u32 tecx, u32 dx_value) {
        retslot(block - 8u, ctor_ret);
        call(0xb66fa0u, block, nullptr, 1, RET_EAX, 0u);
        retslot(block - 4u, target_ret);
        return call(target, tecx, nullptr, 5, RET_EAX, dx_value);
    }
};

typedef CallRet (*Ll32GuestFn)(Guest32Env&, u32, u32, u32);
struct Ll32GuestSite { int site; u32 va, pop, frame, st0; Ll32GuestFn f24, f53; };
}  // namespace lua_lift

extern "C" void ll32_guest_enter(void);   // naked; stub: push offset Ll32GuestSite; call ll32_guest_enter; ret N
#endif
