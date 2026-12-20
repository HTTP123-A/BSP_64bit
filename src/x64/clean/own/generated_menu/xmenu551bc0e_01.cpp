// xmenu551bc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu551bc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu551bc0e {
namespace {
// 551BC0
void ControlBindingScreen_OnWidgetHover(ControlBindingScreen* self, Object_4* object, s32 arg2) {
    if (self->field_15C != 3 && callVirtual<s32>(object, 23) != 16 && callVirtual<s32>(object, 23) != 2) {
        if (callVirtual<s32>(object, 23) == 3) {
            const float x = u8(arg2) == 0 ? 1.0f : 0.5f;
            callVirtual(object, 19, {x});
        }
        else if (object != self->field_200.get() || self->field_1DC == 0) {
            if (callVirtual<s32>(object, 23) == 6) {
                callVirtual(object, 34, {u8(arg2) != 0, 0, 1.0f});
            }
            else if (callVirtual<s32>(object, 23) == 18) callVirtual(object, 33, {u8(arg2) != 0});
        }
    }
}

// 553B00
void ControlBindingScreen_PositionMarker(ControlBindingScreen* self, GuiWidget* guiWidget) {
    if (!guiWidget) {
        callVirtual(self->guiWidget_210.get(), 13 /* SetVisible */, {0});
        return;
    }
    Object_6 local{};
    exe::GuiWidget_GetResolvedPosition(guiWidget, &local.field_14);
    auto* size = exe::GuiWidget_GetSize(guiWidget);
    local.field_0 = size->field_0;
    auto* guiWidget_210 = self->guiWidget_210.get();
    local.field_4 = size->field_4 + 0.0027777778f;
    local.field_8 = guiWidget->pivot;
    local.field_C = guiWidget->field_1C;
    local.field_14 -= local.field_0 * local.field_8;
    local.field_18 -= local.field_C * local.field_4;
    local.field_8 = local.field_14 + 0.0f;
    local.field_C = 0.0f + local.field_18;
    local.field_10 = local.field_1C + 0.01f;
    exe::GuiWidget_SetResolvedPosition(guiWidget_210, &local.field_8);
    callVirtual(self->guiWidget_210.get(), 22 /* SetSize */, {&local});
    callVirtual(self->guiWidget_210.get(), 13 /* SetVisible */, {1});
}

// 553C80
bool NativeString_HasPrefixAt(String* self, Object_8* object, u32 arg2) {
    auto* characters = self->characters.get();
    if (!characters || !object || arg2 > u32(self->length)) return false;
    auto* object2 = as<Object_9>(characters + s32(arg2));
    s32 value_0 = object2->field_0;
    while (u8(value_0) != 0) {
        const s32 value_02 = object->field_0;
        if (u8(value_02) == 0 || u8(value_0) != u8(value_02)) break;
        value_0 = object2->field_1;
        object2 = advance(object2, 1);
        object = advance(object, 1);
    }
    return object->field_0 == 0;
}

// 554020
void function_554020(Object_10* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    auto* child_4 = self->field_4.get();
    if (child_4->field_99 != 0) {
        auto* child_8 = child_4->field_8.get();
        self->field_4.address = addressOf(child_8);
        if (child_8->field_99 == 0) return;
        checked::checkIterator(false);
        return;
    }
    auto* child_0 = child_4->field_0.get();
    if (child_0->field_99 == 0) {
        auto* child_82 = child_0->field_8.get();
        if (child_82->field_99 == 0) {
            for (;;) {
                auto* child_83 = child_82->field_8.get();
                if (child_83->field_99 != 0) break;
                child_82 = child_83;
            }
        }
        else {
            child_82 = child_0;
        }
        self->field_4.address = addressOf(child_82);
        return;
    }
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_99 == 0) {
        while (self->field_4.get() == child_42->field_0.get()) {
            self->field_4.address = addressOf(child_42);
            child_42 = child_42->field_4.get();
            if (child_42->field_99 != 0) break;
        }
    }
    if (self->field_4->field_99 != 0) {
        checked::checkIterator(false);
        return;
    }
    self->field_4.address = addressOf(child_42);
}

// 555770
ControlBindingScreen* ControlBindingScreen_Construct(ControlBindingScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->field_8 = kTable_BriefingScreen;
    self->field_C = kTable_BriefingScreen_;
    self->table = kTable_ControlBindingScreen;
    self->field_8 = kTable_ControlBindingScreen_;
    self->field_C = kTable_ControlBindingScreen__;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_184.length = 0;
    self->field_184.characters.address = 0;
    exe::GuiScroller_Construct(&self->field_1A0);
    self->field_E4 = 0;
    self->field_E0 = 10;
    return self;
}

// 555810
s32 ControlBindingScreen_Destroy_Adjustor8(ControlBindingScreen* self, s32 arg1) {
    return exe::ControlBindingScreen_Destroy(advance(self, -8), arg1);
}

// 555940
String* function_555940(String* self, String* string, String* string2) {
    auto* lowerBound = exe::STL_WordVectorMap_LowerBound(self, string2);
    Object_12 local{};
    local.field_4.address = addressOf(lowerBound);
    checked::checkIterator(addressOf(self) != 0);
    auto* characters = self->characters.get();
    local.field_0.address = addressOf(self);
    Object_12 local2{};
    Object_12* object{};
    if (lowerBound != characters && !exe::NativeString_LessCaseInsensitive(string2, lowerBound + 12)) {
        object = &local;
    }
    else {
        local2.field_4.address = self->characters.address;
        local2.field_0.address = addressOf(self);
        object = &local2;
    }
    auto* child_4 = object->field_4.get();
    string->length = object->field_0.address;
    string->characters.address = addressOf(child_4);
    return string;
}

// 555C60
s32 ControlBindingScreen_Register(ControlBindingScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_FE_controls_PC_listbox));
    self->field_14 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_FE_controls_PC));
    self->field_18 = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string2, 1, 0);
    string2.destroy();
    self->field_16C = 0;
    self->field_170 = 0;
    self->field_174 = 0;
    self->field_178 = 0;
    self->field_17C = 0;
    self->field_180 = 1;
    return callVirtual<s32>(self, 5 /* BindWidgets */);
}

// 55BBE0
// to polish: block left with break
Object_10* function_55BBE0(Length_error_std* self, Object_10* object, u32 arg2, Object_11* object2, Object_15* object3) {
    if (self->field_8 >= 0x1D41D40u) {
        CharacterString characterString{};
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_map_set_T_too_long, 19);
        struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
        Logic_error_std& logic_error_std = logic_error_std_.part;
        exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_length_error_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    }
    auto* child_4 = self->field_4.get();
    auto* inputDevicePair = exe::STL_Tree_Buynode_InputDevicePair(child_4, object2, child_4, object3, 0);
    auto* child_42 = self->field_4.get();
    ++self->field_8;
    if (object2 == child_42) {
        child_42->field_4.address = addressOf(inputDevicePair);
        self->field_4->field_0.address = addressOf(inputDevicePair);
        self->field_4->field_8.address = addressOf(inputDevicePair);
    }
    else if (u8(arg2) == 0) {
        object2->field_8.address = addressOf(inputDevicePair);
        auto* child_43 = self->field_4.get();
        if (object2 == child_43->field_8.get()) child_43->field_8.address = addressOf(inputDevicePair);
    }
    else {
        object2->field_0.address = addressOf(inputDevicePair);
        auto* child_44 = self->field_4.get();
        if (object2 == child_44->field_0.get()) child_44->field_0.address = addressOf(inputDevicePair);
    }
    auto* p = &inputDevicePair->field_4;
    auto* child_45 = inputDevicePair;
    Object_11* child_47{};
    Object_11* p2{};
    Object_11* child_8{};
    Object_11* child_0{};
    Object_11* child_48{};
    Object_11* child_49{};
    Object_11* child_46{};
    Object_11* child_82{};
    while (child_45->field_4->field_98 == 0) {
        do {
            p2 = (*p).get();
            child_48 = p2->field_4.get();
            if (p2 == child_48->field_0.get()) {
                child_8 = child_48->field_8.get();
                if (child_8->field_98 != 0) {
                    if (child_45 == p2->field_8.get()) {
                        exe::STL_Tree_Rotate(self, p2);
                    }
                    else {
                        p2 = child_45;
                    }
                    p2->field_4->field_98 = 1;
                    p2->field_4->field_4->field_98 = 0;
                    exe::STL_Tree_Rotate_552340(self, p2->field_4->field_4);
                    child_45 = p2;
                    break;
                }
            }
            else {
                child_8 = child_48->field_0.get();
                if (child_8->field_98 != 0) {
                    if (child_45 == p2->field_0.get()) {
                        exe::STL_Tree_Rotate_552340(self, p2);
                    }
                    else {
                        p2 = child_45;
                    }
                    p2->field_4->field_98 = 1;
                    p2->field_4->field_4->field_98 = 0;
                    child_46 = p2->field_4->field_4.get();
                    child_82 = child_46->field_8.get();
                    child_46->field_8.address = child_82->field_0.address;
                    child_0 = child_82->field_0.get();
                    if (child_0->field_99 == 0) child_0->field_4.address = addressOf(child_46);
                    child_82->field_4.address = child_46->field_4.address;
                    child_49 = self->field_4.get();
                    if (child_46 == child_49->field_4.get()) {
                        child_49->field_4.address = addressOf(child_82);
                    }
                    else {
                        child_47 = child_46->field_4.get();
                        if (child_46 == child_47->field_0.get()) {
                            child_47->field_0.address = addressOf(child_82);
                        }
                        else {
                            child_47->field_8.address = addressOf(child_82);
                        }
                    }
                    child_82->field_0.address = addressOf(child_46);
                    child_46->field_4.address = addressOf(child_82);
                    child_45 = p2;
                    break;
                }
            }
            p2->field_98 = 1;
            child_8->field_98 = 1;
            (*p)->field_4->field_98 = 0;
            child_45 = (*p)->field_4.get();
        } while (false);
        p = &child_45->field_4;
    }
    self->field_4->field_4->field_98 = 1;
    object->field_4.address = addressOf(inputDevicePair);
    object->length_error_std_0.address = addressOf(self);
    return object;
}

// 55BDE0
Object_18* function_55BDE0(Length_error_std* self, Object_18* object, Object_15* object2) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    u32 value{};
    bool yes{};
    if (child_42->field_99 == 0) {
        value = 1u;
        for (;;) {
            s32 stricmp{};
            if (object2->field_0 == 0) {
                stricmp = child_42->field_C.length != 0 ? -1 : 0;
            }
            else if (child_42->field_C.length == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(object2->field_4, child_42->field_C.characters);
            }
            yes = stricmp < 0;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object3 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object3->field_99 != 0) break;
            child_42 = object3;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_10 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_11* child_43{};
    if (!yes) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            auto* result = exe::function_55BBE0(self, &local, 1, child_42, object2);
            auto* length_error_std_0 = result->length_error_std_0.get();
            object->field_4.address = result->field_4.address;
            object->field_8 = 1;
            object->length_error_std_0.address = addressOf(length_error_std_0);
            return object;
        }
        exe::function_554020(&local);
        child_43 = local.field_4.get();
    }
    if (!exe::NativeString_LessCaseInsensitive(&child_43->field_C, object2)) {
        auto* length_error_std_02 = local.length_error_std_0.get();
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        object->length_error_std_0.address = addressOf(length_error_std_02);
        return object;
    }
    auto* result2 = exe::function_55BBE0(self, &local, value, child_42, object2);
    auto* length_error_std_03 = result2->length_error_std_0.get();
    object->field_4.address = result2->field_4.address;
    object->field_8 = 1;
    object->length_error_std_0.address = addressOf(length_error_std_03);
    return object;
}

// 55C200
void ControlBindingScreen_ShowConflictText(ControlBindingScreen* self) {
    auto* singleton = exe::InputSettings_GetSingleton(self);
    const s32 value_16C = self->field_16C;
    checked::checkIterator(singleton->field_18 != 0 && u32(value_16C) < u32(s32(at<u32>(singleton, 28) - singleton->field_18) >> 3));
    const u32 value = singleton->field_18 + value_16C * 8;
    auto* n9C = exe::STL_InputDeviceMap_Index_N9C(&singleton->field_8, value);
    String string3{};
    string3.characters.address = n9C->characters.address;
    String string2{};
    auto* result = exe::function_555940(n9C, &string2, &self->field_184);
    String* length2 = pointer<String>(result->length);
    String string{};
    string.length = addressOf(result);
    checked::checkIteratorOwner(addressOf(length2), addressOf(n9C));
    if (result->characters.get() == string3.characters.get()) {
        callVirtual(self->guiText_34.get(), 13 /* SetVisible */, {0});
        return;
    }
    string2.length = 0;
    string2.characters.address = 0;
    const bool bindingConflict = exe::InputSettings_FindBindingConflict(singleton, value, &self->field_184, self->field_180, &string2);
    auto* guiText_34 = self->guiText_34.get();
    const s32 value2 = (value & 0xFFFFFF00u) | bindingConflict;
    part<u8>(string.length, 0) = u8(value2);
    callVirtual(guiText_34, 13 /* SetVisible */, {string.length});
    if (u8(value2) != 0) {
        const s32 concat = exe::NativeString_Concat(exe::NativeString_Assign(&string3, kText_FE_pc_controls_conflict), &string, &string2);
        exe::GuiText_SetLocalisedSource(self->guiText_34, value2, concat, 1);
        string.destroy();
        string3.destroy();
    }
    string2.destroy();
}

// 55C3B0
void ControlBindingScreen_RefreshSelectedBinding(ControlBindingScreen* self) {
    if (exe::GuiListbox_GetSelectedIndex(self->guiListbox_20) < 0) return;
    auto* singleton = exe::InputSettings_GetSingleton(0);
    const s32 value_16C = self->field_16C;
    checked::checkIterator(singleton->field_18 != 0 && u32(value_16C) < u32(s32(at<u32>(singleton, 28) - singleton->field_18) >> 3));
    auto* n9C = exe::STL_InputDeviceMap_Index_N9C(&singleton->field_8, singleton->field_18 + value_16C * 8);
    String string{};
    exe::NativeString_Assign(&string, g_E086A0);
    String* string3 = pointer<String>(exe::GuiWidget_FindChildByName(exe::STL_inst(self->guiListbox_20), &string, 1) + 244);
    auto* string4 = &self->field_184;
    string4->assign(*string3);
    string.destroy();
    auto* characters = n9C->characters.get();
    String string2{};
    auto* result = exe::function_555940(n9C, &string2, string4);
    checked::checkIteratorOwner(result->length, addressOf(n9C));
    const bool yes = result->characters.get() == characters;
    self->field_18C = yes;
    String* length2{};
    char* characters2{};
    if (!yes) {
        s32 global_E086A4 = g_E086A4;
        if (self->field_180 != 0) global_E086A4 = g_E086A8;
        exe::NativeString_Assign(&string2, global_E086A4);
        self->field_190 = exe::GuiWidget_FindChildByName(exe::STL_inst(self->guiListbox_20), &string2, 1);
        characters2 = string2.characters.get();
        if (!characters2) {
            exe::ControlBindingScreen_ShowConflictText(self);
            return;
        }
        length2 = pointer<String>(string2.length);
    }
    else {
        self->field_180 = 1;
        exe::NativeString_Assign(&string, g_E086A0);
        self->field_190 = exe::GuiWidget_FindChildByName(exe::STL_inst(self->guiListbox_20), &string, 1);
        characters2 = string.characters.get();
        if (!characters2) {
            exe::ControlBindingScreen_ShowConflictText(self);
            return;
        }
        length2 = pointer<String>(string.length);
    }
    auto* sizedStoragePool = as<SizedStoragePool>(advance(length2, 1));
    auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, sizedStoragePool, 1);
    exe::ControlBindingScreen_ShowConflictText(self);
}

// ---- functions whose arguments come in registers
void enter_555C60(Cpu& c) { enterPrivate(c, 0, [&] { return ControlBindingScreen_Register(incoming<ControlBindingScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::ControlBindingScreen_OnWidgetHover), "auto_menu", "ControlBindingScreen_OnWidgetHover", GAME_MEMBER(ControlBindingScreen_OnWidgetHover)},
    {EXE_ROW(fn::camera::BSP_ControlBindingScreen_PositionMarker), "auto_menu", "ControlBindingScreen_PositionMarker", GAME_MEMBER(ControlBindingScreen_PositionMarker)},
    {EXE_ROW(fn::other::BSP_NativeString_HasPrefixAt), "auto_menu", "NativeString_HasPrefixAt", GAME_MEMBER(NativeString_HasPrefixAt)},
    {EXE_ROW(fn::menu::fn_554020), "auto_menu", "function_554020", GAME_MEMBER(function_554020)},
    {EXE_ROW(fn::menu::ControlBindingScreen_Construct), "auto_menu", "ControlBindingScreen_Construct", GAME_MEMBER(ControlBindingScreen_Construct)},
    {EXE_ROW(fn::menu::ControlBindingScreen_Destroy_Adjustor8), "auto_menu", "ControlBindingScreen_Destroy_Adjustor8", GAME_MEMBER(ControlBindingScreen_Destroy_Adjustor8)},
    {EXE_ROW(fn::menu::fn_555940), "auto_menu", "function_555940", GAME_MEMBER(function_555940)},
    {s32(game::exe::fn::camera::BSP_ControlBindingScreen_Register), "auto_menu", "ControlBindingScreen_Register", enter_555C60},
    {EXE_ROW(fn::menu::fn_55BBE0), "auto_menu", "function_55BBE0", GAME_MEMBER(function_55BBE0)},
    {EXE_ROW(fn::menu::function_55BDE0), "auto_menu", "function_55BDE0", GAME_MEMBER(function_55BDE0)},
    {EXE_ROW(fn::camera::BSP_ControlBindingScreen_ShowConflictText), "auto_menu", "ControlBindingScreen_ShowConflictText", GAME_MEMBER(ControlBindingScreen_ShowConflictText)},
    {EXE_ROW(fn::camera::BSP_ControlBindingScreen_RefreshSelectedBinding), "auto_menu", "ControlBindingScreen_RefreshSelectedBinding", GAME_MEMBER(ControlBindingScreen_RefreshSelectedBinding)},
};
extern "C" const x32::Fn k3a_00553B00 = GAME_MEMBER(ControlBindingScreen_PositionMarker); extern "C" void k3_00553B00(x32::Cpu& c) { k3a_00553B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00554020 = GAME_MEMBER(function_554020); extern "C" void k3_00554020(x32::Cpu& c) { k3a_00554020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00555940 = GAME_MEMBER(function_555940); extern "C" void k3_00555940(x32::Cpu& c) { k3a_00555940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055BBE0 = GAME_MEMBER(function_55BBE0); extern "C" void k3_0055BBE0(x32::Cpu& c) { k3a_0055BBE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055C200 = GAME_MEMBER(ControlBindingScreen_ShowConflictText); extern "C" void k3_0055C200(x32::Cpu& c) { k3a_0055C200(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0055C3B0 = GAME_MEMBER(ControlBindingScreen_RefreshSelectedBinding); extern "C" void k3_0055C3B0(x32::Cpu& c) { k3a_0055C3B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00553C80 = GAME_MEMBER(NativeString_HasPrefixAt); extern "C" void k3_00553C80(x32::Cpu& c) { k3a_00553C80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
