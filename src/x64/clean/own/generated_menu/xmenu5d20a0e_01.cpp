// xmenu5d20a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5d20a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5d20a0e {
namespace {
// 5D20A0
void MultiErrorScreen_LayoutButtons(MultiErrorScreen* self) {
    float x{};
    s32 value{};
    if (!callVirtual<bool>(self->guiWidget_20.get(), 14 /* IsVisible */)) {
        value = 1;
        x = 0.0f;
    }
    else {
        x = self->guiWidget_20->field_114 / 9.6e+02f + 0.0f;
        value = 2;
    }
    if (callVirtual<bool>(self->guiWidget_28.get(), 14 /* IsVisible */)) {
        ++value;
        x = self->guiWidget_28->field_114 / 9.6e+02f + x;
    }
    if (callVirtual<bool>(self->guiWidget_24.get(), 14 /* IsVisible */)) {
        ++value;
        x = self->guiWidget_24->field_114 / 9.6e+02f + x;
    }
    auto* size = exe::GuiWidget_GetSize(self->guiWidget_2C);
    const float x2 = (*size - x) / float(value);
    float x3{};
    if (!callVirtual<bool>(self->guiWidget_20.get(), 14 /* IsVisible */)) {
        x3 = x2;
    }
    else {
        exe::GuiWidget_SetLocalX(self->guiWidget_20, x2);
        x3 = self->guiWidget_20->field_114 / 9.6e+02f + x2 + x2;
    }
    if (callVirtual<bool>(self->guiWidget_28.get(), 14 /* IsVisible */)) {
        exe::GuiWidget_SetLocalX(self->guiWidget_28, x3);
        x3 = self->guiWidget_28->field_114 / 9.6e+02f + x2 + x3;
    }
    if (callVirtual<bool>(self->guiWidget_24.get(), 14 /* IsVisible */)) exe::GuiWidget_SetLocalX(self->guiWidget_24, x3);
}

// 5D2240
s32 MultiErrorScreen_Update(MultiErrorScreen* self, s32 arg1) {
    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
        exe::MultiErrorScreen_Dismiss();
        exe::Session_SetMode(&g_E188A8->field_1EF0, 0);
    }
    if (self->field_50 == 1 && exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74)) {
        if (self->field_54 == 4 && g_E08898 == 4) {
            exe::function_A4D446(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 0, 0, 0, -1);
        }
        else {
            exe::MultiErrorScreen_Dismiss();
            exe::Session_SetMode(&g_E188A8->field_1EF0, 0);
        }
    }
    callVirtual(self->guiWidget_20.get(), 16 /* Update */, {arg1});
    callVirtual(self->guiWidget_24.get(), 16 /* Update */, {arg1});
    return callVirtual<s32>(self->guiWidget_28.get(), 16 /* Update */, {arg1});
}

// 5D2310
GuiWidget* MultiErrorScreen_OnActivate(MultiErrorScreen* self, Object_6* object) {
    auto* result = callVirtual<GuiWidget*>(object, 23);
    if (result != pointer<GuiWidget>(0x3)) return result;
    callVirtual(object, 19, {1.0f});
    auto* guiWidget_F0 = object->guiWidget_F0.get();
    if (!guiWidget_F0) guiWidget_F0 = pointer<GuiWidget>(game::exe::var::data::data_E19538);
    if (guiWidget_F0->vtable == 162) {
        if (self->field_48 == 4 && g_E08898 == 4) {
            auto* result2 = exe::function_A4D446(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 0, 0, 0, -1);
            return result2;
        }
        exe::MultiErrorScreen_Dismiss();
        return exe::Session_SetMode(&g_E188A8->field_1EF0, 0);
    }
    auto* guiWidget_F02 = object->guiWidget_F0.get();
    if (!guiWidget_F02) guiWidget_F02 = pointer<GuiWidget>(game::exe::var::data::data_E19538);
    if (guiWidget_F02->vtable != 163) return guiWidget_F0;
    exe::MultiErrorScreen_Dismiss();
    return exe::Session_SetMode(&g_E188A8->field_1EF0, 0);
}

// 5D23E0
GuiWidget* MultiErrorScreen_OnButton(MultiErrorScreen* self, GuiWidget* guiWidget, u32) {
    if (guiWidget == self->buttonB.get()) {
        if (self->field_4C == 4 && g_E08898 == 4) {
            return exe::function_A4D446(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 0, 0, 0, -1);
        }
        return pointer<GuiWidget>(0x4);
    }
    if (guiWidget != self->guiWidget_1C.get() && guiWidget != self->guiWidget_20.get()) return guiWidget;
    exe::MultiErrorScreen_Dismiss();
    auto* setMode = exe::Session_SetMode(&g_E188A8->field_1EF0, 0);
    return setMode;
}

// 5D2440
void MultiErrorScreen_Register(MultiErrorScreen* self, s32 extra) {
    exe::FrontEndScreen_Register(self);
    String string{};
    string.construct(pointer<char>(kText_MultiError));
    auto* page = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), extra, &string, 1, 0);
    auto* characters = string.characters.get();
    self->guiWidget_10.address = addressOf(page);
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    self->field_54 = 0;
}

// 5D24F0
void MultiErrorScreen_ShowMessage(MultiErrorScreen* self, s32 extra) {
    const s32 value_54 = self->field_54;
    WideString wideString{};
    s32 value{};
    GuiText* guiText_14{};
    s32 value2{};
    if (value_54 == 1) {
        exe::Session_SetMode(&g_E188A8->field_1EF0, 0);
        value2 = kText_FE_pc_multi_liveerror;
    }
    else if (value_54 == 6) {
        exe::Session_SetMode(&g_E188A8->field_1EF0, 0);
        value2 = kText_FE_pc_multi_liveerrorduplicate;
    }
    else {
        if (value_54 == 7) {
            exe::Session_SetMode(&g_E188A8->field_1EF0, 0);
            guiText_14 = self->guiText_14.get();
            if (g_E188A8->field_1FE4 != 1) {
                value2 = kText_ingame_multi_gameclosed_xbox;
                exe::GuiText_SetLocalisedCString(guiText_14, extra, value2, 1);
                value = game::exe::var::strings::empty;
                exe::GuiText_SetLocalisedCString(self->buttonB, extra, value, 1);
                exe::MultiErrorScreen_LayoutButtons(self);
                return;
            }
            value2 = kText_FE_multi_terminated;
            exe::GuiText_SetLocalisedCString(guiText_14, extra, value2, 1);
            value = game::exe::var::strings::empty;
            exe::GuiText_SetLocalisedCString(self->buttonB, extra, value, 1);
            exe::MultiErrorScreen_LayoutButtons(self);
            return;
        }
        if (value_54 == 2) {
            value2 = kText_FE_multi_conlost;
        }
        else if (value_54 == 3) {
            value2 = kText_ingame_multi_kicked;
        }
        else if (value_54 == 4) {
            const s32 global_E08898 = g_E08898;
            if (global_E08898 == 2) {
                value2 = kText_FE_multi_connerr_full;
            }
            else if (global_E08898 == 3) {
                value2 = kText_FE_multi_connerr_publicfull;
            }
            else {
                if (global_E08898 == 4) {
                    exe::GuiText_SetLocalisedCString(self->guiText_14, extra, s32(game::exe::var::strings::empty), 0);
                    exe::GuiText_SetLocalisedCString(self->guiText_14, extra, kText_FE_multi_connerr_dlcfail, 1);
                    const s32 concat = exe::WideString_Concat(&self->guiText_14->text, &wideString, game::exe::var::data::data_E1953C);
                    exe::GuiText_SubmitUtf16(self->guiText_14, concat);
                    exe::WideString_Destruct(&wideString);
                    value = game::exe::var::strings::empty;
                    exe::GuiText_SetLocalisedCString(self->buttonB, extra, value, 1);
                    exe::MultiErrorScreen_LayoutButtons(self);
                    return;
                }
                if (global_E08898 != 5) {
                    const bool result = callVirtual<bool>(g_F8A2FC.get(), 102);
                    guiText_14 = self->guiText_14.get();
                    if (!result) {
                        value2 = kText_FE_multi_connerr;
                        exe::GuiText_SetLocalisedCString(guiText_14, extra, value2, 1);
                        value = game::exe::var::strings::empty;
                        exe::GuiText_SetLocalisedCString(self->buttonB, extra, value, 1);
                        exe::MultiErrorScreen_LayoutButtons(self);
                        return;
                    }
                    exe::GuiText_SetLocalisedCString(guiText_14, extra, s32(game::exe::var::strings::empty), 1);
                    exe::GuiText_SetLocalisedCString(self->buttonB, extra, s32(game::exe::var::strings::empty), 0);
                    value = kText_FE_multi_sessoff;
                    exe::GuiText_SetLocalisedCString(self->buttonB, extra, value, 1);
                    exe::MultiErrorScreen_LayoutButtons(self);
                    return;
                }
                value2 = kText_FE_multi_connerr_ranknotfit;
            }
        }
        else {
            if (value_54 != 5) {
                exe::MultiErrorScreen_LayoutButtons(self);
                return;
            }
            value2 = kText_FE_multi_cablelost_live;
        }
    }
    guiText_14 = self->guiText_14.get();
    exe::GuiText_SetLocalisedCString(guiText_14, extra, value2, 1);
    value = game::exe::var::strings::empty;
    exe::GuiText_SetLocalisedCString(self->buttonB, extra, value, 1);
    exe::MultiErrorScreen_LayoutButtons(self);
}

// 5D26D0
// to polish: block left with break
void MultiErrorScreen_Enter(MultiErrorScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_Message_Text));
    self->guiText_14.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_10, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_MessageLower_Text));
    self->buttonB.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_10, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_dialog_BG_FrameBox));
    self->guiWidget_2C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_10, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Options_Listbox));
    self->guiWidget_1C.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_2C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Yes_Text));
    self->guiWidget_20.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_No_Text));
    self->guiWidget_24.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    string.construct(pointer<char>(kText_Accept_Text));
    self->guiWidget_28.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_1C, &string, 1));
    string.destroy();
    callVirtual(self->guiWidget_2C.get(), 33, {g_E198C4 != 0});
    self->field_50 = 1;
    if (g_F88A30 == 0) {
        self->field_50 = 0;
    }
    else {
        exe::GuiManager_ResetScreens(exe::GuiManager_GetOrCreate(0));
    }
    String string4{};
    auto* constructByte = exe::NativeString_ConstructByte(&string4, -93);
    String string2{};
    String string3{};
    auto* concat = exe::NativeString_Concat(exe::NativeString_ConstructByte(&string3, -94), &string2, constructByte);
    s32 value_4 = concat->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_E19536;
    WideString wideString{};
    exe::WideString_ConstructFromCString(&wideString, value_4);
    string2.destroy();
    string3.destroy();
    string4.destroy();
    do {
        auto* guiWidget_20 = self->guiWidget_20.get();
        auto* p = &self->field_C;
        exe::TextContext_SetGlyphReference(guiWidget_20, &wideString, p, guiWidget_20);
        exe::GuiWidget_SetListenerFields(self->guiWidget_20, 0, 0);
        auto* guiWidget_202 = self->guiWidget_20.get();
        guiWidget_202->field_1B4 = 1;
        string.length = bitsOf(0.0f / 9.6e+02f);
        guiWidget_202->field_1B8 = floatOf(string.length);
        guiWidget_202->field_1BC = 0.011111111f;
        auto* guiWidget_24 = self->guiWidget_24.get();
        exe::TextContext_SetGlyphReference(guiWidget_24, &wideString, p, guiWidget_24);
        exe::GuiWidget_SetListenerFields(self->guiWidget_24, 0, 0);
        auto* guiWidget_242 = self->guiWidget_24.get();
        const float length2 = floatOf(string.length);
        guiWidget_242->field_1B4 = 1;
        guiWidget_242->field_1B8 = length2;
        guiWidget_242->field_1BC = 0.011111111f;
        auto* guiWidget_28 = self->guiWidget_28.get();
        exe::TextContext_SetGlyphReference(guiWidget_28, &wideString, p, guiWidget_28);
        exe::GuiWidget_SetListenerFields(self->guiWidget_28, 0, 0);
        auto* guiWidget_282 = self->guiWidget_28.get();
        const float length3 = floatOf(string.length);
        guiWidget_282->field_1B4 = 1;
        guiWidget_282->field_1B8 = length3;
        guiWidget_282->field_1BC = 0.011111111f;
        exe::TextContext_ClearGlyphChildren(self->guiWidget_20);
        exe::GuiText_SetLocalisedCString(self->guiWidget_20, 0, s32(game::exe::var::strings::empty), 1);
        exe::TextContext_ClearGlyphChildren(self->guiWidget_24);
        exe::GuiText_SetLocalisedCString(self->guiWidget_24, 0, s32(game::exe::var::strings::empty), 1);
        exe::TextContext_ClearGlyphChildren(self->guiWidget_28);
        exe::GuiText_SetLocalisedCString(self->guiWidget_28, 0, s32(game::exe::var::strings::empty), 1);
        const s32 value = (self->field_50 + 3) * 16;
        auto* object = as<Object_2>(&self->base[value]);
        checked::checkIterator(at<u32>(object, 4) && u32(0) < u32(s32(at<u32>(object, 8) - at<u32>(object, 4)) >> 3));
        exe::GuiText_SetLocalisedSource(self->guiWidget_20, 0, object->field_4, 1);
        const s32 value2 = (self->field_50 + 3) * 16;
        auto* object2 = as<Object_2>(&self->base[value2]);
        checked::checkIterator(at<u32>(object2, 4) && u32(1) < u32(s32(at<u32>(object2, 8) - at<u32>(object2, 4)) >> 3));
        exe::GuiText_SetLocalisedSource(self->guiWidget_24, 0, object2->field_4 + 8, 1);
        const s32 value3 = (self->field_50 + 3) * 16;
        auto* object3 = as<Object_2>(&self->base[value3]);
        checked::checkIterator(at<u32>(object3, 4) && u32(2) < u32(s32(at<u32>(object3, 8) - at<u32>(object3, 4)) >> 3));
        exe::GuiText_SetLocalisedSource(self->guiWidget_28, 0, object3->field_4 + 16, 1);
        exe::GuiListbox_SetListener(self->guiWidget_1C, 0);
        callVirtual(self->guiWidget_1C.get(), 24 /* SetActive */, {0});
        exe::GuiListbox_ClearItems(self->guiWidget_1C);
        GuiWidget* guiWidget_243{};
        if (self->field_54 == 4 && g_E08898 == 4) {
            const s32 value4 = (self->field_50 + 3) * 16;
            auto* object4 = as<Object_2>(&self->base[value4]);
            checked::checkIterator(at<u32>(object4, 4) && u32(3) < u32(s32(at<u32>(object4, 8) - at<u32>(object4, 4)) >> 3));
            exe::GuiText_SetLocalisedSource(self->guiWidget_20, 0, object4->field_4 + 24, 1);
            const s32 value5 = (self->field_50 + 3) * 16;
            auto* object5 = as<Object_2>(&self->base[value5]);
            checked::checkIterator(at<u32>(object5, 4) && u32(4) < u32(s32(at<u32>(object5, 8) - at<u32>(object5, 4)) >> 3));
            exe::GuiText_SetLocalisedSource(self->guiWidget_24, 0, object5->field_4 + 32, 1);
            callVirtual(self->guiWidget_20.get(), 13 /* SetVisible */, {1});
            callVirtual(self->guiWidget_24.get(), 13 /* SetVisible */, {1});
            callVirtual(self->guiWidget_28.get(), 13 /* SetVisible */, {0});
            if (self->field_50 != 0) break;
            exe::GuiListbox_InsertRow(self->guiWidget_1C, self->guiWidget_20, 0, 0);
            guiWidget_243 = self->guiWidget_24.get();
        }
        else {
            callVirtual(self->guiWidget_20.get(), 13 /* SetVisible */, {0});
            callVirtual(self->guiWidget_24.get(), 13 /* SetVisible */, {0});
            callVirtual(self->guiWidget_28.get(), 13 /* SetVisible */, {1});
            if (self->field_50 != 0) break;
            guiWidget_243 = self->guiWidget_28.get();
        }
        exe::GuiListbox_InsertRow(self->guiWidget_1C, guiWidget_243, 0, 0);
        if (self->field_50 == 0) {
            callVirtual(self->guiWidget_1C.get(), 24 /* SetActive */, {1});
            exe::GuiListbox_SelectIndex(self->guiWidget_1C, 0);
            exe::GuiListbox_SetInputFilter(self->guiWidget_1C, kFunction_FrontEnd_ReadActions_4C_4D_4A);
            exe::GuiListbox_SetListener(self->guiWidget_1C, &self->buttonA);
            callVirtual(self->guiWidget_1C.get(), 16 /* Update */, {0});
        }
    } while (false);
    exe::MultiErrorScreen_ShowMessage(self);
    auto* frontEndScreen = g_E1930C.get();
    auto* p2 = &frontEndScreen->field_5;
    if (frontEndScreen->field_5 != 0) callVirtual(frontEndScreen, 7 /* BaseExit */);
    frontEndScreen->field_4 = 0;
    *p2 = 0;
    exe::FrontEndScreen_CommitVisibility(frontEndScreen);
    auto* text2 = wideString.text.get();
    if (text2) {
        auto* length4 = wideString.length.get();
        auto* singleton = exe::SizedStoragePool_GetSingleton(length4);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, text2, s32(addressOf(length4)) * 2 + 2, 1);
    }
}

// 5D2EB0
void MultiErrorScreen_Destruct(MultiErrorScreen* self) {
    part<s32>(self->base, 0) = kText_x;
    self->buttonA = kText_P;
    self->field_C = kTable_MultiErrorScreen;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->guiWidget_10);
    exe::destroyArray(&self->field_30, 16, 2, kFunction_NativeStringVector_DestroyStorage);
    self->buttonA = kTable_BriefingScreen;
    exe::FrontEndScreen_Destruct(self);
}

// 5D2F90
MultiErrorScreen* MultiErrorScreen_Construct(MultiErrorScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->buttonA = kTable_BriefingScreen;
    self->field_C = kTable_BriefingScreen_;
    void* p = &self->field_30;
    part<s32>(self->base, 0) = kText_x;
    self->buttonA = kText_P;
    self->field_C = kTable_MultiErrorScreen;
    exe::function_BF7CD1(p, 16, 2, kFunction_4322C0, kFunction_NativeStringVector_DestroyStorage);
    String string{};
    string.construct(pointer<char>(kText_globals_yes));
    auto* characters = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string.construct(pointer<char>(kText_globals_no));
    auto* characters2 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters2) {
        const s32 value2 = string.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value2, 1);
    }
    string.construct(pointer<char>(kText_globals_accept));
    auto* characters3 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters3) {
        const s32 value3 = string.length + 1;
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, value3, 1);
    }
    string.construct(pointer<char>(kText_globals_marketplace_pc));
    auto* characters4 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters4) {
        const s32 value4 = string.length + 1;
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters4, value4, 1);
    }
    string.construct(pointer<char>(kText_globals_back));
    auto* characters5 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p, &string);
    if (characters5) {
        const s32 value5 = string.length + 1;
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters5, value5, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_yes));
    auto* characters6 = string.characters.get();
    void* p2 = &self->field_40;
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters6) {
        const s32 value6 = string.length + 1;
        auto* singleton6 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters6, value6, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_no));
    auto* characters7 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters7) {
        const s32 value7 = string.length + 1;
        auto* singleton7 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters7, value7, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_accept));
    auto* characters8 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters8) {
        const s32 value8 = string.length + 1;
        auto* singleton8 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters8, value8, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_marketplace_pc));
    auto* characters9 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters9) {
        const s32 value9 = string.length + 1;
        auto* singleton9 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters9, value9, 1);
    }
    string.construct(pointer<char>(kText_globals_dialog_back));
    auto* characters10 = string.characters.get();
    exe::STL_CheckedNativeStringVector_Append(p2, &string);
    if (characters10) {
        const s32 value10 = string.length + 1;
        auto* singleton10 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, characters10, value10, 1);
    }
    return self;
}

// 5D3440
s32 GuiListener_FocusTextDim(Object_13* object, s32 arg2) {
    if (callVirtual<s32>(object, 23) == 3) {
        const float x = u8(arg2) == 0 ? 1.0f : 0.5f;
        return callVirtual<s32>(object, 19, {x});
    }
    if (callVirtual<s32>(object, 23) == 6) return callVirtual<s32>(object, 34, {u8(arg2) != 0, 0, 1.0f});
    const s32 result = callVirtual<s32>(object, 23);
    if (result != 18) return result;
    const s32 result2 = callVirtual<s32>(object, 33, {u8(arg2) != 0});
    return result2;
}

// 5D35A0
s32 GuiListener_RefreshTextDim(Object_14* object) {
    if (callVirtual<s32>(object, 23) == 3) {
        const float x = object->field_D4 == 0 ? 1.0f : 0.5f;
        return callVirtual<s32>(object, 19, {x});
    }
    if (callVirtual<s32>(object, 23) == 6) return callVirtual<s32>(object, 34, {object->field_D4 != 0, 0, 1.0f});
    const s32 result = callVirtual<s32>(object, 23);
    if (result != 18) return result;
    const s32 result2 = callVirtual<s32>(object, 33, {object->field_D4 != 0});
    return result2;
}

// 5D3790
// to polish: 3 places without a name
u8* HudPauseMultiScreen_OnActivate(HudPauseMultiScreen* self, Object_16* object) {
    if (callVirtual<s32>(object, 23) != 3) {
        if (callVirtual<s32>(object, 23) == 6) return callVirtual<u8*>(object, 34, {2, 0, 1.0f});
        auto* result = callVirtual<u8*>(object, 23);
        if (result != pointer<u8>(0x12)) return result;
        auto* result2 = callVirtual<u8*>(object, 33, {2});
        return result2;
    }
    callVirtual(object, 19, {1.0f});
    auto* child_4 = object->field_EC.field_4.get();
    auto* object2 = &object->field_EC;
    if (!child_4) child_4 = pointer<u8>(game::exe::var::data::data_E19554);
    if (*child_4 == 162) {
        const s32 left = self->left;
        Object_18* object3 = pointer<Object_18>(at<s32>(self, -4));
        const s32 inst = exe::STL_inst(left);
        return call<u8*>(u32(object3->field_4), advance(self, -4), {inst, left});
    }
    auto* child_42 = object2->field_4.get();
    if (!child_42) child_42 = pointer<u8>(game::exe::var::data::data_E19554);
    if (*child_42 == 183) return child_42;
    auto* child_43 = object2->field_4.get();
    if (!child_43) child_43 = pointer<u8>(game::exe::var::data::data_E19554);
    if (*child_43 == 184) return child_43;
    auto* child_44 = object2->field_4.get();
    if (!child_44) child_44 = pointer<u8>(game::exe::var::data::data_E19554);
    if (*child_44 != 163) return child_44;
    return exe::Game_TogglePauseMenu(g_E188A8);
}

// ---- functions whose arguments come in registers
void enter_5D2440(Cpu& c) { enterPrivate(c, 0, [&] { return MultiErrorScreen_Register(incoming<MultiErrorScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_5D24F0(Cpu& c) { enterPrivate(c, 0, [&] { return MultiErrorScreen_ShowMessage(incoming<MultiErrorScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_MultiErrorScreen_LayoutButtons), "auto_menu", "MultiErrorScreen_LayoutButtons", GAME_MEMBER(MultiErrorScreen_LayoutButtons)},
    {EXE_ROW(fn::menu::MultiErrorScreen_Update), "auto_menu", "MultiErrorScreen_Update", GAME_MEMBER(MultiErrorScreen_Update)},
    {EXE_ROW(fn::menu::MultiErrorScreen_OnActivate), "auto_menu", "MultiErrorScreen_OnActivate", GAME_MEMBER(MultiErrorScreen_OnActivate)},
    {EXE_ROW(fn::menu::MultiErrorScreen_OnButton), "auto_menu", "MultiErrorScreen_OnButton", GAME_MEMBER(MultiErrorScreen_OnButton)},
    {s32(game::exe::fn::other::BSP_MultiErrorScreen_Register), "auto_menu", "MultiErrorScreen_Register", enter_5D2440},
    {s32(game::exe::fn::multiErrorScreen::showMessage), "auto_menu", "MultiErrorScreen_ShowMessage", enter_5D24F0},
    {EXE_ROW(fn::menu::MultiErrorScreen_Enter), "auto_menu", "MultiErrorScreen_Enter", GAME_MEMBER(MultiErrorScreen_Enter)},
    {EXE_ROW(fn::other::BSP_MultiErrorScreen_Destruct_005d2eb0), "auto_menu", "MultiErrorScreen_Destruct", GAME_MEMBER(MultiErrorScreen_Destruct)},
    {EXE_ROW(fn::other::BSP_MultiErrorScreen_Construct), "auto_menu", "MultiErrorScreen_Construct", GAME_MEMBER(MultiErrorScreen_Construct)},
    {EXE_ROW(fn::menu::GuiListener_FocusTextDim), "auto_menu", "GuiListener_FocusTextDim", GAME_STDCALL(GuiListener_FocusTextDim)},
    {EXE_ROW(fn::menu::GuiListener_RefreshTextDim), "auto_menu", "GuiListener_RefreshTextDim", GAME_STDCALL(GuiListener_RefreshTextDim)},
    {EXE_ROW(fn::menu::HudPauseMultiScreen_OnActivate), "auto_menu", "HudPauseMultiScreen_OnActivate", GAME_MEMBER(HudPauseMultiScreen_OnActivate)},
};
extern "C" const x32::Fn k3a_005D20A0 = GAME_MEMBER(MultiErrorScreen_LayoutButtons); extern "C" void k3_005D20A0(x32::Cpu& c) { k3a_005D20A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D2F90 = GAME_MEMBER(MultiErrorScreen_Construct); extern "C" void k3_005D2F90(x32::Cpu& c) { k3a_005D2F90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005D24F0 = &::game::xmenu5d20a0e::enter_5D24F0; extern "C" void k3_005D24F0(x32::Cpu& c) { k3a_005D24F0(c); }   // K3 direct target (batch 6: adapter of this module)
