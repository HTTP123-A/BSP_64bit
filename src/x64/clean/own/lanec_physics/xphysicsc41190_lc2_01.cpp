// xphysicsc41190_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc41190_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xphysicsc41190_lc2 {
namespace {
// C41190
// to polish: 22 places without a name
s32 DynRing_TestNext(DynRing* self) {
    const s32 value_30 = self->field_30;
    auto* object = (*self->field_8.get()).get();
    const s32 value = self->field_C.get()[value_30];
    const s32 value2 = at<s32>(object, value * 8);
    const s32 value3 = at<s32>(object, value_30 * 8 + 4);
    const s32 value4 = at<s32>(object, value_30 * 8);
    const s32 value5 = self->field_18.get()[value_30];
    const s32 value6 = at<s32>(object, value5 * 8 + 4);
    const s32 value7 = at<s32>(object, value5 * 8);
    const s32 ccw = exe::DynMath_Ccw(value7, value6, value4, value3, value2, at<s32>(object, value * 8 + 4));
    if (ccw == 0) return ccw;
    const s32 value_34 = self->field_34;
    auto* child_C = self->field_C.get();
    auto* object2 = (*self->field_8.get()).get();
    const s32 child_C2 = child_C[value_30];
    const s32 child_C3 = child_C[value_34];
    const s32 value8 = at<s32>(object2, child_C3 * 8);
    const s32 value9 = at<s32>(object2, value_34 * 8 + 4);
    const s32 value10 = at<s32>(object2, value_34 * 8);
    const s32 value11 = at<s32>(object2, child_C2 * 8 + 4);
    const s32 value12 = at<s32>(object2, child_C2 * 8);
    const s32 ccw2 = exe::DynMath_Ccw(value12, value11, value10, value9, value8, at<s32>(object2, child_C3 * 8 + 4));
    if (ccw2 == 0) return ccw2;
    const s32 value_302 = self->field_30;
    const s32 value_342 = self->field_34;
    const s32 child_C4 = child_C[value_302];
    return exe::DynRing_TriangleWalkClear(child_C[child_C4], child_C4, self, value_342, value_342, value_302) != 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_DynRing_TestNext_00C41190), "lanec_physics", "DynRing_TestNext", GAME_MEMBER(DynRing_TestNext)},
};
extern "C" const x32::Fn k3a_00C41190 = GAME_MEMBER(DynRing_TestNext); extern "C" void k3_00C41190(x32::Cpu& c) { k3a_00C41190(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
