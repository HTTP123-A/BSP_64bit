// xsharedccf790_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccf790_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccf790_lc4 {
namespace {
// CCF790
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCF790(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    if (memory<u8>(game::exe::var::data::data_E19B52) != 0) goto atCCF7DE;
    ecx = game::exe::var::data::sceneResourceType;
    memory<u8>(game::exe::var::data::data_E19B52) = u8(1);
    memory<u32>(game::exe::var::data::data_E19B80) = game::exe::var::text::MZoneDesc;  // "MZoneDesc"
    enter(c, entry, game::exe::fn::files::BSP_InitializeSceneResource_00b869c0, game::exe::fn::shared::fn_CCF790 + 0x24);  // InitializeSceneResource_00b869c0
    eax = memory<u32>(game::exe::var::data::sceneResourceType);
    ecx = memory<u32>(game::exe::var::data::sceneResourceTypeHigh);
    memory<u32>(game::exe::var::data::data_E19B78) = eax;
    memory<u32>(game::exe::var::data::data_E19B7C) = ecx;
    enter(c, entry, game::exe::fn::scene::typeCounter, game::exe::fn::shared::fn_CCF790 + 0x3F);  // TypeId_GetCounterSingleton
    ecx = memory<u32>(eax + 4);
    edx = ecx + 1;
    memory<u32>(eax + 4) = edx;
    memory<u32>(game::exe::var::data::data_E19B74) = ecx;
atCCF7DE:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCF790), "lanec_shared", "sub_CCF790", enter_CCF790},
};
const bool installed = install(rows);
}  // namespace
}
