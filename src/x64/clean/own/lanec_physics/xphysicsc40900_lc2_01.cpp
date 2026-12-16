// xphysicsc40900_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc40900_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xphysicsc40900_lc2 {
namespace {
// C40900
void DynSap_AppendAxisEndpoints(DynSap* self, Object_3* object, s32 arg2) {
    const s32 value = arg2 * 3;
    const u32 value_8 = self->items_8[value];
    auto* object2 = as<Object_2>(advance(self, value * 4));
    const u32 value_C = object2->field_C;
    Object_3* object3 = pointer<Object_3>(addressOf(object) | 1);
    if (value_8 == value_C) {
        const u32 value2 = value_C * 2 + 2;
        object2->field_C = value2;
        auto* new_ = exe::operator_new(value2 * 8);
        auto* object4 = new_;
        for (u32 i = 0u; i < object2->field_8; ++i) {
            if (object4) {
                auto* child_4 = object2->field_4.get();
                object4->items_0[i].field_0 = child_4->items_0[i].field_0;
                object4->items_0[i].field_4.address = child_4->items_0[i].field_4.address;
            }
        }
        auto* child_42 = object2->field_4.get();
        if (child_42) exe::free(child_42);
        object2->field_4.address = addressOf(new_);
    }
    auto* object5 = &object2->field_4->items_0[s32(object2->field_8)];
    if (object5) {
        object5->field_0 = value_8;
        object5->field_4.address = addressOf(object3);
    }
    ++object2->field_8;
    const u32 value_C2 = object2->field_C;
    if (object2->field_8 == value_C2) {
        const u32 value3 = value_C2 * 2 + 2;
        object2->field_C = value3;
        auto* new_2 = exe::operator_new(value3 * 8);
        auto* object6 = new_2;
        for (u32 j = 0u; j < object2->field_8; ++j) {
            if (object6) {
                auto* child_43 = object2->field_4.get();
                object6->items_0[j].field_0 = child_43->items_0[j].field_0;
                object6->items_0[j].field_4.address = child_43->items_0[j].field_4.address;
            }
        }
        auto* child_44 = object2->field_4.get();
        if (child_44) exe::free(child_44);
        object2->field_4.address = addressOf(new_2);
    }
    auto* object7 = &object2->field_4->items_0[s32(object2->field_8)];
    if (object7) {
        object7->field_0 = value_8;
        object7->field_4.address = addressOf(object);
    }
    ++object2->field_8;
    at<u16>(object, arg2 * 2 + 32) = u16(value_8);
    object->items_26[arg2] = u16(value_8 + 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_DynSap_AppendAxisEndpoints_00C40900), "lanec_physics", "DynSap_AppendAxisEndpoints", GAME_MEMBER(DynSap_AppendAxisEndpoints)},
};
extern "C" const x32::Fn k3a_00C40900 = GAME_MEMBER(DynSap_AppendAxisEndpoints); extern "C" void k3_00C40900(x32::Cpu& c) { k3a_00C40900(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
