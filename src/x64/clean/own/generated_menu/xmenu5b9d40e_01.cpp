// xmenu5b9d40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5b9d40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5b9d40e {
namespace {
// 5B9D40
void Unknown_VtCF0ED8_Destruct(Unknown* self) {
    self->vtable = kTable_Unknown;
    auto* ownedObjectList = &self->field_54;
    exe::OwnedObjectList_Clear(ownedObjectList);
    auto* voiceSlot = &self->field_8;
    exe::VoiceSlot_Stop(voiceSlot);
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_20);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_28);
    auto* orCreate3 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate3, self->field_24);
    self->field_E0.destroy();
    self->field_CC.destroy();
    auto* effectSoundSamples = &self->field_A0;
    exe::EffectSoundSamples_Resize(effectSoundSamples, 0);
    exe::free(effectSoundSamples->field_0);
    const s32 value_94 = self->field_94;
    if (value_94 != 0) exe::free_BF65AC(value_94);
    self->field_94 = 0;
    self->field_98 = 0;
    self->field_9C = 0;
    exe::function_5B7570(&self->field_64);
    exe::function_5B77F0(ownedObjectList);
    exe::destroyArray(voiceSlot, 24, 1, kFunction_VoiceSlot_Destroy);
    exe::FrontEndScreen_Destruct(self);
}

// 5BA6D0
void function_5BA6D0(Object_8* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    Object_9& local = argumentObject<Object_9>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 52;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 52;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        exe::function_5BA1F0(self, self, value_8, s32(arg1) - value3, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        const u32 value5 = (value_82 - value_4) / 52;
        if (arg1 < value5) {
            checked::checkIteratorRange(value_4, value_82);
            const s32 value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            const s32 value6 = s32(arg1 * 52) + value_42;
            local.field_4 = value_42;
            checked::checkIteratorPoint(self, value6);
            exe::function_5B8E10(self, &local, self, value6, self, value_82);
        }
    }
}

// 5BA7B0
Unknown* Unknown_VtCF0ED8_Construct(Unknown* self) {
    Object_10 local{};
    local.unknown_4.address = addressOf(self);
    exe::FrontEndScreen_Construct(self);
    self->vtable = kTable_Unknown;
    exe::function_BF7CD1(&self->field_8, 24, 1, kFunction_Record14_Clear, kFunction_VoiceSlot_Destroy);
    self->field_54.field_0 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    auto* object = &self->field_64;
    object->field_4 = exe::function_5B7550();
    object->field_8 = 0;
    self->field_94 = 0;
    self->field_98 = 0;
    self->field_9C = 0;
    auto* effectSoundSamples = &self->field_A0;
    effectSoundSamples->field_0 = 0;
    effectSoundSamples->field_4 = 0;
    effectSoundSamples->field_8 = 0;
    self->field_CC.length = 0;
    self->field_CC.characters.address = 0;
    self->field_E0.length = 0;
    self->field_E0.characters.address = 0;
    String string{};
    string.construct(pointer<char>(kText_sound_messages_warning_warning_fighter_r));
    exe::EffectSoundSamples_AppendRetained(effectSoundSamples, exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, &string));
    auto* child_0 = local.field_0.get();
    if (child_0) {
        letGo(child_0);
        local.field_0.address = 0;
    }
    string.destroy();
    string.construct(pointer<char>(kText_sound_messages_warning_warning_sub_radio));
    exe::EffectSoundSamples_AppendRetained(effectSoundSamples, exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, &string));
    auto* child_02 = local.field_0.get();
    if (child_02) {
        letGo(child_02);
        local.field_0.address = 0;
    }
    string.destroy();
    string.construct(pointer<char>(kText_sound_messages_warning_warning_land_radi));
    exe::EffectSoundSamples_AppendRetained(effectSoundSamples, exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, &string));
    auto* child_03 = local.field_0.get();
    if (child_03) {
        letGo(child_03);
        local.field_0.address = 0;
    }
    string.destroy();
    string.construct(pointer<char>(kText_sound_messages_warning_warning_ship_radi));
    exe::EffectSoundSamples_AppendRetained(effectSoundSamples, exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, &string));
    auto* child_04 = local.field_0.get();
    if (child_04) {
        letGo(child_04);
        local.field_0.address = 0;
    }
    string.destroy();
    string.construct(pointer<char>(kText_sound_messages_warning_warning_enemy_rad));
    exe::EffectSoundSamples_AppendRetained(effectSoundSamples, exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, &string));
    auto* child_05 = local.field_0.get();
    if (child_05) {
        letGo(child_05);
        local.field_0.address = 0;
    }
    string.destroy();
    return self;
}

// 5BD050
void function_5BD050(Object_12* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    auto* child_4 = self->field_4.get();
    if (child_4->field_15 != 0) {
        auto* child_8 = child_4->field_8.get();
        self->field_4.address = addressOf(child_8);
        if (child_8->field_15 == 0) return;
        checked::checkIterator(false);
        return;
    }
    auto* child_0 = child_4->field_0.get();
    if (child_0->field_15 == 0) {
        auto* child_82 = child_0->field_8.get();
        if (child_82->field_15 == 0) {
            for (;;) {
                auto* child_83 = child_82->field_8.get();
                if (child_83->field_15 != 0) break;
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
    if (child_42->field_15 == 0) {
        while (self->field_4.get() == child_42->field_0.get()) {
            self->field_4.address = addressOf(child_42);
            child_42 = child_42->field_4.get();
            if (child_42->field_15 != 0) break;
        }
    }
    if (self->field_4->field_15 != 0) {
        checked::checkIterator(false);
        return;
    }
    self->field_4.address = addressOf(child_42);
}

// 5BDB10
HudMinimapIconEntry* function_5BDB10(HudMinimapIconEntry* self, u32 arg1) {
    self->vtable = kTable_HudMinimapIconEntry;
    auto* widget = self->widget.get();
    if (widget) {
        callVirtual(widget, 1, {1});
        self->widget.address = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 5BDB50
HudMinimapMarker* CG_scalar_deleting_dtor(HudMinimapMarker* self, u32 arg1) {
    self->vtable = kTable_HudMinimapMarker;
    auto* widget = self->widget.get();
    if (widget) {
        callVirtual(widget, 1, {1});
        self->widget.address = 0;
    }
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 5BE240
void HudMinimapScreen_LoadLayout(HudMinimapScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_minimap_compass_Icon));
    self->guiWidget_4C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_minimap_units_white_Group));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1);
    string.destroy();
    callVirtual(childByName, 13 /* SetVisible */, {0});
    struct { String part; u8 rest[20]; } string2_{};
    String& string2 = string2_.part;
    string2.construct(pointer<char>(kText_item_ship_Icon));
    self->templateKind6.address = addressOf(exe::GuiWidget_FindChildByName(childByName, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_item_plane_Icon));
    self->templateKind15.address = addressOf(exe::GuiWidget_FindChildByName(childByName, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_item_sub_Icon));
    self->templateKind8.address = addressOf(exe::GuiWidget_FindChildByName(childByName, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_item_building_Icon));
    self->templateOther.address = addressOf(exe::GuiWidget_FindChildByName(childByName, &string2, 1));
    string2.destroy();
    string2.construct(pointer<char>(kText_item_marker_Icon));
    self->templateNoUnit.address = addressOf(exe::GuiWidget_FindChildByName(childByName, &string2, 1));
    string2.destroy();
    auto* result = callVirtual<Object_20*>(self->templateKind6.get(), 21 /* GetCurrentColor */, {&string2});
    self->field_D0 = result->field_0;
    self->field_D4 = result->field_4;
    self->field_D8 = result->field_8;
    self->field_DC = result->field_C;
    string2.construct(pointer<char>(kText_minimap_units_red_Group));
    auto* childByName2 = exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1);
    string2.destroy();
    callVirtual(childByName2, 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_item_ship_Icon));
    auto* childByName3 = exe::GuiWidget_FindChildByName(childByName2, &string, 1);
    string.destroy();
    auto* result2 = callVirtual<Object_21*>(childByName3, 21 /* GetCurrentColor */, {&string2});
    self->colourSide1 = result2->field_0;
    self->field_84 = result2->field_4;
    self->field_88 = result2->field_8;
    self->field_8C = result2->field_C;
    string2.construct(pointer<char>(kText_minimap_units_blue_Group));
    auto* childByName4 = exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1);
    string2.destroy();
    callVirtual(childByName4, 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_item_ship_Icon));
    auto* childByName5 = exe::GuiWidget_FindChildByName(childByName4, &string, 1);
    string.destroy();
    auto* result3 = callVirtual<Object_22*>(childByName5, 21 /* GetCurrentColor */, {&string2});
    self->colourSide0 = result3->field_0;
    self->field_94 = result3->field_4;
    self->field_98 = result3->field_8;
    self->field_9C = result3->field_C;
    string2.construct(pointer<char>(kText_minimap_units_grey_Group));
    auto* childByName6 = exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1);
    string2.destroy();
    callVirtual(childByName6, 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_item_ship_Icon));
    auto* childByName7 = exe::GuiWidget_FindChildByName(childByName6, &string, 1);
    string.destroy();
    auto* result4 = callVirtual<Object_23*>(childByName7, 21 /* GetCurrentColor */, {&string2});
    self->colourSide2 = result4->field_0;
    self->field_C4 = result4->field_4;
    self->field_C8 = result4->field_8;
    self->field_CC = result4->field_C;
    string2.construct(pointer<char>(kText_minimap_units_yellow_Group));
    auto* childByName8 = exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1);
    string2.destroy();
    callVirtual(childByName8, 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_item_ship_Icon));
    auto* childByName9 = exe::GuiWidget_FindChildByName(childByName8, &string, 1);
    string.destroy();
    auto* result5 = callVirtual<Object_24*>(childByName9, 21 /* GetCurrentColor */, {&string2});
    self->field_A0 = result5->field_0;
    self->field_A4 = result5->field_4;
    self->field_A8 = result5->field_8;
    self->field_AC = result5->field_C;
    string2.construct(pointer<char>(kText_minimap_units_silver_Group));
    auto* childByName10 = exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1);
    string2.destroy();
    callVirtual(childByName10, 13 /* SetVisible */, {0});
    string.construct(pointer<char>(kText_item_ship_Icon));
    auto* childByName11 = exe::GuiWidget_FindChildByName(childByName10, &string, 1);
    string.destroy();
    auto* result6 = callVirtual<Object_25*>(childByName11, 21 /* GetCurrentColor */, {&string2});
    self->field_B0 = result6->field_0;
    self->field_B4 = result6->field_4;
    self->field_B8 = result6->field_8;
    self->field_BC = result6->field_C;
    string2.construct(pointer<char>(kText_minimap_dir_Icon));
    self->guiWidget_48.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string2, 1));
    string2.destroy();
    advance(&string2, 16)->construct(pointer<char>(kText_unit_marker_Group));
    self->iconLayer.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, advance(&string2, 16), 1));
    advance(&string2, 16)->destroy();
}

// 5BFD80
void function_5BFD80() {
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

// 5BFF00
Object_29* function_5BFF00(Length_error_std* self, Object_29* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    u32 value{};
    bool yes{};
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        value = 1u;
        for (;;) {
            yes = to2 < child_42->field_C;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_15 != 0) break;
            child_42 = object2;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_12 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_30* result{};
    Object_13* child_43{};
    Object_13* child_44{};
    if (!yes) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            value = 1u;
            result = exe::function_5BFB90(self, &local, value, child_42, to);
            child_44 = result->field_4.get();
            object->length_error_std_0.address = result->length_error_std_0.address;
            object->field_4.address = addressOf(child_44);
            object->field_8 = 1;
            return object;
        }
        exe::function_5BD050(&local);
        child_43 = local.field_4.get();
    }
    if (child_43->field_C >= *to) {
        object->length_error_std_0.address = local.length_error_std_0.address;
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        return object;
    }
    result = exe::function_5BFB90(self, &local, value, child_42, to);
    child_44 = result->field_4.get();
    object->length_error_std_0.address = result->length_error_std_0.address;
    object->field_4.address = addressOf(child_44);
    object->field_8 = 1;
    return object;
}

// 5C01D0
Object_12* function_5C01D0(Length_error_std* self, Object_12* object, Length_error_std* length_error_std, Object_13* object2, u32* to) {
    Object_12& local2 = argumentObject<Object_12>(2);
    if (self->field_8 == 0) {
        exe::function_5BFB90(self, object, 1, self->field_4, local2.field_8);
        return object;
    }
    auto* child_0 = self->field_4->field_0.get();
    auto* length_error_std_0 = local2.length_error_std_0.get();
    checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
    auto* child_4 = local2.field_4.get();
    Object_29 local{};
    u32* child_8{};
    if (child_4 == child_0) {
        child_8 = local2.field_8.get();
        if (*child_8 < child_4->field_C) {
            exe::function_5BFB90(self, object, 1, child_4, child_8);
            return object;
        }
    }
    else {
        auto* child_42 = self->field_4.get();
        checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
        child_8 = local2.field_8.get();
        if (child_4 == child_42) {
            auto* child_82 = self->field_4->field_8.get();
            if (child_82->field_C < *child_8) {
                exe::function_5BFB90(self, object, 0, child_82, child_8);
                return object;
            }
        }
        else {
            const u32 child_83 = *child_8;
            const u32 value_C = child_4->field_C;
            bool yes = value_C >= child_83;
            if (value_C > child_83) {
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                exe::function_5BD050(&local2);
                const u32 child_84 = *child_8;
                auto* child_43 = local2.field_4.get();
                if (child_43->field_C < child_84) {
                    if (child_43->field_8->field_15 == 0) {
                        exe::function_5BFB90(self, object, 1, child_4, child_8);
                        return object;
                    }
                    exe::function_5BFB90(self, object, 0, child_43, child_8);
                    return object;
                }
                yes = child_4->field_C >= child_84;
            }
            if (!yes) {
                local.field_4.address = self->field_4.address;
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                local.length_error_std_0.address = addressOf(self);
                exe::function_5BCF70(&local2);
                const bool result = exe::function_5BCC00(&local2, &local);
                auto* child_44 = local2.field_4.get();
                if (result || *child_8 < child_44->field_C) {
                    if (child_4->field_8->field_15 == 0) {
                        exe::function_5BFB90(self, object, 1, child_44, child_8);
                        return object;
                    }
                    exe::function_5BFB90(self, object, 0, child_4, child_8);
                    return object;
                }
            }
        }
    }
    auto* result2 = exe::function_5BFF00(self, &local, child_8);
    object->length_error_std_0.address = result2->length_error_std_0.address;
    object->field_4.address = result2->field_4.address;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::Unknown_VtCF0ED8_Destruct), "auto_menu", "Unknown_VtCF0ED8_Destruct", GAME_MEMBER(Unknown_VtCF0ED8_Destruct)},
    {EXE_ROW(fn::menu::fn_5BA6D0), "auto_menu", "function_5BA6D0", GAME_MEMBER(function_5BA6D0)},
    {EXE_ROW(fn::other::Unknown_VtCF0ED8_Construct_005ba7b0), "auto_menu", "Unknown_VtCF0ED8_Construct", GAME_MEMBER(Unknown_VtCF0ED8_Construct)},
    {EXE_ROW(fn::menu::fn_5BD050), "auto_menu", "function_5BD050", GAME_MEMBER(function_5BD050)},
    {EXE_ROW(fn::menu::function_5BDB10), "auto_menu", "function_5BDB10", GAME_MEMBER(function_5BDB10)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor), "auto_menu", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::menu::HudMinimapScreen_LoadLayout), "auto_menu", "HudMinimapScreen_LoadLayout", GAME_MEMBER(HudMinimapScreen_LoadLayout)},
    {EXE_ROW(fn::menu::function_5BFD80), "auto_menu", "function_5BFD80", GAME_STDCALL(function_5BFD80)},
    {EXE_ROW(fn::menu::fn_5BFF00), "auto_menu", "function_5BFF00", GAME_MEMBER(function_5BFF00)},
    {EXE_ROW(fn::menu::function_5C01D0), "auto_menu", "function_5C01D0", GAME_MEMBER(function_5C01D0)},
};
extern "C" const x32::Fn k3a_005BA7B0 = GAME_MEMBER(Unknown_VtCF0ED8_Construct); extern "C" void k3_005BA7B0(x32::Cpu& c) { k3a_005BA7B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005BD050 = GAME_MEMBER(function_5BD050); extern "C" void k3_005BD050(x32::Cpu& c) { k3a_005BD050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005BFF00 = GAME_MEMBER(function_5BFF00); extern "C" void k3_005BFF00(x32::Cpu& c) { k3a_005BFF00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
