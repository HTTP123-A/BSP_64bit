// xsharedcce800_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce800_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce800_lc4 {
namespace {
// CCE800
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE800(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::ai::land;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F5C) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE800 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDC9A0;
    memory<u32>(game::exe::var::ai::land) = game::exe::var::rdata::rdata_CFB4F8;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE800 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE840
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE840(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::data::data_E08F60;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F64) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE840 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDC9E0;
    memory<u32>(game::exe::var::data::data_E08F60) = game::exe::var::rdata::rdata_CFB518;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE840 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCE800), "lanec_shared", "sub_CCE800", enter_CCE800},
    {s32(game::exe::fn::shared::fn_CCE840), "lanec_shared", "sub_CCE840", enter_CCE840},
};
const bool installed = install(rows);
}  // namespace
}
