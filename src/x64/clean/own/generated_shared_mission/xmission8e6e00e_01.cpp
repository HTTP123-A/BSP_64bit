// xmission8e6e00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission8e6e00e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout8e6e00e {
namespace {
// 90BF50
s32 MissionProgress_SumMultiScores(MissionProgress* self) {
    auto* child_0 = self->sumOnline.field_4->field_0.get();
    auto* object = &self->sumOnline;
    Object_21 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    s32 value = 0;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) return value;
        value += child_0->field_14;
        exe::STL_NativeStringIntTree_IncrementIterator(&local);
        child_0 = local.field_4.get();
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionProgress_SumMultiScores), "auto_shared_mission", "MissionProgress_SumMultiScores", GAME_MEMBER(MissionProgress_SumMultiScores)},
};
extern "C" const x32::Fn k3a_0090BF50 = GAME_MEMBER(MissionProgress_SumMultiScores); extern "C" void k3_0090BF50(x32::Cpu& c) { k3a_0090BF50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
