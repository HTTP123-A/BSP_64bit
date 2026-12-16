// xsharedcdc5d0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcdc5d0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcdc5d0_lc4 {
namespace {
// CDC5D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC5D0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::data::data_E199B0;
    { leaveTo(c, entry, game::exe::fn::render::BSP_FogCloudModelPool_Destroy); return; }  // FogCloudModelPool_Destroy
}

// CDC6E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CDC6E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(game::exe::var::data::data_E19A70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(game::exe::var::planes::orderCancel) = game::exe::var::rdata::rdata_CFB378;
    if (zero) goto atCDC710;
    ecx = game::exe::var::planes::orderCancel;
atCDC6F8:
    if (memory<u32>(eax + 8) == ecx) goto atCDC705;
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto atCDC6F8;
    c.esp = entry + 4; return;
atCDC705:
    word4 = eax;
    ecx = game::exe::var::data::data_E19A6C;
    enter(c, entry - 4, game::exe::fn::other::TMPL_DList_EraseNode_00522b70, game::exe::fn::shared::fn_CDC6E0 + 0x30);  // TMPL_DList_EraseNode_00522b70
atCDC710:
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CDC5D0), "lanec_shared", "sub_CDC5D0", enter_CDC5D0},
    {s32(game::exe::fn::shared::fn_CDC6E0), "lanec_shared", "sub_CDC6E0", enter_CDC6E0},
};
const bool installed = install(rows);
}  // namespace
}
