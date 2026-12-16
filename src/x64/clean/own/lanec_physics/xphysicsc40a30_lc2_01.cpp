// xphysicsc40a30_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc40a30_lc2_calls.h"

namespace game::xphysicsc40a30_lc2 {
namespace {
// C40A30
void DynPairStorage_AddPair(Object_1* object, u32 arg1, u32 arg2) {
    if (!object->field_34) {
        auto* malloc = exe::malloc(16000);
        auto* object2 = as<Object_3>(&malloc->field_C);
        s32 value = 999;
        s32 value2{};
        for (;;) {
            object2->field_0.address = addressOf(&object2->field_4);
            object2 = advance(object2, 16);
            value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
        malloc->field_3E7C = value2;
        const u32 value_30 = object->field_30;
        object->field_34.address = addressOf(malloc);
        if (object->field_2C == value_30) {
            const u32 value3 = value_30 * 2 + 2;
            object->field_30 = value3;
            auto* new_ = exe::operator_new(value3 * 4);
            auto* p = new_;
            for (u32 i = 0u; i < object->field_2C; ++i) {
                if (p) p[i] = object->field_28.get()[i];
            }
            auto* child_28 = object->field_28.get();
            if (child_28) exe::free(child_28);
            object->field_28.address = addressOf(new_);
        }
        auto* p2 = as<Ref<Object_2>>(object->field_28.get() + s32(object->field_2C));
        if (p2) (*p2).address = addressOf(malloc);
        ++object->field_2C;
    }
    auto* child_34 = object->field_34.get();
    auto* child_C = child_34->field_C.get();
    ++object->field_48.field_10;
    object->field_34.address = addressOf(child_C);
    child_34->field_C.address = addressOf(&object->field_48);
    child_34->field_8.address = object->field_48.field_8.address;
    object->field_48.field_8->field_C.address = addressOf(child_34);
    object->field_48.field_8.address = addressOf(child_34);
    if (arg1 >= arg2) {
        child_34->field_4 = arg1;
        child_34->field_0 = arg2;
        exe::DynPairReferences_Append(arg1, child_34);
        exe::DynPairReferences_Append(arg2, child_34);
        return;
    }
    child_34->field_0 = arg1;
    child_34->field_4 = arg2;
    exe::DynPairReferences_Append(arg1, child_34);
    exe::DynPairReferences_Append(arg2, child_34);
}

// ---- functions whose arguments come in registers
void enter_C40A30(Cpu& c) { enterPrivate(c, 2, [&] { return DynPairStorage_AddPair(incoming<Object_1*>(c.edi), incomingArgument<u32>(c, 0), incomingArgument<u32>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynPairStorage_AddPair_00C40A30), "lanec_physics", "DynPairStorage_AddPair", enter_C40A30},
};
const bool installed = install(rows);
}  // namespace
}
