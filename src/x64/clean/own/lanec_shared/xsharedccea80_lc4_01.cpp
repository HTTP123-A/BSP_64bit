// xsharedccea80_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccea80_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccea80_lc4 {
namespace {
// CCEA80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEA80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::script::setTurnsValue3;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08FAC) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCEA80 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDCC20;
    memory<u32>(game::exe::var::script::setTurnsValue3) = game::exe::var::rdata::rdata_CFB61C;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCEA80 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCEAC0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEAC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::data::data_E08FB0;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08FB4) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCEAC0 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDCC60;
    memory<u32>(game::exe::var::data::data_E08FB0) = game::exe::var::rdata::rdata_CFB660;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCEAC0 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCEA80), "lanec_shared", "sub_CCEA80", enter_CCEA80},
    {s32(game::exe::fn::shared::fn_CCEAC0), "lanec_shared", "sub_CCEAC0", enter_CCEAC0},
};
const bool installed = install(rows);
}  // namespace
}
