// xphysicsc4d5a0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc4d5a0_lc2_calls.h"

namespace game::xphysicsc4d5a0_lc2 {
namespace {
// C4D5A0
// to polish: long
DynRing* DynRing_ConstructOwner(DynRing* dynRing, s32 arg2) {
    dynRing->field_8 = arg2;
    dynRing->field_C.address = 0;
    dynRing->field_10 = 0;
    dynRing->field_14 = 0;
    dynRing->field_18.address = 0;
    dynRing->field_1C = 0;
    dynRing->field_20 = 0;
    auto* object = &dynRing->field_24;
    object->field_0.address = 0;
    object->field_4 = 0u;
    object->field_8 = 0u;
    auto* object2 = &dynRing->field_38;
    object2->field_0.address = 0;
    object2->field_4 = 0u;
    object2->field_8 = 0u;
    dynRing->field_44.address = 0;
    dynRing->field_48 = 0u;
    dynRing->field_4C = 0u;
    exe::DynRing_InitializeIndices(dynRing);
    dynRing->field_4 = 0;
    Object_4* child_0{};
    u32 i{};
    Object_4* child_02{};
    u32 value_8{};
    u32 value_4{};
    u32 value_82{};
    u32 value{};
    Object_5* object3{};
    s32 value2{};
    Object_4* new_{};
    void* p{};
    s32 value3{};
    Object_4* object4{};
    Object_5* object5{};
    u32 value4{};
    u32 j{};
    u32 k{};
    s32 value5{};
    Object_4* child_03{};
    Object_5* object6{};
    Object_4* new_2{};
    Object_7* child_44{};
    u32 m{};
    s32 value6{};
    s32* p2{};
    while (dynRing->field_0 >= 3) {
        exe::DynRing_PrepareChain(dynRing);
        s32 value7 = dynRing->field_0 - 3;
        bool leave = false;
        for (;;) {
            if (value7 == 0) {
                leave = true;
                break;
            }
            if (exe::DynRing_TestPrevious(dynRing) == 0) {
                if (exe::DynRing_TestNext(dynRing) == 0) break;
                dynRing->field_30 = dynRing->field_C.get()[dynRing->field_30];
                value_8 = object->field_8;
                if (object->field_4 == value_8) {
                    value = value_8 * 2 + 2;
                    object->field_8 = value;
                    new_ = exe::operator_new(value * 4);
                    object4 = new_;
                    for (j = 0u; j < object->field_4; ++j) {
                        if (object4) at<s32>(&object4->items_0, s32(j) * 4) = at<s32>(&object->field_0->items_0, s32(j) * 4);
                    }
                    child_02 = object->field_0.get();
                    if (child_02) exe::free(child_02);
                    object->field_0.address = addressOf(new_);
                }
                object5 = as<Object_5>(advance(object->field_0.get(), s32(object->field_4) * 4));
                if (object5) object5->field_0 = dynRing->field_30;
                ++object->field_4;
                --value7;
            }
            else {
                dynRing->field_34 = dynRing->field_18.get()[dynRing->field_34];
                child_0 = object->field_0.get();
                value_4 = object->field_4;
                value_82 = object->field_8;
                if (value_4 == value_82) {
                    value4 = value_82 * 2 + 1;
                    object->field_8 = value4;
                    new_2 = exe::operator_new(value4 * 4);
                    if (new_2) new_2->items_0[0].field_0 = dynRing->field_34;
                    p2 = &new_2->field_4;
                    value6 = -4 - s32(addressOf(new_2));
                    for (k = 0u; k < object->field_4; ++k) {
                        if (p2) p2[k] = at<s32>(&object->field_0->items_0, s32(k) * 4 + value6 + s32(addressOf(p2)));
                    }
                    child_03 = object->field_0.get();
                    if (child_03) exe::free(child_03);
                    ++object->field_4;
                    object->field_0.address = addressOf(new_2);
                    --value7;
                }
                else {
                    object3 = as<Object_5>(advance(child_0, s32(value_4) * 4));
                    if (object3) object3->field_0 = at<s32>(object3, -4);
                    value5 = object->field_4 - 1;
                    while (value5 != 0) {
                        object6 = as<Object_5>(advance(object->field_0.get(), value5 * 4));
                        --value5;
                        object6->field_0 = at<s32>(object6, -4);
                    }
                    object->field_0->items_0[0].field_0 = dynRing->field_34;
                    ++object->field_4;
                    --value7;
                }
            }
        }
        if (!leave) {
            const s32 value_30 = dynRing->field_30;
            const s32 value_34 = dynRing->field_34;
            const u32 value_4C = dynRing->field_4C;
            if (dynRing->field_48 == value_4C) {
                const u32 value8 = value_4C * 2 + 2;
                dynRing->field_4C = value8;
                auto* new_3 = as<Object_7>(exe::operator_new(value8 * 8));
                auto* object7 = new_3;
                for (m = 0u; m < dynRing->field_48; ++m) {
                    if (object7) {
                        child_44 = dynRing->field_44.get();
                        object7->items_0[m].field_0 = child_44->items_0[m].field_0;
                        object7->items_0[m].field_4 = child_44->items_0[m].field_4;
                    }
                }
                auto* child_442 = dynRing->field_44.get();
                if (child_442) exe::free(child_442);
                dynRing->field_44.address = addressOf(new_3);
            }
            auto* object8 = &dynRing->field_44->items_0[s32(dynRing->field_48)];
            if (object8) {
                object8->field_0 = value_34;
                object8->field_4 = value_30;
            }
            ++dynRing->field_48;
        }
        dynRing->field_C.get()[dynRing->field_34] = dynRing->field_30;
        dynRing->field_18.get()[dynRing->field_30] = dynRing->field_34;
        const u32 value_83 = object2->field_8;
        if (object2->field_4 == value_83) {
            const u32 value9 = value_83 * 2 + 2;
            object2->field_8 = value9;
            auto* new_4 = as<Object_6>(exe::operator_new(value9 * 12));
            for (i = 0u; i < object2->field_4; ++i) {
                value2 = i * 12;
                p = as<void>(&new_4->items_0[value2]);
                if (p) exe::DYN_Vector4_CopyConstruct(&object2->field_0->items_0[value2], p);
                value3 = at<s32>(object2->field_0, value2);
                if (value3 != 0) exe::free(value3);
            }
            auto* child_04 = object2->field_0.get();
            if (child_04) exe::free(child_04);
            object2->field_0.address = addressOf(new_4);
        }
        void* p3 = as<void>(object2->field_0.get() + s32(object2->field_4));
        if (p3) exe::DYN_Vector4_CopyConstruct(object, p3);
        ++object2->field_4;
        dynRing->field_0 = dynRing->field_0 + 2 - s32(dynRing->field_24.field_4);
        if (object->field_4 != 0u) object->field_4 = 0u;
        dynRing->field_4 = dynRing->field_30;
    }
    return dynRing;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::DynRing_ConstructOwner), "lanec_physics", "DynRing_ConstructOwner", GAME_STDCALL(DynRing_ConstructOwner)},
};
const bool installed = install(rows);
}  // namespace
}
