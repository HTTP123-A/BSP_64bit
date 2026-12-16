// xphysicsc350c0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc350c0_lc2_calls.h"

namespace game::xphysicsc350c0_lc2 {
namespace {
// C350C0
// to polish: 4 places without a name
void Dyn_LCPSolver2_StoreContactImpulses(Object_1* object) {
    auto* child_EA68 = object->field_EA68.get();
    s32 value_4 = child_EA68->field_4;
    if (value_4 > 0) {
        auto* child_0 = child_EA68->field_0.get();
        s32 value = 0;
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_02->field_C8 > 0) {
                const s32 value_EAB8 = object->field_EAB8;
                Object_6* object2 = pointer<Object_6>(value_EAB8 + value);
                auto* object3 = &child_02->field_30;
                Object_7* object4 = pointer<Object_7>(object->field_EAB4 - value_EAB8);
                s32 value2 = 0;
                do {
                    ++value2;
                    at<float>(object3, -4) = at<float>(object4, s32(addressOf(object2)));
                    ++object2;
                    object3 = advance(object3, 48);
                    at<float>(object3, -48) = at<float>(object2, -4);
                } while (value2 < child_02->field_C8);
            }
            child_0 = advance(child_0, 4);
            value += 16;
            const s32 value3 = value_4 - 1;
            if (value_4 == 1) break;
            value_4 = value3;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::Dyn_LCPSolver2_StoreContactImpulses), "lanec_physics", "Dyn_LCPSolver2_StoreContactImpulses", GAME_STDCALL(Dyn_LCPSolver2_StoreContactImpulses)},
};
const bool installed = install(rows);
}  // namespace
}
