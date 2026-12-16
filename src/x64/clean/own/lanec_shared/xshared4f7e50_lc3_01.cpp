// xshared4f7e50_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4f7e50_lc3_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared4f7e50_lc3 {
namespace {
// 4F7E50
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_4F7E50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at4F7E63;
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_4F7E50 + 0x10);  // _free
at4F7E63:
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi + 8) = 0;
    memory<u32>(esi + 0xC) = 0;
    esi = word4;
    c.esp = entry + 4; return;
}

// 4F81C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_4F81C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = ecx;
    ecx = 0;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax + 8) = ecx;
    memory<u32>(eax + 0xC) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_4F7E50), "lanec_shared", "sub_4F7E50", enter_4F7E50},
    {s32(game::exe::fn::shared::fn_4F81C0), "lanec_shared", "sub_4F81C0", enter_4F81C0},
};
const bool installed = install(rows);
}  // namespace
}
