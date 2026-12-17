// xai996f50_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai996f50_lc5_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai996f50_lc5 {
namespace {
// 996F50
// to be polished: plain form, because: plain form asked for
void enter_996F50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, ecx);
    push(c, esi);
    push(c, edi);
    esp -= 8;
    eax = esp;
    esi = edx;
    edx = esp + 0x10;
    memory<u32>(eax + 4) = edx;
    edx = memory<u32>(esp + 0x1C);
    memory<u32>(eax) = 4;
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x10);
    push(c, edx);
    edx = memory<u32>(esp + 0x1C);
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BSP_BotTargetCondition_LoadTarget + 0x28);
    eax = memory<u32>(esp + 8);
    ecx = memory<u32>(esi + 0x14);
    { const u32 left = ecx, right = eax, result = u32(left - right); zero = result == 0; }
    edi = eax;
    if (zero) goto at996FA0;
    if (ecx == 0) goto at996F90;
    edx = esi;
    enter(c, esp, game::exe::fn::entity::watchEnds, game::exe::fn::ai::BSP_BotTargetCondition_LoadTarget + 0x40);  // Observer_UnregisterPair
at996F90:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esi + 0x14) = edi;
    if (zero) goto at996FA0;
    edx = esi;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::watch, game::exe::fn::ai::BSP_BotTargetCondition_LoadTarget + 0x50);  // Observer_RegisterPair
at996FA0:
    edi = pop(c);
    esi = pop(c);
    ecx = pop(c);
    c.esp = esp + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::ai::BSP_BotTargetCondition_LoadTarget), "lanec_ai", "BotTargetCondition_LoadTarget", enter_996F50},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00996F50 = &::game::xai996f50_lc5::enter_996F50; extern "C" void k3_00996F50(x32::Cpu& c) { k3a_00996F50(c); }   // K3 direct target (batch 6: adapter of this module)
