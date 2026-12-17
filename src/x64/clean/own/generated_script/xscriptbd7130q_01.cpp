// xscriptbd7130q_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptbd7130q_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscriptbd7130q {
namespace {
// BD7130
// to be polished: plain form, because: plain form asked for
void enter_BD7130(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ecx;
    word8 = ebx;
    ebx = ecx;
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto atBD7174;
    wordC = edi;
    edi = memory<u32>(ebx + 8);
    ecx = edi;
    ecx -= eax;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax == 0) goto atBD7173;
    word10 = esi;
    esi = edi - 0x14;
    if (esi == edi) goto atBD716E;
    edi = edi;
atBD7160:
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaObjectVector_PopBack + 0x37);  // LuaObject_Destruct
    esi += 0x14u;
    if (esi != edi) goto atBD7160;
atBD716E:
    memory<u32>(ebx + 8) += u32(-20);
    esi = word10;
atBD7173:
    edi = wordC;
atBD7174:
    ebx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_LuaObjectVector_PopBack), "auto_script", "LuaObjectVector_PopBack", enter_BD7130},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00BD7130 = &::game::xscriptbd7130q::enter_BD7130; extern "C" void k3_00BD7130(x32::Cpu& c) { k3a_00BD7130(c); }   // K3 direct target (batch 6: adapter of this module)
