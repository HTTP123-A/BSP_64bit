#pragma once
// SINH TU DONG boi tools\fxlift.py --hyb, tu bsp_hybrid.exe (theo code cave) - khong sua tay
#include "ll_lift.h"
namespace lua_lift {

// 0xb66c00 BSP_LuaStateOwner_ConstructBorrowed: 30 lenh exe, ret 0x4
template <int PC, class E> CallRet lh_b66c00(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool sf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    goto L_122f751;
L_b66c05:;
    e.w8(esi, (u8)edx);
    e.w32(esi + 0x4u, edx);
    e.w32(esi + 0xcu, edx);
    e.w32(esi + 0x10u, edx);
    ecx = 0x31u;
    eax = esi + 0x28u;
L_b66c18:;
    e.w32(eax, edx);
    eax = (u32)(eax + 0x18u);
    { u32 A = ecx, B = (u32)(0x1u); u32 R = (u32)(A - B); sf = ((R >> 31) & 1) != 0; ecx = R; (void)R; }
    if (!sf) { e.tick(); goto L_b66c18; }
    ecx = e.sr32(esp + 0x8u);
    e.w32(esi + 0x4c4u, edx);
    e.w8(esi, (u8)edx);
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    edx = 0xb69e00u;
    e.w32(esi + 0x4u, ecx);
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb66c3cu); CallRet r = e.call(0xa67b20u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    ecx = e.r32(esi + 0x4u);
    { u32 V = 0xd62c04u; esp -= 4; e.sw32(esp, V); }
    edx = 0xffffd8eeu;
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb66c4eu); CallRet r = e.call(0xa67e40u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    eax = esi;
    esi = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
L_122f751:;
    { e.retslot(esp - 4, 0x122f756u); CallRet r = e.call(0x122f4beu, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; }   // 
    edx = 0u;
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    e.tick(); goto L_b66c05;
}

// 0xb66fa0 BSP_LuaObject_CopyConstruct: 50 lenh exe, ret 0x4
template <int PC, class E> CallRet lh_b66fa0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    eax = ecx;
    ecx = e.sr32(esp + 0x4u);
    edx = e.r32(ecx);
    e.w32(eax, edx);
    edx = e.r32(ecx + 0x4u);
    e.w32(eax + 0x4u, edx);
    edx = e.r32(ecx + 0x8u);
    e.w32(eax + 0x8u, edx);
    edx = e.r32(ecx + 0xcu);
    e.w32(eax + 0xcu, edx);
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(ecx + 0x10u));
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    edx = e.r32(eax);
    e.w8(eax + 0x10u, (u8)ecx);
    if (zf) goto L_b66ff2;
    ecx = e.r32(edx + 0xcu);
    ecx = (u32)(ecx + e.r32(eax + 0x8u));
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb66fd6u); CallRet r = e.callx(0x122f5e7u, ecx, A, 3, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 12; }   // 
L_b66ff2:;
    e.ret_esp(esp + 8u); return CallRet{eax, 0.0, edx};
}

// 0xb67190 BSP_LuaObject_IterateNext: 134 lenh exe, ret 0x8
template <int PC, class E> CallRet lh_b67190(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebp; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edi = e.sr32(esp + 0x18u);
    { u32 A = e.r32(edi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    ebp = ecx;
    if (zf) goto L_b671b5;
    eax = e.r32(edi + 0x8u);
    ecx = e.r32(edi);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb671aeu); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    e.w32(edi + 0x4u, 0x0u);
L_b671b5:;
    ecx = e.r32(ebp);
    esi = e.sr32(esp + 0x14u);
    ecx = e.r32(ecx + 0x4u);
    ebx = e.r32(esi + 0x8u);
    { e.retslot(esp - 4, 0xb671c7u); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    { u32 A = ebx, B = (u32)(eax); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (!zf) goto L_b671d6;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b671fe;
    { u32 V = 0x0u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    goto L_b671ef;
L_b671d6:;
    eax = e.r32(ebp);
    ecx = e.r32(eax + 0x4u);
    edx = ebx;
    { e.retslot(esp - 4, 0xb671e3u); CallRet r = e.call(0xa67570u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x0u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_b671fe;
    ecx = e.r32(esi + 0x8u);
    { u32 V = 0x1u; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
L_b671ef:;
    ecx = e.r32(esi);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb671f7u); CallRet r = e.call(0xb66de0u, ecx, A, 3, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 12; }   // BSP_LuaStateOwner_ReleaseTrackedObject
    e.w32(esi + 0x4u, 0x0u);
L_b671fe:;
    edx = e.r32(ebp);
    ecx = e.r32(edx + 0x4u);
    edx = e.r32(ebp + 0x8u);
    { e.retslot(esp - 4, 0xb6720cu); CallRet r = e.call(0xa683a0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_next
    { u32 A = eax, B = (u32)(eax); u32 R = (u32)(A & B); zf = R == 0; (void)R; }
    if (zf) goto L_b672a5;
    eax = e.r32(ebp);
    ecx = e.r32(eax + 0x4u);
    { e.retslot(esp - 4, 0xb6721fu); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    ecx = e.r32(ebp);
    eax = (u32)(eax - 0x1u);
    edx = ecx;
    e.w32(esi, ecx);
    ebx = 0x2u;
    e.w32(esi + 0x4u, ebx);
    e.w32(esi + 0x8u, eax);
    e.w8(esi + 0x10u, 0x1u);
    ecx = e.r32(edx + 0xcu);
    ecx = (u32)(ecx + eax);
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb67245u); CallRet r = e.callx(0x122f5e7u, ecx, A, 3, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 12; }   // 
    esi = 0x1u;
    eax = e.r32(ebp);
    ecx = e.r32(eax + 0x4u);
    { e.retslot(esp - 4, 0xb6726eu); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    ecx = e.r32(ebp);
    edx = ecx;
    e.w32(edi, ecx);
    e.w32(edi + 0x4u, ebx);
    e.w32(edi + 0x8u, eax);
    e.w8(edi + 0x10u, 0x1u);
    ecx = e.r32(edx + 0xcu);
    ecx = (u32)(ecx + eax);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb6728cu); CallRet r = e.callx(0x122f5e7u, ecx, A, 3, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 12; }   // 
L_b672a5:;
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebp = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb67720 BSP_LuaObject_GetByIndex: 84 lenh exe, ret 0x8
template <int PC, class E> CallRet lh_b67720(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    double s0 = 0.0;
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = ebx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    ebx = 0u;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x2u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    e.sw32(esp + 0x8u, ebx);
    if (!zf) goto L_b677b7;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    edx = ebx + 0x1u;
    { e.retslot(esp - 4, 0xb67743u); CallRet r = e.call(0xa672f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_checkstack
    s0 = (double)(i32)e.sr32(esp + 0x18u);
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    esp = (u32)(esp - 0x8u);
    e.sw64f(esp, s0);
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4)}; e.retslot(esp - 4, 0xb67757u); CallRet r = e.call(0xa679d0u, ecx, A, 2, RET_EAX, edx); edx = r.edx; eax = r.eax; esp += 8; }   // 
    eax = e.r32(esi);
    edx = e.r32(esi + 0x8u);
    ecx = e.r32(eax + 0x4u);
    { e.retslot(esp - 4, 0xb67764u); CallRet r = e.call(0xa67c20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0xb6776eu); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    edx = e.r32(esi);
    edi = eax;
    eax = e.sr32(esp + 0x14u);
    e.w32(eax + 0x8u, edi);
    e.w32(eax, edx);
    e.w32(eax + 0x4u, 0x2u);
    e.w32(eax + 0xcu, ebx);
    e.w8(eax + 0x10u, 0x1u);
    ecx = e.r32(edx + 0xcu);
    ecx = (u32)(ecx + edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb67796u); CallRet r = e.callx(0x122f5e7u, ecx, A, 3, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 12; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
L_b677b7:;
    ecx = e.r32(esi + 0x8u);
    edx = e.r32(esi);
    eax = e.sr32(esp + 0x10u);
    ecx = (u32)(ecx + e.sr32(esp + 0x14u));
    esi = e.sr32(esp); esp += 4;
    e.w32(eax + 0xcu, ebx);
    e.w8(eax + 0x10u, (u8)ebx);
    e.w32(eax, edx);
    e.w32(eax + 0x4u, 0x2u);
    e.w32(eax + 0x8u, ecx);
    ebx = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

// 0xb67800 BSP_LuaObject_GetByName: 91 lenh exe, ret 0x8
template <int PC, class E> CallRet lh_b67800(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 A = e.r32(esi + 0x4u), B = (u32)(0x3u); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, 0x0u);
    edx = 0x1u;
    if (zf) goto L_b6784b;
    { e.retslot(esp - 4, 0xb67822u); CallRet r = e.call(0xa672f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_checkstack
    edx = e.sr32(esp + 0x14u);
    eax = edx;
    edi = eax + 0x1u;
    goto L_b67830;
L_b67830:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b67830; }
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    eax = (u32)(eax - edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb67846u); CallRet r = e.call(0xa67a10u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = e.r32(esi + 0x8u);
    goto L_b6787b;
L_b6784b:;
    { e.retslot(esp - 4, 0xb67850u); CallRet r = e.call(0xa672f0u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // lua_checkstack
    edx = e.sr32(esp + 0x14u);
    eax = edx;
    edi = eax + 0x1u;
L_b67860:;
    ecx = (ecx & 0xFFFFFF00u) | (u8)(e.r8(eax));
    eax = (u32)(eax + 0x1u);
    { u8 A = (u8)ecx, B = (u8)((u8)ecx); u8 R = (u8)(A & B); zf = R == 0; (void)R; }
    if (!zf) { e.tick(); goto L_b67860; }
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    eax = (u32)(eax - edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xb67876u); CallRet r = e.call(0xa67a10u, ecx, A, 1, RET_EAX, edx); eax = r.eax; edx = r.edx; esp += 4; }   // 
    edx = 0xffffd8eeu;
L_b6787b:;
    eax = e.r32(esi);
    ecx = e.r32(eax + 0x4u);
    { e.retslot(esp - 4, 0xb67885u); CallRet r = e.call(0xa67c20u, ecx, nullptr, 0, RET_EAX, edx); eax = r.eax; edx = r.edx; }   // 
    ecx = e.r32(esi);
    ecx = e.r32(ecx + 0x4u);
    { e.retslot(esp - 4, 0xb6788fu); CallRet r = e.call(0xa673d0u, ecx, nullptr, 0, RET_EAX, edx); edx = r.edx; eax = r.eax; }   // 
    edx = e.r32(esi);
    edi = eax;
    eax = e.sr32(esp + 0x10u);
    e.w32(eax, edx);
    e.w32(eax + 0x4u, 0x2u);
    e.w32(eax + 0x8u, edi);
    e.w32(eax + 0xcu, 0x0u);
    e.w8(eax + 0x10u, 0x1u);
    ecx = e.r32(edx + 0xcu);
    ecx = (u32)(ecx + edi);
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = edx; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0), e.sr32(esp + 4), e.sr32(esp + 8)}; e.retslot(esp - 4, 0xb678bbu); CallRet r = e.callx(0x122f5e7u, ecx, A, 3, RET_EAX, edx, eax, ebx, esi, edi); eax = r.eax; edx = r.edx; esp += 12; }   // 
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ecx = e.sr32(esp); esp += 4;
    e.ret_esp(esp + 12u); return CallRet{eax, 0.0, edx};
}

}  // namespace lua_lift
