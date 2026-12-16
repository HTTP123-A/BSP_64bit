// xsharedcdb5c0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb5c0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb5c0_lc4 {
namespace {
// CDB5C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB5C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(game::exe::var::data::data_E1976C);
    if (ecx == 0) goto atCDB5EE;
    eax = word4;
    edx = memory<u32>(game::exe::var::data::data_E19770);
    word8 = eax;
    wordC = game::exe::var::data::data_E19768;
    enter(c, entry - 0xC, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, game::exe::fn::shared::fn_CDB5C0 + 0x1F);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(game::exe::var::data::data_E1976C);
    word8 = ecx;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB5C0 + 0x2B);  // _free
atCDB5EE:
    memory<u32>(game::exe::var::data::data_E1976C) = 0;
    memory<u32>(game::exe::var::data::data_E19770) = 0;
    memory<u32>(game::exe::var::data::data_E19774) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

// CDB610
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(game::exe::var::data::data_E1977C);
    if (ecx == 0) goto atCDB63E;
    eax = word4;
    edx = memory<u32>(game::exe::var::data::data_E19780);
    word8 = eax;
    wordC = game::exe::var::data::data_E19778;
    enter(c, entry - 0xC, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, game::exe::fn::shared::fn_CDB610 + 0x1F);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(game::exe::var::data::data_E1977C);
    word8 = ecx;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB610 + 0x2B);  // _free
atCDB63E:
    memory<u32>(game::exe::var::data::data_E1977C) = 0;
    memory<u32>(game::exe::var::data::data_E19780) = 0;
    memory<u32>(game::exe::var::data::data_E19784) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDB5C0), "lanec_shared", "sub_CDB5C0", enter_CDB5C0},
    {s32(game::exe::fn::shared::fn_CDB610), "lanec_shared", "sub_CDB610", enter_CDB610},
};
const bool installed = install(rows);
}  // namespace
}
