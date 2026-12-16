// xphysicsc37390_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc37390_lc2_calls.h"

namespace game::xphysicsc37390_lc2 {
namespace {
// C37390
void DynPairReferences_Append(Object_1* object, s32 arg1) {
    const u32 value_38 = object->field_38;
    if (object->field_34 == value_38) {
        const u32 value = value_38 * 2 + 2;
        object->field_38 = value;
        auto* new_ = exe::operator_new(value * 4);
        auto* p = new_;
        for (u32 i = 0u; i < object->field_34; ++i) {
            if (p) p[i] = object->field_30.get()[i];
        }
        auto* child_30 = object->field_30.get();
        if (child_30) exe::free(child_30);
        object->field_30.address = addressOf(new_);
    }
    auto* p2 = object->field_30.get() + s32(object->field_34);
    if (p2) *p2 = arg1;
    ++object->field_34;
}

// ---- functions whose arguments come in registers
void enter_C37390(Cpu& c) { enterPrivate(c, 1, [&] { return DynPairReferences_Append(incoming<Object_1*>(c.esi), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynPairReferences_Append_00C37390), "lanec_physics", "DynPairReferences_Append", enter_C37390},
};
const bool installed = install(rows);
}  // namespace
}
