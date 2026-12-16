// xsharedcceb40_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcceb40_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcceb40_lc4 {
namespace {
// CCEB40
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEB40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::data::data_E08FC0;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08FC4) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCEB40 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDCCE0;
    memory<u32>(game::exe::var::data::data_E08FC0) = game::exe::var::rdata::rdata_CFB570;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCEB40 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCF3B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCF3B0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::fishSchoolPool::pool;
    enter(c, entry, game::exe::fn::other::BSP_FishSchoolPool_Construct, game::exe::fn::shared::fn_CCF3B0 + 0xA);  // FishSchoolPool_Construct
    word4 = game::exe::fn::shared::fn_CDD120;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCF3B0 + 0x14);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCEB40), "lanec_shared", "sub_CCEB40", enter_CCEB40},
    {s32(game::exe::fn::shared::fn_CCF3B0), "lanec_shared", "sub_CCF3B0", enter_CCF3B0},
};
const bool installed = install(rows);
}  // namespace
}
