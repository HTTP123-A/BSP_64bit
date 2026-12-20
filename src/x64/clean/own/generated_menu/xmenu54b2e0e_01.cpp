// xmenu54b2e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu54b2e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu54b2e0e {
namespace {
// 54B2E0
// to polish: 2 places without a name
Object_1* TMPL_ByteVector_Insert(s32 value, Object_1* object, Object_2* object2, Object_3* object3, Object_4* object4) {
    auto* child_4 = pointer<Object_2>(value)->field_4.get();
    s32 value2{};
    s32 value3{};
    Object_3* child_42{};
    if (child_4) {
        auto* child_8 = pointer<Object_2>(value)->field_8.get();
        if (child_8 != child_4) {
            checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
            checked::checkIteratorOwner(addressOf(object2), value);
            value3 = s32(addressOf(object3) - addressOf(child_4));
            exe::TMPL_ByteVector_InsertN(value, object2, object3, 1, object4);
            child_42 = pointer<Object_2>(value)->field_4.get();
            checked::checkIteratorRange(addressOf(child_42), at<u32>(pointer<Object_2>(value), 8));
            value2 = addressOf(advance(child_42, value3));
            checked::checkIteratorPoint(pointer<Object_2>(value), value2);
            object->field_4 = value2;
            object->field_0 = value;
            return object;
        }
    }
    value3 = 0;
    exe::TMPL_ByteVector_InsertN(value, object2, object3, 1, object4);
    child_42 = pointer<Object_2>(value)->field_4.get();
    checked::checkIteratorRange(addressOf(child_42), at<u32>(pointer<Object_2>(value), 8));
    value2 = addressOf(advance(child_42, value3));
    checked::checkIteratorPoint(pointer<Object_2>(value), value2);
    object->field_4 = value2;
    object->field_0 = value;
    return object;
}

// 54B530
// to polish: 24 places without a name, block left with break, long
void MainMenuCommandBar_Rebuild(MainMenuCommandBar* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15) {
    Object_4& local2 = argumentObject<Object_4>(1);
    s32 local3{};
    local3 = arg15;
    Object_8 local{};
    local.mainMenuCommandBar_48.address = addressOf(self);
    exe::MainMenuCommandBar_HideAlternateWidgets(self);
    exe::MainMenuCommandBar_HideGlyphWidgets(self);
    local.field_3C.construct(pointer<char>(kText_button_FrameBox));
    auto* childByName = exe::GuiWidget_FindChildByName(self->moviePlayMovie, &local.field_3C, 1);
    callVirtual(childByName, 13 /* SetVisible */, {g_E198C4.address != 0});
    local.field_3C.destroy();
    auto* object = &self->glyphs;
    auto* p = pointer<s32>(0x5);
    s32* child_30{};
    for (;;) {
        callVirtual(pointer<void>(at<s32>(object, -20)), 13, {0});
        callVirtual(object->textContext_0.get(), 13, {0});
        exe::TextContext_ClearGlyphChildren(object->textContext_0);
        object = advance(object, 4);
        child_30 = advance(p, -1);
        if (p == pointer<s32>(0x1)) break;
        p = child_30;
    }
    local.field_14.field_4.address = 0;
    local.field_14.field_8.address = 0;
    local.field_20 = 0;
    local.field_4.address = 0;
    local.field_8.address = 0;
    local.field_C = 0;
    local.field_30.address = addressOf(child_30);
    local.field_34 = 0;
    local.field_38 = 0;
    Object_3* child_4{};
    s32 value_20{};
    Object_3* child_8{};
    if (local2.field_0 == 0) {
        child_4 = nullptr;
        child_8 = nullptr;
        value_20 = 0;
    }
    else {
        exe::TMPL_ByteVector_Insert(&local.field_14, &local.field_4C, &local.field_14, 0, &local2);
        exe::STL_CheckedNativeStringVector_Append(&local, local2.field_4);
        exe::function_54B470(&local.field_2C, &local2.field_8);
        value_20 = local.field_20;
        child_8 = local.field_14.field_8.get();
        child_4 = local.field_14.field_4.get();
        child_30 = local.field_30.get();
    }
    const u32 value_C = local2.field_C;
    if (u8(value_C) != 0) {
        if (child_4 && u32(s32(addressOf(child_8) - addressOf(child_4))) < u32(value_20 - s32(addressOf(child_4)))) {
            child_8->items_0[0] = u8(value_C);
            local.field_14.field_8.address = addressOf(&child_8->field_1);
        }
        else {
            checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
            exe::TMPL_ByteVector_Insert(&local.field_14, &local.field_4C, &local.field_14, child_8, &local2.field_C);
        }
        exe::STL_CheckedNativeStringVector_Append(&local, local2.field_10);
        exe::function_54B470(&local.field_2C, &local2.field_14);
        value_20 = local.field_20;
        child_8 = local.field_14.field_8.get();
        child_4 = local.field_14.field_4.get();
        child_30 = local.field_30.get();
    }
    const u32 value = (value_C & 0xFFFFFF00u) | local2.field_18;
    if (u8(value) != 0) {
        if (child_4 && u32(s32(addressOf(child_8) - addressOf(child_4))) < u32(value_20 - s32(addressOf(child_4)))) {
            child_8->items_0[0] = u8(value);
            local.field_14.field_8.address = addressOf(&child_8->field_1);
        }
        else {
            checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
            exe::TMPL_ByteVector_Insert(&local.field_14, &local.field_4C, &local.field_14, child_8, &local2.field_18);
        }
        exe::STL_CheckedNativeStringVector_Append(&local, local2.field_1C);
        exe::function_54B470(&local.field_2C, &local2.field_20);
        value_20 = local.field_20;
        child_8 = local.field_14.field_8.get();
        child_4 = local.field_14.field_4.get();
        child_30 = local.field_30.get();
    }
    const u32 value2 = (value & 0xFFFFFF00u) | local2.field_24;
    if (u8(value2) != 0) {
        if (child_4 && u32(s32(addressOf(child_8) - addressOf(child_4))) < u32(value_20 - s32(addressOf(child_4)))) {
            child_8->items_0[0] = u8(value2);
            local.field_14.field_8.address = addressOf(&child_8->field_1);
        }
        else {
            checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
            exe::TMPL_ByteVector_Insert(&local.field_14, &local.field_4C, &local.field_14, child_8, &local2.field_24);
        }
        exe::STL_CheckedNativeStringVector_Append(&local, local2.field_28);
        exe::function_54B470(&local.field_2C, &local2.field_2C);
        value_20 = local.field_20;
        child_8 = local.field_14.field_8.get();
        child_4 = local.field_14.field_4.get();
        child_30 = local.field_30.get();
    }
    MainMenuCommandBar* mainMenuCommandBar = pointer<MainMenuCommandBar>((value2 & 0xFFFFFF00u) | local2.field_30);
    if (u8(addressOf(mainMenuCommandBar)) != 0) {
        if (child_4 && u32(s32(addressOf(child_8) - addressOf(child_4))) < u32(value_20 - s32(addressOf(child_4)))) {
            child_8->items_0[0] = addressOf(mainMenuCommandBar);
            local.field_14.field_8.address = addressOf(&child_8->field_1);
        }
        else {
            checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
            exe::TMPL_ByteVector_Insert(&local.field_14, &local.field_4C, &local.field_14, child_8, &local2.field_30);
        }
        exe::STL_CheckedNativeStringVector_Append(&local, local2.field_34);
        exe::function_54B470(&local.field_2C, &local3);
        child_8 = local.field_14.field_8.get();
        child_4 = local.field_14.field_4.get();
        child_30 = local.field_30.get();
    }
    if (child_4 && child_8 != child_4) {
        if (self->shown == 0) {
            self->active = 1;
            self->shown = 1;
            exe::FrontEndScreen_CommitVisibility(self);
            callVirtual(self, 6);
            child_8 = local.field_14.field_8.get();
            child_4 = local.field_14.field_4.get();
            child_30 = local.field_30.get();
        }
        const u32 value3 = g_F88A30 != 0 ? 0x1000000u : 0u;
        const s32 value4 = child_4 ? s32(addressOf(child_8) - addressOf(child_4)) : 0;
        local.field_54 = value4;
        local.mainMenuCommandBar_10.address = 0;
        if (value4 > 0) {
            local.field_44.address = value4 * 20 + kTable_MainMenuCommandBar;
            s32 length2{};
            String* string{};
            String* child_42{};
            MainMenuCommandBar* mainMenuCommandBar_10{};
            float x{};
            s32 value5{};
            String* child_44{};
            char* characters{};
            GuiWidget* guiWidget_98{};
            Object_10* object2{};
            char* singleton{};
            String* string2{};
            MainMenuCommandBar* mainMenuCommandBar2{};
            s32 value6{};
            String* string3{};
            MainMenuCommandBar* mainMenuCommandBar_48{};
            String* concatChar{};
            String* child_82{};
            String* child_45{};
            MainMenuCommandBar* mainMenuCommandBar_482{};
            String* concatChar2{};
            String* child_43{};
            String* child_46{};
            s32 value7{};
            Object_12* size{};
            String* string4{};
            do {
                s32 value_0 = local.field_44->field_0;
                auto* mainMenuCommandBar_102 = local.mainMenuCommandBar_10.get();
                if (!child_30 || addressOf(mainMenuCommandBar_102) >= u32(local.field_34 - s32(addressOf(child_30)) >> 2)) {
                    checked::checkIterator(false);
                    child_30 = local.field_30.get();
                }
                if (child_30[s32(addressOf(mainMenuCommandBar_102))] == 0) {
                    value_0 = 3;
                }
                else {
                    if (!child_30 || addressOf(mainMenuCommandBar_102) >= u32(local.field_34 - s32(addressOf(child_30)) >> 2)) {
                        checked::checkIterator(false);
                        child_30 = local.field_30.get();
                    }
                    if (child_30[s32(addressOf(mainMenuCommandBar_102))] == 2) value_0 = 4;
                }
                GuiText* guiText = pointer<GuiText>(at<s32>(&local.mainMenuCommandBar_48->glyphs, value_0 * 4));
                callVirtual(guiText, 13 /* SetVisible */, {1});
                auto* child_47 = local.field_14.field_4.get();
                if (!child_47 || addressOf(mainMenuCommandBar_102) >= u32(s32(local.field_14.field_8.address - addressOf(child_47)))) {
                    checked::checkIterator(false);
                    child_47 = local.field_14.field_4.get();
                }
                do {
                    mainMenuCommandBar2 = pointer<MainMenuCommandBar>((addressOf(mainMenuCommandBar) & 0xFFFFFF00u) | at<u8>(child_47, s32(addressOf(mainMenuCommandBar_102))));
                    local.field_58 = addressOf(mainMenuCommandBar2);
                    exe::NativeString_ConstructByte(&local.field_24, at<s32>(&local, 88));
                    if (u8(addressOf(mainMenuCommandBar2)) == 9) {
                        concatChar = exe::NativeString_ConcatChar(exe::NativeString_ConcatChar(exe::NativeString_ConstructByte(&local.field_7C, -76), &local.field_5C, 47), &local.field_84, -74);
                        local.field_24.assign(*concatChar);
                        local.field_84.destroy();
                        local.field_5C.destroy();
                        characters = local.field_7C.characters.get();
                        if (!characters) break;
                        length2 = local.field_7C.length;
                    }
                    else {
                        if (u8(addressOf(mainMenuCommandBar2)) != 1) break;
                        concatChar2 = exe::NativeString_ConcatChar(exe::NativeString_ConcatChar(exe::NativeString_ConstructByte(&local.field_6C, -73), &local.field_74, 47), &local.field_64, -72);
                        local.field_24.assign(*concatChar2);
                        local.field_64.destroy();
                        local.field_74.destroy();
                        characters = local.field_6C.characters.get();
                        if (!characters) break;
                        length2 = local.field_6C.length;
                    }
                    singleton = exe::SizedStoragePool_GetSingleton(characters);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
                } while (false);
                do {
                    exe::GuiText_SetLocalisedCString(guiText, mainMenuCommandBar2, s32(game::exe::var::strings::empty), 1);
                    if (value3 >> 24 == 0u) {
                        do {
                            callVirtual(guiText, 13 /* SetVisible */, {0});
                            child_43 = local.field_4.get();
                            mainMenuCommandBar_10 = local.mainMenuCommandBar_10.get();
                            if (child_43) {
                                child_82 = local.field_8.get();
                                if (addressOf(mainMenuCommandBar_10) < u32(s32(addressOf(child_82) - addressOf(child_43)) >> 3)) break;
                            }
                            checked::checkIterator(false);
                            child_82 = local.field_8.get();
                            child_43 = local.field_4.get();
                        } while (false);
                        object2 = pointer<Object_10>(s32(addressOf(mainMenuCommandBar_10)) * 8);
                        value6 = at<s32>(object2, s32(addressOf(child_43)) + 4);
                        if (value6 != 0) {
                            if (exe::stricmp(value6, kText_globals_navigate) == 0) break;
                            child_82 = local.field_8.get();
                            child_43 = local.field_4.get();
                        }
                        if (!child_43 || addressOf(mainMenuCommandBar_10) >= u32(s32(addressOf(child_82) - addressOf(child_43)) >> 3)) {
                            checked::checkIterator(false);
                            child_82 = local.field_8.get();
                            child_43 = local.field_4.get();
                        }
                        value5 = at<s32>(object2, s32(addressOf(child_43)) + 4);
                        if (value5 != 0) {
                            if (exe::stricmp(value5, kText_globals_scroll_menu) == 0) break;
                            child_82 = local.field_8.get();
                            child_43 = local.field_4.get();
                        }
                        if (!child_43 || addressOf(mainMenuCommandBar_10) >= u32(s32(addressOf(child_82) - addressOf(child_43)) >> 3)) {
                            checked::checkIterator(false);
                            child_43 = local.field_4.get();
                        }
                        value7 = at<s32>(object2, s32(addressOf(child_43)) + 4);
                        if (value7 == 0 || exe::stricmp(value7, kText_globals_change) != 0) {
                            local.field_9C = 0.0f;
                            local.field_A0 = 0.0f;
                            local.field_A4 = 0.0f;
                            local.field_A8 = 1.0f;
                            exe::GuiText_ConfigureShadow(guiText, 1, 0, s32(floatBits(0.05f)), &local.field_9C);
                            exe::GuiText_SetLocalisedSource(guiText, mainMenuCommandBar_10, &local.field_24, 1);
                            mainMenuCommandBar_48 = local.mainMenuCommandBar_48.get();
                            callVirtual(pointer<void>(at<s32>(mainMenuCommandBar_48, value_0 * 4 + 132)), 13, {1});
                            child_44 = local.field_4.get();
                            if (!child_44 || local.mainMenuCommandBar_10.address >= u32(s32(local.field_8.address - addressOf(child_44)) >> 3)) {
                                checked::checkIterator(false);
                                child_44 = local.field_4.get();
                            }
                            exe::GuiText_SetEllipsizedSource(at<s32>(mainMenuCommandBar_48, value_0 * 4 + 132), mainMenuCommandBar_48, &object2->items_0[s32(addressOf(child_44))], -1.0f, 1);
                            child_46 = local.field_4.get();
                            if (!child_46 || local.mainMenuCommandBar_10.address >= u32(s32(local.field_8.address - addressOf(child_46)) >> 3)) {
                                checked::checkIterator(false);
                                child_46 = local.field_4.get();
                            }
                            string4 = as<String>(&object2->items_0[s32(addressOf(child_46))]);
                            string = as<String>(advance(mainMenuCommandBar_48, value_0 * 8 + 92));
                            string->assign(*string4);
                            callVirtual(mainMenuCommandBar_48->guiWidget_98[value_0].get(), 13 /* SetVisible */, {1});
                            size = exe::GuiWidget_GetSize(mainMenuCommandBar_48->guiWidget_98[value_0]);
                            x = at<float>(pointer<u8>(at<s32>(mainMenuCommandBar_48, value_0 * 4 + 132)), 276) / 9.6e+02f;
                            guiWidget_98 = mainMenuCommandBar_48->guiWidget_98[value_0].get();
                            local.field_4C.field_4 = bitsOf(size->field_4);
                            local.field_3C.length = bitsOf(x);
                            local.field_4C.field_0 = bitsOf(floatOf(local.field_3C.length) + 0.04f);
                            callVirtual(guiWidget_98, 22 /* SetSize */, {&local.field_4C});
                            mainMenuCommandBar_10 = local.mainMenuCommandBar_10.get();
                        }
                    }
                    else {
                        local.field_8C = 0.0f;
                        local.field_90 = 0.0f;
                        local.field_94 = 0.0f;
                        local.field_98 = 1.0f;
                        exe::GuiText_ConfigureShadow(guiText, 1, 0, s32(floatBits(0.05f)), &local.field_8C);
                        exe::GuiText_SetLocalisedSource(guiText, mainMenuCommandBar2, &local.field_24, 1);
                        mainMenuCommandBar_482 = local.mainMenuCommandBar_48.get();
                        callVirtual(mainMenuCommandBar_482->commandTexts[value_0].get(), 13 /* SetVisible */, {1});
                        child_45 = local.field_4.get();
                        mainMenuCommandBar_10 = local.mainMenuCommandBar_10.get();
                        if (!child_45 || addressOf(mainMenuCommandBar_10) >= u32(s32(local.field_8.address - addressOf(child_45)) >> 3)) {
                            checked::checkIterator(false);
                            child_45 = local.field_4.get();
                        }
                        exe::GuiText_SetEllipsizedSource(mainMenuCommandBar_482->commandTexts[value_0], mainMenuCommandBar_10, child_45 + s32(addressOf(mainMenuCommandBar_10)), -1.0f, 1);
                        child_42 = local.field_4.get();
                        if (!child_42 || addressOf(mainMenuCommandBar_10) >= u32(s32(local.field_8.address - addressOf(child_42)) >> 3)) {
                            checked::checkIterator(false);
                            child_42 = local.field_4.get();
                        }
                        string2 = child_42 + s32(addressOf(mainMenuCommandBar_10));
                        string3 = as<String>(advance(mainMenuCommandBar_482, value_0 * 8 + 92));
                        string3->assign(*string2);
                    }
                } while (false);
                local.field_24.destroy();
                local.field_44.address = addressOf(advance(local.field_44.get(), 4));
                child_30 = local.field_30.get();
                mainMenuCommandBar = advance(mainMenuCommandBar_10, 1);
                local.mainMenuCommandBar_10.address = addressOf(mainMenuCommandBar);
            } while (s32(addressOf(mainMenuCommandBar)) < local.field_54);
            child_4 = local.field_14.field_4.get();
        }
        if (child_30) {
            exe::free(child_30);
            child_4 = local.field_14.field_4.get();
        }
        auto* child_48 = local.field_4.get();
        local.field_30.address = 0;
        local.field_34 = 0;
        local.field_38 = 0;
        if (child_48) {
            auto* child_83 = local.field_8.get();
            for (; child_48 != child_83; ++child_48) child_48->destroy();
            exe::free(local.field_4);
            child_4 = local.field_14.field_4.get();
        }
    }
    else {
        if (child_30) {
            exe::free(child_30);
            child_4 = local.field_14.field_4.get();
        }
        local.field_30.address = 0;
        local.field_34 = 0;
        local.field_38 = 0;
        if (local.field_4) {
            exe::STL_NativeStringRange_Destroy(local.field_4, local.field_8, &local, local.field_3C.length);
            exe::free(local.field_4);
            child_4 = local.field_14.field_4.get();
        }
    }
    local.field_4.address = 0;
    local.field_8.address = 0;
    local.field_C = 0;
    const bool yes = !child_4;
    if (!yes) exe::free(child_4);
}

// 54D550
// to polish: 4 places without a name
void HudHintsScreen_Destruct(HudHintsScreen* self) {
    self->vtable = kTable_HudHintsScreen;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->page);
    auto* object = &self->playing;
    s32 value = 2;
    for (;;) {
        auto* child_0 = object->field_0.get();
        if (child_0) {
            callVirtual(child_0, 2, {0});
            auto* child_02 = object->field_0.get();
            if (child_02) {
                letGo(child_02);
                object->field_0.address = 0;
            }
            object->field_0.address = 0;
        }
        Object_18* object2 = pointer<Object_18>(at<s32>(object, -8));
        if (object2) {
            letGo(object2);
            at<s32>(object, -8) = 0;
        }
        at<s32>(object, -8) = 0;
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    exe::destroyArray(&self->playing, 4, 2, kFunction_RefCountedPointerSlot_Destroy);
    exe::destroyArray(&self->samples, 4, 2, kFunction_RefCountedPointerSlot_Destroy_);
    exe::FrontEndScreen_Destruct(self);
}

// 54D980
void HudHintsScreen_Layout(HudHintsScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_hints_pause_Group));
    self->largeGroup.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_hints_title_Text));
    self->largeTitle.address = addressOf(exe::GuiWidget_FindChildByName(self->largeGroup, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_hints_description_Text));
    self->largeText.address = addressOf(exe::GuiWidget_FindChildByName(self->largeGroup, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_hints_button_Text));
    self->buttonText.address = addressOf(exe::GuiWidget_FindChildByName(self->largeGroup, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_hints_1_Icon));
    self->guiWidget_3C.address = addressOf(exe::GuiWidget_FindChildByName(self->largeGroup, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_hints_2_Icon));
    self->guiWidget_40.address = addressOf(exe::GuiWidget_FindChildByName(self->largeGroup, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_hints_FrameBox));
    self->largeBack.address = addressOf(exe::GuiWidget_FindChildByName(self->largeGroup, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_hints_normal_Group));
    self->smallGroup.address = addressOf(exe::GuiWidget_FindChildByName(self->page, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_hints_description_Text));
    self->smallText.address = addressOf(exe::GuiWidget_FindChildByName(self->smallGroup, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_hints_FrameBox));
    self->smallBack.address = addressOf(exe::GuiWidget_FindChildByName(self->smallGroup, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_hints_1_Icon));
    self->guiWidget_44.address = addressOf(exe::GuiWidget_FindChildByName(self->smallGroup, &string2, 1));
    string2.destroy();
}

// 54E3D0
// to polish: 2 places without a name
s32 HudHintsScreen_Exit(HudHintsScreen* self) {
    callVirtual(self->largeGroup.get(), 13 /* SetVisible */, {0});
    exe::Game_SetHintPause(g_E188A8, 0);
    exe::PooledStringList_ClearStorage(advance(exe::AwardTracker_GetSingleton(0), 72));
    auto* string = as<String>(advance(exe::AwardTracker_GetSingleton(0), 28));
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    return callVirtual<s32>(self->smallGroup.get(), 13 /* SetVisible */, {0});
}

// 54E440
// to polish: block left with break
void TutorialHint_AdvanceBasicStep(TutorialHint* self) {
    self->field_8 = 0;
    self->field_9 = 0;
    callVirtual(self->field_20.get(), 13, {0});
    exe::Game_SetHintPause(g_E188A8, 0);
    self->field_54 = 0.0f;
    auto* singleton = exe::InputManager_GetSingleton(0);
    exe::InputAction_Reset(singleton->field_4 + 12240);
    auto* singleton2 = exe::InputManager_GetSingleton(0);
    exe::InputAction_Reset(singleton2->field_4 + 3552);
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    String string2{};
    do {
        exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(0), &string2);
        auto* characters = string2.characters.get();
        if (characters && exe::stricmp(characters, kText_BASICPLANE) == 0) {
            exe::NativeString_Resize(&string, 11, 0);
            auto* characters2 = string.characters.get();
            if (characters2) std::memcpy(characters2, pointer<void>(kText_BASICPLANE2), u32(string.length));
        }
        else {
            s32 value{};
            if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_BASICPLANE2)) {
                if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_BASICSHIP)) {
                    if (!exe::NativeString_EqualsCStringInsensitive(&string2, kText_BASICSUB)) break;
                    value = kText_BASICSUB2;
                }
                else {
                    value = kText_BASICSHIP2;
                }
            }
            else {
                value = kText_BASICPLANE3;
            }
            exe::NativeString_AssignCString(&string, value);
        }
    } while (false);
    exe::AwardTracker_FinishActiveHint(exe::AwardTracker_GetSingleton(0));
    if (string.length != 0) exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string, 0);
    string2.destroy();
    string.destroy();
}

// 54E610
void HudHintsScreen_Dismiss(HudHintsScreen* self) {
    self->timeLeft = 0.0f;
    if (!callVirtual<bool>(self->largeGroup.get(), 14 /* IsVisible */)) {
        if (callVirtual<bool>(self->smallGroup.get(), 14 /* IsVisible */)) callVirtual(self->smallGroup.get(), 13 /* SetVisible */, {0});
    }
    else {
        callVirtual(self->largeGroup.get(), 13 /* SetVisible */, {0});
        exe::Game_SetHintPause(g_E188A8, 0);
        auto* game2 = g_E188A8.get();
        if (game2->field_634 != 0) {
            exe::Game_SetCinematicMode(game2, 0, 0, 1);
            exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), 27, 0);
            exe::Game_SetGuiLayersVisible(g_E188A8, 1);
            exe::AwardTracker_FinishActiveHint(exe::AwardTracker_GetSingleton(0));
            return;
        }
    }
    exe::AwardTracker_FinishActiveHint(exe::AwardTracker_GetSingleton(0));
}

// 54ED40
Object_24* function_54ED40(Object_23* self, s32 arg1) {
    checked::checkIndex<28>(self, arg1);
    return pointer<Object_24>(self->field_4 + arg1 * 28);
}

// 54EFC0
// to polish: 12 places without a name
Object_29* HudIdleCameraScreen_Exit(HudIdleCameraScreen* self) {
    Object_27* object = pointer<Object_27>(s32(addressOf(exe::Game_GetEffectiveGameMode(g_E188A8))) * 16);
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_E1932C = object->field_E1932C.get();
        if (!child_E1932C) break;
        const s32 value3 = object->field_E19330 - s32(addressOf(child_E1932C));
        const u32 value4 = value3 / 28;
        if (value >= value4) break;
        checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
        auto* child_E1932C3 = object->field_E1932C.get();
        if (at<s32>(child_E1932C3, value2) != 0) {
            void* p = !self ? nullptr : &self->field_8;
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            if (exe::Observer_IsPairRegistered(at<s32>(object->field_E1932C, value2), p)) {
                void* p2 = !self ? nullptr : &self->field_8;
                checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
                exe::Observer_UnregisterPair(at<s32>(object->field_E1932C, value2), p2);
            }
        }
        checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
        auto* child_E1932C6 = object->field_E1932C.get();
        if (at<s32>(child_E1932C6, value2 + 4) != 0) {
            void* p3 = !self ? nullptr : &self->field_8;
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            if (exe::Observer_IsPairRegistered(at<s32>(object->field_E1932C, value2 + 4), p3)) {
                void* p4 = !self ? nullptr : &self->field_8;
                checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
                exe::Observer_UnregisterPair(at<s32>(object->field_E1932C, value2 + 4), p4);
            }
        }
        ++value;
        value2 += 28;
    }
    u32 value5 = 0u;
    s32 value6 = 0;
    for (;;) {
        auto* child_E193AC = object->field_E193AC.get();
        if (!child_E193AC) return child_E193AC;
        const s32 value7 = object->field_E193B0 - s32(addressOf(child_E193AC));
        Object_29* object2 = pointer<Object_29>(value7 / 28);
        auto* object3 = object2;
        if (value5 >= addressOf(object3)) return object3;
        checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
        auto* child_E193AC3 = object->field_E193AC.get();
        if (at<s32>(child_E193AC3, value6) != 0) {
            void* p5 = !self ? nullptr : &self->field_8;
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
            if (exe::Observer_IsPairRegistered(at<s32>(object->field_E193AC, value6), p5)) {
                void* p6 = !self ? nullptr : &self->field_8;
                checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
                exe::Observer_UnregisterPair(at<s32>(object->field_E193AC, value6), p6);
            }
        }
        checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
        auto* child_E193AC6 = object->field_E193AC.get();
        if (at<s32>(child_E193AC6, value6 + 4) != 0) {
            void* p7 = !self ? nullptr : &self->field_8;
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
            if (exe::Observer_IsPairRegistered(at<s32>(object->field_E193AC, value6 + 4), p7)) {
                void* p8 = !self ? nullptr : &self->field_8;
                checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
                exe::Observer_UnregisterPair(at<s32>(object->field_E193AC, value6 + 4), p8);
            }
        }
        ++value5;
        value6 += 28;
    }
}

// 54F3E0
// to polish: 8 places without a name
Object_26* HudIdleCameraScreen_OnObservedReleased(HudIdleCameraScreen* self, s32 arg1) {
    auto* effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
    if (arg1 == self->field_14) {
        self->field_14 = 0;
        return effectiveGameMode;
    }
    Object_30* object = pointer<Object_30>(s32(addressOf(effectiveGameMode)) * 16);
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_E1932C = object->field_E1932C.get();
        if (!child_E1932C) break;
        const s32 value3 = object->field_E19330 - s32(addressOf(child_E1932C));
        const u32 value4 = value3 / 28;
        if (value >= value4) break;
        checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
        auto* child_E1932C3 = object->field_E1932C.get();
        if (arg1 == at<s32>(child_E1932C3, value2)) {
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            at<s32>(object->field_E1932C, value2) = 0;
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            object->field_E1932C->items_18[value2] = 0;
        }
        checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
        auto* child_E1932C6 = object->field_E1932C.get();
        if (arg1 == at<s32>(child_E1932C6, value2 + 4)) {
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            at<s32>(object->field_E1932C, value2 + 4) = 0;
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            object->field_E1932C->items_18[value2] = 0;
        }
        ++value;
        value2 += 28;
    }
    u32 value5 = 0u;
    s32 value6 = 0;
    for (;;) {
        auto* child_E193AC = object->field_E193AC.get();
        if (!child_E193AC) return child_E193AC;
        const s32 value7 = object->field_E193B0 - s32(addressOf(child_E193AC));
        Object_26* object2 = pointer<Object_26>(value7 / 28);
        auto* object3 = object2;
        if (value5 >= addressOf(object3)) return object3;
        checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
        auto* child_E193AC3 = object->field_E193AC.get();
        if (arg1 == at<s32>(child_E193AC3, value6)) {
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
            at<s32>(object->field_E193AC, value6) = 0;
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
            object->field_E193AC->items_18[value6] = 0;
        }
        checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
        auto* child_E193AC6 = object->field_E193AC.get();
        if (arg1 == at<s32>(child_E193AC6, value6 + 4)) {
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
            at<s32>(object->field_E193AC, value6 + 4) = 0;
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value5);
            object->field_E193AC->items_18[value6] = 0;
        }
        ++value5;
        value6 += 28;
    }
}

// 54F900
// to polish: 24 places without a name
Object_40* HudIdleCameraScreen_Enter(HudIdleCameraScreen* self) {
    if (!self->bsp_1C) {
        auto* new_ = exe::operator_new(900);
        std::memset(new_, 0, 900u);
        BSP* constructBase{};
        if (!new_) {
            constructBase = nullptr;
        }
        else {
            constructBase = exe::CameraMover_ConstructBase(new_);
        }
        self->bsp_1C.address = addressOf(constructBase);
        Object_32 local{};
        local.field_0 = 1.0f;
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 1.0f;
        local.field_18 = 0.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 1.0f;
        local.field_2C = 0.0f;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = 0.0f;
        local.field_3C = 1.0f;
        exe::EntityPlaceAndCommit(constructBase, 0, g_E188A8->world, &local);
        exe::Observer_RegisterPair(self->bsp_1C, &self->field_8);
    }
    auto* camera = g_E188A8->camera.get();
    if (!(camera->flags & 2)) exe::Transform_RefreshWorldMatrix(camera);
    exe::Matrix_Copy4x4X87(as<Matrix>(self->bsp_1C->items_74), as<Matrix>(camera->world));
    self->field_20 = 1e+01f;
    self->field_24 = 0;
    exe::Game_SetCameraMover(g_E188A8, self->bsp_1C);
    Object_37* object = pointer<Object_37>(s32(addressOf(exe::Game_GetEffectiveGameMode(g_E188A8))) * 16);
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_E1932C = object->field_E1932C.get();
        if (!child_E1932C) break;
        const s32 value3 = object->field_E19330 - s32(addressOf(child_E1932C));
        const u32 value4 = value3 / 28;
        if (value >= value4) break;
        checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
        s32 value5 = at<s32>(object->field_E1932C, value2 + 12);
        if (value5 == 0) value5 = game::exe::var::data::data_E1931C;
        checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
        auto* object2 = as<Object_39>(advance(object->field_E1932C.get(), value2));
        object2->field_0 = exe::EntityRegistry_FindEntityByName(g_E188A8->world, value5);
        checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
        auto* child_E1932C5 = object->field_E1932C.get();
        if (at<s32>(child_E1932C5, value2) != 0) {
            void* p = &self->field_8;
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            if (!exe::Observer_IsPairRegistered(at<s32>(object->field_E1932C, value2), p)) {
                checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
                exe::Observer_RegisterPair(at<s32>(object->field_E1932C, value2), p);
            }
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            s32 value6 = at<s32>(object->field_E1932C, value2 + 20);
            if (value6 == 0) value6 = game::exe::var::data::data_E1931C;
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            auto* object3 = as<Object_39>(advance(object->field_E1932C.get(), value2));
            object3->field_4 = exe::EntityRegistry_FindEntityByName(g_E188A8->world, value6);
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            auto* child_E1932C10 = object->field_E1932C.get();
            if (at<s32>(child_E1932C10, value2 + 4) != 0) {
                void* p2 = &self->field_8;
                checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
                if (!exe::Observer_IsPairRegistered(at<s32>(object->field_E1932C, value2 + 4), p2)) {
                    checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
                    exe::Observer_RegisterPair(at<s32>(object->field_E1932C, value2 + 4), p2);
                }
                checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
                object->field_E1932C->items_18[value2] = 1;
                ++value;
                value2 += 28;
                continue;
            }
            else {
                checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
            }
        }
        else {
            checked::checkIndex<28>(advance(&object->field_E1932C, -4), value);
        }
        object->field_E1932C->items_18[value2] = 0;
        ++value;
        value2 += 28;
    }
    u32 value7 = 0u;
    s32 value8 = 0;
    for (;;) {
        auto* child_E193AC = object->field_E193AC.get();
        if (!child_E193AC) return child_E193AC;
        const s32 value9 = object->field_E193B0 - s32(addressOf(child_E193AC));
        Object_40* object4 = pointer<Object_40>(value9 / 28);
        auto* object5 = object4;
        if (value7 >= addressOf(object5)) return object5;
        checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
        s32 value10 = at<s32>(object->field_E193AC, value8 + 12);
        if (value10 == 0) value10 = game::exe::var::data::data_E1931C;
        checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
        auto* object6 = as<Object_41>(advance(object->field_E193AC.get(), value8));
        object6->field_0 = exe::EntityRegistry_FindEntityByName(g_E188A8->world, value10);
        checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
        auto* child_E193AC5 = object->field_E193AC.get();
        if (at<s32>(child_E193AC5, value8) == 0) {
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
            object->field_E193AC->items_18[value8] = 0;
            ++value7;
            value8 += 28;
        }
        else {
            void* p3 = &self->field_8;
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
            if (!exe::Observer_IsPairRegistered(at<s32>(object->field_E193AC, value8), p3)) {
                checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
                exe::Observer_RegisterPair(at<s32>(object->field_E193AC, value8), p3);
            }
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
            s32 value11 = at<s32>(object->field_E193AC, value8 + 20);
            if (value11 == 0) value11 = game::exe::var::data::data_E1931C;
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
            auto* object7 = as<Object_41>(advance(object->field_E193AC.get(), value8));
            object7->field_4 = exe::EntityRegistry_FindEntityByName(g_E188A8->world, value11);
            checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
            auto* child_E193AC10 = object->field_E193AC.get();
            if (at<s32>(child_E193AC10, value8 + 4) == 0) {
                checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
                ++value7;
                const s32 value12 = value8 + 28;
                object->field_E193AC->items_18[value8] = 0;
                value8 = value12;
            }
            else {
                void* p4 = &self->field_8;
                checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
                if (!exe::Observer_IsPairRegistered(at<s32>(object->field_E193AC, value8 + 4), p4)) {
                    checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
                    exe::Observer_RegisterPair(at<s32>(object->field_E193AC, value8 + 4), p4);
                }
                checked::checkIndex<28>(advance(&object->field_E193AC, -4), value7);
                ++value7;
                const s32 value13 = value8 + 28;
                object->field_E193AC->items_18[value8] = 1;
                value8 = value13;
            }
        }
    }
}

// 550410
// to polish: 12 places without a name, block left with break
void HudIdleCameraScreen_Update(HudIdleCameraScreen* self, float x1) {
    if (!self->bsp_1C) return;
    self->field_20 = x1 + self->field_20;
    auto* effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
    auto* game2 = g_E188A8.get();
    const s32 value = at<s32>(pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348)), 40);
    Object_42* object = pointer<Object_42>(s32(addressOf(effectiveGameMode)) * 16);
    s32 value_4{};
    s32 value_E19330{};
    if (value == 0) {
        value_4 = object->field_E19328.field_4;
        if (value_4 == 0) return;
        value_E19330 = object->field_E19330;
    }
    else {
        value_4 = object->field_E193A8.field_4;
        if (value_4 == 0) return;
        value_E19330 = object->field_E193B0;
    }
    const s32 value2 = value_E19330 - value_4;
    const s32 value3 = value2 / 28;
    const s32 value4 = value3;
    if (value4 == 0) return;
    auto* object2 = value != 0 ? &object->field_E193A8 : &object->field_E19328;
    Object_24* result{};
    do {
        result = exe::function_54ED40(object2, 0);
        if (!(self->field_20 > 6.0f) && at<u8>(result, self->field_24 * 28 + 24) != 0 && (!exe::InputAction_WasPressedThisFrame(282) || exe::function_6529E0(g_E198C4->field_BC))) {
            if (!exe::InputAction_WasPressedThisFrame(283) || exe::function_6529E0(g_E198C4->field_BC)) break;
            s32 value5 = (value4 + self->field_24 - 1) % value4;
            self->field_24 = value5;
            while (at<u8>(result, value5 * 28 + 24) == 0) {
                value5 = (value5 + value4 - 1) % value4;
                self->field_24 = value5;
            }
        }
        else {
            s32 value6 = (self->field_24 + 1) % value4;
            self->field_24 = value6;
            while (at<u8>(result, value6 * 28 + 24) == 0) {
                value6 = (value6 + 1) % value4;
                self->field_24 = value6;
            }
        }
        self->field_20 = 0.0f;
    } while (false);
    const s32 value_24 = self->field_24;
    EntityPose* entityPose = pointer<EntityPose>(at<s32>(result, value_24 * 28 + 4));
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, value_24);
    const s32 value_242 = self->field_24;
    EntityPose* entityPose2 = pointer<EntityPose>(at<s32>(result, value_242 * 28));
    if (entityPose2->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose2, value_242);
    struct { Matrix part; u8 rest[124]; } matrix_{};
    Matrix& matrix = matrix_.part;
    exe::Matrix_InvertOrthogonalScaledAffine(&matrix, exe::Matrix_BuildLookAt(advance(&matrix, 64), &entityPose2->field_FC, &entityPose->field_FC, 0, 1.0f, 0));
    exe::Matrix_Copy4x4X87(as<Matrix>(self->bsp_1C->items_74), &matrix);
    exe::SceneNode_InvalidateSubtreePose(self->bsp_1C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::TMPL_ByteVector_Insert_0054b2e0), "auto_menu", "TMPL_ByteVector_Insert", GAME_MEMBER(TMPL_ByteVector_Insert)},
    {EXE_ROW(fn::hud::BSP_MainMenuCommandBar_Rebuild), "auto_menu", "MainMenuCommandBar_Rebuild", GAME_MEMBER(MainMenuCommandBar_Rebuild)},
    {EXE_ROW(fn::menu::HudHintsScreen_Destruct), "auto_menu", "HudHintsScreen_Destruct", GAME_MEMBER(HudHintsScreen_Destruct)},
    {EXE_ROW(fn::menu::HudHintsScreen_Layout), "auto_menu", "HudHintsScreen_Layout", GAME_MEMBER(HudHintsScreen_Layout)},
    {EXE_ROW(fn::menu::HudHintsScreen_Exit), "auto_menu", "HudHintsScreen_Exit", GAME_MEMBER(HudHintsScreen_Exit)},
    {EXE_ROW(fn::mission::nextTutorialStep), "auto_menu", "TutorialHint_AdvanceBasicStep", GAME_MEMBER(TutorialHint_AdvanceBasicStep)},
    {EXE_ROW(fn::hudHintsScreen::dismiss), "auto_menu", "HudHintsScreen_Dismiss", GAME_MEMBER(HudHintsScreen_Dismiss)},
    {EXE_ROW(fn::menu::fn_54ED40), "auto_menu", "function_54ED40", GAME_MEMBER(function_54ED40)},
    {EXE_ROW(fn::menu::HudIdleCameraScreen_Exit), "auto_menu", "HudIdleCameraScreen_Exit", GAME_MEMBER(HudIdleCameraScreen_Exit)},
    {EXE_ROW(fn::menu::HudIdleCameraScreen_OnObservedReleased), "auto_menu", "HudIdleCameraScreen_OnObservedReleased", GAME_MEMBER(HudIdleCameraScreen_OnObservedReleased)},
    {EXE_ROW(fn::menu::HudIdleCameraScreen_Enter), "auto_menu", "HudIdleCameraScreen_Enter", GAME_MEMBER(HudIdleCameraScreen_Enter)},
    {EXE_ROW(fn::menu::HudIdleCameraScreen_Update), "auto_menu", "HudIdleCameraScreen_Update", GAME_MEMBER(HudIdleCameraScreen_Update)},
};
extern "C" const x32::Fn k3a_0054B530 = GAME_MEMBER(MainMenuCommandBar_Rebuild); extern "C" void k3_0054B530(x32::Cpu& c) { k3a_0054B530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054B2E0 = GAME_MEMBER(TMPL_ByteVector_Insert); extern "C" void k3_0054B2E0(x32::Cpu& c) { k3a_0054B2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054E440 = GAME_MEMBER(TutorialHint_AdvanceBasicStep); extern "C" void k3_0054E440(x32::Cpu& c) { k3a_0054E440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054E610 = GAME_MEMBER(HudHintsScreen_Dismiss); extern "C" void k3_0054E610(x32::Cpu& c) { k3a_0054E610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0054ED40 = GAME_MEMBER(function_54ED40); extern "C" void k3_0054ED40(x32::Cpu& c) { k3a_0054ED40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
