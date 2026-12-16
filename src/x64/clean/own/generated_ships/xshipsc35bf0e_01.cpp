// xshipsc35bf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshipsc35bf0e_calls.h"

namespace game::xshipsc35bf0e {
namespace {
// C35BF0
// to polish: 3 places without a name
s32 DYN_ConvexHull_SupportVertex(Vec3* to, Object_1* object) {
    const s32 value_4 = object->field_4;
    float x{};
    s32 value{};
    s32 value2{};
    if (value_4 < 4) {
        value = 0;
        x = -3.4028235e+38f;
        value2 = -1;
    }
    else {
        const s32 value_0 = object->field_0;
        const float y = to->y;
        const float x2 = to->x;
        const float z = to->z;
        const s32 value3 = value_4 - 3;
        Object_2* object2 = pointer<Object_2>(value_0 + 8);
        Object_3* object3 = pointer<Object_3>(value_0 + 24);
        x = -3.4028235e+38f;
        value = 0;
        value2 = -1;
        do {
            float x3 = at<float>(object2, -8) * x2 + at<float>(object2, -4) * y + z * object2->field_0;
            if (x3 > x) {
                value2 = value;
            }
            else {
                x3 = x;
            }
            float x4 = at<float>(object3, -4) * y + object2->field_8 * x2 + object3->field_0 * z;
            if (x4 > x3) {
                value2 = value + 1;
            }
            else {
                x4 = x3;
            }
            float x5 = object3->field_C * y + object2->field_18 * x2 + object3->field_10 * z;
            if (x5 > x4) {
                value2 = value + 2;
            }
            else {
                x5 = x4;
            }
            x = object3->field_1C * y + object2->field_28 * x2 + object3->field_20 * z;
            if (x > x5) {
                value2 = value + 3;
            }
            else {
                x = x5;
            }
            value += 4;
            object2 = advance(object2, 64);
            object3 = advance(object3, 64);
        } while (value < value3);
    }
    if (value < value_4) {
        const float y2 = to->y;
        const float x6 = to->x;
        const float z2 = to->z;
        Object_4* object4 = pointer<Object_4>(value * 16 + object->field_0);
        do {
            const float x7 = object4->field_4 * y2 + object4->field_0 * x6 + object4->field_8 * z2;
            if (x7 > x) {
                x = x7;
                value2 = value;
            }
            ++value;
            object4 = advance(object4, 16);
        } while (value < value_4);
    }
    return value2;
}

// C35DE0
// to polish: 5 places without a name
void DYN_ConvexHull_AppendUniqueNeighbor(DYN* self, s32 extra, s32 extra2) {
    auto* child_0 = self->field_0.get();
    const s32 value = extra * 3;
    auto* object = as<Object_6>(child_0 + value);
    Object_7* object2 = pointer<Object_7>(child_0[value] + s32(object->field_4 * 2));
    auto* child_02 = object->field_0.get();
    if (child_02 != object2) {
        while (child_02->items_0[0] != u16(extra2)) {
            child_02 = advance(child_02, 2);
            if (child_02 == object2) break;
        }
    }
    if (child_02 != advance(object->field_0.get(), s32(object->field_4) * 2)) return;
    const u32 value_8 = object->field_8;
    if (object->field_4 == value_8) {
        const u32 value2 = value_8 * 2 + 2;
        object->field_8 = value2;
        auto* new_ = exe::operator_new(value2 * 2);
        auto* object3 = new_;
        for (u32 i = 0u; i < object->field_4; ++i) {
            if (object3) at<u16>(object3, s32(i) * 2) = at<u16>(object->field_0, s32(i) * 2);
        }
        auto* child_03 = object->field_0.get();
        if (child_03) exe::free(child_03);
        object->field_0.address = addressOf(new_);
    }
    auto* object4 = advance(object->field_0.get(), s32(object->field_4) * 2);
    if (object4) object4->items_0[0] = u16(extra2);
    ++object->field_4;
}

// ---- functions whose arguments come in registers
void enter_C35BF0(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_ConvexHull_SupportVertex(incoming<Vec3*>(c.edi), incomingArgument<Object_1*>(c, 0)); }); }
void enter_C35DE0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_ConvexHull_AppendUniqueNeighbor(incoming<DYN*>(c.ecx), incoming<s32>(c.eax), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::DYN_ConvexHull_SupportVertex_00C35BF0), "auto_ships", "DYN_ConvexHull_SupportVertex", enter_C35BF0},
    {s32(game::exe::fn::ships::DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0), "auto_ships", "DYN_ConvexHull_AppendUniqueNeighbor", enter_C35DE0},
};
const bool installed = install(rows);
}  // namespace
}
