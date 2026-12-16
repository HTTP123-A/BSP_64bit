// xsharedccea00_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccea00_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccea00_lc4 {
namespace {
// CCEA00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEA00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::returnToBaseOrder;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08F9C) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCEA00 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDCBA0;
    memory<u32>(game::exe::var::returnToBaseOrder) = game::exe::var::rdata::rdata_CFB5DC;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCEA00 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCEA40
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCEA40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A68);
    eax += 1;
    word4 = game::exe::var::ship::moveCommand;
    ecx = game::exe::var::data::data_E19A6C;
    memory<u32>(game::exe::var::data::data_E19A68) = eax;
    memory<u32>(game::exe::var::data::data_E08FA4) = eax;
    enter(c, entry - 4, game::exe::fn::other::BSP_CommandList_Append, game::exe::fn::shared::fn_CCEA40 + 0x21);  // CommandList_Append
    word4 = game::exe::fn::shared::fn_CDCBE0;
    memory<u32>(game::exe::var::ship::moveCommand) = game::exe::var::rdata::rdata_CFB600;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCEA40 + 0x35);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCEA00), "lanec_shared", "sub_CCEA00", enter_CCEA00},
    {s32(game::exe::fn::shared::fn_CCEA40), "lanec_shared", "sub_CCEA40", enter_CCEA40},
};
const bool installed = install(rows);
}  // namespace
}
