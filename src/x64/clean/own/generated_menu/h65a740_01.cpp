// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h65a740_calls.h"
#include "../auto/plain_support.h"

namespace game::h65a740 {
namespace {
// 65A740
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_65A740(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false, negative = false;
    esp -= 0x20u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    push(c, edi);
    edi = esi + 0x9C;
    ebx = 4;
at65A754:
    ecx = memory<u32>(edi - 0x10);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x20);
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x2B);
    ecx = memory<u32>(edi + 0x30);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x37);
    edi += 4;
    ebx -= 1;
    if (ebx != 0) goto at65A754;
    eax = memory<u32>(esi + 0x314);
    ecx = memory<u32>(esi + eax * 4 + 0xCC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x55);
    if (memory<u32>(esi + 0x2EC) == ebx) goto at65A96F;
    ecx = memory<u32>(esi + 0x2E8);
    edi = memory<u32>(ecx);
    ebx = esi + 0x2E4;
    ebp = 0;
    if (s32(memory<u32>(esi + 0x310)) <= s32(ebp)) goto at65A7D7;
    esp = esp;
at65A7C0:
    if (edi != memory<u32>(ebx + 4)) goto at65A7CA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x8A);  // LIBCRT_unmatched_00bf6713
at65A7CA:
    edi = memory<u32>(edi);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x310))) goto at65A7C0;
at65A7D7:
    if (edi != memory<u32>(ebx + 4)) goto at65A7E1;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0xA1);  // LIBCRT_unmatched_00bf6713
at65A7E1:
    edx = memory<u32>(edi + 8);
    ebp = memory<u32>(esi + 0x314);
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0xB2);  // Hud_PayloadIconFrame
    memory<u32>(esp + ebp * 4 + 0x20) = eax;
    { const u32 left = ebp, right = 0xFFFFFFFFu, result = u32(left + right); ebp = result; negative = s32(result) < 0; }
    memory<u32>(esp + 0x10) = 1;
    memory<u32>(esp + 0x14) = ebp;
    if (negative) goto at65A86D;
    eax = ebp;
    eax += 2;
    memory<u32>(esp + 0x10) = eax;
at65A810:
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(ecx);
    ebp = ebx;
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esp + 0x1C) = edx;
    if (zero) goto at65A823;
    if (ebp == ebx) goto at65A828;
at65A823:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0xE8);  // LIBCRT_unmatched_00bf6713
at65A828:
    if (edi != memory<u32>(esp + 0x1C)) goto at65A831;
    edi = memory<u32>(ebx + 4);
at65A831:
    if (ebp != 0) goto at65A83A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0xFA);  // LIBCRT_unmatched_00bf6713
at65A83A:
    edi = memory<u32>(edi + 4);
    if (edi != memory<u32>(ebp + 4)) goto at65A851;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x107);  // LIBCRT_unmatched_00bf6713
    if (edi != memory<u32>(ebp + 4)) goto at65A851;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x111);  // LIBCRT_unmatched_00bf6713
at65A851:
    eax = memory<u32>(edi + 8);
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x11C);  // Hud_PayloadIconFrame
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(esp + ecx * 4 + 0x20) = eax;
    { const u32 left = ecx, right = 1, result = u32(left - right); ecx = result; negative = s32(result) < 0; }
    memory<u32>(esp + 0x14) = ecx;
    if (!negative) goto at65A810;
at65A86D:
    ecx = memory<u32>(ebx + 4);
    edi = memory<u32>(ecx);
    ebp = 0;
    if (s32(memory<u32>(esi + 0x310)) <= s32(ebp)) goto at65A8A2;
    esp = esp;
at65A880:
    eax = ebx;
    if (eax != 0) goto at65A88B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x14B);  // LIBCRT_unmatched_00bf6713
at65A88B:
    if (edi != memory<u32>(ebx + 4)) goto at65A895;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x155);  // LIBCRT_unmatched_00bf6713
at65A895:
    edi = memory<u32>(edi);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x310))) goto at65A880;
at65A8A2:
    ebp = memory<u32>(esi + 0x314);
    ebp += 1;
    if (s32(ebp) > 3) goto at65A922;
at65A8B0:
    eax = ebx;
    if (eax != 0) goto at65A8BB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x17B);  // LIBCRT_unmatched_00bf6713
at65A8BB:
    eax = ebx;
    if (edi != memory<u32>(eax + 4)) goto at65A8C7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x187);  // LIBCRT_unmatched_00bf6713
at65A8C7:
    edx = memory<u32>(ebx + 4);
    edi = memory<u32>(edi);
    eax = ebx;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1C) = edx;
    if (zero) goto at65A8DB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x19B);  // LIBCRT_unmatched_00bf6713
at65A8DB:
    if (edi != memory<u32>(esp + 0x1C)) goto at65A8EF;
    if (memory<u32>(esi + 0x2EC) <= 4) goto at65A922;
    eax = memory<u32>(ebx + 4);
    edi = memory<u32>(eax);
at65A8EF:
    eax = ebx;
    if (eax != 0) goto at65A8FA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x1BA);  // LIBCRT_unmatched_00bf6713
at65A8FA:
    eax = ebx;
    if (edi != memory<u32>(eax + 4)) goto at65A906;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x1C6);  // LIBCRT_unmatched_00bf6713
at65A906:
    ecx = memory<u32>(edi + 8);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x1D1);  // Hud_PayloadIconFrame
    memory<u32>(esp + 0x10) += 1;
    memory<u32>(esp + ebp * 4 + 0x20) = eax;
    ebp += 1;
    if (s32(ebp) <= 3) goto at65A8B0;
at65A922:
    edi = 0;
    if (s32(memory<u32>(esp + 0x10)) <= s32(edi)) goto at65AB33;
    ebx = memory<u32>(esp + 0x10);
    esi += 0x8Cu;
at65A938:
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x203);
    fpu.push(1.0);
    ecx = memory<u32>(esi);
    eax = memory<u16>(esp + edi * 4 + 0x20);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x21D);
    edi += 1;
    esi += 4;
    if (s32(edi) < s32(ebx)) goto at65A938;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x20u;
    c.esp = esp + 4; return;
at65A96F:
    if (memory<u32>(esi + 0x384) == 0) goto at65AB33;
    eax = memory<u32>(esi + 0x380);
    edi = memory<u32>(eax);
    ebx = esi + 0x37C;
    ebp = 0;
    if (s32(memory<u32>(esi + 0x310)) <= s32(ebp)) goto at65A9AB;
at65A994:
    if (edi != memory<u32>(ebx + 4)) goto at65A99E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x25E);  // LIBCRT_unmatched_00bf6713
at65A99E:
    edi = memory<u32>(edi);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x310))) goto at65A994;
at65A9AB:
    if (edi != memory<u32>(ebx + 4)) goto at65A9B5;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x275);  // LIBCRT_unmatched_00bf6713
at65A9B5:
    ecx = memory<u32>(edi + 8);
    ebp = memory<u32>(esi + 0x314);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x286);  // Hud_PayloadIconFrame
    memory<u32>(esp + ebp * 4 + 0x20) = eax;
    { const u32 left = ebp, right = 0xFFFFFFFFu, result = u32(left + right); ebp = result; negative = s32(result) < 0; }
    memory<u32>(esp + 0x10) = 1;
    memory<u32>(esp + 0x14) = ebp;
    if (negative) goto at65AA41;
    edx = ebp;
    edx += 2;
    memory<u32>(esp + 0x10) = edx;
at65A9E4:
    eax = memory<u32>(ebx + 4);
    ecx = memory<u32>(eax);
    ebp = ebx;
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esp + 0x1C) = ecx;
    if (zero) goto at65A9F7;
    if (ebp == ebx) goto at65A9FC;
at65A9F7:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x2BC);  // LIBCRT_unmatched_00bf6713
at65A9FC:
    if (edi != memory<u32>(esp + 0x1C)) goto at65AA05;
    edi = memory<u32>(ebx + 4);
at65AA05:
    if (ebp != 0) goto at65AA0E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x2CE);  // LIBCRT_unmatched_00bf6713
at65AA0E:
    edi = memory<u32>(edi + 4);
    if (edi != memory<u32>(ebp + 4)) goto at65AA25;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x2DB);  // LIBCRT_unmatched_00bf6713
    if (edi != memory<u32>(ebp + 4)) goto at65AA25;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x2E5);  // LIBCRT_unmatched_00bf6713
at65AA25:
    edx = memory<u32>(edi + 8);
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x2F0);  // Hud_PayloadIconFrame
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(esp + ecx * 4 + 0x20) = eax;
    { const u32 left = ecx, right = 1, result = u32(left - right); ecx = result; negative = s32(result) < 0; }
    memory<u32>(esp + 0x14) = ecx;
    if (!negative) goto at65A9E4;
at65AA41:
    eax = memory<u32>(ebx + 4);
    edi = memory<u32>(eax);
    ebp = 0;
    if (s32(memory<u32>(esi + 0x310)) <= s32(ebp)) goto at65AA72;
at65AA50:
    eax = ebx;
    if (eax != 0) goto at65AA5B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x31B);  // LIBCRT_unmatched_00bf6713
at65AA5B:
    if (edi != memory<u32>(ebx + 4)) goto at65AA65;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x325);  // LIBCRT_unmatched_00bf6713
at65AA65:
    edi = memory<u32>(edi);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x310))) goto at65AA50;
at65AA72:
    ebp = memory<u32>(esi + 0x314);
    ebp += 1;
    if (s32(ebp) > 3) goto at65AAF2;
at65AA80:
    eax = ebx;
    if (eax != 0) goto at65AA8B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x34B);  // LIBCRT_unmatched_00bf6713
at65AA8B:
    eax = ebx;
    if (edi != memory<u32>(eax + 4)) goto at65AA97;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x357);  // LIBCRT_unmatched_00bf6713
at65AA97:
    ecx = memory<u32>(ebx + 4);
    edi = memory<u32>(edi);
    eax = ebx;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1C) = ecx;
    if (zero) goto at65AAAB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x36B);  // LIBCRT_unmatched_00bf6713
at65AAAB:
    if (edi != memory<u32>(esp + 0x1C)) goto at65AABF;
    if (memory<u32>(esi + 0x384) <= 4) goto at65AAF2;
    edx = memory<u32>(ebx + 4);
    edi = memory<u32>(edx);
at65AABF:
    eax = ebx;
    if (eax != 0) goto at65AACA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x38A);  // LIBCRT_unmatched_00bf6713
at65AACA:
    eax = ebx;
    if (edi != memory<u32>(eax + 4)) goto at65AAD6;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x396);  // LIBCRT_unmatched_00bf6713
at65AAD6:
    eax = memory<u32>(edi + 8);
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x3A1);  // Hud_PayloadIconFrame
    memory<u32>(esp + 0x10) += 1;
    memory<u32>(esp + ebp * 4 + 0x20) = eax;
    ebp += 1;
    if (s32(ebp) <= 3) goto at65AA80;
at65AAF2:
    edi = 0;
    if (s32(memory<u32>(esp + 0x10)) <= s32(edi)) goto at65AB33;
    ebx = memory<u32>(esp + 0x10);
    esi += 0x8Cu;
at65AB04:
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x3CF);
    fpu.push(1.0);
    ecx = memory<u32>(esi);
    eax = memory<u16>(esp + edi * 4 + 0x20);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip + 0x3E9);
    edi += 1;
    esi += 4;
    if (s32(edi) < s32(ebx)) goto at65AB04;
at65AB33:
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0x20u;
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip), "auto_menu", "HudSupportManagerScreen_UpdatePayloadStrip", enter_65A740},
};
const bool installed = install(rows);
}  // namespace
}
