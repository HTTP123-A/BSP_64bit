// xphysicsc40cc0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc40cc0_lc2_calls.h"

namespace game::xphysicsc40cc0_lc2 {
namespace {
// C40CC0
// to polish: 9 places without a name
void DynRadix_RemoveSlot(Object_1* object, Object_2* object2) {
    const s32 value_20 = object->field_20;
    auto* child_4 = object2->field_4.get();
    const u32 value_8 = object2->field_8;
    auto* object3 = as<Object_4>(advance(child_4, value_20 * 8));
    object3->field_0 = at<s32>(child_4, s32(value_8) * 8 + -8);
    Object_5* object4 = pointer<Object_5>(at<s32>(child_4, s32(value_8) * 8 + -4));
    object3->field_4.address = addressOf(object4);
    object4->field_20 = u16(value_20);
    const u32 value = object2->field_8 - 1;
    if (value > object2->field_8 && value > object2->field_C) {
        object2->field_C = value;
        auto* new_ = exe::operator_new(value * 8);
        auto* object5 = new_;
        for (u32 i = 0u; i < object2->field_8; ++i) {
            if (object5) {
                auto* child_42 = object2->field_4.get();
                at<s32>(object5, s32(i) * 8) = at<s32>(child_42, s32(i) * 8);
                at<s32>(object5, s32(i) * 8 + 4) = at<s32>(child_42, s32(i) * 8 + 4);
            }
        }
        auto* child_43 = object2->field_4.get();
        if (child_43) exe::free(child_43);
        object2->field_4.address = addressOf(new_);
    }
    object2->field_8 = value;
}

// ---- functions whose arguments come in registers
void enter_C40CC0(Cpu& c) { enterPrivate(c, 0, [&] { return DynRadix_RemoveSlot(incoming<Object_1*>(c.eax), incoming<Object_2*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynRadix_RemoveSlot_00C40CC0), "lanec_physics", "DynRadix_RemoveSlot", enter_C40CC0},
};
const bool installed = install(rows);
}  // namespace
}
