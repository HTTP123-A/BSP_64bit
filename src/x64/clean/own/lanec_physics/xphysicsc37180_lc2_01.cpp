// xphysicsc37180_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc37180_lc2_calls.h"

namespace game::xphysicsc37180_lc2 {
namespace {
// C37180
// to polish: 6 places without a name
Object_2* DynRadixEntries_AppendObject(Object_1* object, Object_2* object2) {
    const u32 value_8 = object->field_8;
    const u32 value = value_8 + 1;
    if (value > value_8 && value > object->field_C) {
        object->field_C = value;
        auto* new_ = exe::operator_new(value * 8);
        auto* object3 = new_;
        for (u32 i = 0u; i < object->field_8; ++i) {
            if (object3) {
                auto* child_4 = object->field_4.get();
                at<s32>(object3, s32(i) * 8) = at<s32>(child_4, s32(i) * 8);
                at<s32>(object3, s32(i) * 8 + 4) = at<s32>(child_4, s32(i) * 8 + 4);
            }
        }
        auto* child_42 = object->field_4.get();
        if (child_42) exe::free(child_42);
        object->field_4.address = addressOf(new_);
    }
    object->field_8 = value;
    at<s32>(object->field_4, s32(value_8) * 8 + 4) = addressOf(object2);
    object2->field_20 = u16(value_8);
    return object2;
}

// ---- functions whose arguments come in registers
void enter_C37180(Cpu& c) { enterPrivate(c, 1, [&] { return DynRadixEntries_AppendObject(incoming<Object_1*>(c.esi), incomingArgument<Object_2*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynRadixEntries_AppendObject_00C37180), "lanec_physics", "DynRadixEntries_AppendObject", enter_C37180},
};
const bool installed = install(rows);
}  // namespace
}
