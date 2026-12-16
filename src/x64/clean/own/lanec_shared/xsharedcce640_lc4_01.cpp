// xsharedcce640_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcce640_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcce640_lc4 {
namespace {
// CCE640
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE640(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::ai::cmdBomb;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F24) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE640 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDC7E0;
    memory<u32>(game::exe::var::ai::cmdBomb) = game::exe::var::rdata::rdata_CFB41C;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE640 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCE680
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCE680(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::ai::cmdBombDive;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F2C) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCE680 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDC820;
    memory<u32>(game::exe::var::ai::cmdBombDive) = game::exe::var::rdata::rdata_CFB43C;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCE680 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCE640), "lanec_shared", "sub_CCE640", enter_CCE640},
    {s32(game::exe::fn::shared::fn_CCE680), "lanec_shared", "sub_CCE680", enter_CCE680},
};
const bool installed = install(rows);
}  // namespace
}
