// xphysicsc41230_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc41230_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xphysicsc41230_lc2 {
namespace {
// C41230
// to polish: 22 places without a name
s32 DynRing_TestPrevious(DynRing* self) {
    const s32 value_34 = self->field_34;
    auto* object = (*self->field_8.get()).get();
    auto* child_C = self->field_C.get();
    const s32 child_C2 = child_C[value_34];
    const s32 value = at<s32>(object, child_C2 * 8);
    const s32 value2 = at<s32>(object, value_34 * 8 + 4);
    const s32 value3 = at<s32>(object, value_34 * 8);
    const s32 value4 = self->field_18.get()[value_34];
    const s32 value5 = at<s32>(object, value4 * 8 + 4);
    const s32 value6 = at<s32>(object, value4 * 8);
    const s32 ccw = exe::DynMath_Ccw(value6, value5, value3, value2, value, at<s32>(object, child_C2 * 8 + 4));
    if (ccw == 0) return ccw;
    auto* child_18 = self->field_18.get();
    const s32 child_182 = child_18[value_34];
    auto* object2 = (*self->field_8.get()).get();
    const s32 value_30 = self->field_30;
    const s32 value7 = at<s32>(object2, child_182 * 8);
    const s32 value8 = at<s32>(object2, value_30 * 8 + 4);
    const s32 value9 = at<s32>(object2, value_30 * 8);
    const s32 child_183 = child_18[value_30];
    const s32 value10 = at<s32>(object2, child_183 * 8 + 4);
    const s32 value11 = at<s32>(object2, child_183 * 8);
    const s32 ccw2 = exe::DynMath_Ccw(value11, value10, value9, value8, value7, at<s32>(object2, child_182 * 8 + 4));
    if (ccw2 == 0) return ccw2;
    const s32 value_342 = self->field_34;
    const s32 value_302 = self->field_30;
    const s32 child_184 = child_18[value_342];
    return exe::DynRing_TriangleWalkClear(child_C[value_302], value_302, self, child_184, child_184, value_342) != 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_DynRing_TestPrevious_00C41230), "lanec_physics", "DynRing_TestPrevious", GAME_MEMBER(DynRing_TestPrevious)},
};
extern "C" const x32::Fn k3a_00C41230 = GAME_MEMBER(DynRing_TestPrevious); extern "C" void k3_00C41230(x32::Cpu& c) { k3a_00C41230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
