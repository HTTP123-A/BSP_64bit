// xcontainersa45d90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainersa45d90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayouta45d90e {
namespace {
// A460E0
s32 StatRecordHeap_Sort(s32 value, s32 extra) {
    const s32 value2 = (extra - value) / 80;
    const s32 value3 = value2;
    if (value3 <= 1) return value3;
    s32 value4 = extra - 80;
    const s32 value5 = 80 - value;
    OnGameStack<XLiveStatRecord, 84> xLiveStatRecord_;
    XLiveStatRecord& xLiveStatRecord = *xLiveStatRecord_.get();
    for (;;) {
        xLiveStatRecord.field_50 = 0;
        exe::XLiveStatRecord_CopyConstruct(&xLiveStatRecord, value4);
        exe::function_A44E20_placed(value, value4, value4, &xLiveStatRecord);
        value4 -= 80;
        const s32 value6 = (value5 + value4) / 80;
        const s32 value7 = value6;
        if (value7 <= 1) return value7;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_A460E0), "auto_shared_containers", "StatRecordHeap_Sort", GAME_REGISTERS(StatRecordHeap_Sort)},
};
extern "C" const x32::Fn k3a_00A460E0 = GAME_REGISTERS(StatRecordHeap_Sort); extern "C" void k3_00A460E0(x32::Cpu& c) { k3a_00A460E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
