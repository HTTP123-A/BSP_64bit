// xphysicsc410e0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc410e0_lc2_calls.h"

namespace game::xphysicsc410e0_lc2 {
namespace {
// C410E0
// to polish: 15 places without a name
s32 DynRing_TriangleWalkClear(s32 extra, s32 extra2, Object_1* object2, s32 arg2, s32 arg3, s32 arg4) {
    float local2{};
    local2 = floatOf(arg4);
    const s32 local22 = bitsOf(local2);
    DynMath dynMath{};
    u32 local{};
    if (extra != arg2) {
        auto* object3 = (*object2->field_8.get()).get();
        do {
            const s32 value2 = at<s32>(object3, extra * 8 + 4);
            const s32 value3 = at<s32>(object3, extra2 * 8 + 4);
            const s32 value4 = at<s32>(object3, extra2 * 8);
            const s32 value5 = at<s32>(object3, local22 * 8 + 4);
            const s32 value6 = at<s32>(object3, local22 * 8);
            const s32 value7 = at<s32>(object3, arg3 * 8 + 4);
            const s32 value8 = at<s32>(object3, arg3 * 8);
            exe::DynMath_Barycentric(&dynMath, &local, &local2, value8, value7, value6, value5, value4, value3, at<s32>(object3, extra * 8), value2);
            if (local2 >= 0.0f && dynMath.field_0 >= 0.0f && 1.0f >= local2 + dynMath.field_0) return 0;
            extra = object2->field_C.get()[extra];
        } while (extra != arg2);
    }
    return 1;
}

// ---- functions whose arguments come in registers
void enter_C410E0(Cpu& c) { enterPrivate(c, 4, [&] { return DynRing_TriangleWalkClear(incoming<s32>(c.eax), incoming<s32>(c.ebx), incomingArgument<Object_1*>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<s32>(c, 3)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynRing_TriangleWalkClear_00C410E0), "lanec_physics", "DynRing_TriangleWalkClear", enter_C410E0},
};
const bool installed = install(rows);
}  // namespace
}
