// xphysicsc4c550_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc4c550_lc2_calls.h"

namespace game::xphysicsc4c550_lc2 {
namespace {
// C4C550
void DynSap_RetireEndpointPairs(Object_1* object, Object_2* object2) {
    s32 value = 0;
    bool leave{};
    while (value < object2->field_34) {
        Object_4* object3 = pointer<Object_4>(at<s32>(object2->field_30, value * 4));
        auto* child_0 = object3->field_0.get();
        if (child_0 == object2) child_0 = object3->field_4.get();
        const s32 value_34 = child_0->field_34;
        if (value_34 > 0) {
            auto* child_30 = child_0->field_30.get();
            s32 value2 = 0;
            for (;;) {
                leave = false;
                if (child_30->items_0[0].get() == object3) break;
                ++value2;
                child_30 = advance(child_30, 4);
                if (value2 >= value_34) {
                    leave = true;
                    break;
                }
            }
            if (!leave) exe::DynPairReferences_Erase(child_0, value2);
        }
        object3->field_C->field_8.address = object3->field_8.address;
        object3->field_8->field_C.address = object3->field_C.address;
        object3->field_C.address = object->field_34.address;
        --object->field_58;
        ++value;
        object->field_34.address = addressOf(object3);
    }
}

// ---- functions whose arguments come in registers
void enter_C4C550(Cpu& c) { enterPrivate(c, 1, [&] { return DynSap_RetireEndpointPairs(incoming<Object_1*>(c.ebx), incomingArgument<Object_2*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynSap_RetireEndpointPairs_00C4C550), "lanec_physics", "DynSap_RetireEndpointPairs", enter_C4C550},
};
const bool installed = install(rows);
}  // namespace
}
