// xcamera_and_input6a5640y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input6a5640y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input6a5640y {
namespace {
// 6A5640
void InputSettings_WriteControlPreset(InputSettings* self, Object_3* writer) {
    callVirtual(writer, 1, {0, kText_Preset});
    auto* child_0 = self->field_8.field_4->field_0.get();
    auto* object = &self->field_8;
    Object_7 local4{};
    local4.field_4.address = addressOf(child_0);
    local4.field_0.address = addressOf(object);
    Object_4 local{};
    Object_5 local2{};
    Object_6 local3{};
    BSP bsp{};
    Object_9 local5{};
    u32* child_8{};
    s32 value_10{};
    float x_14{};
    Object_15* object3{};
    s32 value{};
    u32* child_4{};
    s32 value_102{};
    Object_14* child_42{};
    s32 value_4{};
    s32 value2{};
    bool yes{};
    Object_12* n2C{};
    Object_13* object2{};
    for (;;) {
        auto* child_43 = object->field_4.get();
        checked::checkIteratorOwner(local4.field_0.address, addressOf(object));
        if (child_0 == child_43) {
            callVirtual(writer, 2);
            return;
        }
        checked::checkIteratorNode(local4.field_0.address, addressOf(child_0));
        local2.field_0 = 0;
        s32 value_103 = child_0->field_10;
        if (value_103 == 0) value_103 = game::exe::var::data::data_E198EC;
        local2.field_4 = value_103;
        callVirtual(writer, 1, {local2.field_0, local2.field_4});
        checked::checkIterator(addressOf(child_0) != at<u32>(local4.field_0.address, 4));
        callVirtual(writer, 1, {0, kText_inputSettings});
        auto* child_02 = child_0->field_24->field_0.get();
        void* child_04 = &child_0->field_20;
        local3.field_4.address = addressOf(child_02);
        local3.field_0.address = addressOf(child_04);
        for (;;) {
            bsp.particles.address = child_0->field_24.address;
            checked::checkIteratorOwner(addressOf(child_04), addressOf(child_0) + 32);
            if (child_02 == bsp.particles.get()) break;
            checked::checkIteratorNode(addressOf(child_04), addressOf(child_02));
            local2.field_0 = 0;
            value_4 = child_02->field_C.field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::data_E198EC;
            local2.field_4 = value_4;
            callVirtual(writer, 1, {local2.field_0, local2.field_4});
            value2 = 0;
            value = 0;
            for (;;) {
                checked::checkIterator(addressOf(child_02) != at<u32>(local3.field_0.address, 4));
                checked::checkIndex<20>(advance(child_02, 20), value2);
                object3 = &child_02->field_C;
                object2 = pointer<Object_13>(object3->field_C + value);
                if (object2->field_0 != -1) {
                    callVirtual(writer, 1, {1, value2});
                    callVirtual(writer, 3, {0, kText_deviceType, 1, object2->field_0});
                    callVirtual(writer, 3, {0, kText_deviceIdx, 1, object2->field_4});
                    callVirtual(writer, 3, {0, kText_key, 1, object2->field_C});
                    value_10 = object2->field_10;
                    if (u8(value_10) != 0) callVirtual(writer, 3, {0, kText_slider, 3, u8(value_10)});
                    child_42 = local3.field_4.get();
                    checked::checkIterator(addressOf(child_42) != at<u32>(local3.field_0.address, 4));
                    n2C = exe::STL_BitVectorMap_Index_N2C(&local4.field_4->field_80, &child_42->field_C);
                    child_8 = n2C->field_8.get();
                    checked::checkIteratorRange(addressOf(child_8), at<u32>(n2C, 12));
                    checked::checkIterator(n2C != nullptr);
                    local5.field_4.address = addressOf(child_8);
                    local5.field_8 = 0u;
                    checked::checkIterator(n2C != nullptr);
                    local5.field_0.address = addressOf(n2C);
                    exe::STL_BitIterator_Advance(&local5, value2);
                    child_4 = local5.field_4.get();
                    const u32 owner = local5.field_0.address;
                    if (!owner) {
                        checked::checkIterator(false);
                        checked::checkIterator(false);
                    }
                    checked::checkIterator(owner && child_4);
                    const u32 first = at<u32>(owner, 8);
                    checked::checkIteratorRange(first, at<u32>(owner, 12));
                    checked::checkIterator(local5.field_8 + (u32(s32(addressOf(child_4) - first) >> 2) << 5) < at<u32>(owner, 0));
                    yes = (*child_4 & (1u << s32(local5.field_8 & 0x1Fu))) != 0;
                    if (yes) callVirtual(writer, 3, {0, kText_reverse, 3, yes});
                    callVirtual(writer, 2);
                }
                value += 20;
                ++value2;
                if (value >= 40) break;
                child_02 = local3.field_4.get();
            }
            callVirtual(writer, 2);
            exe::function_552DB0(&local3);
            child_02 = local3.field_4.get();
            child_0 = local4.field_4.get();
            child_04 = local3.field_0.get();
        }
        callVirtual(writer, 2);
        callVirtual(writer, 1, {0, kText_sensitivitySettings});
        auto* object4 = &child_0->field_38;
        auto* child_03 = child_0->field_38.field_4->field_0.get();
        bsp.order.address = addressOf(child_03);
        bsp.model.address = addressOf(object4);
        for (;;) {
            bsp.count.address = object4->field_4.address;
            checked::checkIteratorOwner(bsp.model.address, addressOf(object4));
            if (child_03 == bsp.count.get()) break;
            checked::checkIteratorNode(bsp.model.address, addressOf(child_03));
            x_14 = child_03->field_14;
            local2.field_0 = 2;
            local2.field_4 = bitsOf(x_14);
            checked::checkIterator(addressOf(child_03) != at<u32>(bsp.model.address, 4));
            local.field_0 = 0;
            value_102 = child_03->field_10;
            if (value_102 == 0) value_102 = game::exe::var::data::data_E198EC;
            local.field_4 = value_102;
            callVirtual(writer, 3, {local.field_0, local.field_4, local2.field_0, local2.field_4});
            exe::increment_native_soldier_loop_iterator(&bsp);
            child_03 = bsp.order.get();
        }
        callVirtual(writer, 2);
        callVirtual(writer, 2);
        exe::STL_InputDeviceIterator_Next(&local4);
        child_0 = local4.field_4.get();
    }
}

// 6ABA50
// to polish: long
void InputSettings_ReadKeyboardArchive(InputSettings* self, Object_17* reader) {
    Object_21 local4{};
    local4.field_0.address = addressOf(reader);
    auto* child_18 = &self->field_8;
    self->field_5 = 1;
    auto* child_0 = child_18->field_4->field_0.get();
    auto* child_02 = local4.field_0.get();
    Object_20 local3{};
    local3.field_1C.address = addressOf(child_0);
    local3.field_18.address = addressOf(child_18);
    Object_18 local{};
    Object_19 local2{};
    s32 value{};
    Object_22* object{};
    Object_11* child_8{};
    Object_23* object2{};
    Object_24* object3{};
    Object_11* count{};
    s32 value_4{};
    u32 value_C3{};
    Object_11* child_C{};
    Object_16* child_4{};
    s32 value_10{};
    Object_11* child_82{};
    Object_23* n2C{};
    s32 value_42{};
    s32 value_102{};
    Object_11* child_83{};
    s32 value2{};
    u32 value_C4{};
    for (;;) {
        auto* child_42 = self->field_8.field_4.get();
        checked::checkIteratorOwner(addressOf(child_18), addressOf(&self->field_8));
        if (child_0 == child_42) {
            exe::InputSettings_ApplyKeyboardBindings(self);
            return;
        }
        checked::checkIteratorNode(addressOf(child_18), addressOf(child_0));
        local2.field_0 = 0;
        s32 value_103 = child_0->field_10;
        if (value_103 == 0) value_103 = game::exe::var::data::data_E198EC;
        local2.field_4 = value_103;
        if (callVirtual<bool>(child_02, 5, {local2.field_0, local2.field_4})) {
            checked::checkIterator(addressOf(child_0) != at<u32>(child_18, 4));
            local2.field_0 = 0;
            s32 value_104 = child_0->field_10;
            if (value_104 == 0) value_104 = game::exe::var::data::data_E198EC;
            local2.field_4 = value_104;
            callVirtual(child_02, 1, {local2.field_0, local2.field_4});
            checked::checkIterator(addressOf(child_0) != at<u32>(child_18, 4));
            callVirtual(child_02, 1, {0, kText_inputSettings});
            auto* child_03 = child_0->field_24->field_0.get();
            void* child_05 = &child_0->field_20;
            local3.field_10.field_4.address = addressOf(child_03);
            local3.field_10.field_0.address = addressOf(child_05);
            for (;;) {
                local3.field_20.particles.address = child_0->field_24.address;
                checked::checkIteratorOwner(addressOf(child_05), addressOf(child_0) + 32);
                if (child_03 == local3.field_20.particles.get()) break;
                checked::checkIteratorNode(addressOf(child_05), addressOf(child_03));
                local2.field_0 = 0;
                value_42 = child_03->field_C.field_4;
                if (value_42 == 0) value_42 = game::exe::var::data::data_E198EC;
                local2.field_4 = value_42;
                if (callVirtual<bool>(child_02, 5, {local2.field_0, local2.field_4})) {
                    checked::checkIterator(addressOf(child_03) != at<u32>(local3.field_10.field_0.address, 4));
                    local2.field_0 = 0;
                    value_4 = child_03->field_C.field_4;
                    if (value_4 == 0) value_4 = game::exe::var::data::data_E198EC;
                    local2.field_4 = value_4;
                    callVirtual(child_02, 1, {local2.field_0, local2.field_4});
                    value2 = 0;
                    value = 0;
                    do {
                        if (!callVirtual<bool>(child_02, 5, {1, value2})) {
                            local3.field_4C = 0;
                            checked::checkIterator(addressOf(child_03) != at<u32>(local3.field_10.field_0.address, 4));
                            checked::checkIndex<20>(advance(child_03, 20), value2);
                            object = pointer<Object_22>(child_03->field_C.field_C + value);
                            object->field_0 = -1;
                            object->field_4 = 0;
                            object->field_8 = 0;
                            object->field_C = -1;
                            object->field_10 = at<s32>(&local3, 76);
                        }
                        else {
                            callVirtual(child_02, 1, {1, value2});
                            checked::checkIterator(addressOf(child_03) != at<u32>(local3.field_10.field_0.address, 4));
                            checked::checkIndex<20>(advance(child_03, 20), value2);
                            object3 = pointer<Object_24>(child_03->field_C.field_C + value);
                            callVirtual(child_02, 4, {0, kText_deviceType, 1, &local3});
                            object3->field_0 = local3.field_0;
                            callVirtual(child_02, 4, {0, kText_deviceIdx, 1, &local3.field_4});
                            object3->field_4 = local3.field_4;
                            callVirtual(child_02, 4, {0, kText_key, 1, &local3.field_8});
                            object3->field_C = local3.field_8;
                            // memreview: a damaged or edited profile ("keyboardSetup"): what is no device or no key of the keyboard is not bound
                            if (u32(object3->field_0) > 2u || (object3->field_0 == 0 && u32(object3->field_C) > 255u)) { object3->field_0 = -1; object3->field_C = -1; }
                            callVirtual(child_02, 3, {0, kText_slider, 3, &object3->field_10, 3, 0});
                            callVirtual(child_02, 3, {0, kText_reverse, 3, &local4, 3, 0});
                            checked::checkIterator(addressOf(child_03) != at<u32>(local3.field_10.field_0.address, 4));
                            n2C = as<Object_23>(exe::STL_BitVectorMap_Index_N2C(&local3.field_1C->field_80, &child_03->field_C));
                            child_83 = n2C->field_8.get();
                            checked::checkIteratorRange(addressOf(child_83), at<u32>(n2C, 12));
                            checked::checkIterator(n2C != nullptr);
                            local3.field_20.count.address = addressOf(child_83);
                            local3.field_38 = 0u;
                            checked::checkIterator(n2C != nullptr);
                            at<s32>(&local3.field_20, 16) = addressOf(n2C);
                            exe::STL_BitIterator_Advance(advance(&local3.field_20, 16), value2);
                            object2 = pointer<Object_23>(at<s32>(&local3.field_20, 16));
                            if (!object2) {
                                checked::checkIterator(false);
                                checked::checkIterator(false);
                            }
                            count = as<Object_11>(local3.field_20.count.get());
                            if (part<u8>(local4.field_0, 0) == 0) {
                                checked::checkIterator(object2 && count);
                                child_82 = object2->field_8.get();
                                value_C3 = object2->field_C;
                                local3.field_C.address = addressOf(child_82);
                                checked::checkIteratorRange(addressOf(child_82), value_C3);
                                checked::checkIterator(local3.field_38 + (u32(s32(addressOf(count) - addressOf(child_82)) >> 2) << 5) < at<u32>(object2, 0));
                                count->field_0 = count->field_0 & ~s32(1u << s32(local3.field_38 & 0x1Fu));
                                callVirtual(child_02, 2);
                            }
                            else {
                                checked::checkIterator(object2 && count);
                                child_8 = object2->field_8.get();
                                value_C4 = object2->field_C;
                                local3.field_C.address = addressOf(child_8);
                                checked::checkIteratorRange(addressOf(child_8), value_C4);
                                checked::checkIterator(local3.field_38 + (u32(s32(addressOf(count) - addressOf(child_8)) >> 2) << 5) < at<u32>(object2, 0));
                                count->field_0 = count->field_0 | (1u << s32(local3.field_38 & 0x1Fu));
                                callVirtual(child_02, 2);
                            }
                        }
                        ++value2;
                        value += 20;
                    } while (value < 40);
                    callVirtual(child_02, 2);
                    child_0 = local3.field_1C.get();
                }
                exe::function_552DB0(&local3.field_10);
                child_03 = local3.field_10.field_4.get();
                child_05 = local3.field_10.field_0.get();
            }
            callVirtual(child_02, 2);
            callVirtual(child_02, 1, {0, kText_sensitivitySettings});
            auto* child_04 = child_0->field_38.field_4->field_0.get();
            auto* model = &child_0->field_38;
            local3.field_C.address = addressOf(model);
            local3.field_20.order.address = addressOf(child_04);
            local3.field_20.model.address = addressOf(model);
            for (;;) {
                child_C = local3.field_C.get();
                child_4 = child_C->field_4.get();
                checked::checkIteratorOwner(addressOf(model), addressOf(child_C));
                if (child_04 == child_4) break;
                checked::checkIteratorNode(addressOf(model), addressOf(child_04));
                local2.field_0 = 0;
                value_102 = child_04->field_10;
                if (value_102 == 0) value_102 = game::exe::var::data::data_E198EC;
                local2.field_4 = value_102;
                if (callVirtual<bool>(child_02, 5, {local2.field_0, local2.field_4})) {
                    checked::checkIterator(addressOf(child_04) != at<u32>(model, 4));
                    local2.field_0 = 2;
                    local2.field_4 = addressOf(&child_04->field_14);
                    checked::checkIterator(addressOf(child_04) != at<u32>(model, 4));
                    local.field_0 = 0;
                    value_10 = child_04->field_10;
                    if (value_10 == 0) value_10 = game::exe::var::data::data_E198EC;
                    local.field_4 = value_10;
                    callVirtual(child_02, 4, {local.field_0, local.field_4, local2.field_0, local2.field_4});
                }
                exe::increment_native_soldier_loop_iterator(&local3.field_20);
                child_04 = local3.field_20.order.get();
                model = local3.field_20.model.get();
            }
            callVirtual(child_02, 2);
            callVirtual(child_02, 2);
        }
        exe::STL_InputDeviceIterator_Next(&local3.field_18);
        child_0 = local3.field_1C.get();
        child_18 = local3.field_18.get();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::InputSettings_WriteControlPreset), "auto_camera_and_input", "InputSettings_WriteControlPreset", GAME_MEMBER(InputSettings_WriteControlPreset)},
    {EXE_ROW(fn::mission::readKeyboard), "auto_camera_and_input", "InputSettings_ReadKeyboardArchive", GAME_MEMBER(InputSettings_ReadKeyboardArchive)},
};
extern "C" const x32::Fn k3a_006ABA50 = GAME_MEMBER(InputSettings_ReadKeyboardArchive); extern "C" void k3_006ABA50(x32::Cpu& c) { k3a_006ABA50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
