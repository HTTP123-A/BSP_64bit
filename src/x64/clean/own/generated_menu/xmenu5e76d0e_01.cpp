// xmenu5e76d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu5e76d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu5e76d0e {
namespace {
// 5E76D0
// to polish: 9 places without a name
bool MainMenu_CheckLiveSignIn() {
    auto* xenonSystemManager = g_F8ABE8.get();
    Object_2 local{};
    if (!exe::XenonSystemManager_HasSelectedUser(xenonSystemManager) || exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) != 2) {
        exe::NativeString_Assign(&local.field_14, s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&local.field_C, kText_FE_pc_xsm_requireslive);
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        at<s32>(&string, 8) = 1;
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton, 2, &local.field_C, 2, 0, 0, &local.field_14, 0, 0, string.length, string.characters, at<s32>(&string, 8));
        local.field_C.destroy();
        local.field_14.destroy();
        return false;
    }
    callVirtual(g_F8A2FC.get(), 104, {0});
    callVirtual(g_F8A2FC.get(), 54, {1});
    callVirtual(g_F8A2FC.get(), 14);
    auto* result = callVirtual<Object_5*>(g_F8A2FC.get(), 32);
    auto* child_4 = result->field_4.get();
    auto* child_42 = (*child_4).get();
    checked::checkIterator(addressOf(child_42) != addressOf(child_4));
    const s32 value_20 = child_42->field_C.field_20;
    auto* object = as<Object_10>(advance(g_E188A8.get(), 1616));
    object->field_48 = child_42->field_C.field_1C;
    object->field_4C = value_20;
    auto* object2 = child_42->field_C.field_14 < 16u ? &child_42->field_C : child_42->field_C.field_0.get();
    exe::NativeString_Assign(advance(&local.field_3, 1), object2);
    exe::PlayerProfile_SetDisplayName(advance(g_E188A8.get(), 1616), advance(&local.field_3, 1));
    as<String>(advance(&local.field_3, 1))->destroy();
    auto* object3 = as<Object_11>(advance(g_E188A8.get(), 1616));
    object3->field_59 = exe::XenonSystemManager_GetCommunicationPrivilege(g_F8ABE8, &local.field_3);
    g_E188A8->field_6A8 = child_42->field_C.field_2C;
    exe::Game_RequestState(g_E188A8, 6);
    exe::Game_RequestState(g_E188A8, 7);
    return true;
}

// 5E97D0
// to polish: 7 places without a name, block left with break
Object_17* MultiMainMenuScreen_HandleGuiEvent(MultiMainMenuScreen* self, s32 extra, GuiWidget* guiWidget) {
    Object_17* result{};
    do {
        if (callVirtual<s32>(guiWidget, 23 /* GetTypeId */) == 3) {
            callVirtual(guiWidget, 19 /* SetAlpha */, {1.0f});
            auto* child_F0 = guiWidget->field_F0.get();
            if (!child_F0) child_F0 = pointer<Object_17>(game::exe::var::data::data_E1960C);
            if (child_F0->field_0 == 162) {
                auto* child_18 = self->field_18.get();
                if (child_18->field_77 == 0) {
                    result = call<Object_17*>(u32(at<s32>(pointer<u8>(at<s32>(self, -4)), 4)), advance(self, -4), {guiWidget, child_18});
                }
                else {
                    result = self->field_14.get();
                    if (result->field_77 == 0) {
                        result = call<Object_17*>(u32(at<s32>(pointer<u8>(at<s32>(self, -4)), 4)), advance(self, -4), {guiWidget, result});
                    }
                }
            }
            else {
                result = guiWidget->field_F0.get();
                if (!result) result = pointer<Object_17>(game::exe::var::data::data_E1960C);
                if (result->field_0 == 163) result = exe::MultiMainMenu_RefreshOnlineState(advance(self, -12), extra);
            }
        }
        else {
            result = callVirtual<Object_17*>(guiWidget, 23 /* GetTypeId */);
            if (result == pointer<Object_17>(0x12)) {
                if (guiWidget == self->guiWidget_C0.get()) {
                    exe::GuiScroller_BeginThumbDrag(&self->field_60);
                    result = callVirtual<Object_17*>(guiWidget, 33, {2});
                }
            }
            else {
                result = callVirtual<Object_17*>(guiWidget, 23 /* GetTypeId */);
                if (result == pointer<Object_17>(0x6)) {
                    s32 value{};
                    if (guiWidget == self->guiWidget_58.get()) {
                        value = 2;
                    }
                    else {
                        if (guiWidget != self->selectionF4.get()) break;
                        value = 1;
                    }
                    exe::GuiScroller_SetAutoScroll(&self->field_60, value, s32(floatBits(0.004f)), 1);
                    result = callVirtual<Object_17*>(guiWidget, 34, {2, 0, 1.0f});
                }
            }
        }
    } while (false);
    if (guiWidget->field_76 == 0) return result;
    const s32 result2 = callVirtual<s32>(guiWidget, 10 /* GetCurrentNodeName */);
    struct { Object_15 part; u8 rest[68]; } local_{};
    Object_15& local = local_.part;
    exe::AwardRecord_CopyConstruct(&local.field_14, exe::AwardTable_FindRecord(g_E19900 + 16, result2));
    auto* firstIcon = self->firstIcon.get();
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    callVirtual(firstIcon, 18 /* SetScale */, {&local});
    local.field_0 = 1.25f;
    local.field_4 = 1.25f;
    callVirtual(guiWidget, 18 /* SetScale */, {&local});
    auto* localPosition = exe::GuiWidget_GetLocalPosition(guiWidget);
    exe::GuiWidget_SetLocalPositionAndBounds(self->guiWidget_C8, localPosition);
    exe::GuiWidget_SetLocalZ(self->guiWidget_C8, -1e+02f);
    callVirtual(self->guiWidget_C8.get(), 13 /* SetVisible */, {1});
    exe::GuiText_SetLocalisedSource(self->guiText_3C, extra, &local.field_14, 1);
    exe::GuiText_SetLocalisedSource(self->guiText_40, extra, &local.field_20, 1);
    auto* localPosition2 = exe::GuiWidget_GetLocalPosition(guiWidget);
    const float x_0 = localPosition2->field_0;
    auto* localPosition3 = exe::GuiWidget_GetLocalPosition(self->guiWidget_D0);
    const float roundValue = exe::HudDigitGauge_RoundValue((x_0 - localPosition3->field_0) / 0.084375f);
    auto* localPosition4 = exe::GuiWidget_GetLocalPosition(guiWidget);
    const float x_4 = localPosition4->field_4;
    auto* localPosition5 = exe::GuiWidget_GetLocalPosition(self->guiWidget_D0);
    const float roundValue2 = exe::HudDigitGauge_RoundValue((x_4 - localPosition5->field_4) / 0.102778f);
    self->field_D4.address = s32(roundValue);
    self->achievements = s32(roundValue2);
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiWidget, &local.field_8);
    float x_02 = resolvedPosition->field_4 - floatOf(self->field_E0);
    const float x = x_02 - 0.102778f;
    local.field_0 = x - 0.102778f;
    const float x2 = !(x_02 > 0.0f) ? -0.0f - x_02 : x_02;
    const float x3 = !(x > 0.0f) ? -0.0f - x : x;
    Object_17* destroyActualStorage{};
    if (!(x3 > x2)) {
        const float x4 = !(x > 0.0f) ? -0.0f - x : x;
        x_02 = local.field_0;
        const float x5 = !(x_02 > 0.0f) ? -0.0f - x_02 : x_02;
        if (x5 > x4) {
            self->field_E4 = bitsOf(x);
            self->firstIcon.address = addressOf(guiWidget);
            self->field_14->field_77 = 1;
            self->field_18->field_77 = 1;
            destroyActualStorage = exe::AwardRecord_DestroyActualStorage(&local.field_14);
            return destroyActualStorage;
        }
    }
    self->field_E4 = bitsOf(x_02);
    self->firstIcon.address = addressOf(guiWidget);
    self->field_14->field_77 = 1;
    self->field_18->field_77 = 1;
    destroyActualStorage = exe::AwardRecord_DestroyActualStorage(&local.field_14);
    return destroyActualStorage;
}

// 5EA2D0
// to polish: 17 places without a name, block left with break
void MultiMainMenuScreen_Update(MultiMainMenuScreen* self, s32 extra, u32 arg1) {
    do {
        if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
            if (self->modeList->field_77 == 0) {
                if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 77)) break;
                self->modeList->field_77 = 1;
            }
            else {
                auto* game2 = g_E188A8.get();
                if (self->innerList->field_77 == 0) {
                    if (!exe::FrontEnd_ActionEdgeOrRepeat(game2, 77)) break;
                    self->innerList->field_77 = 1;
                }
                else if (!exe::FrontEnd_ActionEdgeOrRepeat(game2, 76)) {
                    if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 77)) {
                        s32 value{};
                        if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 70)) {
                            if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 71)) break;
                            const s32 value_E4 = self->field_E4;
                            if (value_E4 == self->achievementRows - 1) break;
                            value = value_E4 + 1;
                        }
                        else {
                            const s32 value_E42 = self->field_E4;
                            if (value_E42 == 0) break;
                            value = value_E42 - 1;
                        }
                        self->field_E4 = value;
                    }
                    else {
                        const s32 value_E0 = self->field_E0;
                        if (value_E0 == 2) break;
                        self->field_E0 = value_E0 + 1;
                    }
                }
                else {
                    const s32 value_E02 = self->field_E0;
                    if (value_E02 == 0) {
                        Object_21* modeList{};
                        if (!callVirtual<bool>(self->innerList.get(), 14)) {
                            modeList = self->modeList.get();
                        }
                        else {
                            modeList = self->innerList.get();
                        }
                        modeList->field_77 = 0;
                        exe::GuiWidget_SetUniformScale(self->guiWidget_E8, 1.0f);
                        callVirtual(self->field_D4.get(), 13, {0});
                        break;
                    }
                    self->field_E0 = value_E02 - 1;
                }
            }
            exe::MultiMainMenuScreen_UpdateSessionList(self);
            exe::SoundRequestQueue_GetSingleton(0)->field_19 = 1;
        }
        else {
            exe::MultiMainMenu_RefreshOnlineState(self, extra);
        }
    } while (false);
    do {
        const float x_F0 = self->field_F0;
        if (x_F0 > 1e-05f) {
            const float x = x_F0 * floatOf(arg1);
            exe::GuiScroller_ScrollTowardEnd(&self->scroller, x + x);
        }
        else {
            if (!(-1e-05f > x_F0)) break;
            const float x2 = -x_F0 * floatOf(arg1);
            exe::GuiScroller_ScrollTowardStart(&self->scroller, x2 + x2);
        }
        const float x_F02 = self->field_F0;
        const float x3 = floatOf(arg1) * x_F02;
        self->field_F0 = x_F02 - (x3 + x3);
    } while (false);
    exe::GuiScroller_Update(&self->scroller, 1);
    u32 value2 = arg1 & 0xFFFFFF00u;
    struct { String part; u8 rest[32]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 32) = 0;
    at<s32>(&string, 36) = 0;
    s32 value3{};
    if (self->innerList->field_77 != 0 && self->modeList->field_77 != 0) {
        value3 = 1;
    }
    else {
        value2 = (value2 & 0xFFFFFF00u) | 0xA2u;
        exe::NativeString_Resize(advance(&string, 32), 14, 0);
        const s32 value4 = at<s32>(&string, 36);
        if (value4 != 0) std::memcpy(pointer<void>(value4), pointer<void>(kText_globals_select), u32(at<s32>(&string, 32)));
        value3 = 0;
    }
    advance(&string, 24)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 16)->construct(pointer<char>(kText_globals_back));
    advance(&string, 8)->construct(pointer<char>(game::exe::var::strings::empty));
    string.construct(pointer<char>(kText_globals_navigate));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, value2, advance(&string, 32), value3, -77, &string, 1, 0, advance(&string, 8), 1, -93, advance(&string, 16), 2, 0, advance(&string, 24), 1);
    string.destroy();
    advance(&string, 8)->destroy();
    advance(&string, 16)->destroy();
    advance(&string, 24)->destroy();
    advance(&string, 32)->destroy();
}

// 5EA990
u8* MultiModeSelectorWidgetListener_Current0C(MultiModeSelectorScreen* self, GuiText* guiText) {
    auto* result = callVirtual<u8*>(guiText, 23 /* GetTypeId */);
    if (result == pointer<u8>(0x3)) {
        auto* child_F0 = guiText->field_F0.get();
        if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E19618);
        if (*child_F0 != 162) {
            auto* child_F02 = guiText->field_F0.get();
            if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E19618);
            if (*child_F02 != 163) return child_F02;
        }
        const float x = guiText->hovered == 0 ? 1.0f : 0.5f;
        return callVirtual<u8*>(guiText, 19 /* SetAlpha */, {x});
    }
    if (self->field_D4 == 0) {
        if (guiText != self->guiText_28.get() && guiText != self->guiText_24.get()) {
            if (guiText == self->guiText_90.get()) exe::GuiScroller_EndThumbDrag(&self->field_30);
        }
        else {
            exe::GuiScroller_SetAutoScroll(&self->field_30, 0, 0, 0);
        }
    }
    else if (guiText != self->guiText_A4.get() && guiText != self->guiText_A8.get()) return result;
    if (callVirtual<s32>(guiText, 23 /* GetTypeId */) == 6) return callVirtual<u8*>(guiText, 34, {guiText->hovered != 0, 0, 1.0f});
    auto* result2 = callVirtual<u8*>(guiText, 23 /* GetTypeId */);
    if (result2 != pointer<u8>(0x12)) return result2;
    auto* result3 = callVirtual<u8*>(guiText, 33 /* SetStateColor */, {guiText->hovered != 0});
    return result3;
}

// 5EAAC0
// to polish: block left with break
u8* MultiModeSelectorWidgetListener_Current18(MultiModeSelectorScreen* self, GuiText* guiText, s32 arg2) {
    auto* result = callVirtual<u8*>(guiText, 23 /* GetTypeId */);
    if (result == pointer<u8>(0x3)) {
        auto* child_F0 = guiText->field_F0.get();
        if (!child_F0) child_F0 = pointer<u8>(game::exe::var::data::data_E19618);
        if (*child_F0 != 162) {
            auto* child_F02 = guiText->field_F0.get();
            if (!child_F02) child_F02 = pointer<u8>(game::exe::var::data::data_E19618);
            if (*child_F02 != 163) return child_F02;
        }
        const float x = u8(arg2) == 0 ? 1.0f : 0.5f;
        return callVirtual<u8*>(guiText, 19 /* SetAlpha */, {x});
    }
    do {
        bool yes{};
        if (self->field_D4 == 0) {
            if (guiText != self->guiText_90.get()) break;
            yes = self->field_78 != 0;
        }
        else {
            if (guiText == self->guiText_A4.get()) break;
            yes = guiText != self->guiText_A8.get();
        }
        if (yes) return result;
    } while (false);
    if (callVirtual<s32>(guiText, 23 /* GetTypeId */) == 6) return callVirtual<u8*>(guiText, 34, {u8(arg2) != 0, 0, 1.0f});
    auto* result2 = callVirtual<u8*>(guiText, 23 /* GetTypeId */);
    if (result2 != pointer<u8>(0x12)) return result2;
    auto* result3 = callVirtual<u8*>(guiText, 33 /* SetStateColor */, {u8(arg2) != 0});
    return result3;
}

// 5EABC0
void MultiModeSelectorScreen_Destruct(MultiModeSelectorScreen* self) {
    self->base = kTable_MultiModeSelectorScreen;
    self->field_8 = kTable_MultiModeSelectorScreen_;
    self->field_C = kTable_MultiModeSelectorScreen__;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_14);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_18);
    auto* orCreate3 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate3, self->field_1C);
    self->field_8 = kTable_BriefingScreen;
    exe::FrontEndScreen_Destruct(self);
}

// 5EAC60
void MultiModeSelector_BeginJoin(MultiModeSelector* self) {
    exe::Session_SetMode(&g_E188A8->session, 1);
    auto* object = &g_E188A8->onlineName;
    if (!callVirtual<bool>(g_F8A2FC.get(), 102)) {
        self->field_F8 = 2;
        return;
    }
    auto* list = callVirtual<u8*>(g_F8A2FC.get(), 32);
    const u32 head = at<u32>(list, 4);
    checked::checkIterator(at<u32>(head, 0) != at<u32>(list, 4));
    if (g_E08700 != 0) exe::MultiModeSelector_SetMode(5);
    object->field_38 = exe::Game_GetEffectiveGameMode(g_E188A8);
    const u32 value_740 = g_E188A8->field_740;
    const u32 value_35C = g_F8ABE8->field_35C;
    u32 local{};
    local = value_740;
    u32 local2{};
    local2 = value_35C;
    auto* p = value_35C < value_740 ? &local : &local2;
    object->field_7C = *p;
    const u32 value_73C = g_E188A8->field_73C;
    const u32 value_358 = g_F8ABE8->field_358;
    local2 = value_73C;
    local = value_358;
    auto* p2 = value_358 < value_73C ? &local2 : &local;
    object->field_78 = *p2;
    auto* game2 = g_E188A8.get();
    object->field_80 = game2->field_698;
    object->field_84 = game2->field_69C;
    if (callVirtual<bool>(g_F8A2FC.get(), 91, {object})) self->field_F8 = 1;
}

// 5EBC90
// to polish: 5 places without a name
void MultiModeSelectorScreen_OnListboxSelectionChanged(MultiModeSelectorScreen* self, u32 extra, u32, GuiListbox* guiListbox) {
    if (guiListbox != self->guiListbox_A0.get()) {
        const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(guiListbox);
        g_E19614 = selectedIndex;
        struct { String part; u8 rest[8]; } string_{};
        String& string = string_.part;
        exe::NativeString_Assign(&string, table_E089A4[selectedIndex]);
        exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &string);
        string.destroy();
        const s32 global_E19614 = g_E19614;
        if (global_E19614 <= 5) {
            exe::GuiText_SetLocalisedCString(self->guiText_20, extra, table_E089BC[global_E19614], 1);
            exe::GuiText_SetLocalisedCString(self->guiText_24, extra, table_E0898C[g_E19614], 1);
            callVirtual(self->field_1C.get(), 34, {global<u16>(game::exe::var::menu::modeResetValue2), 0, 1.0f});
            auto* guiScroller = &self->field_34;
            exe::GuiScroller_AttachContent(guiScroller, 0);
            auto* size = exe::GuiWidget_GetSize(self->guiText_90);
            const double value_4 = size->field_4;
            const double normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(self->guiText_24);
            auto* guiText_20 = self->guiText_20.get();
            at<double>(&string, 8) = normalizedTextHeight * 1.5;
            const double normalizedTextHeight2 = exe::TextContext_GetNormalizedTextHeight(guiText_20);
            exe::GuiScroller_SetScrollRange(guiScroller, float(normalizedTextHeight2 + at<double>(&string, 8) - value_4));
        }
    }
}

// 5EBDD0
// to polish: 9 places without a name
void MultiModeSelectorScreen_RefreshServerInfo(MultiModeSelectorScreen* self) {
    auto* child_10 = self->field_10.get();
    auto* object = &g_E188A8->onlineName;
    String string{};
    if (child_10) {
        const s32 value_18 = child_10->field_18;
        if (value_18 != 0) {
            string.length = value_18;
            float x = float(string.length);
            if (value_18 < 0) x += 4.2949673e+09f;
            object->field_6C = x;
        }
    }
    string.construct(pointer<char>(kText_server_name_t_Text));
    auto* childByName = exe::GuiWidget_FindChildByName(self->guiText_A4, &string, 1);
    string.destroy();
    String string2{};
    exe::NativeString_Assign(&string2, object);
    const s32 characters = string2.characters.address;
    s32 value{};
    if (characters != 0 && exe::stricmp(characters, kText_globals_newplayer) == 0) {
        value = 1;
    }
    else {
        value = 0;
    }
    exe::GuiText_SetLocalisedSource(childByName, 1, &string2, value);
    string.construct(pointer<char>(kText_connection_t_Text));
    auto* childByName2 = exe::GuiWidget_FindChildByName(self->guiText_A4, &string, 1);
    string.destroy();
    callVirtual(childByName2, 13 /* SetVisible */, {0});
    exe::SessionBrowserRow_SetConnectionIcons(self->sessionBrowserRow_AC, s32(object->field_6C));
    struct { String part; u8 rest[8]; } string3_{};
    String& string3 = string3_.part;
    auto* fromInt = exe::NativeString_FromInt(&string3, self->field_E4);
    exe::GuiText_SetLocalisedSource(self->guiText_C0, 1, fromInt, 1);
    string3.destroy();
    auto* fromInt2 = exe::NativeString_FromInt(&string3, self->field_E8);
    exe::GuiText_SetLocalisedSource(self->guiText_C4, 1, fromInt2, 1);
    string3.destroy();
    auto* guiText_C4 = self->guiText_C4.get();
    float x2{};
    if (g_F8A2FC->field_4D == 0) {
        callVirtual(guiText_C4, 31 /* SetFlag77 */, {0});
        callVirtual(self->field_D0.get(), 31, {0});
        auto* guiText_C42 = self->guiText_C4.get();
        string3.length = bitsOf(0.894118f);
        string3.characters.address = bitsOf(0.8f);
        at<float>(&string3, 8) = 0.596078f;
        at<float>(&string3, 12) = 1.0f;
        callVirtual(guiText_C42, 20 /* SetColor */, {&string3});
        string3.length = bitsOf(0.894118f);
        string3.characters.address = bitsOf(0.8f);
        x2 = 0.596078f;
    }
    else {
        callVirtual(guiText_C4, 31 /* SetFlag77 */, {1});
        callVirtual(self->field_D0.get(), 31, {1});
        auto* guiText_C43 = self->guiText_C4.get();
        string3.length = bitsOf(0.4705882f);
        string3.characters.address = bitsOf(0.4705882f);
        at<float>(&string3, 8) = 0.4705882f;
        at<float>(&string3, 12) = 1.0f;
        callVirtual(guiText_C43, 20 /* SetColor */, {&string3});
        string3.length = bitsOf(0.4705882f);
        string3.characters.address = bitsOf(0.4705882f);
        x2 = 0.4705882f;
    }
    auto* child_D0 = self->field_D0.get();
    at<float>(&string3, 8) = x2;
    at<float>(&string3, 12) = 1.0f;
    callVirtual(child_D0, 20, {&string3});
    if (self->field_F0 < 0) self->field_F0 = 0;
    exe::NativeString_Assign(&string, table_E08E00[self->field_F0]);
    exe::GuiText_SetEllipsizedSource(self->guiText_C8, 1, &string, self->field_DC, 1);
    string.destroy();
    exe::NativeString_Assign(&string3, table_E08E00[self->field_EC]);
    exe::GuiText_SetEllipsizedSource(self->guiText_CC, 1, &string3, self->field_DC, 1);
    string3.destroy();
    callVirtual(pointer<void>(at<s32>(self, 212)), 34, {part<u16>(self->field_F0, 0), 0, 1.0f});
    callVirtual(self->field_D8.get(), 34, {part<u16>(self->field_EC, 0), 0, 1.0f});
    string2.destroy();
}

// 5EC250
// to polish: 13 places without a name
void MultiModeSelectorScreen_RefreshMapList(MultiModeSelectorScreen* self) {
    if (self->field_F8 != 3) return;
    auto* child_5C = g_E198AC->field_5C.get();
    const s32 value_4 = child_5C->field_24.field_4;
    auto* object = &child_5C->field_24;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (object->field_8 - value_4) / 1076;
        value = value2;
    }
    auto* game2 = g_E188A8.get();
    if (game2->field_60C >= value) exe::Game_SelectSceneRecord(game2, 0);
    self->field_F8 = 0;
    self->field_FC = 5.0f;
    exe::GuiListbox_SelectIndex(self->guiText_A8, -1);
    callVirtual(self->guiText_A8.get(), 24 /* PropagateStateToArrowIcons */, {0});
    self->guiText_A8->field_77 = 1;
    callVirtual(self->guiText_A8.get(), 13 /* SetVisible */, {0});
    auto* frontEndScreen = g_E19698.get();
    frontEndScreen->field_4 = 1;
    frontEndScreen->field_5 = 1;
    exe::FrontEndScreen_CommitVisibility(frontEndScreen);
    callVirtual(frontEndScreen, 6 /* BaseEnter */);
    struct { String part; u8 rest[32]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(advance(&string, 32), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(advance(&string, 24), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(advance(&string, 16), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, 0, &string, 0, 0, advance(&string, 8), 1, 0, advance(&string, 16), 1, 0, advance(&string, 24), 2, 0, advance(&string, 32), 1);
    string.destroy();
    advance(&string, 8)->destroy();
    advance(&string, 16)->destroy();
    advance(&string, 24)->destroy();
    advance(&string, 32)->destroy();
    auto* object2 = &g_E188A8->onlineName;
    object2->field_27 = part<u8>(self->field_E4, 0);
    object2->field_29 = part<u8>(self->field_E8, 0);
    object2->field_2C = u8(part<u8>(self->field_EC, 0) + 1);
    object2->field_2D = u8(part<u8>(self->field_F0, 0) + 1);
}

// 5EC4C0
void MultiModeSelectorScreen_SetCustomMode(MultiModeSelectorScreen* self, s32 arg1) {
    callVirtual(self->field_1C.get(), 13, {arg1});
    self->field_E0 = u8(arg1);
    callVirtual(self->guiText_A8.get(), 24 /* PropagateStateToArrowIcons */, {arg1});
    callVirtual(self->guiText_20.get(), 24 /* PropagateStateToArrowIcons */, {u8(arg1) == 0});
    const s32 value = ~(u8(arg1) != 0 ? -1 : 0) & addressOf(self);
    auto* p = value == 0 ? nullptr : pointer<s32>(value + 12);
    exe::GuiWidget_SetListenerFields(self->guiText_20, p, 0);
    auto* p2 = value == 0 ? nullptr : pointer<s32>(value + 8);
    exe::GuiListbox_SetListener(self->guiText_20, p2);
    auto* multiModeSelectorScreen = u8(arg1) != 0 ? self : nullptr;
    auto* p3 = !multiModeSelectorScreen ? nullptr : &multiModeSelectorScreen->field_C;
    exe::GuiWidget_SetListenerFields(self->guiText_A8, p3, 0);
    auto* p4 = !multiModeSelectorScreen ? nullptr : &multiModeSelectorScreen->field_8;
    auto* guiText_A8 = self->guiText_A8.get();
    exe::GuiListbox_SetListener(guiText_A8, p4);
    if (u8(arg1) != 0) {
        callVirtual(self->guiText_A8.get(), 13 /* SetVisible */, {1});
        self->guiText_A8->field_77 = 0;
        exe::GuiListbox_SelectIndex(self->guiText_A8, 0);
        exe::MultiModeSelectorScreen_RefreshServerInfo(self);
    }
    exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
}

// 5EC5B0
void MultiModeSelectorScreen_Enter(MultiModeSelectorScreen* self, u32 extra) {
    Object_39 local2{};
    if (!exe::MenuManager_HasScreen(g_E198B4, 4, 0)) {
        if (g_E188A8->paused == 0) {
            exe::NativeString_Assign(&local2.field_4, kText_globals_multimodeselector_title);
        }
        else {
            exe::NativeString_Assign(&local2.field_4, kText_FE_main_skirmish_title);
        }
        exe::FrontEndFrame_Select(0, 0, 0, &local2.field_4);
        local2.field_4.destroy();
        exe::FrontEndFrame_SetFlag(2, extra);
    }
    const u32 value = (g_E19610 == 2) * 0x1000000;
    callVirtual(self->guiText_20.get(), 24 /* PropagateStateToArrowIcons */, {0});
    exe::GuiListbox_SetListener(self->guiText_20, 0);
    exe::GuiListbox_ClearRows(self->guiText_20);
    local2.field_4.construct(pointer<char>(kText_MainListbox_Text));
    local2.guiText_0.address = addressOf(exe::GuiWidget_FindChildByName(self->guiText_20, &local2.field_4, 1));
    const s32 characters = local2.field_4.characters.address;
    Object_40* object{};
    if (characters == 0) {
        object = nullptr;
    }
    else {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local2.field_4.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        object = nullptr;
    }
    struct { Object_38 part; u8 rest[7]; } local_{};
    Object_38& local = local_.part;
    do {
        auto* cloneSubtree = exe::GuiWidget_CloneSubtree(local2.guiText_0, 0);
        exe::GuiListbox_InsertRow(self->guiText_20, cloneSubtree, 0, 0);
        exe::GuiText_SetLocalisedCString(cloneSubtree, extra, table_E0898C[s32(addressOf(object))], 1);
        if (object == pointer<Object_40>(0x5) && value >> 24 == 0u) {
            extra &= 0xFFFFFF00u;
        }
        else {
            extra = (extra & 0xFFFFFF00u) | 1;
        }
        local.field_0 = u8(extra);
        callVirtual(cloneSubtree, 13 /* SetVisible */, {at<s32>(&local, 0)});
        const bool yes = u8(extra) != 0 && object->field_CF2B00 != 0;
        object = advance(object, 1);
        cloneSubtree->field_77 = !yes;
    } while (s32(addressOf(object)) < 6);
    s32 global_E19614 = g_E19614;
    const s32 value2 = (value >> 24 != 0u) + 4;
    if (global_E19614 >= 0) {
        if (global_E19614 > value2) global_E19614 = value2;
    }
    else {
        global_E19614 = 0;
    }
    g_E19614 = global_E19614;
    exe::GuiListbox_ResetHighlight(self->guiText_20, 1, 1);
    const s32 value_F4 = self->field_F4;
    auto* guiText_20 = self->guiText_20.get();
    if (value_F4 == -1) {
        exe::GuiListbox_SelectFirstSelectable(guiText_20);
    }
    else {
        exe::GuiListbox_SelectIndex(guiText_20, value_F4);
    }
    auto* p = &self->field_8;
    self->field_F4 = -1;
    exe::GuiListbox_SetListener(self->guiText_20, p);
    callVirtual(self->guiText_20.get(), 32 /* ApplyStateColor */, {1});
    callVirtual(self->guiText_20.get(), 24 /* PropagateStateToArrowIcons */, {1});
    callVirtual(self->field_1C.get(), 13, {0});
    self->field_E0 = 0;
    callVirtual(self->guiText_A8.get(), 24 /* PropagateStateToArrowIcons */, {0});
    callVirtual(self->guiText_20.get(), 24 /* PropagateStateToArrowIcons */, {1});
    auto* p2 = &self->field_C;
    exe::GuiWidget_SetListenerFields(self->guiText_20, p2, 0);
    exe::GuiListbox_SetListener(self->guiText_20, p);
    exe::GuiWidget_SetListenerFields(self->guiText_A8, 0, 0);
    auto* guiText_A8 = self->guiText_A8.get();
    exe::GuiListbox_SetListener(guiText_A8, 0);
    exe::InputManager_Update(exe::InputManager_GetSingleton(guiText_A8), 0);
    self->field_E4 = 8;
    self->field_E8 = 0;
    self->field_EC = 19;
    self->field_F0 = 0;
    self->field_F8 = 3;
    if (g_E08700 != 0) {
        exe::MultiModeSelectorScreen_RefreshMapList(self);
        callVirtual(self->field_1C.get(), 13, {1});
        self->field_E0 = 1;
        callVirtual(self->guiText_A8.get(), 24 /* PropagateStateToArrowIcons */, {1});
        callVirtual(self->guiText_20.get(), 24 /* PropagateStateToArrowIcons */, {0});
        exe::GuiWidget_SetListenerFields(self->guiText_20, 0, 0);
        exe::GuiListbox_SetListener(self->guiText_20, 0);
        exe::GuiWidget_SetListenerFields(self->guiText_A8, p2, 0);
        exe::GuiListbox_SetListener(self->guiText_A8, p);
        callVirtual(self->guiText_A8.get(), 13 /* SetVisible */, {1});
        self->guiText_A8->field_77 = 0;
        exe::GuiListbox_SelectIndex(self->guiText_A8, 0);
        exe::MultiModeSelectorScreen_RefreshServerInfo(self);
        exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
    }
    auto* object_31 = g_F8A2FC.get();
    if (object_31 && callVirtual<bool>(object_31, 102)) {
        auto* child_10 = self->field_10.get();
        auto* p3 = &self->field_10;
        if (child_10) {
            exe::function_A4D45E(child_10);
            (*p3).address = 0;
        }
        if (exe::function_A4D458(0, 0, p3) == 0) {
            local2.guiText_0.address = addressOf(pointer<GuiText>(0x8));
            exe::function_A4D452(6, &local, &local2);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_5E97D0(Cpu& c) { enterPrivate(c, 1, [&] { return MultiMainMenuScreen_HandleGuiEvent(incoming<MultiMainMenuScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<GuiWidget*>(c, 0)); }); }
void enter_5EA2D0(Cpu& c) { enterPrivate(c, 1, [&] { return MultiMainMenuScreen_Update(incoming<MultiMainMenuScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_5EBC90(Cpu& c) { enterPrivate(c, 2, [&] { return MultiModeSelectorScreen_OnListboxSelectionChanged(incoming<MultiModeSelectorScreen*>(c.ecx), incoming<u32>(c.ebx), incomingArgument<u32>(c, 0), incomingArgument<GuiListbox*>(c, 1)); }); }
void enter_5EC5B0(Cpu& c) { enterPrivate(c, 0, [&] { return MultiModeSelectorScreen_Enter(incoming<MultiModeSelectorScreen*>(c.ecx), incoming<u32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MainMenu_CheckLiveSignIn), "auto_menu", "MainMenu_CheckLiveSignIn", GAME_STDCALL(MainMenu_CheckLiveSignIn)},
    {s32(game::exe::fn::hud::BSP_MultiMainMenuScreen_HandleGuiEvent), "auto_menu", "MultiMainMenuScreen_HandleGuiEvent", enter_5E97D0},
    {s32(game::exe::fn::hud::BSP_MultiMainMenuScreen_Update), "auto_menu", "MultiMainMenuScreen_Update", enter_5EA2D0},
    {EXE_ROW(fn::menu::MultiModeSelectorWidgetListener_Current0C), "auto_menu", "MultiModeSelectorWidgetListener_Current0C", GAME_MEMBER(MultiModeSelectorWidgetListener_Current0C)},
    {EXE_ROW(fn::menu::MultiModeSelectorWidgetListener_Current18), "auto_menu", "MultiModeSelectorWidgetListener_Current18", GAME_MEMBER(MultiModeSelectorWidgetListener_Current18)},
    {EXE_ROW(fn::other::BSP_MultiModeSelectorScreen_Destruct), "auto_menu", "MultiModeSelectorScreen_Destruct", GAME_MEMBER(MultiModeSelectorScreen_Destruct)},
    {EXE_ROW(fn::other::BSP_MultiModeSelector_BeginJoin), "auto_menu", "MultiModeSelector_BeginJoin", GAME_MEMBER(MultiModeSelector_BeginJoin)},
    {s32(game::exe::fn::other::BSP_MultiModeSelectorScreen_OnListboxSelectionCh), "auto_menu", "MultiModeSelectorScreen_OnListboxSelectionChanged", enter_5EBC90},
    {EXE_ROW(fn::other::BSP_MultiModeSelectorScreen_RefreshServerInfo), "auto_menu", "MultiModeSelectorScreen_RefreshServerInfo", GAME_MEMBER(MultiModeSelectorScreen_RefreshServerInfo)},
    {EXE_ROW(fn::other::BSP_MultiModeSelectorScreen_RefreshMapList), "auto_menu", "MultiModeSelectorScreen_RefreshMapList", GAME_MEMBER(MultiModeSelectorScreen_RefreshMapList)},
    {EXE_ROW(fn::models::BSP_MultiModeSelectorScreen_SetCustomMode), "auto_menu", "MultiModeSelectorScreen_SetCustomMode", GAME_MEMBER(MultiModeSelectorScreen_SetCustomMode)},
    {s32(game::exe::fn::other::BSP_MultiModeSelectorScreen_Enter), "auto_menu", "MultiModeSelectorScreen_Enter", enter_5EC5B0},
};
extern "C" const x32::Fn k3a_005EAC60 = GAME_MEMBER(MultiModeSelector_BeginJoin); extern "C" void k3_005EAC60(x32::Cpu& c) { k3a_005EAC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005EBDD0 = GAME_MEMBER(MultiModeSelectorScreen_RefreshServerInfo); extern "C" void k3_005EBDD0(x32::Cpu& c) { k3a_005EBDD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005EC250 = GAME_MEMBER(MultiModeSelectorScreen_RefreshMapList); extern "C" void k3_005EC250(x32::Cpu& c) { k3a_005EC250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005EC4C0 = GAME_MEMBER(MultiModeSelectorScreen_SetCustomMode); extern "C" void k3_005EC4C0(x32::Cpu& c) { k3a_005EC4C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
