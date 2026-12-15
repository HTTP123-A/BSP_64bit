// dcall.h - direct calls between two converted functions (claude2 direct_calls_1312, 13/12/2026). CHUA THU trong game.
//
// WHY: when converted function X (any module) calls converted function Y through its env (e.call / callx / raw at Y's exe
// address), the call today goes C++ -> exe address -> our 5-byte E9 -> Y's stub -> bridge -> Y's C++ body, paying the whole
// bridge a second time. Harbour battle: ~200,000 of the 222,000 hooked calls per frame come from our own C++ (edges.tsv).
// HOW: one table for ALL modules, {exe VA -> callee body + convention}, filled ONCE after every installer (dcall_install.cpp,
// [direct_calls]) from the per-module source tables, and only for a VA whose entry bytes are REALLY our E9 to that module's
// entry (so a VA that is not hooked, excluded, refused by ret_bad / livein_bad / inner_patch, owned by another module, or
// wrapped by a keep-regs thunk keeps the old way). The caller's env asks dcall_try() before its bridge; 0 = old way.
// Two kinds of callee:
//   DC_LIFT  machine-lifted module (mkgame32: naked stub -> xx32_lh_<va>(Regs*, Out*) -> xx32_run_lift). The direct path calls
//            the SAME xx32_lh_<va> helper with a register block + [return address][arguments] built here, so the callee's
//            entry bookkeeping (PC from fnstcw, counters, private stack, LiftRec / depth, ESP check, fallback) is exactly
//            today's; skipped: the caller's exe-call asm, the E9, the stub's 7 pushes + 16 movups. fallback=1 (no private
//            stack) -> 0 = old way (the body did not run).
//   DC_ENTRY hand port whose hook target is a plain C function in the exe's convention (__fastcall / __thiscall / __stdcall
//            callee-pop, or __cdecl): called as a typed C call (no asm, no xmm saves).
// Same registers in (ecx, edx; a lift also eax ebx esi edi as given by callx), same return channels (EAX, EDX per the
// callee's stub, ST0 as the qword the bridge stores), the caller's x87 control word unchanged (the callee reads it as
// today), popped bytes reported as today (the callee's ret N). Return kind mismatch, fewer arguments than the callee
// pops, too little real stack or private stack -> 0 = old way.
// Switches ([direct_calls], all default 0 / off): enabled=1; modules=<list> callees registered (default all);
// callers=<list> env families that may use it (default all). The caller checks are compiled only with /DDCALL_ENABLE=1
// (bsp_ultra in CMakeLists.txt): module harnesses / tests that include an env header build as before without dcall.cpp.
#pragma once
#include <cstdint>
#include <cstddef>

#ifndef DCALL_ENABLE
#define DCALL_ENABLE 0
#endif

namespace dcall {
using u32 = uint32_t;

// module ids: callee module of a table row, caller env family of a dcall_try. Names = ini names (dcall_install.cpp).
enum Module : int {
    M_RENDER_REST = 0,   // also the caller id of rest_lift / rest_lift2 / rest_lift3 (they share render_rest's rr::Game32Env)
    M_REST_LIFT, M_REST_LIFT2, M_REST_LIFT3, M_EFFECT, M_MODEL_ANIM, M_CAMERA_INPUT, M_PHYSICS_PORT, M_MATH_GEOM,
    M_APP_CORE, M_SCENE_LOD, M_FXCAM64, M_RENDER_CORE, M_WORLD_GEO, M_GAME_WORLD, M_WEAPON, M_UI_MENU, M_VFS_ASSET,
    M_UNIT_ENTITY, M_APP_CORE_LIFT, M_FRONTEND_UI_LIFT, M_LUA_LIFT, M_BOT_AI_LIFT, M_DYN_PHYSICS_LIFT, M_SCENE_DATA,
    M_GUNS, M_MISSION_RULES, M_PLATFORM_CORE, M_AUDIO_PORT, M_NET_LIFT, M_HARD_LIFT,
    M_COUNT
};
static_assert(M_COUNT <= 32, "module masks are 32 bit");

enum : int { RK_VOID = 0, RK_EAX = 1, RK_ST0 = 2 };   // = RET_VOID / RET_EAX / RET_ST0 of every env

// what the caller has at its call site (e.call: eax = target as the old `mov eax, target`; ebx esi edi = 0)
struct Call {
    u32 target, ecx, edx, eax, ebx, esi, edi;
    const u32* args;   // args[0] = [esp] at the call
    int n;             // dwords pushed by the caller
    int kind;          // RK_*
    u32 ret_va;        // return VA the lifted caller wrote into its retslot (0 when the env has none)
    int x;             // 1 = callx (eax ebx esi edi given by the caller), 0 = call
};
struct Res {
    u32 eax, edx;
    double st0;        // ST0 as the bridge stores it (fstp qword), only for RK_ST0
    u32 pop;           // bytes the callee popped (its ret N), = what the bridge measures
};

// ---- source rows (per module, generated; see dcall_install.cpp)
// register block + out block of every mkgame32 stub (Rr32Regs / R232Regs / Fx32Regs ... and their *Out are this layout)
struct LhRegs { u32 eax, ecx, edx, ebx, esi, edi, ebp; };
struct LhOut { double st0; u32 fallback; u32 edx; };
static_assert(sizeof(LhRegs) == 28 && sizeof(LhOut) == 16, "stub register / out blocks");
typedef u32(__cdecl* LhFn)(LhRegs*, LhOut*);

enum : unsigned {
    F_ST0 = 1,        // callee returns in ST0 (lift stub: fld qword [o.st0]; entry: float / double return type)
    F_EAX_KEEP = 2,   // lift stub returns the ENTRY eax (does not load the result)
    F_EDX_OUT = 4,    // lift stub returns edx = o.edx
    F_EDX_KEEP = 8,   // lift stub returns the ENTRY edx (pop edx); neither 4 nor 8 = edx as left by the helper (unknown)
    F_CDECL = 16,     // DC_ENTRY: __cdecl (caller pops); else callee-pop called as __fastcall (ecx, edx, stack)
    F_LIVEIN = 32,    // lift reads eax / ebx / esi / edi / ebp at entry beyond ecx / edx: only callx may go direct
};
struct LiftRow {      // DC_LIFT
    u32 va;
    LhFn lh;           // xx32_lh_<va>
    const void* stub;  // xx32_l_<va> (the HookJmp target): the E9 must point here
    unsigned short nargw, pop;   // run_lift's nargw (dwords copied after the return address), stub's ret N
    unsigned flags;
};
struct EntryRow {     // DC_ENTRY
    u32 va;
    const void* fn;    // the C entry (= the HookJmp target)
    unsigned short nstack, pop;  // stack dwords the entry takes, bytes it pops (cdecl: 0)
    unsigned flags;
};

// ---- the table (dcall_install.cpp)
enum : unsigned char { DC_NONE = 0, DC_LIFT = 1, DC_ENTRY = 2, DC_BODY = 3 };
struct Ent {
    u32 va;
    u32 rel;           // E9 rel32 at va when registered (checked per call: still our hook)
    const void* fn;    // LhFn, the C entry, or (DC_BODY) the BodyRow
    unsigned short nargw, pop;
    unsigned flags;
    unsigned char type, mod, pad0, pad1;
    const void* aux;   // DC_BODY: the module's RunBody<Env, CallRet> (dcall_body.h); DC_LIFT: the stub (build check)
};
static_assert(sizeof(Ent) == 28, "Ent");
}  // namespace dcall

extern "C" {
extern volatile long dcall_on;              // [direct_calls] enabled, set once after the table is built
extern volatile unsigned long dcall_callers;   // bit = caller env family allowed ([direct_calls] callers=)
extern volatile long dcall_hits[dcall::M_COUNT];   // statistics (plain add): direct calls per CALLER family
extern volatile long dcall_use_body;         // 0: dcall_build skips DC_BODY rows ([direct_calls] body=0: DC_LIFT only)
int __cdecl dcall_count_body();                // DC_BODY rows in the table
extern volatile long dcall_refused;          // a registered VA went the old way (kind / args / stack)
// 1 = ran the callee directly, *r = its result. 0 = take the old way (exe address) unchanged.
int __cdecl dcall_try(int caller, const dcall::Call* c, dcall::Res* r);
// installers / tests: add rows (before dcall_build); 0 rows registered when [direct_calls] enabled=0
void __cdecl dcall_add_lift(int mod, const dcall::LiftRow* rows, int n);
void __cdecl dcall_add_entry(int mod, const dcall::EntryRow* rows, int n);
int __cdecl dcall_build(unsigned long module_mask, unsigned long caller_mask);   // returns registered rows; sets dcall_on
void __cdecl dcall_reset();   // tests
int __cdecl dcall_count(int mod);   // rows registered for a callee module (log)
}

// caller side, one line per env: returns true when the callee ran directly.
//   if (dcall_on) { dcall::Res d_; if (dcall::Try(M_xxx, target, ecx, edx, eax, ebx, esi, edi, args, n, kind, ret, x, d_)) ... }
namespace dcall {
inline bool Try(int caller, u32 target, u32 ecx, u32 edx, u32 eax, u32 ebx, u32 esi, u32 edi, const u32* args, int n,
                int kind, u32 ret_va, int x, Res& r) {
    Call c;
    c.target = target; c.ecx = ecx; c.edx = edx; c.eax = eax; c.ebx = ebx; c.esi = esi; c.edi = edi;
    c.args = args; c.n = n; c.kind = kind; c.ret_va = ret_va; c.x = x;
    return dcall_try(caller, &c, &r) != 0;
}
}  // namespace dcall
