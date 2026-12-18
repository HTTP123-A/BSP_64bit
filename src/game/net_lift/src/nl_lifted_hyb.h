#pragma once
// SINH TU DONG boi tools\fxlift.py --hyb, tu bsp_hybrid.exe (theo code cave) - khong sua tay
#include "nl_lift.h"
namespace nl {

// 0xa3f9d0 BSP_XLiveManager_Destroy: 46 lenh exe, ret 0x0
template <int PC, class E> CallRet lh_a3f9d0(E& e, u32 ecx, u32 edx, u32 esp) {
    u32 eax = e.rin(0), ebx = e.rin(1), esi = e.rin(2), edi = e.rin(3), ebp = e.rin(4);
    bool zf = false;
    (void)eax; (void)ebx; (void)ecx; (void)edx; (void)esi; (void)edi; (void)ebp; (void)esp;
    { u32 V = 0xffffffffu; esp -= 4; e.sw32(esp, V); }
    { u32 V = 0xcb4176u; esp -= 4; e.sw32(esp, V); }
    eax = 0u;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    ;
    { u32 V = ecx; esp -= 4; e.sw32(esp, V); }
    { u32 V = esi; esp -= 4; e.sw32(esp, V); }
    esi = ecx;
    { u32 V = edi; esp -= 4; e.sw32(esp, V); }
    e.sw32(esp + 0x8u, esi);
    e.w32(esi, 0xd2413cu);
    ecx = e.r32(esi + 0x3acu);
    e.sw32(esp + 0x14u, 0x1u);
    edi = 0u;
    { u32 A = e.r32(esi + 0x14cu), B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a3fa2a;
    eax = e.r32(esi + 0x14cu);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a3fa2a;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa3fa21u); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa3fa21u, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
    e.w32(esi + 0x14cu, edi);
L_a3fa2a:;
    eax = e.r32(esi + 0x364u);
    { u32 A = eax, B = (u32)(edi); u32 R = (u32)(A - B); zf = R == 0; (void)R; }
    if (zf) goto L_a3fa3d;
    { u32 V = eax; esp -= 4; e.sw32(esp, V); }
    { const u32 A[] = {e.sr32(esp + 0)}; e.retslot(esp - 4, 0xa3fa3au); CallRet r = e.call(0xbf65acu, ecx, A, 1, RET_EAX, edx); e.popchk(0xa3fa3au, 0); eax = r.eax; edx = r.edx; }   // _free
    esp = (u32)(esp + 0x4u);
L_a3fa3d:;
    ecx = esi;
    e.w32(esi + 0x364u, edi);
    e.w32(esi + 0x368u, edi);
    e.w32(esi + 0x36cu, edi);
    e.sw32(esp + 0x14u, 0xffffffffu);
    { e.retslot(esp - 4, 0xa3fa5eu); CallRet r = e.call(0xa3f5d0u, ecx, nullptr, 0, RET_EAX, edx); e.popchk(0xa3fa5eu, 0); eax = r.eax; edx = r.edx; }   // BSP_XLiveManagerBase_Destroy
    ecx = e.sr32(esp + 0xcu);
    edi = e.sr32(esp); esp += 4;
    esi = e.sr32(esp); esp += 4;
    ;
    esp = (u32)(esp + 0x10u);
    e.ret_esp(esp + 4u); return CallRet{eax, 0.0, edx};
}

}  // namespace nl
