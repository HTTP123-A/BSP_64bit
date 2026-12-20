// xmenu661b50y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu661b50y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu661b50y {
namespace {
// 661B50
// to polish: block left with break
void HudSupportManager_StepSlotRingScroll(HudSupportManager* self, float dt) {
    const float x_2BC = self->field_2BC;
    String string{};
    string.length = bitsOf(x_2BC);
    if (x_2BC != 0.0f) {
        const float x = floatOf(string.length) - dt * 4.0f;
        self->field_2BC = x;
        if (0.0f > x) self->field_2BC = 0.0f;
        String string2{};
        do {
            auto* guiWidget_148 = self->guiWidget_148.get();
            const float x_2BC2 = self->field_2BC;
            s32 length2{};
            char* characters{};
            if (self->field_154 == 0) {
                const float x2 = (5.0f - x_2BC2) * self->field_2A8 + self->field_2A4;
                callVirtual(guiWidget_148, 17 /* SetRotate */, {x2});
                const float x3 = -self->field_2A4 - (5.0f - self->field_2BC) * self->field_2A8;
                callVirtual(self->field_14C.get(), 17, {x3});
                exe::HudRadialIcon_SetLargeIconAlpha(self->guiWidget_148, self->field_2BC);
                auto* object = &self->field_BC;
                float x4 = (1.0f - self->field_2BC) * self->field_2A8;
                s32 value = 4;
                s32 value2{};
                for (;;) {
                    Object_5* object2 = pointer<Object_5>(at<s32>(object, -16));
                    string.length = bitsOf(self->field_2A4 + x4);
                    callVirtual(object2, 17, {string.length});
                    auto* child_0 = object->field_0.get();
                    string.length = bitsOf(-self->field_2A4 - x4);
                    callVirtual(child_0, 17, {string.length});
                    object = advance(object, 4);
                    value2 = value - 1;
                    x4 += self->field_2A8;
                    if (value == 1) break;
                    value = value2;
                }
                exe::HudRadialIcon_SetLargeIconAlpha(self->guiWidget_AC, 1.0f - self->field_2BC);
                auto* child_02 = (*self->field_3E4.get()).get();
                if (self->field_2C4 > 0) {
                    do {
                        checked::checkIterator(addressOf(child_02) != self->field_3E4.address);
                        child_02 = child_02->field_0.get();
                        ++value2;
                    } while (value2 < self->field_2C4);
                }
                checked::checkIterator(addressOf(child_02) != self->field_3E4.address);
                if (child_02->field_14 != 0 || !(1.0f - self->field_2BC > 0.6f)) break;
                string2.construct(pointer<char>(kText_icon_L_Icon));
                callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_AC, &string2, 1), 19, {s32(floatBits(0.6f))});
                characters = string2.characters.get();
                if (!characters) break;
                length2 = string2.length;
            }
            else {
                callVirtual(guiWidget_148, 17 /* SetRotate */, {x_2BC2 * self->field_2A8 + self->field_2A4});
                const float x5 = -self->field_2A4 - self->field_2BC * self->field_2A8;
                callVirtual(self->field_14C.get(), 17, {x5});
                exe::HudRadialIcon_SetLargeIconAlpha(self->guiWidget_148, self->field_2BC);
                auto* object3 = &self->field_BC;
                float x6 = (self->field_2BC + 1.0f) * self->field_2A8;
                s32 value3 = 4;
                s32 value4{};
                for (;;) {
                    Object_5* object4 = pointer<Object_5>(at<s32>(object3, -16));
                    string.length = bitsOf(self->field_2A4 + x6);
                    callVirtual(object4, 17, {string.length});
                    auto* child_03 = object3->field_0.get();
                    string.length = bitsOf(-self->field_2A4 - x6);
                    callVirtual(child_03, 17, {string.length});
                    object3 = advance(object3, 4);
                    value4 = value3 - 1;
                    x6 += self->field_2A8;
                    if (value3 == 1) break;
                    value3 = value4;
                }
                exe::HudRadialIcon_SetLargeIconAlpha(self->guiWidget_B8, 1.0f - self->field_2BC);
                auto* child_04 = (*self->field_3E4.get()).get();
                if (self->field_2C4 > 0) {
                    do {
                        checked::checkIterator(addressOf(child_04) != self->field_3E4.address);
                        child_04 = child_04->field_0.get();
                        ++value4;
                    } while (value4 < self->field_2C4);
                }
                checked::checkIterator(addressOf(child_04) != self->field_3E4.address);
                if (child_04->field_14 != 0 || !(1.0f - self->field_2BC > 0.6f)) break;
                string.construct(pointer<char>(kText_icon_L_Icon));
                callVirtual(exe::GuiWidget_FindChildByName(self->guiWidget_B8, &string, 1), 19, {s32(floatBits(0.6f))});
                characters = string.characters.get();
                if (!characters) break;
                length2 = string.length;
            }
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(length2 + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        } while (false);
        if (self->field_2BC == 0.0f) {
            auto* guiWidget_1482 = self->guiWidget_148.get();
            if (guiWidget_1482) callVirtual(guiWidget_1482, 1 /* Provisional */, {1});
            self->field_2C1 = 0;
            callVirtual(self->field_F8.get(), 13, {1});
            callVirtual(self->field_FC.get(), 13, {1});
        }
    }
}

// 6A51C0
void InputSettings_WriteKeyboardArchive(InputSettings* self, Object_12* writer) {
    auto* object = &self->field_8;
    auto* child_0 = object->field_4->field_0.get();
    Object_16 local4{};
    local4.field_4.address = addressOf(child_0);
    local4.field_0.address = addressOf(object);
    Object_13 local{};
    Object_14 local2{};
    Object_15 local3{};
    TaggedValue taggedValue{};
    TaggedValue taggedValue2{};
    BSP bsp{};
    Object_19 local5{};
    Object_19 local6{};
    Object_20 local7{};
    Object_23* child_4{};
    s32 value_10{};
    u32* child_8{};
    s32 value{};
    Object_24* n2C{};
    Object_25* object2{};
    u32* child_82{};
    s32 value_102{};
    Object_24* child_03{};
    s32 value2{};
    float x_14{};
    void* p{};
    u32* child_42{};
    s32 value_103{};
    for (;;) {
        local6.field_10.address = object->field_4.address;
        checked::checkIteratorOwner(local4.field_0.address, addressOf(object));
        if (child_0 == local6.field_10.get()) return;
        checked::checkIteratorNode(local4.field_0.address, addressOf(child_0));
        local2.field_0 = 0;
        s32 value_104 = child_0->field_10;
        if (value_104 == 0) value_104 = game::exe::var::data::data_E198EC;
        local2.field_4 = value_104;
        callVirtual(writer, 1, {local2.field_0, local2.field_4});
        checked::checkIterator(addressOf(child_0) != at<u32>(local4.field_0.address, 4));
        callVirtual(writer, 1, {0, kText_inputSettings});
        auto* child_02 = child_0->field_24->field_0.get();
        void* child_05 = &child_0->field_20;
        local3.field_4.address = addressOf(child_02);
        local3.field_0.address = addressOf(child_05);
        for (;;) {
            p = &child_0->field_20;
            local6.field_18.address = child_0->field_24.address;
            checked::checkIteratorOwner(addressOf(child_05), addressOf(p));
            if (child_02 == local6.field_18.get()) break;
            checked::checkIteratorNode(addressOf(child_05), addressOf(child_02));
            local2.field_0 = 0;
            value_10 = child_02->field_10;
            if (value_10 == 0) value_10 = game::exe::var::data::data_E198EC;
            local2.field_4 = value_10;
            callVirtual(writer, 1, {local2.field_0, local2.field_4});
            value2 = 0;
            value = 0;
            for (;;) {
                checked::checkIterator(addressOf(child_02) != at<u32>(local3.field_0.address, 4));
                checked::checkIndex<20>(advance(child_02, 0x14), value2);
                object2 = pointer<Object_25>(u32(child_02->field_18) + u32(value));
                if (object2->field_0 != -1) {
                    callVirtual(writer, 1, {1, value2});
                    callVirtual(writer, 3, {0, kText_deviceType, 1, object2->field_0});
                    callVirtual(writer, 3, {0, kText_deviceIdx, 1, object2->field_4});
                    callVirtual(writer, 3, {0, kText_key, 1, object2->field_C});
                    local5.field_0 = 3;
                    taggedValue.tag = 3;
                    value_102 = object2->field_10;
                    local5.field_4 = 0;
                    taggedValue.value = u8(value_102);
                    if (!exe::TaggedValue_Equals(&taggedValue, &local5)) {
                        callVirtual(writer, 3, {0, kText_slider, taggedValue.tag, at<s32>(&taggedValue, 4)});
                    }
                    child_4 = local3.field_4.get();
                    checked::checkIterator(addressOf(child_4) != at<u32>(local3.field_0.address, 4));
                    n2C = exe::STL_BitVectorMap_Index_N2C(&local4.field_4->field_80, &child_4->field_C);
                    child_82 = n2C->field_8.get();
                    checked::checkIteratorRange(addressOf(child_82), n2C->field_C);
                    checked::checkIterator(n2C != nullptr);
                    local7.field_4.address = addressOf(child_82);
                    local7.field_8 = 0u;
                    checked::checkIterator(n2C != nullptr);
                    local7.field_0.address = addressOf(n2C);
                    exe::STL_BitIterator_Advance(&local7, value2);
                    child_03 = local7.field_0.get();
                    child_42 = local7.field_4.get();
                    if (!child_03) {
                        checked::checkIterator(false);
                        checked::checkIterator(false);
                    }
                    checked::checkIterator(child_03 && child_42);
                    child_8 = child_03->field_8.get();
                    checked::checkIteratorRange(addressOf(child_8), child_03->field_C);
                    const u32 bit = (u32(s32(addressOf(child_42) - addressOf(child_8)) >> 2) << 5) + local7.field_8;
                    checked::checkIterator(bit < at<u32>(child_03, 0));
                    local6.field_0 = 3;
                    taggedValue2.tag = 3;
                    local6.field_4 = 0;
                    taggedValue2.value = (*child_42 & (1u << s32(local7.field_8 & 0x1Fu))) != 0;
                    if (!exe::TaggedValue_Equals(&taggedValue2, &local6)) {
                        callVirtual(writer, 3, {0, kText_reverse, taggedValue2.tag, at<s32>(&taggedValue2, 4)});
                    }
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
            child_05 = local3.field_0.get();
        }
        callVirtual(writer, 2);
        callVirtual(writer, 1, {0, kText_sensitivitySettings});
        auto* object3 = &child_0->field_38;
        auto* child_04 = child_0->field_38.field_4->field_0.get();
        bsp.order.address = addressOf(child_04);
        bsp.model.address = addressOf(object3);
        for (;;) {
            local6.field_20.address = object3->field_4.address;
            checked::checkIteratorOwner(bsp.model.address, addressOf(object3));
            if (child_04 == local6.field_20.get()) break;
            checked::checkIteratorNode(bsp.model.address, addressOf(child_04));
            x_14 = child_04->field_14;
            local2.field_0 = 2;
            local2.field_4 = bitsOf(x_14);
            checked::checkIterator(addressOf(child_04) != at<u32>(bsp.model.address, 4));
            local.field_0 = 0;
            value_103 = child_04->field_10;
            if (value_103 == 0) value_103 = game::exe::var::data::data_E198EC;
            local.field_4 = value_103;
            callVirtual(writer, 3, {local.field_0, local.field_4, local2.field_0, local2.field_4});
            exe::increment_native_soldier_loop_iterator(&bsp);
            child_04 = bsp.order.get();
        }
        callVirtual(writer, 2);
        callVirtual(writer, 2);
        exe::STL_InputDeviceIterator_Next(&local4);
        child_0 = local4.field_4.get();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudSupportManager_StepSlotRingScroll), "auto_menu", "HudSupportManager_StepSlotRingScroll", GAME_MEMBER(HudSupportManager_StepSlotRingScroll)},
    {EXE_ROW(fn::mission::writeKeyboard), "auto_menu", "InputSettings_WriteKeyboardArchive", GAME_MEMBER(InputSettings_WriteKeyboardArchive)},
};
extern "C" const x32::Fn k3a_006A51C0 = GAME_MEMBER(InputSettings_WriteKeyboardArchive); extern "C" void k3_006A51C0(x32::Cpu& c) { k3a_006A51C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
