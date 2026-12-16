// xai9a66c0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9a66c0b_calls.h"
#include "../auto/plain_support.h"

namespace game::xai9a66c0b {
namespace {
// 9A66C0
// to be polished: plain form, because: plain form asked for
void enter_9A66C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false, less = false;
    push(c, ecx);
    fpu.push(memory<float>(esp + 8));
    push(c, esi);
    esi = ecx;
    push(c, edi);
    push(c, ecx);
    edi = esi + 0x3F8;
    memory<float>(esp) = float(fpu.pop());
    ecx = edi;
    memory<u32>(esi + 0x470) = 0xFFu;
    enter(c, esp, game::exe::fn::other::BSP_BotApproachDepthCharge_Update, game::exe::fn::ai::BSP_BotTaskDepthCharge_Tick + 0x24);  // BotApproachDepthCharge_Update
    fpu.push(memory<float>(esi + 0x438));
    esp -= 0xCu;
    memory<float>(esp + 8) = float(fpu.pop());
    ecx = esi + 0x508;
    fpu.push(memory<float>(edi + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x34));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C));
    fpu[0] = fpu.add(fpu[0], memory<float>(edi + 0x34));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_BotStateMoveTo_SetRanges, game::exe::fn::ai::BSP_BotTaskDepthCharge_Tick + 0x5F);  // BotStateMoveTo_SetRanges
    fpu.push(memory<float>(esp + 0x10));
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotTaskDepthCharge_UpdateState, game::exe::fn::ai::BSP_BotTaskDepthCharge_Tick + 0x6E);  // BotTaskDepthCharge_UpdateState
    fpu.push(memory<float>(esp + 0x10));
    ecx = memory<u32>(esi + 0x310);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::ai::BSP_BotTaskDepthCharge_Tick + 0x83);
    { const u32 left = memory<u32>(esi + 0x424), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = memory<u32>(esi + 0x470);
    memory<u32>(esi + 0x2E4) = eax;
    if (less || zero) goto at9A67B7;
    eax = memory<u32>(esi + 0x3FC);
    if (eax == 0) goto at9A67B7;
    edx = memory<u32>(eax + 0x72C);
    ecx = eax + 0x72C;
    eax = memory<u32>(edx + 0x38);
    enter(c, esp, eax, game::exe::fn::ai::BSP_BotTaskDepthCharge_Tick + 0xB3);
    if (u8(eax) == 0) goto at9A67B7;
    eax = memory<u32>(esi + 0x310);
    ecx = esi + 0x6C4;
    if (eax == ecx) goto at9A67B7;
    edx = esi + 0x67C;
    if (eax == edx) goto at9A67B7;
    ecx = esi + 0x7A0;
    if (eax == ecx) goto at9A67B7;
    edx = esi + 0x6E4;
    if (eax == edx) goto at9A67B7;
    ecx = memory<u32>(esi + 0x3FC);
    enter(c, esp, game::exe::fn::planes::releaseOrdnance, game::exe::fn::ai::BSP_BotTaskDepthCharge_Tick + 0xF0);  // Unit_RequestOrdnanceRelease
    memory<u32>(esi + 0x424) += 0xFFFFFFFFu;
at9A67B7:
    edi = pop(c);
    esi = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ai::BSP_BotTaskDepthCharge_Tick), "auto_ai", "BotTaskDepthCharge_Tick", enter_9A66C0},
};
const bool installed = install(rows);
}  // namespace
}
