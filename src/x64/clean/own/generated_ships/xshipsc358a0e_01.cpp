// xshipsc358a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc358a0e_calls.h"

namespace game::xshipsc358a0e {
namespace {
// C358A0
// to polish: 4 places without a name
Object_2* DYN_ConvexHull_FindSupportVertex(Object_1* object, Object_2* object2, Vec3* to) {
    const float x = to->x;
    const float y = to->y;
    const float z = to->z;
    const s32 value = s32(1.99f * z);
    auto* child_0 = object->field_0.get();
    const s32 value2 = value - (s32(x * -1.99f) * 3 + s32(-1.99f * y)) * 3;
    s32 value3 = s16(object->items_4A[value2]);
    auto* child_C = object->field_C.get();
    auto* object3 = as<Object_4>(advance(child_0, value3 * 16));
    const s32 value_C = object3->field_C;
    s32 child_C2 = child_C[value_C];
    s32 value4 = value_C + 1;
    float x2 = y * object3->field_4 + x * object3->field_0 + z * object3->field_8;
    if (child_C2 > 0) {
        const float y2 = to->y;
        const float z2 = to->z;
        s32 value5 = 0;
        do {
            const s32 child_C3 = child_C[value5 + value4];
            auto* object4 = as<Object_5>(advance(child_0, child_C3 * 16));
            const float x3 = object4->field_4 * y2 + object4->field_0 * x + object4->field_8 * z2;
            if (x3 > x2 + 0.0001f) {
                const s32 value_C2 = object4->field_C;
                child_C2 = child_C[value_C2];
                value4 = value_C2 + 1;
                value5 = -1;
                x2 = x3;
                value3 = child_C3;
            }
            ++value5;
        } while (value5 < child_C2);
    }
    const s32 value6 = value3 * 16;
    auto* object5 = as<Object_6>(advance(child_0, value6));
    object2->field_0 = at<s32>(child_0, value6);
    object2->field_4 = object5->field_4;
    object2->field_8 = object5->field_8;
    return object2;
}

// ---- functions whose arguments come in registers
void enter_C358A0(Cpu& c) { enterPrivate(c, 2, [&] { return DYN_ConvexHull_FindSupportVertex(incoming<Object_1*>(c.eax), incomingArgument<Object_2*>(c, 0), incomingArgument<Vec3*>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::DYN_ConvexHull_FindSupportVertex_00C358A0), "auto_ships", "DYN_ConvexHull_FindSupportVertex", enter_C358A0},
};
const bool installed = install(rows);
}  // namespace
}
