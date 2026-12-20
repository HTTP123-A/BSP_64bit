// xmenuac85a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuac85a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuac85a0e {
namespace {
// AC85A0
void GuiScrollbar_ReadProperties(GuiScrollbar* self, Object_2* object) {
    exe::GuiWidget_ReadPropertiesAndChildren(self, object);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    callVirtual(object, 3, {0, kText_Alignment, 0, &string, 0, s32(game::exe::var::strings::empty)});
    auto* characters = string.characters.get();
    if (characters && exe::stricmp(characters, kText_Vertical) == 0) {
        self->field_F8 = 0;
    }
    else {
        self->field_F8 = 1;
    }
    auto* p = &self->field_F0;
    callVirtual(object, 3, {0, kText_MinValue, 2, p, 2, 0});
    auto* p2 = &self->maximum;
    callVirtual(object, 3, {0, kText_MaxValue, 2, p2, 2, 0});
    exe::GuiScrollbar_SetMinimum(self, *p);
    const float p22 = *p2;
    if (*p > p22) *p = p22;
    if (self->value > p22) exe::GuiScrollbar_SetValue(self, p22);
    callVirtual(self, 31 /* LayoutChildren */);
    string.destroy();
}

// AC8770
void GuiScrollbar_DescribeProperties(GuiScrollbar* self, Object_4* object) {
    exe::GuiWidget_DescribeProperties(self, object);
    Object_6 local{};
    local.field_8 = 0;
    local.field_C = 0;
    if (self->field_F8 == 0) callVirtual(object, 3, {0, kText_Alignment, 0, kText_Vertical});
    local.field_4 = 0.0f;
    const float x_F0 = self->field_F0;
    local.field_0 = 2;
    TaggedValue taggedValue{};
    taggedValue.tag = 2;
    taggedValue.value = x_F0;
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_MinValue, taggedValue.tag, taggedValue.value});
    }
    local.field_4 = 0.0f;
    const float maximum = self->maximum;
    local.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = maximum;
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_MaxValue, taggedValue.tag, taggedValue.value});
    }
}

// AC8A80
// to polish: 40 places without a name
void GuiScrollbar_LayoutChildren(GuiScrollbar* self) {
    String string{};
    string.construct(pointer<char>(kText_BackArrow_Icon));
    auto* childByNameSuffix = exe::GuiWidget_FindChildByNameSuffix(self, &string);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_ForwArrow_Icon));
    auto* childByNameSuffix2 = exe::GuiWidget_FindChildByNameSuffix(self, &string2);
    string2.destroy();
    String string3{};
    string3.construct(pointer<char>(kText_Background_Icon));
    auto* childByNameSuffix3 = exe::GuiWidget_FindChildByNameSuffix(self, &string3);
    string3.destroy();
    String string4{};
    string4.construct(pointer<char>(kText_Slider_Icon));
    auto* childByNameSuffix4 = exe::GuiWidget_FindChildByNameSuffix(self, &string4);
    string4.destroy();
    struct { Object_7 part; u8 rest[4]; } local_{};
    Object_7& local = local_.part;
    double value_0{};
    double value_4{};
    if (self->field_F8 == 1) {
        exe::GuiWidget_SetLocalXYAndBounds(childByNameSuffix, 0, 0);
        at<double>(&local, 0) = self->size;
        auto* size3 = exe::GuiWidget_GetSize(childByNameSuffix2);
        local.field_0 = float(at<double>(&local, 0) - size3->field_0);
        exe::GuiWidget_SetLocalXYAndBounds(childByNameSuffix2, local.field_0, 0);
        if (childByNameSuffix3) {
            auto* size4 = exe::GuiWidget_GetSize(childByNameSuffix);
            exe::GuiWidget_SetLocalXYAndBounds(childByNameSuffix3, size4->field_0, 0);
        }
        if (!childByNameSuffix4) return;
        if (self->maximum != self->field_F0) {
            at<double>(&string2, 0) = self->size;
            auto* size5 = exe::GuiWidget_GetSize(childByNameSuffix);
            const double value_02 = size5->field_0;
            at<double>(&string3, 0) = value_02 + value_02;
            auto* size6 = exe::GuiWidget_GetSize(childByNameSuffix4);
            local.field_0 = self->field_F0;
            const double value_03 = local.field_0;
            const double value = (self->value - value_03) / (self->maximum - value_03) * (at<double>(&string2, 0) - (size6->field_0 + at<double>(&string3, 0)));
            at<double>(&string3, 0) = value;
            auto* size7 = exe::GuiWidget_GetSize(childByNameSuffix);
            value_0 = float(size7->field_0 + at<double>(&string3, 0));
            value_4 = 0.0;
        }
        else {
            auto* size = exe::GuiWidget_GetSize(childByNameSuffix);
            value_0 = size->field_0;
            value_4 = 0.0;
        }
    }
    else {
        exe::GuiWidget_SetLocalXYAndBounds(childByNameSuffix, 0, 0);
        at<double>(&local, 0) = self->field_24;
        auto* size8 = exe::GuiWidget_GetSize(childByNameSuffix2);
        local.field_0 = float(at<double>(&local, 0) - size8->field_4);
        exe::GuiWidget_SetLocalXYAndBounds(childByNameSuffix2, 0, local.field_0);
        if (childByNameSuffix3) {
            auto* size9 = exe::GuiWidget_GetSize(childByNameSuffix);
            exe::GuiWidget_SetLocalXYAndBounds(childByNameSuffix3, 0, size9->field_4);
        }
        if (!childByNameSuffix4) return;
        if (self->maximum != self->field_F0) {
            at<double>(&string2, 0) = self->field_24;
            auto* size10 = exe::GuiWidget_GetSize(childByNameSuffix);
            const double value_42 = size10->field_4;
            at<double>(&string3, 0) = value_42 + value_42;
            local.field_0 = self->field_F0;
            auto* size11 = exe::GuiWidget_GetSize(childByNameSuffix4);
            const double value_04 = local.field_0;
            const double value2 = (at<double>(&string2, 0) - (size11->field_4 + at<double>(&string3, 0))) * (self->value - value_04) / (self->maximum - value_04);
            at<double>(&string3, 0) = value2;
            auto* size12 = exe::GuiWidget_GetSize(childByNameSuffix);
            value_4 = float(size12->field_4 + at<double>(&string3, 0));
        }
        else {
            auto* size2 = exe::GuiWidget_GetSize(childByNameSuffix);
            value_4 = size2->field_4;
        }
        value_0 = 0.0;
    }
    exe::GuiWidget_SetLocalXYAndBounds(childByNameSuffix4, value_0, value_4);
}

// ACA540
void GuiGrid_SyncScrollbars(GuiGrid* self) {
    String string{};
    string.construct(pointer<char>(kText_Horizontal_Scrollbar));
    auto* childByNameSuffix = exe::GuiWidget_FindChildByNameSuffix(self, &string);
    string.destroy();
    if (childByNameSuffix) exe::GuiScrollbar_SetValue(childByNameSuffix, -0.0f - self->offset);
    String string2{};
    string2.construct(pointer<char>(kText_Vertical_Scrollbar));
    auto* childByNameSuffix2 = exe::GuiWidget_FindChildByNameSuffix(self, &string2);
    string2.destroy();
    if (childByNameSuffix2) exe::GuiScrollbar_SetValue(childByNameSuffix2, -0.0f - self->field_114);
}

// ACA6C0
void function_ACA6C0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// ACA7E0
Object_13* function_ACA7E0(Object_13* self, Object_13* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 2;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                if (value <= value2) {
                    exe::function_5A03C0(value_4, value_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (object->field_8 - value_43 >> 2) * 4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 2) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
                    const s32 value6 = value_4 + value5 * 4;
                    exe::function_5A03C0(value_4, value6, value_42);
                    self->field_8 = exe::function_AC9E70(value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free(value_42);
                const s32 value_44 = object->field_4;
                const s32 value7 = value_44 != 0 ? object->field_8 - value_44 >> 2 : 0;
                if (exe::TMPL_DwordVector_ConstructN(self, value7)) {
                    self->field_8 = exe::function_AC9E70(object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_5A15D0(self);
    }
    return self;
}

// ACA980
Object_14* function_ACA980(Object_14* object, Object_14* object2, Object_14* object3) {
    for (; object != object2; object = advance(object, 20)) {
        object3->field_0 = object->field_0;
        exe::function_ACA7E0(&object3->field_4, &object->field_4);
        object3 = advance(object3, 20);
    }
    return object3;
}

// ACABA0
Object_16* function_ACABA0(Object_15* self, Object_15* object, Object_16* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = self->field_0;
            exe::STL_PointerVector_CopyConstruct(&object2->field_4, &self->field_4);
        }
        object2 = advance(object2, 20);
        self = advance(self, 20);
    }
}

// ACACA0
Object_18* function_ACACA0(Object_17* self, Object_17* object, Object_18* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = self->field_0;
            exe::STL_PointerVector_CopyConstruct(&object2->field_4, &self->field_4);
        }
        object2 = advance(object2, 20);
        self = advance(self, 20);
    }
}

// ACAF10
Object_14* function_ACAF10(Object_14* object, Object_14* object2, Object_14* object3) {
    exe::function_ACA980(object, object2, object3);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 20;
    return advance(object3, value * 20);
}

// ACAFD0
void function_ACAFD0(Object_19* self, s32 extra, Object_20* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_0 = object->field_0;
            exe::STL_PointerVector_CopyConstruct(&self->field_4, &object->field_4);
        }
        --extra;
        self = advance(self, 20);
    }
}

// ACB170
Object_22* function_ACB170(Object_21* self, Object_22* object, s32 arg2, Object_14* object2, s32 arg4, Object_14* object3) {
    checked::checkIteratorOwner(arg2, arg4);
    if (object2 != object3) {
        auto* result = exe::function_ACAF10(object3, self->field_8, object2);
        exe::STL_DwordVectorRecordRange_Destroy(result, self->field_8, self, object);
        self->field_8.address = addressOf(result);
    }
    object->field_0 = arg2;
    object->field_4.address = addressOf(object2);
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiScrollbar_ReadProperties), "auto_menu", "GuiScrollbar_ReadProperties", GAME_MEMBER(GuiScrollbar_ReadProperties)},
    {EXE_ROW(fn::menu::GuiScrollbar_DescribeProperties), "auto_menu", "GuiScrollbar_DescribeProperties", GAME_MEMBER(GuiScrollbar_DescribeProperties)},
    {EXE_ROW(fn::menu::GuiScrollbar_LayoutChildren), "auto_menu", "GuiScrollbar_LayoutChildren", GAME_MEMBER(GuiScrollbar_LayoutChildren)},
    {EXE_ROW(fn::menu::GuiGrid_SyncScrollbars), "auto_menu", "GuiGrid_SyncScrollbars", GAME_MEMBER(GuiGrid_SyncScrollbars)},
    {EXE_ROW(fn::menu::fn_ACA6C0), "auto_menu", "function_ACA6C0", GAME_STDCALL(function_ACA6C0)},
    {EXE_ROW(fn::menu::fn_ACA7E0), "auto_menu", "function_ACA7E0", GAME_MEMBER(function_ACA7E0)},
    {EXE_ROW(fn::menu::fn_ACA980), "auto_menu", "function_ACA980", GAME_CDECL(function_ACA980)},
    {EXE_ROW(fn::menu::fn_ACABA0), "auto_menu", "function_ACABA0", GAME_REGISTERS(function_ACABA0)},
    {EXE_ROW(fn::menu::fn_ACACA0), "auto_menu", "function_ACACA0", GAME_REGISTERS(function_ACACA0)},
    {EXE_ROW(fn::menu::fn_ACAF10), "auto_menu", "function_ACAF10", GAME_CDECL(function_ACAF10)},
    {EXE_ROW(fn::menu::fn_ACAFD0), "auto_menu", "function_ACAFD0", GAME_REGISTERS(function_ACAFD0)},
    {EXE_ROW(fn::menu::fn_ACB170), "auto_menu", "function_ACB170", GAME_MEMBER(function_ACB170)},
};
extern "C" const x32::Fn k3a_00ACA6C0 = GAME_STDCALL(function_ACA6C0); extern "C" void k3_00ACA6C0(x32::Cpu& c) { k3a_00ACA6C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACA7E0 = GAME_MEMBER(function_ACA7E0); extern "C" void k3_00ACA7E0(x32::Cpu& c) { k3a_00ACA7E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACA980 = GAME_CDECL(function_ACA980); extern "C" void k3_00ACA980(x32::Cpu& c) { k3a_00ACA980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACABA0 = GAME_REGISTERS(function_ACABA0); extern "C" void k3_00ACABA0(x32::Cpu& c) { k3a_00ACABA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACACA0 = GAME_REGISTERS(function_ACACA0); extern "C" void k3_00ACACA0(x32::Cpu& c) { k3a_00ACACA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACAF10 = GAME_CDECL(function_ACAF10); extern "C" void k3_00ACAF10(x32::Cpu& c) { k3a_00ACAF10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACAFD0 = GAME_REGISTERS(function_ACAFD0); extern "C" void k3_00ACAFD0(x32::Cpu& c) { k3a_00ACAFD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ACB170 = GAME_MEMBER(function_ACB170); extern "C" void k3_00ACB170(x32::Cpu& c) { k3a_00ACB170(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
