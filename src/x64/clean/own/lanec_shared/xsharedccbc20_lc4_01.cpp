// xsharedccbc20_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccbc20_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccbc20_lc4 {
namespace {
// CCBC20
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCBC20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = 1;
    word8 = 0;
    ecx = game::exe::var::data::data_E195BC;
    enter(c, entry - 8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_CCBC20 + 0xE);  // NativeString_Resize
    eax = memory<u32>(game::exe::var::data::data_E195C0);
    if (eax == 0) goto atCCBC4F;
    ecx = memory<u32>(game::exe::var::data::data_E195BC);
    ecx += 1;
    word4 = ecx;
    word8 = game::exe::var::strings::empty;
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_CCBC20 + 0x2C);  // _memcpy
atCCBC4F:
    word4 = game::exe::fn::shared::fn_CDAE10;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCBC20 + 0x39);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCBC60
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCBC60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = 1;
    word8 = 0;
    ecx = game::exe::var::data::data_E195C4;
    enter(c, entry - 8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_CCBC60 + 0xE);  // NativeString_Resize
    eax = memory<u32>(game::exe::var::data::data_E195C8);
    if (eax == 0) goto atCCBC8F;
    ecx = memory<u32>(game::exe::var::data::data_E195C4);
    ecx += 1;
    word4 = ecx;
    word8 = game::exe::var::strings::empty;
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_CCBC60 + 0x2C);  // _memcpy
atCCBC8F:
    word4 = game::exe::fn::shared::fn_CDAE40;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCBC60 + 0x39);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCBC20), "lanec_shared", "sub_CCBC20", enter_CCBC20},
    {s32(game::exe::fn::shared::fn_CCBC60), "lanec_shared", "sub_CCBC60", enter_CCBC60},
};
const bool installed = install(rows);
}  // namespace
}
