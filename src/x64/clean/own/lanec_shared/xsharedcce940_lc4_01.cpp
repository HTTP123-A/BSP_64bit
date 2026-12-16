// xsharedcce940_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce940_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce940_lc4 {
namespace {
// CCE940
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE940(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::ai::followPath;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F84) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE940 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDCAE0;
    memory<u32>(game::exe::var::ai::followPath) = game::exe::var::rdata::rdata_CFB63C;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE940 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE980
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE980(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::ai::patrol;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F8C) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE980 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDCB20;
    memory<u32>(game::exe::var::ai::patrol) = game::exe::var::rdata::rdata_CFB5A4;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE980 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCE940), "lanec_shared", "sub_CCE940", enter_CCE940},
    {s32(game::exe::fn::shared::fn_CCE980), "lanec_shared", "sub_CCE980", enter_CCE980},
};
const bool installed = install(rows);
}  // namespace
}
