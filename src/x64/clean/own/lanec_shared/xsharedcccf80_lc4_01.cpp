// xsharedcccf80_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcccf80_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcccf80_lc4 {
namespace {
// CCCF80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCCF80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::managerSet;
    enter(c, entry, game::exe::fn::shared::fn_6842F0, game::exe::fn::shared::fn_CCCF80 + 0xA);
    memory<u32>(game::exe::var::data::data_E1989C) = eax;
    memory<u8>(eax + 0x11) = u8(1);
    eax = memory<u32>(game::exe::var::data::data_E1989C);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(game::exe::var::data::data_E1989C);
    memory<u32>(eax) = eax;
    eax = memory<u32>(game::exe::var::data::data_E1989C);
    memory<u32>(eax + 8) = eax;
    word4 = game::exe::fn::shared::fn_CDBBB0;
    memory<u32>(game::exe::var::data::data_E198A0) = 0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCCF80 + 0x3E);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCDCF0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCDCF0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::data_E19974;
    enter(c, entry, game::exe::fn::shared::fn_6D86B0, game::exe::fn::shared::fn_CCDCF0 + 0xA);
    memory<u32>(game::exe::var::data::data_E19978) = eax;
    memory<u8>(eax + 0x19) = u8(1);
    eax = memory<u32>(game::exe::var::data::data_E19978);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(game::exe::var::data::data_E19978);
    memory<u32>(eax) = eax;
    eax = memory<u32>(game::exe::var::data::data_E19978);
    memory<u32>(eax + 8) = eax;
    word4 = game::exe::fn::shared::fn_CDC280;
    memory<u32>(game::exe::var::data::data_E1997C) = 0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCDCF0 + 0x3E);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCCF80), "lanec_shared", "sub_CCCF80", enter_CCCF80},
    {s32(game::exe::fn::shared::fn_CCDCF0), "lanec_shared", "sub_CCDCF0", enter_CCDCF0},
};
const bool installed = install(rows);
}  // namespace
}
