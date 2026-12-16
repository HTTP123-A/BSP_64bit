// xphysicsc4d370_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc4d370_lc2_calls.h"

namespace game::xphysicsc4d370_lc2 {
namespace {
// C4D370
// to polish: 10 places without a name
void DynRing_PrepareChain(Object_1* object) {
    auto* child_C = object->field_C.get();
    s32 value_4{};
    for (;;) {
        value_4 = object->field_4;
        auto* object2 = (*object->field_8.get()).get();
        const s32 value_0 = child_C->items_0[value_4];
        const s32 value_02 = object->field_18->items_0[value_4];
        const float x = at<float>(object2, value_02 * 8);
        const float x2 = at<float>(object2, value_02 * 8 + 4);
        const float x3 = (at<float>(object2, value_4 * 8 + 4) - x2) * (at<float>(object2, value_0 * 8) - x);
        const float x4 = (at<float>(object2, value_0 * 8 + 4) - x2) * (at<float>(object2, value_4 * 8) - x) - x3;
        if (x4 > 0.0f) {
            const s32 value_03 = child_C->items_0[value_4];
            if (exe::DynRing_TriangleWalkClear(child_C->items_0[value_03], value_03, object, value_02, value_02, value_4) != 0) break;
        }
        object->field_4 = child_C->items_0[value_4];
    }
    const s32 value = value_4 * 4;
    object->field_34 = at<s32>(object->field_18, value);
    object->field_30 = at<s32>(child_C, value);
    const u32 value_2C = object->field_2C;
    if (object->field_28 == value_2C) {
        const u32 value2 = value_2C * 2 + 2;
        object->field_2C = value2;
        auto* new_ = exe::operator_new(value2 * 4);
        auto* p = new_;
        for (u32 i = 0u; i < object->field_28; ++i) {
            if (p) p[i] = object->field_24.get()[i];
        }
        auto* child_24 = object->field_24.get();
        if (child_24) exe::free(child_24);
        object->field_24.address = addressOf(new_);
    }
    auto* p2 = object->field_24.get() + s32(object->field_28);
    if (p2) *p2 = object->field_34;
    ++object->field_28;
    const u32 value_2C2 = object->field_2C;
    if (object->field_28 == value_2C2) {
        const u32 value3 = value_2C2 * 2 + 2;
        object->field_2C = value3;
        auto* new_2 = exe::operator_new(value3 * 4);
        auto* p3 = new_2;
        for (u32 j = 0u; j < object->field_28; ++j) {
            if (p3) p3[j] = object->field_24.get()[j];
        }
        auto* child_242 = object->field_24.get();
        if (child_242) exe::free(child_242);
        object->field_24.address = addressOf(new_2);
    }
    auto* p4 = object->field_24.get() + s32(object->field_28);
    if (p4) *p4 = object->field_4;
    ++object->field_28;
    const u32 value_2C3 = object->field_2C;
    if (object->field_28 == value_2C3) {
        const u32 value4 = value_2C3 * 2 + 2;
        object->field_2C = value4;
        auto* new_3 = exe::operator_new(value4 * 4);
        auto* p5 = new_3;
        for (u32 k = 0u; k < object->field_28; ++k) {
            if (p5) p5[k] = object->field_24.get()[k];
        }
        auto* child_243 = object->field_24.get();
        if (child_243) exe::free(child_243);
        object->field_24.address = addressOf(new_3);
    }
    auto* p6 = object->field_24.get() + s32(object->field_28);
    if (p6) *p6 = object->field_30;
    ++object->field_28;
}

// ---- functions whose arguments come in registers
void enter_C4D370(Cpu& c) { enterPrivate(c, 0, [&] { return DynRing_PrepareChain(incoming<Object_1*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_DynRing_PrepareChain_00C4D370), "lanec_physics", "DynRing_PrepareChain", enter_C4D370},
};
const bool installed = install(rows);
}  // namespace
}
