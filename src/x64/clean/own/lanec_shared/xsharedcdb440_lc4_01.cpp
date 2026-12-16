// xsharedcdb440_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdb440_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdb440_lc4 {
namespace {
// CDB440
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB440(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E1975C);
    if (eax == 0) goto atCDB452;
    word4 = eax;
    enter(c, entry - 4, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB440 + 0xF);  // _free
atCDB452:
    memory<u32>(game::exe::var::data::data_E1975C) = 0;
    memory<u32>(game::exe::var::data::data_E19760) = 0;
    memory<u32>(game::exe::var::data::data_E19764) = 0;
    c.esp = entry + 4; return;
}

// CDB480
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDB480(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    ecx = memory<u32>(game::exe::var::data::data_E196C0);
    if (ecx == 0) goto atCDB4AE;
    eax = word4;
    edx = memory<u32>(game::exe::var::data::data_E196C4);
    word8 = eax;
    wordC = game::exe::var::data::titles;
    enter(c, entry - 0xC, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, game::exe::fn::shared::fn_CDB480 + 0x1F);  // STL_NativeStringRange_Destroy_00432050
    ecx = memory<u32>(game::exe::var::data::data_E196C0);
    word8 = ecx;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_CDB480 + 0x2B);  // _free
atCDB4AE:
    memory<u32>(game::exe::var::data::data_E196C0) = 0;
    memory<u32>(game::exe::var::data::data_E196C4) = 0;
    memory<u32>(game::exe::var::data::data_E196C8) = 0;
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDB440), "lanec_shared", "sub_CDB440", enter_CDB440},
    {s32(game::exe::fn::shared::fn_CDB480), "lanec_shared", "sub_CDB480", enter_CDB480},
};
const bool installed = install(rows);
}  // namespace
}
