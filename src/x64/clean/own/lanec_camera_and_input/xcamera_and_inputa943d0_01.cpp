// xcamera_and_inputa943d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputa943d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_inputa943d0 {
namespace {
// A943D0
InputDevice* InputDevice_Construct(InputDevice* self) {
    self->assignedSlot = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->assignedSlot = kTable_CG;
    std::memset(&self->field_C, 0, 256u);
    std::memset(&self->field_10C, 0, 256u);
    return self;
}

// A95BD0
s32 GamepadInputDevice_GetClass() {
    return 2;
}

// A96350
s32 KeyboardDevice_Class() {
    return 0;
}

// A96370
KeyboardInputDevice* function_A96370(KeyboardInputDevice* self, u32 arg1) {
    self->assignedSlot = kTable_CG;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// A97220
bool TextListenerBase_Slot00NoOp(u32, u32) {
    return false;
}

// A974D0
s32 function_A974D0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// A99150
JoystickObject* JoystickObject_InitializeName_Provisional(JoystickObject* self) {
    self->name = 0;
    self->field_4 = 0;
    return self;
}

// A99160
void JoystickObject_DestroyName_Provisional(JoystickObject* self) {
    as<String>(self)->destroy();
}

// A9A0F0
s32 MouseDevice_Class() {
    return 1;
}

// A9A110
MouseDevice* function_A9A110(MouseDevice* self, u32 arg1) {
    self->field_0 = kTable_CG;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// A9A390
MouseInputDevice* CG_scalar_deleting_dtor(MouseInputDevice* self, u32 arg1) {
    self->assignedSlot = kTable_CG;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// A9A5F0
s32 XInputDevice_IdentifierZero() {
    return 0;
}

// A9AC00
void GuiWidget_BasePostConstructReturn() {

}

// A9AC30
void GuiListbox_ConstructedNoOp() {

}

// A9E100
void GuiWidget_BaseVisibilityChangedNoOp(u32) {

}

// A9E120
void GuiWidget_BaseBounds64(u32, u32, u32, u32) {

}

// AA1D00
s32 STL_GuiIconStateVector_Size(Object_8* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 6;
    return 0;
}

// AA1E60
void STL_rotate_ptr(Object_9* self, s32 extra, Object_9* object, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 2;
    const s32 value2 = s32(addressOf(object) - addressOf(self)) >> 2;
    s32 value3{};
    if (value == 0) {
        value3 = value2;
    }
    else {
        s32 value4 = value2;
        value3 = value;
        for (;;) {
            const s32 value5 = value4 % value3;
            if (value5 == 0) break;
            value4 = value3;
            value3 = value5;
        }
    }
    if (value3 < value2 && value3 > 0) {
        auto* object2 = self + value3;
        s32 value6{};
        Object_9* object3{};
        do {
            const s32 value_0 = object2->field_0;
            auto* object4 = object2 + value;
            if (object4 == object) object4 = self;
            if (object4 == object2) {
                object4 = object2;
            }
            else {
                auto* object5 = object2;
                for (;;) {
                    object5->field_0 = object4->field_0;
                    value6 = s32(addressOf(object) - addressOf(object4)) >> 2;
                    object3 = value >= value6 ? self + value - value6 : object4 + value;
                    if (object3 == object2) break;
                    object5 = object4;
                    object4 = object3;
                }
            }
            --value3;
            --object2;
            object4->field_0 = value_0;
        } while (value3 > 0);
    }
}

// AA2A30
void STL_Med3_WidgetByName(s32* self, s32* to, s32* to2, s32 arg2) {
    s32 local{};
    local = arg2;
    if (exe::GuiWidget_NameLess(to, self)) {
        const s32 to3 = *to;
        *to = *self;
        *self = to3;
    }
    if (exe::GuiWidget_NameLess(to2, to)) {
        const s32 to22 = *to2;
        *to2 = *to;
        *to = to22;
    }
    if (exe::GuiWidget_NameLess(to, self)) {
        const s32 to4 = *to;
        *to = *self;
        *self = to4;
    }
}

// AA2C80
// to polish: 4 places without a name, block left with break
void STL_insertion_sort(Object_10* self, Object_10* object, u32) {
    if (self != object) {
        auto* object2 = as<Object_10>(&self->field_4);
        auto* object3 = as<Object_10>(&object2->field_4);
        s32 stricmp{};
        Object_10* object4{};
        Object_11* result{};
        s32 stricmp2{};
        Object_10* object5{};
        Object_12* result2{};
        Object_13* result3{};
        Object_14* result4{};
        for (; object2 != object; object2 = advance(object2, 4)) {
            bool leave = false;
            do {
                result = callVirtual<Object_11*>(self->field_0.get(), 10);
                result2 = callVirtual<Object_12*>(object2->field_0.get(), 10);
                if (result2->field_0 == 0) {
                    stricmp = result->field_0 != 0 ? -1 : 0;
                }
                else {
                    if (result->field_0 == 0) {
                        object5 = object2;
                        break;
                    }
                    stricmp = exe::stricmp(result2->field_4, result->field_4);
                }
                if (stricmp < 0) {
                    if (self == object2 || object2 == object3) {
                        leave = true;
                        break;
                    }
                    exe::STL_rotate_ptr(self, object2, object3, 0, 0);
                    leave = true;
                    break;
                }
                object5 = object2;
            } while (false);
            if (!leave) {
                for (;;) {
                    object4 = advance(object5, -4);
                    result3 = callVirtual<Object_13*>(pointer<void>(at<s32>(object5, -4)), 10);
                    result4 = callVirtual<Object_14*>(object2->field_0.get(), 10);
                    if (result4->field_0 == 0) {
                        stricmp2 = result3->field_0 != 0 ? -1 : 0;
                    }
                    else {
                        if (result3->field_0 == 0) break;
                        stricmp2 = exe::stricmp(result4->field_4, result3->field_4);
                    }
                    if (stricmp2 >= 0) break;
                    object5 = object4;
                }
                if (object5 != object2 && object2 != object3) exe::STL_rotate_ptr(object5, object2, object3, 0, 0);
            }
            object3 = advance(object3, 4);
        }
    }
}

// AA2D90
void STL_Median_WidgetByName(s32 value, s32 extra, s32 arg1, s32 arg2) {
    const s32 value2 = arg1 - value >> 2;
    if (value2 <= 40) {
        exe::STL_Med3_WidgetByName(value, extra, arg1, arg2);
        return;
    }
    const s32 value3 = value2 + 1;
    const s32 value4 = value3 + s32((value3 >> 31) & 7) >> 3;
    const s32 value5 = value4 * 8;
    const s32 value6 = value4 * 4;
    const s32 value7 = value6 + value;
    exe::STL_Med3_WidgetByName(value, value7, value5 + value, arg2);
    exe::STL_Med3_WidgetByName(extra - value6, extra, value6 + extra, arg2);
    const s32 value8 = arg1 - value6;
    exe::STL_Med3_WidgetByName(arg1 - value5, value8, arg1, arg2);
    exe::STL_Med3_WidgetByName(value7, extra, value8, arg2);
}

// AA2E30
// to polish: 4 places without a name, block left with break
void STL_AdjustHeap_WidgetByName(Object_15* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        s32 stricmp{};
        Object_16* result{};
        Object_17* result2{};
        for (;;) {
            do {
                result = callVirtual<Object_16*>(pointer<void>(at<s32>(self, value * 4 + -4)), 10);
                result2 = callVirtual<Object_17*>(self->items_0[value].get(), 10);
                if (result2->field_0 == 0) {
                    stricmp = result->field_0 != 0 ? -1 : 0;
                }
                else {
                    if (result->field_0 == 0) {
                        value2 = value;
                        break;
                    }
                    stricmp = exe::stricmp(result2->field_4, result->field_4);
                }
                value2 = stricmp >= 0 ? value : value - 1;
            } while (false);
            self->items_0[value3].address = self->items_0[value2].address;
            value = value2 * 2 + 2;
            if (value >= arg1) break;
            value3 = value2;
        }
        yes = value != arg1;
    }
    if (!yes) {
        self->items_0[value2].address = at<s32>(self, arg1 * 4 + -4);
        value2 = arg1 - 1;
    }
    exe::STL_PushHeap_WidgetByName(self, value2, extra, arg2, arg3);
}

// AA34A0
// to polish: 22 places without a name, block left with break, long
void STL_UnguardedPartition_WidgetByName(Object_18* self, Object_19* object, Object_20* object2, s32 arg2) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) >> 2;
    auto* object3 = advance(object, (value - (value >> 31) >> 1) * 4);
    exe::STL_Median_WidgetByName(object, object3, advance(object2, -4), arg2);
    auto* object4 = as<Object_20>(&object3->field_4);
    Object_21* result{};
    s32 stricmp{};
    Object_22* result2{};
    s32 stricmp2{};
    Object_23* result3{};
    Object_24* result4{};
    for (; object < object3; object3 = advance(object3, -4)) {
        bool leave = false;
        do {
            result = callVirtual<Object_21*>(object3->field_0.get(), 10);
            result2 = callVirtual<Object_22*>(pointer<void>(at<s32>(object3, -4)), 10);
            if (result2->field_0 == 0) {
                stricmp2 = result->field_0 != 0 ? -1 : 0;
            }
            else {
                if (result->field_0 == 0) break;
                stricmp2 = exe::stricmp(result2->field_4, result->field_4);
            }
            if (stricmp2 < 0) {
                leave = true;
                break;
            }
        } while (false);
        if (leave) break;
        bool leave2 = false;
        do {
            result4 = callVirtual<Object_24*>(pointer<void>(at<s32>(object3, -4)), 10);
            result3 = callVirtual<Object_23*>(object3->field_0.get(), 10);
            if (result3->field_0 == 0) {
                stricmp = result4->field_0 != 0 ? -1 : 0;
            }
            else {
                if (result4->field_0 == 0) break;
                stricmp = exe::stricmp(result3->field_4, result4->field_4);
            }
            if (stricmp < 0) {
                leave2 = true;
                break;
            }
        } while (false);
        if (leave2) break;
    }
    Object_25* result5{};
    Object_26* result6{};
    Object_27* result7{};
    s32 stricmp3{};
    Object_28* result8{};
    s32 stricmp4{};
    for (; object4 < object2; ++object4) {
        bool leave3 = false;
        do {
            result5 = callVirtual<Object_25*>(object3->field_0.get(), 10);
            result7 = callVirtual<Object_27*>(object4->field_0.get(), 10);
            if (result7->field_0 == 0) {
                stricmp4 = result5->field_0 != 0 ? -1 : 0;
            }
            else {
                if (result5->field_0 == 0) break;
                stricmp4 = exe::stricmp(result7->field_4, result5->field_4);
            }
            if (stricmp4 < 0) {
                leave3 = true;
                break;
            }
        } while (false);
        if (leave3) break;
        bool leave4 = false;
        do {
            result8 = callVirtual<Object_28*>(object4->field_0.get(), 10);
            result6 = callVirtual<Object_26*>(object3->field_0.get(), 10);
            if (result6->field_0 == 0) {
                stricmp3 = result8->field_0 != 0 ? -1 : 0;
            }
            else {
                if (result8->field_0 == 0) break;
                stricmp3 = exe::stricmp(result6->field_4, result8->field_4);
            }
            if (stricmp3 < 0) {
                leave4 = true;
                break;
            }
        } while (false);
        if (leave4) break;
    }
    auto* object5 = object3;
    auto* object6 = object4;
    auto* object7 = object4;
    bool leave5{};
    s32 stricmp5{};
    Object_29* result9{};
    s32 stricmp6{};
    s32 stricmp7{};
    s32 stricmp8{};
    Object_30* result10{};
    Object_31* child_0{};
    Object_20* object8{};
    Object_32* result11{};
    Object_33* result12{};
    Object_31* object9{};
    Object_34* result13{};
    Object_35* result14{};
    bool leave6{};
    bool leave7{};
    Object_36* result15{};
    Object_37* result16{};
    bool leave8{};
    for (;;) {
        if (object4 < object2) {
            do {
                leave7 = false;
                leave6 = false;
                do {
                    result11 = callVirtual<Object_32*>(object4->field_0.get(), 10);
                    result9 = callVirtual<Object_29*>(object3->field_0.get(), 10);
                    if (result9->field_0 == 0) {
                        stricmp5 = result11->field_0 != 0 ? -1 : 0;
                    }
                    else {
                        if (result11->field_0 == 0) break;
                        stricmp5 = exe::stricmp(result9->field_4, result11->field_4);
                    }
                    if (stricmp5 < 0) {
                        leave6 = true;
                        break;
                    }
                } while (false);
                if (!leave6) {
                    do {
                        result10 = callVirtual<Object_30*>(object3->field_0.get(), 10);
                        result16 = callVirtual<Object_37*>(object4->field_0.get(), 10);
                        if (result16->field_0 == 0) {
                            stricmp6 = result10->field_0 != 0 ? -1 : 0;
                        }
                        else {
                            if (result10->field_0 == 0) break;
                            stricmp6 = exe::stricmp(result16->field_4, result10->field_4);
                        }
                        if (stricmp6 < 0) {
                            leave7 = true;
                            break;
                        }
                    } while (false);
                    if (!leave7) {
                        object8 = advance(object7, 4);
                        child_0 = object7->field_0.get();
                        object7->field_0.address = object4->field_0.address;
                        object4->field_0.address = addressOf(child_0);
                        object7 = object8;
                    }
                }
                if (leave7) break;
                ++object4;
            } while (object4 < object2);
            object6 = object7;
        }
        bool yes = object5 != object;
        if (object5 > object) {
            do {
                leave8 = false;
                leave5 = false;
                do {
                    result12 = callVirtual<Object_33*>(object3->field_0.get(), 10);
                    result13 = callVirtual<Object_34*>(pointer<void>(at<s32>(object5, -4)), 10);
                    if (result13->field_0 == 0) {
                        stricmp7 = result12->field_0 != 0 ? -1 : 0;
                    }
                    else {
                        if (result12->field_0 == 0) break;
                        stricmp7 = exe::stricmp(result13->field_4, result12->field_4);
                    }
                    if (stricmp7 < 0) {
                        leave5 = true;
                        break;
                    }
                } while (false);
                if (!leave5) {
                    do {
                        result15 = callVirtual<Object_36*>(pointer<void>(at<s32>(object5, -4)), 10);
                        result14 = callVirtual<Object_35*>(object3->field_0.get(), 10);
                        if (result14->field_0 == 0) {
                            stricmp8 = result15->field_0 != 0 ? -1 : 0;
                        }
                        else {
                            if (result15->field_0 == 0) break;
                            stricmp8 = exe::stricmp(result14->field_4, result15->field_4);
                        }
                        if (stricmp8 < 0) {
                            leave8 = true;
                            break;
                        }
                    } while (false);
                    if (!leave8) {
                        object9 = pointer<Object_31>(at<s32>(object3, -4));
                        object3 = advance(object3, -4);
                        object3->field_0.address = at<s32>(object5, -4);
                        at<s32>(object5, -4) = addressOf(object9);
                    }
                }
                if (leave8) break;
                object5 = advance(object5, -4);
            } while (object < object5);
            yes = object5 != object;
            object6 = object7;
        }
        if (yes) {
            object5 = advance(object5, -4);
            if (object4 == object2) {
                object3 = advance(object3, -4);
                if (object5 != object3) {
                    auto* child_02 = object5->field_0.get();
                    object5->field_0.address = object3->field_0.address;
                    object3->field_0.address = addressOf(child_02);
                }
                auto* child_03 = object3->field_0.get();
                object7 = advance(object6, -4);
                object3->field_0.address = at<s32>(object6, -4);
                object7->field_0.address = addressOf(child_03);
                object6 = object7;
            }
            else {
                auto* child_04 = object4->field_0.get();
                object4->field_0.address = object5->field_0.address;
                object5->field_0.address = addressOf(child_04);
                ++object4;
            }
        }
        else {
            if (object4 == object2) {
                self->field_0.address = addressOf(object3);
                self->field_4.address = addressOf(object6);
                return;
            }
            if (object6 != object4) {
                auto* child_05 = object3->field_0.get();
                object3->field_0.address = object6->field_0.address;
                object6->field_0.address = addressOf(child_05);
            }
            auto* child_06 = object3->field_0.get();
            object3->field_0.address = object4->field_0.address;
            ++object6;
            object3 = advance(object3, 4);
            auto* object10 = advance(object4, 4);
            object4->field_0.address = addressOf(child_06);
            object4 = object10;
            object7 = object6;
        }
    }
}

// AA37D0
void STL_MakeHeap_WidgetByName(Object_38* self, s32 extra, s32 arg1, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 2;
    s32 value2 = value - (value >> 31) >> 1;
    if (value2 > 0) {
        for (;;) {
            const s32 value3 = value2 - 1;
            exe::STL_AdjustHeap_WidgetByName(self, value3, value, at<s32>(self, value2 * 4 + -4), arg1);
            if (value3 <= 0) break;
            value2 = value3;
        }
    }
}

// AA3D30
GuiNamedWidgetEntry* GuiNamedWidgetEntry_CopyConstruct(GuiNamedWidgetEntry* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->field_8 = at<s32>(string, 8);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::InputDevice_Construct), "lanec_camera_and_input", "InputDevice_Construct", GAME_MEMBER(InputDevice_Construct)},
    {EXE_ROW(fn::camera_and_input::GamepadInputDevice_GetClass), "lanec_camera_and_input", "GamepadInputDevice_GetClass", GAME_STDCALL(GamepadInputDevice_GetClass)},
    {EXE_ROW(fn::camera_and_input::KeyboardDevice_Class), "lanec_camera_and_input", "KeyboardDevice_Class", GAME_STDCALL(KeyboardDevice_Class)},
    {EXE_ROW(fn::camera_and_input::function_A96370), "lanec_camera_and_input", "function_A96370", GAME_MEMBER(function_A96370)},
    {EXE_ROW(fn::camera_and_input::TextListenerBase_Slot00NoOp), "lanec_camera_and_input", "TextListenerBase_Slot00NoOp", GAME_STDCALL(TextListenerBase_Slot00NoOp)},
    {EXE_ROW(fn::menu::fn_A974D0), "lanec_camera_and_input", "function_A974D0", GAME_MEMBER(function_A974D0)},
    {EXE_ROW(fn::camera::BSP_JoystickObject_InitializeName_Provisional), "lanec_camera_and_input", "JoystickObject_InitializeName_Provisional", GAME_MEMBER(JoystickObject_InitializeName_Provisional)},
    {EXE_ROW(fn::camera::BSP_JoystickObject_DestroyName_Provisional), "lanec_camera_and_input", "JoystickObject_DestroyName_Provisional", GAME_MEMBER(JoystickObject_DestroyName_Provisional)},
    {EXE_ROW(fn::camera_and_input::MouseDevice_Class), "lanec_camera_and_input", "MouseDevice_Class", GAME_STDCALL(MouseDevice_Class)},
    {EXE_ROW(fn::camera_and_input::function_A9A110), "lanec_camera_and_input", "function_A9A110", GAME_MEMBER(function_A9A110)},
    {EXE_ROW(fn::camera_and_input::CG_scalar_deleting_dtor), "lanec_camera_and_input", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::camera_and_input::XInputDevice_IdentifierZero), "lanec_camera_and_input", "XInputDevice_IdentifierZero", GAME_STDCALL(XInputDevice_IdentifierZero)},
    {EXE_ROW(fn::camera_and_input::GuiWidget_BasePostConstructReturn), "lanec_camera_and_input", "GuiWidget_BasePostConstructReturn", GAME_STDCALL(GuiWidget_BasePostConstructReturn)},
    {EXE_ROW(fn::camera_and_input::GuiListbox_ConstructedNoOp), "lanec_camera_and_input", "GuiListbox_ConstructedNoOp", GAME_STDCALL(GuiListbox_ConstructedNoOp)},
    {EXE_ROW(fn::camera_and_input::GuiWidget_BaseVisibilityChangedNoOp), "lanec_camera_and_input", "GuiWidget_BaseVisibilityChangedNoOp", GAME_STDCALL(GuiWidget_BaseVisibilityChangedNoOp)},
    {EXE_ROW(fn::camera_and_input::GuiWidget_BaseBounds64), "lanec_camera_and_input", "GuiWidget_BaseBounds64", GAME_STDCALL(GuiWidget_BaseBounds64)},
    {EXE_ROW(fn::hud::STL_GuiIconStateVector_Size), "lanec_camera_and_input", "STL_GuiIconStateVector_Size", GAME_MEMBER(STL_GuiIconStateVector_Size)},
    {EXE_ROW(fn::other::STL_rotate_ptr_00aa1e60), "lanec_camera_and_input", "STL_rotate_ptr", GAME_REGISTERS(STL_rotate_ptr)},
    {EXE_ROW(fn::hud::STL_Med3_WidgetByName_00aa2a30), "lanec_camera_and_input", "STL_Med3_WidgetByName", GAME_REGISTERS(STL_Med3_WidgetByName)},
    {EXE_ROW(fn::other::STL_insertion_sort_00aa2c80), "lanec_camera_and_input", "STL_insertion_sort", GAME_REGISTERS(STL_insertion_sort)},
    {EXE_ROW(fn::hud::STL_Median_WidgetByName_00aa2d90), "lanec_camera_and_input", "STL_Median_WidgetByName", GAME_REGISTERS(STL_Median_WidgetByName)},
    {EXE_ROW(fn::hud::STL_AdjustHeap_WidgetByName_00aa2e30), "lanec_camera_and_input", "STL_AdjustHeap_WidgetByName", GAME_REGISTERS(STL_AdjustHeap_WidgetByName)},
    {EXE_ROW(fn::hud::STL_UnguardedPartition_WidgetByName_00aa34a0), "lanec_camera_and_input", "STL_UnguardedPartition_WidgetByName", GAME_REGISTERS(STL_UnguardedPartition_WidgetByName)},
    {EXE_ROW(fn::hud::STL_MakeHeap_WidgetByName_00aa37d0), "lanec_camera_and_input", "STL_MakeHeap_WidgetByName", GAME_REGISTERS(STL_MakeHeap_WidgetByName)},
    {EXE_ROW(fn::camera_and_input::GuiNamedWidgetEntry_CopyConstruct), "lanec_camera_and_input", "GuiNamedWidgetEntry_CopyConstruct", GAME_MEMBER(GuiNamedWidgetEntry_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00A974D0 = GAME_MEMBER(function_A974D0); extern "C" void k3_00A974D0(x32::Cpu& c) { k3a_00A974D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA1D00 = GAME_MEMBER(STL_GuiIconStateVector_Size); extern "C" void k3_00AA1D00(x32::Cpu& c) { k3a_00AA1D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA1E60 = GAME_REGISTERS(STL_rotate_ptr); extern "C" void k3_00AA1E60(x32::Cpu& c) { k3a_00AA1E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA2A30 = GAME_REGISTERS(STL_Med3_WidgetByName); extern "C" void k3_00AA2A30(x32::Cpu& c) { k3a_00AA2A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA2C80 = GAME_REGISTERS(STL_insertion_sort); extern "C" void k3_00AA2C80(x32::Cpu& c) { k3a_00AA2C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA2D90 = GAME_REGISTERS(STL_Median_WidgetByName); extern "C" void k3_00AA2D90(x32::Cpu& c) { k3a_00AA2D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA2E30 = GAME_REGISTERS(STL_AdjustHeap_WidgetByName); extern "C" void k3_00AA2E30(x32::Cpu& c) { k3a_00AA2E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA34A0 = GAME_REGISTERS(STL_UnguardedPartition_WidgetByName); extern "C" void k3_00AA34A0(x32::Cpu& c) { k3a_00AA34A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA37D0 = GAME_REGISTERS(STL_MakeHeap_WidgetByName); extern "C" void k3_00AA37D0(x32::Cpu& c) { k3a_00AA37D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
