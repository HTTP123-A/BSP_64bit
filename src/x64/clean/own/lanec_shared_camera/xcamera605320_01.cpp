// xcamera605320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera605320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout605320 {
namespace {
// 60C960
s32 PlaneSpawnCamera_Slot130_ReturnZero() {
    return 0;
}

// 60C9B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_60C9B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::camera::BSP_CameraMover_DestructBase, game::exe::fn::shared::fn_60C9B0 + 0x8);  // CameraMover_DestructBase
    if ((part<u8>(arg1, 0) & 1) == 0) goto at60C9C8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_60C9B0 + 0x15);  // _free_00bf6989
at60C9C8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::PlaneSpawnCamera_Slot130_ReturnZero), "lanec_shared_camera", "PlaneSpawnCamera_Slot130_ReturnZero", GAME_STDCALL(PlaneSpawnCamera_Slot130_ReturnZero)},
    {s32(game::exe::fn::shared::fn_60C9B0), "lanec_shared_camera", "CameraMover_ScalarDelete", enter_60C9B0},
};
const bool installed = install(rows);
}  // namespace
}
