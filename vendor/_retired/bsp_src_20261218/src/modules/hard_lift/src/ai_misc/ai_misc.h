// ai_misc.h - hard_lift group ai_misc (namespace hl::ai_misc). CHUA THU trong game.
// claude3 lift_hard_1211, 11/12/2026. Hand ports of 6 exe functions (see out/ai_misc/NOTES.md).
#pragma once
#include "hl_core.h"
namespace hl {
namespace ai_misc {

// ------------------------------------------------------------------ shared leaf helpers
// NativeString {u32 len, u32 ptr}: "zero, Resize(len, 1), memcpy(ptr, lit, len + 1) if ptr" (inlined in the exe).
template <class E>
inline void str_lit(E& e, u32 s, u32 len, u32 lit) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    call_v(e, 0x41DD40, s, {len, 1});                 // BSP_NativeString_Resize (thiscall, ret 8)
    const u32 p = e.r32(s + 4);
    if (p) call_i(e, 0xBF7680, 0, {p, lit, e.r32(s) + 1});   // _memcpy (cdecl)
}
// NativeString destructor inline: if ptr, SizedStoragePool::GetSingleton()->ReturnBlock(ptr, len + 1, 1)
template <class E>
inline void str_free(E& e, u32 ptr, u32 len) {
    if (!ptr) return;
    const u32 pool = call_i(e, 0x419CC0, 0, {});      // BSP_SizedStoragePool_GetSingleton
    call_v(e, 0xBD1510, pool, {ptr, len + 1, 1});     // BSP_SizedStoragePool_ReturnBlock (ret 0xc)
}

// ------------------------------------------------------------------ 00A92840
// BSP_InputActions_RetargetMouseBindings_Provisional (thiscall, ret 4). self+4 = array of 0x30-byte groups,
// self+8 = count (re-read every outer step). group+0x10/+0x14 = 0x34-byte actions/count; action+4 == 1 ->
// action+0xC = arg; action+0x18/+0x1C and +0x24/+0x28 = 0x14-byte bindings/count, binding+0 == 1 -> binding+8 = arg.
// All counts signed (jle/jl) and re-read each iteration (writes may alias). No return value (eax = garbage).
template <class E>
void retarget_a92840(E& e, u32 self, u32 arg) {
    u32 p = e.r32(self + 4);
    u32 end = e.r32(self + 8) * 48u + p;
    if (p == end) return;
    do {
        for (i32 i = 0; i < (i32)e.r32(p + 0x14); ++i) {
            const u32 a = e.r32(p + 0x10) + (u32)i * 0x34u;
            if (e.r32(a + 4) == 1) e.w32(a + 0xC, arg);
            for (i32 j = 0; j < (i32)e.r32(a + 0x1C); ++j) {
                const u32 b = e.r32(a + 0x18) + (u32)j * 0x14u;
                if (e.r32(b) == 1) e.w32(b + 8, arg);
            }
            for (i32 j = 0; j < (i32)e.r32(a + 0x28); ++j) {
                const u32 b = e.r32(a + 0x24) + (u32)j * 0x14u;
                if (e.r32(b) == 1) e.w32(b + 8, arg);
            }
        }
        end = e.r32(self + 8) * 48u + e.r32(self + 4);
        p += 0x30;
    } while (p != end);
}

// ------------------------------------------------------------------ 00C40FF0
// DYN_TaskManager_Destroy_00C40FF0 (stdcall 1 arg, ret 4; ECX not read). SetWorkerCount(0) reads the manager in
// ESI (custom live-in) -> callx. [0xCE225C] (CloseHandle-like) is read once and called twice (exe keeps it in EDI).
template <class E>
void tm_destroy_c40ff0(E& e, const Regs& R, u32 tm) {
    const u32 zero = 0;
    const Regs g{0, R.ecx, R.edx, R.ebx, tm, R.edi};
    e.callx(0xC37690, g, &zero, 1, RET_VOID);         // DYN_TaskManager_SetWorkerCount_00C37690 (esi, ret 4)
    const u32 close = e.r32(0xCE225C);
    u32 a = e.r32(tm + 0x354);
    e.call(close, 0, &a, 1, RET_EAX);
    a = e.r32(tm + 0x350);
    e.call(close, 0, &a, 1, RET_EAX);
    call_v(e, 0xBF6989, 0, {e.r32(tm)});              // _free (cdecl)
    a = tm + 0x18;
    e.call(e.r32(0xCE2214), 0, &a, 1, RET_VOID);      // DeleteCriticalSection-like (stdcall)
    const u32 p = e.r32(tm + 0xC);
    if (p) call_v(e, 0xBF6989, 0, {p});
}

// ------------------------------------------------------------------ 00701250
// BSP_DummyTargetVehicle_HitOnTheFly (thiscall, ret 4: the arg is not read). Returns AL = 0 (upper EAX = garbage).
// Lock guard (Enter/Leave via IAT 0xCE2218/0xCE2210, counter +0x18), Lua self:SetBoolean("<11-char lit>", 1),
// point effect from an identity matrix with translation self+0xFC.. (refcounted smart ptr arg by value:
// InterlockedIncrement 0xCE221C before, the callee owns it), result holder released (0xCE2220, vt0 when 0),
// effect+9 = 1, MissionEntity_Kill(2).
template <class E>
u32 hit_701250(E& e, u32 self) {
    const u32 lock = call_i(e, 0x4C1570, self, {});  // BSP_MissionEntityLock_Get
    const u32 cs = e.r32(lock + 4);
    if (cs) {
        e.call(e.r32(0xCE2218), 0, &cs, 1, RET_VOID);
        e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    }
    const u32 mk = e.local_mark();
    const u32 str = e.local(8);
    const u32 lo = e.local(0x14);                     // LuaObject (exe esp+0x24 .. +0x38)
    const u32 out = e.local(4);                       // effect result holder (exe esp+0x10)
    const u32 M = e.local(0x40);                      // matrix (exe esp+0x38)
    str_lit(e, str, 0xB, 0xCFD208);
    const u32 o = call_i(e, 0x927B40, self, {lo});    // BSP_MissionEntity_LuaSelfObject
    call_v(e, 0xB673A0, o, {str, 1});                 // BSP_LuaObject_SetBoolean
    call_v(e, 0xB67700, lo, {});                      // BSP_LuaObject_Destruct
    str_free(e, e.r32(str + 4), e.r32(str));
    if (e.r8(self + 0xC8) == 0) call_v(e, 0x414DB0, self, {});   // BSP_EntityPose_RefreshWorld
    static const u32 ident[12] = {0x3F800000u, 0, 0, 0, 0, 0x3F800000u, 0, 0, 0, 0, 0x3F800000u, 0};
    for (int k = 0; k < 12; ++k) e.w32(M + 4u * k, ident[k]);
    e.w32(M + 0x30, e.r32(self + 0xFC));
    e.w32(M + 0x34, e.r32(self + 0x100));
    e.w32(M + 0x38, e.r32(self + 0x104));
    e.w32(M + 0x3C, 0x3F800000u);
    const u32 edx = e.r32(e.r32(0xE188A8) + 0x19EC);
    const u32 h = e.r32(e.r32(self + 0x538) + 0x140);
    u32 slot = 0;
    if (h) {
        slot = h;
        const u32 a = h + 4;
        e.call(e.r32(0xCE221C), 0, &a, 1, RET_EAX);   // InterlockedIncrement
    }
    const u32 pa[4] = {slot, M, 0, 0};
    const u32 r = e.call(0x868420, out, pa, 4, RET_EAX, edx).eax;   // BSP_PointEffect_CreateFromMatrix (ecx, edx)
    const u32 fx = e.r32(r);
    const u32 q = e.r32(out);
    if (q) {
        const u32 a = q + 4;
        if (e.call(e.r32(0xCE2220), 0, &a, 1, RET_EAX).eax == 0)  // InterlockedDecrement
            e.call(vfn(e, q, 0), q, nullptr, 0, RET_VOID);
    }
    e.w8(fx + 9, 1);
    call_v(e, 0x926D90, self, {2});                   // BSP_MissionEntity_Kill
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        e.call(e.r32(0xCE2210), 0, &cs, 1, RET_VOID);
    }
    e.local_release(mk);
    return 0;
}

// ------------------------------------------------------------------ 00701460
// BSP_DummyTarget_FixedStepTick (thiscall, ret 4, float dt). Globals 0xF8758C/90/94/0xF876A4 are .bss tunables
// (read from memory, not constants). x87: v = [F876A4] - self+0x9C, (v > w) and (-b > a) (unordered = exit).
template <class R, class E>
void tick_701460(E& e, u32 self, u32 dt) {
    if (0.0f > e.rf(self + 0x9C)) {                   // comiss: unordered -> skip
        if (call_i(e, 0x923810, self - 0x3E4, {1}) == 0) e.w32(self + 0x9C, e.r32(0xF876A4));
    }
    const u32 b = e.r32(e.r32(self + 0x80) + 0xC);
    const u32 va[3] = {0, 0 /* 0.0f */, 1};
    e.call(vfn(e, b, 0x24), b, va, 3, RET_VOID);
    const u32 edi = self - 0x370;
    e.w32(edi + 0x10, e.r32(0xF8758C));
    e.w32(edi + 0x14, e.r32(0xF87590));
    e.w32(edi + 0x18, e.r32(0xF87594));
    call_v(e, 0x85DAD0, edi, {});                     // BSP_Matrix_OrthonormalizeFromRowYThenZ
    call_v(e, 0x6E1300, self, {xcopy(dt)});           // BSP_BombProjectile_TickAdvance (fld/fstp)
    if (e.r32(e.r32(0xE188A8) + 0x1FE4) == 2) return;
    const u32 ebp = self - 0x3E4;
    if (call_i(e, 0x923810, ebp, {1}) != 0) return;  // BSP_EntityAncestor
    if (e.r32(self + 0xB8) != 0) return;
    const u32 u = e.r32(self - 0xD0);
    const R v = (R)e.rf(0xF876A4) - (R)e.rf(self + 0x9C);
    const R w = (R)e.rf(u + 0xDC);
    if (!(v > w)) return;                             // fcompi; jbe
    const R a = (R)e.rf(self - 0xC8);
    const R nb = -(R)e.rf(u + 0xD8);
    if (!(nb > a)) return;
    const u32 mk = e.local_mark();
    const u32 bag = e.local(0x114);                   // ScenePropertyBag (exe esp+0x14 .. +0x128)
    call_v(e, 0x8F41A0, bag, {0});                    // BSP_ScenePropertyBag_Construct
    call_v(e, 0x8F3710, bag, {0xCE8EE0, e.r32(self - 0x38C)});   // AddIntProperty
    call_v(e, 0x8F3710, bag, {0xCE5804, e.r32(self - 0x390) == 0 ? 1u : 0u});
    call_v(e, 0x8F3710, bag, {0xCFC840, e.r32(self + 0xA0)});
    call_v(e, 0x8F3710, bag, {0xCF882C, 8});
    call_v(e, 0x8F37E0, bag, {0xCFC85C, xcopy(e.r32(self - 0xCC)), xcopy(e.r32(self - 0xC8)),
                              xcopy(e.r32(self - 0xC4))});           // AddVector3PropertyXYZ
    const u32 fn10 = vfn(e, ebp, 0x10);
    const u32 ebx = e.r32(self - 0xD0);
    const u32 vr = e.call(fn10, ebp, nullptr, 0, RET_EAX).eax;     // vt10 (no args; Create's last 3 args pushed before)
    const u32 veh = call_i(e, 0x701170, e.r32(ebx + 0xE0), {0, vr, 0, edi, bag});   // BSP_DummyTargetVehicle_Create
    const u32 p = call_i(e, 0xBF681B, 0, {0xC});     // operator new (cdecl)
    u32 ref = 0;
    if (p) ref = call_i(e, 0x922E20, p, {bag});       // BSP_ScenePropertyBagRef_Construct
    e.w32(veh + 0xC0, ref);
    call_v(e, 0x700940, self + 0xA4, {veh});          // BSP_ObserverMember_SetTarget_00700940
    call_v(e, 0x8F5410, bag, {});                     // BSP_ScenePropertyBag_DestroyOwnedRecords
    e.local_release(mk);
}

// ------------------------------------------------------------------ 0093C520
// BSP_RepairTask_RepairFailures (thiscall, ret 4, float dt). vector<{int id; NativeString name; float t}> at
// self+0x14 (begin +4, end +8, 16-byte elements). t -= rate * dt; t <= 0 -> vt19C(name, 0), session message 0x9B
// (id) routed, element replaced by the last one, vector resized to size-1 (0x93BA80, value arg by value: its int and
// float words are uninitialised stack in the exe -> 0 here, masked in the harness; resize only shrinks).
template <class R, class E>
void repair_93c520(E& e, u32 self, u32 dt) {
    u32 mult;
    if (e.r8(self + 0x46) == 0) mult = 0;
    else if (e.r32(self + 0x24) == 1) mult = e.r32(call_i(e, 0x424C40, self, {}) + 0x3D0);   // GameSettings
    else mult = 0x3F800000u;
    const u32 g = e.r32(0xF88C30);
    if (g) {
        const u32 unit = e.r32(self);
        u32 t;
        if (e.r8(0xE0C978) != 0 && e.r32(g + 0xAC) != 0)
            t = bf((float)call_d(e, 0x8E6430, g, {3, unit}));          // BSP_GameplayModifiers_ProductForUnit
        else
            t = 0x3F800000u;
        mult = bf(F<R>((R)fb(t) * (R)fb(mult)));
    }
    const u32 vec = self + 0x14;
    u32 idx = 0, off = 0;
    for (;;) {
        u32 b = e.r32(vec + 4);
        if (!b) break;
        if (idx >= (u32)((i32)(e.r32(vec + 8) - b) >> 4)) break;
        if (idx >= (u32)((i32)(e.r32(vec + 8) - b) >> 4)) call_v(e, 0xBF6713, 0, {});   // checked iterator
        const u32 el = e.r32(vec + 4) + off;
        const float nt = F<R>((R)e.rf(el + 0xC) - (R)fb(mult) * (R)fb(dt));
        e.wf(el + 0xC, nt);
        if (0.0f < nt || nt != nt) {                  // fldz; fcompi; jb (unordered too)
            ++idx;
            off += 0x10;
            continue;
        }
        const u32 unit = e.r32(self);
        const u32 va[2] = {el + 4, 0};
        e.call(vfn(e, unit, 0x19C), unit, va, 2, RET_EAX);
        const u32 id = e.r32(el);
        const u32 mk = e.local_mark();
        const u32 msg = e.local(0x2C);
        call_v(e, 0x75B430, msg, {0x9B});              // BSP_SessionMessage_ConstructBase
        e.w16(msg + 0x18, 0);
        e.w8(msg + 0x1A, 0);
        e.w32(msg + 4, 1);
        e.w8(msg + 0x1C, 0);
        e.w32(msg + 0, 0xD03400);
        e.w32(msg + 0x20, id);
        e.w32(msg + 0x24, 0);
        e.w8(msg + 0x28, 0);
        call_v(e, 0x77C2A0, e.r32(self), {msg, 7, 0});    // BSP_Session_RouteMessage (ret 0xc)
        e.w32(msg + 0, 0xCE4974);
        e.local_release(mk);
        const u32 end = e.r32(vec + 8);
        if (e.r32(vec + 4) > end) call_v(e, 0xBF6713, 0, {});
        const u32 last = end - 0x10;
        if (last > e.r32(vec + 8) || last < e.r32(vec + 4)) call_v(e, 0xBF6713, 0, {});
        if (last >= e.r32(vec + 8)) call_v(e, 0xBF6713, 0, {});
        e.w32(el, e.r32(last));
        const u32 src = last + 4, dst = el + 4;
        if (dst != src) {
            call_v(e, 0x41DD40, dst, {e.r32(src), 1});
            if (e.r32(src) != 0) call_i(e, 0xBF7680, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
        }
        e.w32(el + 0xC, xcopy(e.r32(last + 0xC)));
        const u32 b2 = e.r32(vec + 4);
        const u32 cnt = b2 == 0 ? 0u : (u32)((i32)(e.r32(vec + 8) - b2) >> 4);
        const u32 ra[5] = {cnt - 1, 0, 0, 0, 0};
        e.call(0x93BA80, vec, ra, 5, RET_VOID);       // vector resize(n, T) (ret 0x14)
    }
}

// ------------------------------------------------------------------ 00538F80
// BSP_HudFormationScreen_Register (thiscall, ret 0). 30 straight-line "NativeString(lit) -> LoadPage / FindChild ->
// self+dst" blocks (table below, extracted from the asm), then listbox setup, 3D scene + quads, a loop over the
// unit-class list (resource factory, model root, child nodes whose name ends with "<7-char lit>" hidden, two list
// inserts), two more quads and the model quad. Node_GetNameHeader (0xB6D800, `lea eax,[ecx+0x54]; ret`, 2 bytes,
// no side effect) is inlined.
struct HudBlk {
    u8 page;    // 1 = GuiManager_GetOrCreate()->LoadPage(&s, 1, 0), 0 = (self+src)->FindChildByName(&s, 1)
    u8 len;
    u16 src;
    u16 dst;
    u32 lit;
};
static const HudBlk kHudBlk[30] = {
    {1, 13, 0, 0x98, 0xCED9B0},  {1, 14, 0, 0x9C, 0xCED9A0},  {1, 8, 0, 0xA0, 0xCED994},   {1, 20, 0, 0xA4, 0xCED97C},
    {1, 18, 0, 0xA8, 0xCED968},  {0, 25, 0xA8, 0xD4, 0xCED94C}, {0, 25, 0xA8, 0xD8, 0xCED930}, {0, 14, 0xA8, 0xE0, 0xCED920},
    {0, 14, 0xA8, 0xE4, 0xCED910}, {0, 13, 0xA8, 0xE8, 0xCED900}, {0, 24, 0xA8, 0xDC, 0xCED8E4}, {0, 11, 0xA8, 0xEC, 0xCED8D8},
    {0, 19, 0xA8, 0xFC, 0xCED8C4}, {0, 19, 0xA8, 0x100, 0xCED8B0}, {0, 20, 0xA8, 0x104, 0xCED898}, {0, 20, 0xA8, 0x108, 0xCED880},
    {0, 21, 0xA8, 0x10C, 0xCED868}, {0, 17, 0xA8, 0xF0, 0xCED854}, {0, 17, 0xA8, 0xF4, 0xCED840}, {0, 9, 0xA8, 0xF8, 0xCED834},
    {0, 14, 0xA0, 0xB8, 0xCED824}, {0, 11, 0xA0, 0xBC, 0xCED818}, {0, 11, 0xA0, 0xC0, 0xCED80C}, {0, 17, 0xA0, 0xC4, 0xCED7F8},
    {0, 19, 0xA0, 0xC8, 0xCED7E4}, {0, 20, 0xA0, 0xCC, 0xCED7CC}, {0, 17, 0xA0, 0xD0, 0xCED7B8}, {0, 12, 0xA4, 0xB0, 0xCED7A8},
    {0, 14, 0x9C, 0xB4, 0xCED798}, {0, 18, 0x98, 0xAC, 0xCED784},
};

template <class R, class E>
void hud_register_538f80(E& e, u32 self) {
    call_v(e, 0x4F71D0, self, {});                    // BSP_FrontEndScreen_Register
    e.w32(self + 0x164, 0);
    e.w8(self + 0x168, 0);
    e.w8(self + 0x169, 0);
    e.w32(self + 0x170, 0x128);
    e.w32(self + 0x8C, 0);
    e.w32(self + 0x80, 0x3F800000u);
    e.w8(self + 0x95, 0);
    e.w8(self + 0x94, 0);
    const u32 mk = e.local_mark();
    const u32 s = e.local(8);                         // exe esp+0x2c
    const u32 t = e.local(8);                         // exe esp+0x3c
    const u32 tmp = e.local(0x40);                    // exe esp+0x48
    const u32 q = e.local(8);                         // by-value NativeString args of BuildQuad
    const u32 c1 = e.local(4);                        // exe esp+0x1c
    const u32 c2 = e.local(4);                        // exe esp+0x28
    const u32 vec = e.local(12);                      // exe esp+0x3c (end)
    for (int i = 0; i < 30; ++i) {
        const HudBlk& k = kHudBlk[i];
        str_lit(e, s, k.len, k.lit);
        u32 r;
        if (k.page) {
            const u32 mgr = call_i(e, 0x4C12B0, 0, {});              // BSP_GuiManager_GetOrCreate
            r = call_i(e, 0xAA5840, mgr, {s, 1, 0});                 // BSP_GuiManager_LoadPage (ret 0xc)
        } else {
            r = call_i(e, 0xAA7E00, e.r32(self + k.src), {s, 1});    // BSP_GuiWidget_FindChildByName (ret 8)
        }
        e.w32(self + k.dst, r);
        str_free(e, e.r32(s + 4), e.r32(s));
        if (i == 28) {
            const u32 w = e.r32(self + 0xB4);
            const u32 z = 0;
            e.call(vfn(e, w, 0x34), w, &z, 1, RET_VOID);
        }
    }
    {
        u32 lb = e.r32(self + 0xAC);
        call_v(e, 0xA9AC40, lb, {self + 0x78});       // BSP_GuiListbox_SetListener
        lb = e.r32(self + 0xAC);
        call_v(e, 0xA9AC70, lb, {0x5353A0});          // BSP_GuiListbox_SetInputFilter
        lb = e.r32(self + 0xAC);
        const u32 one = 1;
        e.call(vfn(e, lb, 0x60), lb, &one, 1, RET_VOID);
    }
    e.w32(self + 0x1C, 0x40000000u);                  // 2.0f
    e.wf(self + 0x20, F<R>((R)1.0 - (R)0.0));         // fld1; fsub qword [0xD7A258] (= 0.0)
    e.w32(self + 0x2C, 2);                            // EBP = 2 since block 3
    e.w32(self + 0x150, 0);
    e.w32(self + 0x14C, 0);
    const u32 scene = self + 8;
    call_v(e, 0x93CCC0, scene, {});                   // BSP_Simple3dScene_Init
    call_v(e, 0xB6FE10, e.r32(self + 0x10), {6});     // BSP_Camera_SetClearFlags
    const u32 gs = call_i(e, 0x424C40, 0, {});       // BSP_GameSettings_GetSingleton
    const u32 xb = e.r32(gs + 0x434);
    const u32 y = bf(F<R>((R)fb(xb) + (R)fb(xb)));
    e.w32(self + 0x90, xb);
    call_i(e, 0x41E870, q, {0xCED76C});               // BSP_NativeString_Assign (constructs q)
    {
        const u32 a[11] = {0x11, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u,
                           e.r32(q), e.r32(q + 4), 0x453AE000u /* 2990 */, y, y, 5};
        e.w32(self + 0x178, e.call(0x93DE10, scene, a, 11, RET_EAX).eax);   // BSP_MapScene_BuildQuad (ret 0x2c)
    }
    for (u32 it = e.r32(e.r32(e.r32(0xE188A8) + 0x19CC) + 0x34C); it; it = e.r32(it + 4)) {
        const u32 ent = e.r32(it + 8);
        const u32 rm = call_i(e, 0x4C1400, 0, {});   // BSP_ResourceManager_GetSingleton
        const u32 fac = call_i(e, 0xB80D70, rm, {ent + 0x424});      // LoadDefaultFactory
        const u32 a8[2] = {6, 0x3F800000u};
        const u32 m = e.call(vfn(e, fac, 8), fac, a8, 2, RET_EAX).eax;
        const u32 root = e.r32(m + 0xC);
        call_v(e, 0xB6D890, root, {e.r32(self + 0xC)});              // BSP_Node_PropagateRootRegistration
        for (u32 nd = e.r32(root + 0x34); nd; nd = e.r32(nd + 0x3C)) {
            str_lit(e, s, 7, 0xCED764);
            const u32 slen = e.r32(s);
            const u32 h = nd + 0x54;                  // BSP_Node_GetNameHeader (inlined)
            const u32 nlen = e.r32(h);
            bool match = false;
            if (slen <= nlen) {
                const u32 tail = e.r32(h + 4) - slen + nlen;
                e.w32(t, 0);
                e.w32(t + 4, 0);
                u32 n = 0;
                while (e.r8(tail + n) != 0) ++n;
                call_v(e, 0x41DD40, t, {n, 1});
                const u32 tp = e.r32(t + 4);
                const u32 tl = e.r32(t);
                if (tp) call_i(e, 0xBF7680, 0, {tp, tail, tl + 1});
                const u32 sl = e.r32(s);
                if (sl == tl) {
                    u32 c;
                    if (sl == 0) c = tl != 0 ? 0xFFFFFFFFu : 0u;
                    else if (tl == 0) c = tl + 1;
                    else c = call_i(e, 0xBF7FBF, 0, {e.r32(s + 4), tp});   // __stricmp (cdecl)
                    match = c == 0;
                }
                str_free(e, tp, tl);
            }
            str_free(e, e.r32(s + 4), e.r32(s));
            if (match) call_v(e, 0xB6DA70, nd, {0 /* 0.0f */, 0});       // BSP_SceneNode_SetVisibilityFactor
        }
        const u32 a10[2] = {6, 0};
        const u32 rv = e.call(vfn(e, root, 0x10), root, a10, 2, RET_EAX).eax;
        e.w32(c1, rv);
        u32 mp = ent + 0xCC;
        if (e.r8(ent + 0xC8) == 0) {
            const u32 par = e.r32(ent + 0x3C);
            if (par) call_v(e, 0x414DB0, par, {});    // BSP_EntityPose_RefreshWorld
            const u32 par2 = e.r32(ent + 0x3C);
            u32 src;
            if (par2) src = call_i(e, 0x413920, ent + 0x74, {tmp, par2 + 0xCC});   // BSP_Matrix_Multiply4x4
            else src = ent + 0x74;
            for (u32 k = 0; k < 16; ++k) e.w32(ent + 0xCC + 4 * k, xcopy(e.r32(src + 4 * k)));
            e.w8(ent + 0xC8, 1);
            e.w8(ent + 0x10C, 0);
        }
        e.call(vfn(e, root, 0x34), root, &mp, 1, RET_VOID);
        call_v(e, 0x93D2D0, scene, {root, 1});        // BSP_MapScene_SetupOceanMaterials
        call_v(e, 0x93D2D0, scene, {rv, 0});
        const u32 h1 = e.r32(self + 0x198);
        const u32 n1 = call_i(e, 0x535880, self + 0x194, {h1, e.r32(h1 + 4), c1});   // list buy node (stdcall 3)
        call_v(e, 0x537E80, self + 0x194, {1});       // list inc size
        e.w32(h1 + 4, n1);
        e.w32(e.r32(n1 + 4), n1);
        call_v(e, 0xB6E680, rv, {root});              // BSP_Node_SetParent
        const u32 fa = fac + 4;
        if (e.call(e.r32(0xCE2220), 0, &fa, 1, RET_EAX).eax == 0)   // InterlockedDecrement
            e.call(vfn(e, fac, 0), fac, nullptr, 0, RET_VOID);
        e.w32(c2, m);
        const u32 h2 = e.r32(self + 0x1A4);
        const u32 n2 = call_i(e, 0x5357E0, self + 0x1A0, {h2, e.r32(h2 + 4), c2});
        call_v(e, 0x537B80, self + 0x1A0, {1});
        e.w32(h2 + 4, n2);
        e.w32(e.r32(n2 + 4), n2);
    }
    {
        const u32 g48 = xcopy(e.r32(0xE0CF40));       // .data 48000.0f (fld/fst)
        str_lit(e, q, 0x1F, 0xCED744);
        const u32 a[11] = {0, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u,
                           e.r32(q), e.r32(q + 4), 0xC3FA0000u /* -500 */, g48, g48, 0x12C};
        e.call(0x93DE10, scene, a, 11, RET_EAX);
    }
    {
        const u32 g48 = xcopy(e.r32(0xE0CF40));
        str_lit(e, q, 0x18, 0xCED728);
        const u32 a[11] = {1, 0, 0, 0, 0x3E99999Au /* 0.3 */,
                           e.r32(q), e.r32(q + 4), 0x447A0000u /* 1000 */, g48, g48, 2};
        e.call(0x93DE10, scene, a, 11, RET_EAX);
    }
    const R x = (R)e.rf(self + 0x90);
    e.w32(self + 0x138, 0);
    e.wf(self + 0x184, F<R>(x * x));
    const R x2 = (R)e.rf(self + 0x90);
    call_v(e, 0x536310, self, {bf(F<R>(x2 + x2))});  // BSP_HudFormationScreen_BuildQuadModel
    e.w32(self + 0x18C, 0x453AE000u);                 // 2990
    e.w32(self + 0x190, 0x44BB8000u);                 // 1500
    e.w32(self + 0x188, 0x44AF0000u);                 // 1400
    const u32 o = e.r32(self + 0x174);
    e.w32(vec, 0);
    e.w32(vec + 4, 0x44AF0000u);
    e.w32(vec + 8, 0);
    e.call(vfn(e, o, 0x30), o, &vec, 1, RET_VOID);
    e.local_release(mk);
}

}  // namespace ai_misc
}  // namespace hl
