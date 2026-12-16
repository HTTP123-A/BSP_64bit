// xshared6842f0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6842f0_lc3_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared6842f0_lc3 {
namespace {
// 6842F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6842F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0x14u;
    enter(c, entry - 4, game::exe::fn::crt::newMemory, game::exe::fn::shared::fn_6842F0 + 0x7);  // operator_new_00bf681b
    if (eax == 0) goto at684304;
    memory<u32>(eax) = 0;
at684304:
    ecx = eax + 4;
    if (ecx == 0) goto at684311;
    memory<u32>(ecx) = 0;
at684311:
    ecx = eax + 8;
    if (ecx == 0) goto at68431E;
    memory<u32>(ecx) = 0;
at68431E:
    memory<u8>(eax + 0x10) = u8(1);
    memory<u8>(eax + 0x11) = u8(0);
    c.esp = entry + 4; return;
}

// 6D86B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6D86B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0x1Cu;
    enter(c, entry - 4, game::exe::fn::crt::newMemory, game::exe::fn::shared::fn_6D86B0 + 0x7);  // operator_new_00bf681b
    if (eax == 0) goto at6D86C4;
    memory<u32>(eax) = 0;
at6D86C4:
    ecx = eax + 4;
    if (ecx == 0) goto at6D86D1;
    memory<u32>(ecx) = 0;
at6D86D1:
    ecx = eax + 8;
    if (ecx == 0) goto at6D86DE;
    memory<u32>(ecx) = 0;
at6D86DE:
    memory<u8>(eax + 0x18) = u8(1);
    memory<u8>(eax + 0x19) = u8(0);
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_6842F0), "lanec_shared", "sub_6842F0", enter_6842F0},
    {s32(game::exe::fn::shared::fn_6D86B0), "lanec_shared", "sub_6D86B0", enter_6D86B0},
};
const bool installed = install(rows);
}  // namespace
}
