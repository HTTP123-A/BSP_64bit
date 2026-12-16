// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "hc57020_calls.h"
#include "../auto/plain_support.h"

namespace game::hc57020 {
namespace {
// C57020
// to be polished: plain form, because: instruction rdtsc
void enter_C57020(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    ecx = memory<u32>(game::exe::var::data::data_109E9F8);
    { const u32 left = memory<u32>(ecx + eax * 4 + 0xC), right = 0, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    ebx = ecx + eax * 4 + 0xC;
    if (!zero) goto atC5704A;
    word8 = esi;
    esi = memory<u32>(ecx + 4);
    wordC = eax;
    eax = arg1;
    word10 = eax;
    enter(c, entry - 0x10, game::exe::fn::other::Dyn_ProfileNode_AppendChild_00C50390, game::exe::fn::other::Dyn_ProfileScope_Enter_00C57020 + 0x21);  // Dyn_ProfileNode_AppendChild_00C50390
    ecx = memory<u32>(game::exe::var::data::data_109E9F8);
    memory<u32>(ebx) = eax;
    esi = word8;
atC5704A:
    eax = memory<u32>(ebx);
    memory<u32>(edi + 0x10) = eax;
    edx = memory<u32>(ecx + 4);
    memory<u32>(eax) = edx;
    memory<u32>(ecx + 4) = eax;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    memory<u32>(edi) = eax;
    memory<u32>(edi + 4) = edx;
    eax = edi;
    ebx = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Dyn_ProfileScope_Enter_00C57020), "auto_physics", "Dyn_ProfileScope_Enter", enter_C57020},
};
const bool installed = install(rows);
}  // namespace
}
