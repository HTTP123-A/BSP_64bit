// xphysicsc33510_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc33510_lc2_calls.h"

namespace game::xphysicsc33510_lc2 {
namespace {
// C33510
void DynRing_InitializeIndices(Object_1* object) {
    const s32 value_4 = object->field_8->field_4;
    object->field_0 = value_4;
    if (u32(value_4) > u32(object->field_1C)) {
        if (u32(value_4) > u32(object->field_20)) {
            object->field_20 = value_4;
            auto* new_ = exe::operator_new(value_4 * 4);
            auto* object2 = new_;
            for (u32 i = 0u; i < u32(object->field_1C); ++i) {
                if (object2) object2->items_0[i] = object->field_18->items_0[i];
            }
            auto* child_18 = object->field_18.get();
            if (child_18) exe::free(child_18);
            object->field_18.address = addressOf(new_);
        }
        for (s32 j = object->field_1C; u32(j) < u32(value_4); ++j) {
            auto* p = &object->field_18->items_0[j];
            if (p) *p = 0;
        }
    }
    object->field_1C = value_4;
    const s32 value_0 = object->field_0;
    if (u32(value_0) > u32(object->field_10)) {
        if (u32(value_0) > u32(object->field_14)) {
            object->field_14 = value_0;
            auto* new_2 = as<Object_4>(exe::operator_new(value_0 * 4));
            auto* object3 = new_2;
            for (u32 k = 0u; k < u32(object->field_10); ++k) {
                if (object3) object3->items_0[k] = object->field_C->items_0[k];
            }
            auto* child_C = object->field_C.get();
            if (child_C) exe::free(child_C);
            object->field_C.address = addressOf(new_2);
        }
        for (s32 m = object->field_10; u32(m) < u32(value_0); ++m) {
            auto* p2 = &object->field_C->items_0[m];
            if (p2) *p2 = 0;
        }
    }
    object->field_10 = value_0;
    s32 value = 0;
    for (s32 n = 1; n - 1 < object->field_0; ++n) {
        at<s32>(&object->field_18->items_0, value) = n - 2;
        at<s32>(&object->field_C->items_0, value) = n;
        value += 4;
    }
    object->field_18->items_0[0] = object->field_0 - 1;
    at<s32>(object->field_C, object->field_0 * 4 + -4) = 0;
}

// ---- functions whose arguments come in registers
void enter_C33510(Cpu& c) { enterPrivate(c, 0, [&] { return DynRing_InitializeIndices(incoming<Object_1*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::app::BSP_DynRing_InitializeIndices_00C33510), "lanec_physics", "DynRing_InitializeIndices", enter_C33510},
};
const bool installed = install(rows);
}  // namespace
}
