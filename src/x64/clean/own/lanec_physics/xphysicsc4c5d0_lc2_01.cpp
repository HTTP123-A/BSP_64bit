// xphysicsc4c5d0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc4c5d0_lc2_calls.h"

namespace game::xphysicsc4c5d0_lc2 {
namespace {
// C4C5D0
void DynPairStorage_RetirePair(Object_1* object, Object_2* object2, Object_1* object3) {
    const s32 value_34 = object->field_34;
    Object_3* object4{};
    if (value_34 <= 0) {
        object4 = nullptr;
    }
    else {
        auto* child_30 = object->field_30.get();
        auto* object5 = child_30;
        s32 value = 0;
        bool leave{};
        for (;;) {
            auto* child_0 = object5->items_0[0].get();
            leave = false;
            if (child_0->field_0.get() == object3 || child_0->field_4.get() == object3) break;
            ++value;
            object5 = advance(object5, 4);
            if (value >= value_34) {
                leave = true;
                break;
            }
        }
        object4 = leave ? nullptr : pointer<Object_3>(at<s32>(child_30, value * 4));
    }
    if (value_34 > 0) {
        auto* child_302 = object->field_30.get();
        s32 value2 = 0;
        bool leave2{};
        for (;;) {
            leave2 = false;
            if (child_302->items_0[0].get() == object4) break;
            ++value2;
            child_302 = advance(child_302, 4);
            if (value2 >= value_34) {
                leave2 = true;
                break;
            }
        }
        if (!leave2) exe::DynPairReferences_Erase(object, value2);
    }
    const s32 value_342 = object3->field_34;
    if (value_342 > 0) {
        auto* child_303 = object3->field_30.get();
        s32 value3 = 0;
        bool leave3{};
        for (;;) {
            leave3 = false;
            if (child_303->items_0[0].get() == object4) break;
            ++value3;
            child_303 = advance(child_303, 4);
            if (value3 >= value_342) {
                leave3 = true;
                break;
            }
        }
        if (!leave3) exe::DynPairReferences_Erase(object3, value3);
    }
    object4->field_C->field_8.address = object4->field_8.address;
    object4->field_8->field_C.address = object4->field_C.address;
    object4->field_C.address = object2->field_34.address;
    --object2->field_58;
    object2->field_34.address = addressOf(object4);
}

// ---- functions whose arguments come in registers
void enter_C4C5D0(Cpu& c) { enterPrivate(c, 2, [&] { return DynPairStorage_RetirePair(incoming<Object_1*>(c.eax), incomingArgument<Object_2*>(c, 0), incomingArgument<Object_1*>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynPairStorage_RetirePair_00C4C5D0), "lanec_physics", "DynPairStorage_RetirePair", enter_C4C5D0},
};
const bool installed = install(rows);
}  // namespace
}
