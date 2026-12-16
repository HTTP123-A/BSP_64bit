// xsharedccf450_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedccf450_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedccf450_lc4 {
namespace {
// CCF450
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCF450(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = game::exe::var::flagPool::pool;
    enter(c, entry, game::exe::fn::other::BSP_FlagPool_Construct, game::exe::fn::shared::fn_CCF450 + 0xA);  // FlagPool_Construct
    word4 = game::exe::fn::shared::fn_CDD170;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CCF450 + 0x14);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CCF6F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CCF6F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    if (memory<u8>(game::exe::var::data::data_E19B50) != 0) goto atCCF73E;
    ecx = game::exe::var::data::sceneResourceType;
    memory<u8>(game::exe::var::data::data_E19B50) = u8(1);
    memory<u32>(game::exe::var::data::data_E19B60) = game::exe::var::text::MNote;  // "MNote"
    enter(c, entry, game::exe::fn::files::BSP_InitializeSceneResource_00b869c0, game::exe::fn::shared::fn_CCF6F0 + 0x24);  // InitializeSceneResource_00b869c0
    eax = memory<u32>(game::exe::var::data::sceneResourceType);
    ecx = memory<u32>(game::exe::var::data::sceneResourceTypeHigh);
    memory<u32>(game::exe::var::data::data_E19B58) = eax;
    memory<u32>(game::exe::var::data::data_E19B5C) = ecx;
    enter(c, entry, game::exe::fn::scene::typeCounter, game::exe::fn::shared::fn_CCF6F0 + 0x3F);  // TypeId_GetCounterSingleton
    ecx = memory<u32>(eax + 4);
    edx = ecx + 1;
    memory<u32>(eax + 4) = edx;
    memory<u32>(game::exe::var::data::data_E19B54) = ecx;
atCCF73E:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CCF450), "lanec_shared", "sub_CCF450", enter_CCF450},
    {s32(game::exe::fn::shared::fn_CCF6F0), "lanec_shared", "sub_CCF6F0", enter_CCF6F0},
};
const bool installed = install(rows);
}  // namespace
}
