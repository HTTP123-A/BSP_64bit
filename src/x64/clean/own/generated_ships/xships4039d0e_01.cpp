// xships4039d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4039d0e_calls.h"

namespace game::xships4039d0e {
namespace {
// 4039D0
// to polish: 9 places without a name
Object_2* DYN_ConvexHull_CopyInternal(Object_1* object, Object_2* object2) {
    if (object2->field_4 != 0u) object2->field_4 = 0u;
    const u32 value_4 = object->field_4;
    if (object2->field_8 < value_4) {
        object2->field_8 = value_4;
        auto* new_ = exe::operator_new(value_4 * 16);
        auto* object3 = new_;
        const s32 value = 0;
        for (u32 i = 0u; i < object2->field_4; ++i) {
            if (object3) {
                auto* child_0 = object2->field_0.get();
                auto* object4 = as<Object_6>(&child_0->items_0[i]);
                object3->items_0[i].field_0 = child_0->items_0[i].field_0;
                object3->items_0[i].field_4 = object4->field_4;
                object3->items_0[i].field_8 = object4->field_8;
                object3->items_0[i].field_C = object4->field_C;
            }
        }
        auto* child_02 = object2->field_0.get();
        if (child_02) exe::free(child_02);
        object2->field_0.address = addressOf(new_);
    }
    object2->field_4 = object->field_4;
    const s32 value2 = 0;
    for (u32 j = 0u; j < object->field_4; ++j) {
        auto* object5 = &object2->field_0->items_0[j];
        if (object5) {
            auto* child_03 = object->field_0.get();
            object5->field_0 = at<s32>(child_03, s32(j) * 16);
            object5->field_4 = at<s32>(child_03, s32(j) * 16 + 4);
            object5->field_8 = at<s32>(child_03, s32(j) * 16 + 8);
            object5->field_C = at<s32>(child_03, s32(j) * 16 + 12);
        }
    }
    if (object2->field_10 != 0u) object2->field_10 = 0u;
    const u32 value_10 = object->field_10;
    if (object2->field_14 < value_10) {
        object2->field_14 = value_10;
        auto* new_2 = as<Object_8>(exe::operator_new(value_10 * 2));
        auto* object6 = new_2;
        for (u32 k = 0u; k < object2->field_10; ++k) {
            if (object6) at<u16>(object6, s32(k) * 2) = at<u16>(object2->field_C, s32(k) * 2);
        }
        auto* child_C = object2->field_C.get();
        if (child_C) exe::free(child_C);
        object2->field_C.address = addressOf(new_2);
    }
    object2->field_10 = object->field_10;
    for (u32 m = 0u; m < object->field_10; ++m) {
        const s32 value3 = m * 2;
        auto* p = as<u16>(&object2->field_C->items_0[value3]);
        if (p) *p = at<u16>(object->field_C, value3);
    }
    object2->field_18 = object->field_18;
    object2->field_1C = object->field_1C;
    object2->field_20 = object->field_20;
    object2->field_24 = object->field_24;
    object2->field_28 = object->field_28;
    object2->field_2C = object->field_2C;
    auto* object7 = as<Object_3>(object2->items_30);
    const s32 value4 = s32(addressOf(object) - addressOf(object2));
    s32 value5 = 27;
    for (;;) {
        object7->field_0 = at<u16>(object7, value4);
        object7 = advance(object7, 2);
        const s32 value6 = value5 - 1;
        if (value5 == 1) return object2;
        value5 = value6;
    }
}

// ---- functions whose arguments come in registers
void enter_4039D0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_ConvexHull_CopyInternal(incoming<Object_1*>(c.eax), incoming<Object_2*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::DYN_ConvexHull_CopyInternal_004039D0), "auto_ships", "DYN_ConvexHull_CopyInternal", enter_4039D0},
};
const bool installed = install(rows);
}  // namespace
}
