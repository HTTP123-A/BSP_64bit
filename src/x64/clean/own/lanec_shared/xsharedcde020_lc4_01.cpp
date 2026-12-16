// xsharedcde020_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcde020_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcde020_lc4 {
namespace {
// CDE020
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDE020(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::data::data_F87478;
    { leaveTo(c, entry, game::exe::fn::other::Mit_PoolAllocator_532_2_DestroyGlobal); return; }  // Mit_PoolAllocator_532_2_DestroyGlobal
}

// CDE180
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDE180(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::ship::zoneAround);
    if (eax == 0) goto atCDE190;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::crt::free, game::exe::fn::shared::fn_CDE180 + 0xF);  // _free_00bf6989
    ecx = word4;
atCDE190:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDE020), "lanec_shared", "sub_CDE020", enter_CDE020},
    {s32(game::exe::fn::shared::fn_CDE180), "lanec_shared", "sub_CDE180", enter_CDE180},
};
const bool installed = install(rows);
}  // namespace
}
