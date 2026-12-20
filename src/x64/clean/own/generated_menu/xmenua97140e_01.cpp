// xmenua97140e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenua97140e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenua97140e {
namespace {
// A97140
void TextListenerBase_Destroy(TextListenerBase* self) {
    self->field_0 = kTable_TextListenerBase;
    auto* child_4 = self->field_28.field_4.get();
    auto* object = &self->field_28;
    u32 local[2]{};
    exe::function_A96FB0(object, local, object, child_4->field_0, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->field_18.destroy();
    self->field_10.destroy();
    self->field_8.destroy();
}

// A97260
TextListenerBase* TextListenerBase_Construct(TextListenerBase* self) {
    self->field_0 = kTable_TextListenerBase;
    self->field_8.length = 0;
    self->field_8.characters.address = 0;
    self->field_10.length = 0;
    self->field_10.characters.address = 0;
    self->field_18.length = 0;
    self->field_18.characters.address = 0;
    auto* object = &self->field_28;
    auto* result = exe::function_A964D0();
    object->field_4.address = addressOf(result);
    result->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->field_4 = 0;
    return self;
}

// A972E0
// to polish: 2 places without a name, block left with break
bool InputInstanceGuid_Equals(InputInstanceGuid* self, Object_8* object) {
    u32 value = 16u;
    bool leave = false;
    do {
        if (at<s32>(self, 0) != at<s32>(object, 0)) {
            leave = true;
            break;
        }
        value -= 4;
        object = advance(object, 4);
        self = advance(self, 4);
    } while (value >= 4u);
    s32 value2{};
    bool leave2{};
    do {
        leave2 = false;
        s32 value_0{};
        s32 value_02{};
        if (!leave) {
            if (value == 0u) break;
            value_02 = self->field_0;
            value_0 = object->field_0;
            value2 = value_02 - value_0;
            if (value_02 != value_0) {
                leave2 = true;
                break;
            }
        }
        else {
            value_02 = self->field_0;
            value_0 = object->field_0;
            value2 = value_02 - value_0;
            if (value_02 != value_0) {
                leave2 = true;
                break;
            }
        }
        const s32 value3 = value - 1;
        auto* object2 = as<Object_9>(object->items_1);
        auto* object3 = as<Object_6>(self->items_1);
        if (value3 != 0) {
            const s32 value_03 = object3->field_0;
            const s32 value_04 = object2->field_0;
            value2 = value_03 - value_04;
            if (value_03 == value_04) {
                const s32 value4 = value3 - 1;
                auto* object4 = &object2->field_1;
                auto* object5 = &object3->field_1;
                if (value4 != 0) {
                    const s32 value_05 = object5->field_0;
                    const s32 value_06 = object4->field_0;
                    value2 = value_05 - value_06;
                    if (value_05 == value_06) {
                        auto* p = &object4->field_1;
                        auto* p2 = &object5->field_1;
                        if (value4 != 1) {
                            const s32 p22 = *p2;
                            const s32 p3 = *p;
                            value2 = p22 - p3;
                            if (p22 != p3) leave2 = true;
                        }
                    }
                    else {
                        leave2 = true;
                    }
                }
            }
            else {
                leave2 = true;
            }
        }
    } while (false);
    s32 value5{};
    if (!leave2) {
        value5 = 0;
    }
    else {
        if (value2 <= 0) return false;
        value5 = 1;
    }
    return value5 == 0;
}

// A97740
// to polish: 6 places without a name
s32 function_A97740(Object_11* object, Object_11* object2, s32 arg3) {
    const s32 value = arg3 - (s32(addressOf(object2) - addressOf(object)) >> 4) * 16;
    if (object != object2) {
        Object_12* object3 = pointer<Object_12>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -16);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -16);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            at<s32>(object3, s32(addressOf(object4)) + 8) = object4->field_8;
            at<s32>(object3, s32(addressOf(object4)) + 12) = object4->field_C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
    return value;
}

// A97790
Object_13* function_A97790(Object_13* self, Object_13* object, Object_13* object2, u32, u32, u32) {
    for (; self != object; self = advance(self, 16)) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
        }
        object2 = advance(object2, 16);
    }
    return object2;
}

// A97850
Object_13* function_A97850(Object_13* object, Object_13* object2, Object_14* object3) {
    for (; object != object2; object = advance(object, 16)) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
        object->field_C = object3->field_C;
    }
    return object;
}

// A97880
void function_A97880(Object_13* self, u32 i, Object_14* object, u32, u32, u32) {
    for (; i != 0u; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
            self->field_C = object->field_C;
        }
        self = advance(self, 16);
    }
}

// A97A20
Object_13* function_A97A20(Object_15* self, Object_13* object, u32 arg2, Object_14* object2) {
    exe::function_A97880(object, arg2, object2, self, object2, addressOf(self) & 0xFFFFFF00u);
    return advance(object, s32(arg2) * 16);
}

// A97CB0
// to polish: 5 places without a name
void function_A97CB0(Object_15* self, u32, Object_13* object, u32 arg3, Object_16* object2) {
    const s32 value_4 = object2->field_4;
    Object_14 local{};
    local.field_0 = object2->field_0;
    const s32 value_8 = object2->field_8;
    local.field_4 = value_4;
    const s32 value_C = object2->field_C;
    auto* child_4 = self->field_4.get();
    local.field_8 = value_8;
    local.field_C = value_C;
    const u32 value = child_4 ? u32(s32(self->field_C.address - addressOf(child_4)) >> 4) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
    if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_A97B90();
    const s32 value3 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        auto* child_8 = self->field_8.get();
        if (u32(s32(addressOf(child_8) - addressOf(object)) >> 4) >= arg3) {
            const s32 value4 = arg3 * 16;
            Object_13* object3 = pointer<Object_13>(s32(addressOf(child_8)) - value4);
            self->field_8.address = addressOf(exe::function_A97AD0(self, object3, child_8, child_8));
            exe::function_A979C0(object, object3, child_8);
            exe::function_A97850(object, advance(object, value4), &local);
            return;
        }
        const s32 value5 = arg3 * 16;
        exe::function_A97AD0(self, object, child_8, advance(object, value5));
        auto* child_82 = self->field_8.get();
        exe::function_A97A20(self, child_82, s32(arg3) - (s32(addressOf(child_82) - addressOf(object)) >> 4), &local);
        self->field_8.address = addressOf(advance(self->field_8.get(), value5));
        exe::function_A97850(object, s32(self->field_8.address) - value5, &local);
        return;
    }
    const s32 value6 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(16)) - value6) >= value ? pointer<Bad_alloc_std>(s32(value) + value6) : nullptr;
    const s32 value7 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
    if (addressOf(bad_alloc_std) < u32(value7 + s32(arg3))) {
        const s32 value8 = child_4 ? s32(self->field_8.address - addressOf(child_4)) >> 4 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value8 + s32(arg3));
    }
    auto* result = exe::function_A974D0(bad_alloc_std);
    const u32 value9 = arg3 & 0xFFFFFF00u;
    auto* result2 = exe::function_A97A20(self, exe::function_A97790(self->field_4, object, result, self, result, value9), arg3, &local);
    exe::function_A97790(object, self->field_8, result2, self, result, value9 & 0xFFFFFF00u);
    auto* child_42 = self->field_4.get();
    const s32 value10 = child_42 ? s32(self->field_8.address - addressOf(child_42)) >> 4 : 0;
    const s32 value11 = s32(arg3) + value10;
    if (child_42) exe::free(child_42);
    self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 16));
    self->field_8.address = addressOf(advance(result, value11 * 16));
    self->field_4.address = addressOf(result);
}

// A9AC40
void GuiListbox_SetListener(GuiListbox* self, s32 arg1) {
    self->field_114 = arg1;
}

// A9AC70
void GuiListbox_SetInputFilter(GuiListbox* self, s32 routine) {
    self->field_144 = routine;
}

// A9B7F0
s32 GuiListbox_DescribeProperties(GuiListbox* self, Object_19* object) {
    exe::GuiWidget_DescribeProperties(self, object);
    TaggedValue taggedValue{};
    part<u8>(taggedValue.value, 0) = self->field_11C;
    Object_22 local2{};
    local2.field_0 = 3;
    local2.field_4 = 0;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_DontMoveTheItems, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->field_11E;
    local2.field_4 = 0;
    local2.field_0 = 3;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_AutoControl, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->field_11D;
    local2.field_0 = 3;
    local2.field_4 = 0;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_CenterVertical, taggedValue.tag, taggedValue.value});
    }
    at<float>(&local2, 4) = 0.0f;
    const float x_13C = self->field_13C;
    local2.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_13C);
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_LineDistance, taggedValue.tag, taggedValue.value});
    }
    at<float>(&local2, 4) = 0.0f;
    const float x_128 = self->field_128;
    local2.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_128);
    if (!exe::TaggedValue_Equals(&taggedValue, &local2)) {
        callVirtual(object, 3, {0, kText_HeightPlus, taggedValue.tag, taggedValue.value});
    }
    const s32 value_170 = self->field_170;
    if (value_170 == 0 || self->field_174 - value_170 >> 3 == 0) return value_170;
    callVirtual(object, 1, {0, kText_Items});
    u32 value = 0u;
    Object_20 local{};
    for (;;) {
        const s32 value_1702 = self->field_170;
        if (value_1702 == 0 || value >= u32(self->field_174 - value_1702 >> 3)) {
            const s32 result = callVirtual<s32>(object, 2);
            return result;
        }
        checked::checkIterator(value_1702 != 0 && value < u32(s32(u32(self->field_174) - u32(value_1702)) >> 3));
        Object_23* object2 = pointer<Object_23>(u32(self->field_170) + value * 8);
        local.field_0 = 0;
        s32 value_4 = object2->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_F8BC48;
        local.field_4 = value_4;
        ++value;
        callVirtual(object, 3, {1, value, local.field_0, local.field_4});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_TextListenerBase_Destroy), "auto_menu", "TextListenerBase_Destroy", GAME_MEMBER(TextListenerBase_Destroy)},
    {EXE_ROW(fn::hud::BSP_TextListenerBase_Construct), "auto_menu", "TextListenerBase_Construct", GAME_MEMBER(TextListenerBase_Construct)},
    {EXE_ROW(fn::camera::BSP_InputInstanceGuid_Equals), "auto_menu", "InputInstanceGuid_Equals", GAME_REGISTERS(InputInstanceGuid_Equals)},
    {EXE_ROW(fn::menu::function_A97740), "auto_menu", "function_A97740", GAME_CDECL(function_A97740)},
    {EXE_ROW(fn::menu::fn_A97790), "auto_menu", "function_A97790", GAME_REGISTERS(function_A97790)},
    {EXE_ROW(fn::menu::fn_A97850), "auto_menu", "function_A97850", GAME_CDECL(function_A97850)},
    {EXE_ROW(fn::guids::put), "auto_menu", "function_A97880", GAME_REGISTERS(function_A97880)},
    {EXE_ROW(fn::menu::fn_A97A20), "auto_menu", "function_A97A20", GAME_MEMBER(function_A97A20)},
    {EXE_ROW(fn::menu::function_A97CB0), "auto_menu", "function_A97CB0", GAME_MEMBER(function_A97CB0)},
    {EXE_ROW(fn::hud::BSP_GuiListbox_SetListener), "auto_menu", "GuiListbox_SetListener", GAME_MEMBER(GuiListbox_SetListener)},
    {EXE_ROW(fn::camera::BSP_GuiListbox_SetInputFilter), "auto_menu", "GuiListbox_SetInputFilter", GAME_MEMBER(GuiListbox_SetInputFilter)},
    {EXE_ROW(fn::menu::GuiListbox_DescribeProperties), "auto_menu", "GuiListbox_DescribeProperties", GAME_MEMBER(GuiListbox_DescribeProperties)},
};
extern "C" const x32::Fn k3a_00A97140 = GAME_MEMBER(TextListenerBase_Destroy); extern "C" void k3_00A97140(x32::Cpu& c) { k3a_00A97140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A97260 = GAME_MEMBER(TextListenerBase_Construct); extern "C" void k3_00A97260(x32::Cpu& c) { k3a_00A97260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A97A20 = GAME_MEMBER(function_A97A20); extern "C" void k3_00A97A20(x32::Cpu& c) { k3a_00A97A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A972E0 = GAME_REGISTERS(InputInstanceGuid_Equals); extern "C" void k3_00A972E0(x32::Cpu& c) { k3a_00A972E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A97790 = GAME_REGISTERS(function_A97790); extern "C" void k3_00A97790(x32::Cpu& c) { k3a_00A97790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A97850 = GAME_CDECL(function_A97850); extern "C" void k3_00A97850(x32::Cpu& c) { k3a_00A97850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A97880 = GAME_REGISTERS(function_A97880); extern "C" void k3_00A97880(x32::Cpu& c) { k3a_00A97880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9AC40 = GAME_MEMBER(GuiListbox_SetListener); extern "C" void k3_00A9AC40(x32::Cpu& c) { k3a_00A9AC40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9AC70 = GAME_MEMBER(GuiListbox_SetInputFilter); extern "C" void k3_00A9AC70(x32::Cpu& c) { k3a_00A9AC70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
