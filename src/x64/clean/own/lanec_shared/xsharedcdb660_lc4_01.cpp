// xsharedcdb660_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb660_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb660_lc4 {
namespace {
// CDB660
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB660(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(game::exe::var::data::data_E1978C);
    if (ecx == 0) goto atCDB68E;
    eax = word4;
    edx = memory<u32>(game::exe::var::data::data_E19790);
    word8 = eax;
    wordC = game::exe::var::data::data_E19788;
    enter(c, entry - 0xC, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, game::exe::fn::shared::fn_CDB660 + 0x1F);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(game::exe::var::data::data_E1978C);
    word8 = ecx;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB660 + 0x2B);  // _free
atCDB68E:
    memory<u32>(game::exe::var::data::data_E1978C) = 0;
    memory<u32>(game::exe::var::data::data_E19790) = 0;
    memory<u32>(game::exe::var::data::data_E19794) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

// CDBBB0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDBBB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    eax = memory<u32>(game::exe::var::data::data_E1989C);
    edx = memory<u32>(eax);
    wordC = esi;
    word10 = eax;
    ecx = game::exe::var::data::managerSet;
    word14 = ecx;
    word18 = edx;
    esi = ecx;
    word1C = esi;
    eax = entry - 8;
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::other::fn_684D00, game::exe::fn::shared::fn_CDBBB0 + 0x20);
    ecx = memory<u32>(game::exe::var::data::data_E1989C);
    word10 = ecx;
    enter(c, entry - 0x10, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDBBB0 + 0x2C);  // _free
    eax = 0;
    memory<u32>(game::exe::var::data::data_E1989C) = eax;
    memory<u32>(game::exe::var::data::data_E198A0) = eax;
    esi = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDB660), "lanec_shared", "sub_CDB660", enter_CDB660},
    {s32(game::exe::fn::shared::fn_CDBBB0), "lanec_shared", "sub_CDBBB0", enter_CDBBB0},
};
const bool installed = install(rows);
}  // namespace
}
