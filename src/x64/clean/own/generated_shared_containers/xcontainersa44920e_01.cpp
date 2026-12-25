// xcontainersa44920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainersa44920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayouta44920e {
namespace {
// A44920
void StatRecord_Swap(XLiveStatRecord* self, XLiveStatRecord* xLiveStatRecord) {
    XLiveStatRecord xLiveStatRecord2{};
    exe::XLiveStatRecord_CopyConstruct(&xLiveStatRecord2, self);
    exe::XLiveStatRecord_Assign(self, xLiveStatRecord);
    exe::XLiveStatRecord_Assign(xLiveStatRecord, &xLiveStatRecord2);
    xLiveStatRecord2.field_8.destroy();
}

// A44E20
void StatRecordHeap_Pop(XLiveStatRecord* self, s32 extra, XLiveStatRecord* xLiveStatRecord, s32 arg2, s32 arg3, s32 arg4, char* to, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22) {
    XLiveStatRecord& xLiveStatRecord3 = argumentObject<XLiveStatRecord>(2);
    exe::XLiveStatRecord_Assign(xLiveStatRecord, self);
    OnGameStack<XLiveStatRecord, 80> xLiveStatRecord2_;
    XLiveStatRecord& xLiveStatRecord2 = *xLiveStatRecord2_.get();
    exe::XLiveStatRecord_CopyConstruct(&xLiveStatRecord2, &xLiveStatRecord3);
    const s32 value = (extra - s32(addressOf(self))) / 80;
    const s32 value2 = value;
    exe::function_A44C20_placed(self, 0, value2, &xLiveStatRecord2);
    xLiveStatRecord3.field_8.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_A44920), "auto_shared_containers", "StatRecord_Swap", GAME_REGISTERS(StatRecord_Swap)},
    {EXE_ROW(fn::network::fn_A44E20), "auto_shared_containers", "StatRecordHeap_Pop", GAME_REGISTERS(StatRecordHeap_Pop)},
};
extern "C" const x32::Fn k3a_00A44920 = GAME_REGISTERS(StatRecord_Swap); extern "C" void k3_00A44920(x32::Cpu& c) { k3a_00A44920(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
