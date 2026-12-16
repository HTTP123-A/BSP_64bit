// xphysicsc40e50_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc40e50_lc2_calls.h"

namespace game::xphysicsc40e50_lc2 {
namespace {
// C40E50
void DynPairReferences_Erase(Object_1* object, s32 arg1) {
    auto* child_30 = object->field_30.get();
    child_30->items_0[arg1] = at<s32>(child_30, s32(object->field_34) * 4 + -4);
    const u32 value = object->field_34 - 1;
    if (value > object->field_34) {
        if (value > object->field_38) {
            object->field_38 = value;
            auto* new_ = exe::operator_new(value * 4);
            auto* object2 = new_;
            for (u32 i = 0u; i < object->field_34; ++i) {
                if (object2) object2->items_0[i] = object->field_30->items_0[i];
            }
            auto* child_302 = object->field_30.get();
            if (child_302) exe::free(child_302);
            object->field_30.address = addressOf(new_);
        }
        for (u32 j = object->field_34; j < value; ++j) {
            auto* p = &object->field_30->items_0[j];
            if (p) *p = 0;
        }
    }
    object->field_34 = value;
}

// ---- functions whose arguments come in registers
void enter_C40E50(Cpu& c) { enterPrivate(c, 1, [&] { return DynPairReferences_Erase(incoming<Object_1*>(c.esi), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynPairReferences_Erase_00C40E50), "lanec_physics", "DynPairReferences_Erase", enter_C40E50},
};
const bool installed = install(rows);
}  // namespace
}
