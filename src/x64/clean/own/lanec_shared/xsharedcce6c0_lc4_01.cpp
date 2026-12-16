// xsharedcce6c0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce6c0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce6c0_lc4 {
namespace {
// CCE6C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE6C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::ai::cmdBombKamikaze;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F34) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE6C0 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDC860;
    memory<u32>(game::exe::var::ai::cmdBombKamikaze) = game::exe::var::rdata::rdata_CFB45C;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE6C0 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE700
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE700(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::ai::captureAttack;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F3C) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE700 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDC8A0;
    memory<u32>(game::exe::var::ai::captureAttack) = game::exe::var::rdata::rdata_CFB480;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE700 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCE6C0), "lanec_shared", "sub_CCE6C0", enter_CCE6C0},
    {s32(game::exe::fn::shared::fn_CCE700), "lanec_shared", "sub_CCE700", enter_CCE700},
};
const bool installed = install(rows);
}  // namespace
}
