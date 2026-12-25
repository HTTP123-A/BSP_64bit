// xsharedccb620_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccb620_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccb620_lc4 {
namespace {
// CCB620
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCB620(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::data::queue;
    enter(c, entry, game::exe::fn::shared::fn_582580, game::exe::fn::shared::fn_CCB620 + 0xA);
    memory<u32>(game::exe::var::data::data_E194E8) = eax;
    memory<u8>(eax + 0x19) = u8(1);
    eax = memory<u32>(game::exe::var::data::data_E194E8);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(game::exe::var::data::data_E194E8);
    memory<u32>(eax) = eax;
    eax = memory<u32>(game::exe::var::data::data_E194E8);
    memory<u32>(eax + 8) = eax;
    word4 = game::exe::fn::shared::fn_CDAAC0;
    memory<u32>(game::exe::var::data::data_E194EC) = 0;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCB620 + 0x3E);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCBA80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCBA80(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::var::strings::empty;
    ecx = game::exe::var::data::paddedMessageText;
    enter(c, entry - 4, game::exe::fn::other::BSP_WideString_ConstructFromCString, game::exe::fn::shared::fn_CCBA80 + 0xF);  // WideString_ConstructFromCString
    word4 = game::exe::fn::shared::fn_CDAD10;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCBA80 + 0x19);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCB620), "lanec_shared", "sub_CCB620", enter_CCB620},
    {s32(game::exe::fn::shared::fn_CCBA80), "lanec_shared", "sub_CCBA80", enter_CCBA80},
};
const bool installed = install(rows);
}  // namespace
}
