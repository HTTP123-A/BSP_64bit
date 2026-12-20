// xmenu67cb40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu67cb40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu67cb40e {
namespace {
// 67CB40
void PressStartScreen_Enter(PressStartScreen* self) {
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    exe::FrontEndFrame_Select(0, 0, -1, &string);
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_press_start_Text));
    auto* childByName = exe::GuiWidget_FindChildByName(self->promptElement, &string2, 1);
    const s32 characters = string2.characters.address;
    self->signInHandled.address = addressOf(childByName);
    if (characters != 0) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    self->field_10 = 0;
    self->field_14 = 0;
}

// 67CF50
bool PressStartScreen_RunInviteFastPath(PressStartScreen* self, s32 extra) {
    if (g_E19880 == 0) return false;
    callVirtual(self->signInHandled.get(), 13, {0});
    auto* triv = g_F8ABE8.get();
    const s32 body = exe::TRIV_body(triv);
    if (body == 0) {
        exe::OnlineSignin_RequestUser(triv, exe::XenonSystemManager_FindSlotForInvitee(triv));
        return true;
    }
    if (body != 1 && body == 2) {
        exe::PressStartScreen_ApplySignIn(extra);
        exe::TitleScreen_Skip();
    }
    return true;
}

// 67CFB0
// to polish: long
void PressStartScreen_Update(PressStartScreen* self, float x1) {
    g_E19888 = std::fmod(x1 * 2.5f + g_E19888, 6.2831855f);
    auto* signInHandled = self->signInHandled.get();
    Object_5 local{};
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    local.field_8 = 1.0f;
    local.field_C = std::fabs(float(std::sin(double(g_E19888))));
    callVirtual(signInHandled, 20, {&local});
    if (!exe::PressStartScreen_RunInviteFastPath(self)) {
        auto* triv = g_F8ABE8.get();
        const s32 body = exe::TRIV_body(triv);
        callVirtual(self->signInHandled.get(), 13, {0});
        if (!exe::XenonSystemManager_IsProfileChangePending(triv)) {
            if (body == 0) {
                auto* singleton = exe::MenuPromptScreen_GetSingleton(triv);
                callVirtual(self->signInHandled.get(), 13, {(addressOf(singleton) & 0xFFFFFF00u) | (singleton->field_5 == 0)});
                auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
                if (singleton2->field_5 != 0) exe::MenuPromptScreen_DismissSlot(exe::MenuPromptScreen_GetSingleton(0), 0);
                auto* provisional = exe::InputBackend_GetDeviceByClassAndIndex_Provisional(g_F8BBF4, 2, 0);
                if (triv->field_3E8 == 0) {
                    if (g_E1987C != 0) {
                        if (!provisional) {
                            g_E1987C = 0;
                        }
                        else {
                            exe::Game_RebindPrimaryInput();
                            provisional = nullptr;
                        }
                    }
                    if (g_E19885 != 0) {
                        exe::Game_RebindPrimaryInput();
                        g_E19885 = 0;
                        exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 0);
                        return;
                    }
                    if (!provisional) {
                        if (!exe::InputAction_WasPressedThisFrame(78)) {
                            if (g_E08CC0 != 0) {
                                auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
                                if (singleton3->field_5 == 0) {
                                    exe::OnlineSignin_RequestUser(triv, 0);
                                    exe::TRIV_body(triv);
                                    g_E08CC0 = 0;
                                }
                            }
                        }
                        else {
                            auto* singleton4 = exe::MenuPromptScreen_GetSingleton(0);
                            if (singleton4->field_5 == 0) {
                                if (g_E19884 == 0) {
                                    exe::OnlineSignin_RequestUser(triv, 0);
                                    exe::TRIV_body(triv);
                                    exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(triv), 0);
                                    return;
                                }
                                if (!exe::PressStartScreen_PollButtonEdge(g_F8BBF4)) {
                                    g_E19884 = 0;
                                    exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 0);
                                    return;
                                }
                            }
                            else {
                                g_E19884 = 1;
                                auto* singleton5 = exe::MenuPromptScreen_GetSingleton(0);
                                if (singleton5->field_188 == 0) {
                                    auto* singleton6 = exe::MenuPromptScreen_GetSingleton(0);
                                    if (singleton6->field_218 == 0) {
                                        exe::MenuPromptScreen_DismissSlot(exe::MenuPromptScreen_GetSingleton(0), 2);
                                        exe::FrontEndScreen_Close(exe::MenuPromptScreen_GetSingleton(0));
                                        exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 0);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                    else {
                        auto* singleton7 = exe::MenuPromptScreen_GetSingleton(0);
                        if (singleton7->field_5 != 0) {
                            exe::MenuPromptScreen_DismissSlot(exe::MenuPromptScreen_GetSingleton(0), 2);
                            exe::FrontEndScreen_Close(exe::MenuPromptScreen_GetSingleton(0));
                            g_E19884 = 1;
                            exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 0);
                            return;
                        }
                        if (g_E19884 == 0) {
                            exe::OnlineSignin_RequestUser(triv, callVirtual<s32>(provisional, 13));
                            exe::TRIV_body(triv);
                            exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(triv), 0);
                            return;
                        }
                        if (!exe::PressStartScreen_DeviceButtonHeld(provisional)) {
                            exe::Game_RebindPrimaryInput();
                            g_E19884 = 0;
                            exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 0);
                            return;
                        }
                    }
                }
                exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), 0);
            }
            else if (body == 1) {
                g_E19885 = 1;
            }
            else if (body == 2) {
                if (self->field_10 == 0) {
                    if (triv->field_3E8 == 0) {
                        self->field_10 = 1;
                        g_E19885 = 0;
                        if (!exe::XenonSystemManager_HasSelectedUser(triv)) {
                            exe::ProfileManager_RefreshCheckpointState(exe::ProfileManager_GetSingleton(triv));
                            exe::Settings_ResetControlDefaults(game::exe::var::settingsObject);
                            exe::Settings_ResetGameDefaults(game::exe::var::settingsObject);
                            exe::Settings_ResetAudioDefaults(game::exe::var::settingsObject);
                            exe::Settings_ResetVideoDefaults(game::exe::var::settingsObject, 0, 1);
                            exe::Settings_ApplyAll(game::exe::var::settingsObject, 0);
                            exe::InputSettings_LoadForCurrentProfile(exe::InputSettings_GetSingleton(0), 0);
                            callVirtual(g_F8BBF4.get(), 3 /* EnumerateNoop */);
                            exe::Settings_SetXboxCompatibilityMode(game::exe::var::settingsObject, callVirtual<s32>(g_F8BBF4.get(), 2 /* DefaultSlot08False */));
                            exe::InputConfiguration_Load(advance(g_E188A8.get(), 60), 0);
                            exe::TitleScreen_Skip();
                        }
                        else {
                            exe::PressStartScreen_ApplySignIn(0);
                            g_E08CC0 = 1;
                        }
                    }
                }
                else {
                    if (self->field_14 != 0) {
                        auto* singleton8 = exe::MenuPromptScreen_GetSingleton(triv);
                        if (singleton8->field_5 == 0) {
                            self->field_14 = 0;
                            exe::MenuPromptScreen_DismissAll(exe::MenuPromptScreen_GetSingleton(0));
                            exe::TitleScreen_Skip();
                            return;
                        }
                    }
                    const bool result = exe::function_A3E540(triv);
                    if (self->field_14 == 0 && !result) {
                        auto* singleton9 = exe::MenuPromptScreen_GetSingleton(triv);
                        if (singleton9->field_5 != 0) self->field_14 = 1;
                    }
                }
            }
        }
        else {
            String string3{};
            exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
            String string2{};
            exe::NativeString_Assign(&string2, kText_FE_xbox_xsm_profilechanged);
            String string{};
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* singleton10 = exe::MenuPromptScreen_GetSingleton(0);
            exe::MenuPromptScreen_Raise(singleton10, 2, &string2, 2, 0, 0, &string3, 0, 0, string.length, string.characters, 1);
            string2.destroy();
            string3.destroy();
            exe::XenonSystemManager_ResetSignInState(triv);
            exe::Game_RebindPrimaryInput();
        }
    }
}

// 67D870
void GuiText_SetSourceRange(GuiText* self, String* string, String* string2, s32 arg2, s32 arg3, s32 arg4) {
    String string3{};
    String string4{};
    exe::NativeString_Concat(string, &string3, exe::NativeString_Substring(string2, &string4, arg3, arg4 - arg3));
    string4.destroy();
    const s32 value = string->length - arg3 + arg2;
    exe::GuiText_SetLocalisedSource(self, arg3, &string3, 0);
    exe::GuiText_PositionCursor(self, value);
    string3.destroy();
}

// 67D940
void GuiText_FitRangeToOneLine(GuiText* self, String* string, String* string2, s32 arg2) {
    exe::GuiText_SetSourceRange(self, string, string2, arg2, 0, string2->length);
    if (self->field_110 > 1) {
        s32 length2 = string2->length;
        const s32 value = arg2 + 8;
        if (value < length2) length2 = value;
        s32 value2 = -1;
        do {
            ++value2;
            exe::GuiText_SetSourceRange(self, string, string2, arg2, value2, length2);
        } while (self->field_110 > 1);
        while (u32(length2) < u32(string2->length)) {
            ++length2;
            exe::GuiText_SetSourceRange(self, string, string2, arg2, value2, length2);
            if (self->field_110 > 1) break;
        }
        if (self->field_110 > 1) exe::GuiText_SetSourceRange(self, string, string2, arg2, value2, length2 - 1);
    }
}

// 67E580
void UnitLibraryScreen_ResetSelection(UnitLibraryScreen* self) {
    auto* page = self->page.get();
    self->mode = 0;
    auto* child_0 = page->field_68->field_0.get();
    for (;;) {
        auto* page2 = self->page.get();
        auto* child_68 = page2->field_68.get();
        checked::checkIterator(addressOf(page) == addressOf(page2));
        if (child_0 == child_68) break;
        checked::checkIterator(child_0 != page->field_68.get());
        callVirtual(child_0->field_8.get(), 13, {1});
        checked::checkIterator(child_0 != page->field_68.get());
        child_0 = child_0->field_0.get();
    }
    callVirtual(self->field_78.get(), 13, {0});
    const s32 result = callVirtual<s32>(self->guiListbox_70.get(), 13 /* SetVisible */, {1});
    exe::GuiMovie_Stop(self->guiMovie_94, result);
    exe::MainMenu_StartTitleMusic(child_0);
    auto* object_17 = g_E198BC.get();
    if (object_17) object_17->field_48 = 1;
}

// 67E9A0
// to polish: 15 places without a name
void UnitLibraryScreen_ToggleDescription(UnitLibraryScreen* self) {
    auto* page = self->page.get();
    self->mode = 1;
    auto* child_0 = page->field_68->field_0.get();
    for (;;) {
        auto* page2 = self->page.get();
        auto* child_68 = page2->field_68.get();
        checked::checkIterator(addressOf(page) == addressOf(page2));
        if (child_0 == child_68) break;
        checked::checkIterator(child_0 != page->field_68.get());
        callVirtual(child_0->field_8.get(), 13, {0});
        checked::checkIterator(child_0 != page->field_68.get());
        child_0 = child_0->field_0.get();
    }
    callVirtual(self->field_78.get(), 13, {1});
    callVirtual(self->togglePanel.get(), 13, {1});
    callVirtual(self->guiListbox_70.get(), 13 /* SetVisible */, {0});
    callVirtual(self->guiListbox_74.get(), 24 /* SetActive */, {1});
    exe::GuiListbox_SelectIndex(self->guiListbox_74, 0);
    callVirtual(self->guiListbox_74.get(), 32 /* RefreshSelection */, {1});
    exe::GuiListbox_SetListener(self->guiListbox_74, &self->widgetListenerVtable);
    const s32 stop = exe::MoviePlayer_Stop(g_E18D48);
    exe::GuiMovie_Stop(self->guiMovie_94, stop);
    auto* object_17 = g_E198BC.get();
    if (object_17) object_17->field_48 = 0;
    struct { String part; u8 rest[40]; } string_{};
    String& string = string_.part;
    part<u8>(string.length, 0) = !callVirtual<bool>(self->togglePanel.get(), 14);
    callVirtual(self->togglePanel.get(), 13, {string.length});
    advance(&string, 32)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 24)->construct(pointer<char>(kText_globals_back));
    advance(&string, 16)->construct(pointer<char>(game::exe::var::strings::empty));
    advance(&string, 8)->construct(pointer<char>(game::exe::var::strings::empty));
    string.construct(pointer<char>(kText_FE_unitlib_toggledesc));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, -94, &string, 1, 0, advance(&string, 8), 1, 0, advance(&string, 16), 1, -93, advance(&string, 24), 2, 0, advance(&string, 32), 1);
    string.destroy();
    advance(&string, 8)->destroy();
    advance(&string, 16)->destroy();
    advance(&string, 24)->destroy();
    advance(&string, 32)->destroy();
    advance(&string, 40)->construct(pointer<char>(game::exe::var::strings::empty));
    exe::MainMenuCommandBar_SetHelpLine(g_E1930C, advance(&string, 40));
    advance(&string, 40)->destroy();
}

// 67ED30
// to polish: 4 places without a name
void UnitLibraryScreen_ReleaseModelParts(UnitLibraryScreen* self) {
    u32 value = 0u;
    for (;;) {
        const s32 value_114 = self->field_114;
        if (value_114 == 0 || value >= u32(self->field_118 - value_114 >> 2)) break;
        checked::checkIndex<4>(advance(self, 288), value);
        auto* child_124 = self->field_124.get();
        const s32 value2 = value * 4;
        Object_20* object = pointer<Object_20>(at<s32>(child_124, value2));
        auto* object2 = advance(child_124, value2);
        if (object) {
            callVirtual(object, 1, {1});
            object2->field_0 = 0;
        }
        checked::checkIndex<4>(advance(self, 272), value);
        Ref<Object_21>* p = pointer<Ref<Object_21>>(self->field_114 + value2);
        auto* p2 = (*p).get();
        if (p2) {
            letGo(p2);
            (*p).address = 0;
        }
        ++value;
    }
    auto* child_128 = self->field_128.get();
    checked::checkIteratorRange(self->field_124.address, addressOf(child_128));
    auto* child_1242 = self->field_124.get();
    checked::checkIteratorRange(addressOf(child_1242), self->field_128.address);
    if (child_1242 != child_128) {
        const s32 value3 = s32(self->field_128.address - addressOf(child_128)) >> 2;
        const s32 value4 = value3 * 4;
        auto* object3 = advance(child_1242, value4);
        if (value3 > 0) exe::memmove_s(child_1242, value4, child_128, value4);
        self->field_128.address = addressOf(object3);
    }
    const s32 value_118 = self->field_118;
    checked::checkIteratorRange(self->field_114, value_118);
    const s32 value_1142 = self->field_114;
    checked::checkIteratorRange(value_1142, self->field_118);
    if (value_1142 != value_118) {
        const s32 value5 = self->field_118 - value_118 >> 2;
        const s32 value6 = value5 * 4;
        const s32 value7 = value6 + value_1142;
        if (value5 > 0) exe::memmove_s(value_1142, value6, value_118, value6);
        self->field_118 = value7;
    }
    auto* modelGroups_10C = self->modelGroups_10C.get();
    if (modelGroups_10C) {
        callVirtual(modelGroups_10C, 1, {1});
        self->modelGroups_10C.address = 0;
    }
    auto* gameResource_108 = self->gameResource_108.get();
    if (gameResource_108) {
        letGo(gameResource_108);
        self->gameResource_108.address = 0;
    }
}

// 67F080
// to polish: 25 places without a name
void UnitLibraryScreen_Register(UnitLibraryScreen* self) {
    exe::FrontEndScreen_Register(self);
    struct { String part; u8 rest[76]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_UnitLibGui));
    self->page.address = addressOf(exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0));
    string.destroy();
    self->field_EC = 0;
    self->field_F0 = 0;
    self->field_F4 = 0;
    self->field_F8 = 0;
    self->field_FC = 0;
    self->field_100 = 0;
    self->field_104 = 0;
    self->field_E4 = 1;
    exe::Simple3dScene_Init(&self->sceneVtable);
    exe::Camera_SetRenderModeAndMask(self->camera, 0);
    exe::Camera_SetClearFlags(self->camera, 7);
    auto* lightingOwner = exe::Scene_GetLightingOwner(self->scene);
    auto* child_1C = lightingOwner->field_1C.get();
    auto* child_1C2 = (*child_1C).get();
    checked::checkIterator(addressOf(child_1C2) != addressOf(child_1C));
    auto* light_8 = child_1C2->light_8.get();
    const float x = std::sqrt(0.0f * 0.0f + 5.0f);
    const float x2 = !(x > 0.0f) ? 0.0f : 1.0f / x;
    light_8->field_1E0 = x2;
    string.characters.address = bitsOf(0.6f);
    at<float>(&string, 8) = 0.6f;
    string.length = bitsOf(x2 * 0.0f);
    light_8->field_1E4 = x2 + x2;
    const float length2 = floatOf(string.length);
    string.length = bitsOf(0.6f);
    light_8->field_1E8 = length2;
    at<float>(&string, 12) = 1.0f;
    exe::Light_SetBaseDiffuse(light_8, &string);
    auto* lightingOwner2 = exe::Scene_GetLightingOwner(self->scene);
    auto* ambientLight_10 = lightingOwner2->ambientLight_10.get();
    string.length = bitsOf(0.2f);
    string.characters.address = bitsOf(0.2f);
    at<float>(&string, 8) = 0.2f;
    at<float>(&string, 12) = 1.0f;
    exe::AmbientLight_SetAmbient(ambientLight_10, &string);
    callVirtual(g_F8BBF0.get(), 1, {g_F88A04});
    exe::RenderResources_InitializeMembers_PartialEntry(g_F8D39C, g_F88A0C, g_F88A0D, g_F889D8);
    at<float>(&string, 8) = 1e+02f;
    at<float>(&string, 16) = 1e+02f;
    at<float>(&string, 12) = 6e+02f;
    at<float>(&string, 20) = 0.0f;
    at<float>(&string, 24) = 0.0f;
    at<float>(&string, 28) = 0.0f;
    string.length = bitsOf(0.0f);
    string.characters.address = bitsOf(0.0f);
    exe::SceneRenderer_SetMotionBlurParams(g_F8D39C, &string);
    at<float>(&string, 80) = 1.0f;
    at<float>(&string, 52) = 0.04f;
    at<float>(&string, 56) = 0.0f;
    at<float>(&string, 44) = 4.0f;
    at<float>(&string, 40) = 0.6f;
    at<u8>(&string, 76) = 0;
    at<float>(&string, 64) = 3.0f;
    at<float>(&string, 48) = 0.5f;
    at<float>(&string, 60) = 0.5f;
    at<float>(&string, 68) = 3.0f;
    at<float>(&string, 72) = 1e+01f;
    exe::SceneRenderer_SetHdrParams(g_F8D39C, advance(&string, 40));
    auto* shadowOwner = exe::DirectionalLight_CreateShadowOwner(light_8);
    exe::DirectionalLight_SetShadowOwner(light_8, shadowOwner);
    letGo(shadowOwner);
    self->gameResource_108.address = 0;
    self->modelGroups_10C.address = 0;
    string.construct(pointer<char>(kText_SCRIPTS_datatables_autoload_VehicleClass));
    exe::LuaStateOwner_RunScriptWithOverrides(&g_E188A8->field_1A0C, &string, 0);
    string.destroy();
    advance(&string, 32)->construct(pointer<char>(kText_SCRIPTS_datatables_autoload_DeviceClasse));
    exe::LuaStateOwner_RunScriptWithOverrides(&g_E188A8->field_1A0C, advance(&string, 32), 0);
    advance(&string, 32)->destroy();
    self->tablesAreLoaded.address = addressOf(pointer<LuaObject>(0x1));
}

// 680DB0
// to polish: 71 places without a name, block left with break, long
void UnitLibraryScreen_LoadUnitModel(UnitLibraryScreen* self) {
    LuaObject luaObject{};
    luaObject.accuracy50percentRange.address = addressOf(self);
    exe::UnitLibraryScreen_ReleaseModelParts(self);
    struct { String part; u8 rest[20]; } string_{};
    String& string = string_.part;
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 31, 1);
    const s32 characters = string.characters.address;
    const s32 length2 = string.length;
    if (characters != 0) std::memcpy(pointer<void>(characters), pointer<void>(kText_GIUnitLib_ShowSelectedVehicle), u32(length2 + 1));
    struct { String part; u8 rest[160]; } string2_{};
    String& string2 = string2_.part;
    struct { FileBlock part; u8 rest[4]; } fileBlock_{};
    FileBlock& fileBlock = fileBlock_.part;
    exe::FileBlock_Construct(&fileBlock, exe::NativeString_ConcatInt(&string, advance(&string2, 28), self->tablesAreLoaded), 1);
    advance(&string2, 28)->destroy();
    if (characters != 0) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    LuaObject luaObject5{};
    exe::LuaObject_Destruct(&luaObject5, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, &luaObject5), advance(&string2, 120), kText_VehicleClass));
    exe::LuaObject_Destruct(advance(&string2, 148), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, advance(&string2, 148)), advance(&string2, 80), kText_DeviceClass));
    exe::LuaObject_GetByIndex(advance(&string2, 120), advance(&string2, 100), self->tablesAreLoaded);
    LuaObject luaObject4{};
    exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string2, 100), &luaObject4, kText_Mesh)));
    self->gameResource_108.address = addressOf(exe::Resource_LoadWithGameFactory(&string));
    s32 characters2 = string.characters.address;
    if (characters2 != 0) {
        const s32 value = string.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(value);
        characters2 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value, 1);
    }
    exe::LuaObject_Destruct(&luaObject4, characters2);
    auto* allocate2 = as<UnitPartInstance>(allocate(428u));
    luaObject.owned.address = addressOf(allocate2);
    ModelGroups* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::UnitPartInstance_Construct(allocate2, 0, callVirtual<s32>(self->gameResource_108.get(), 2 /* BuildNodeInstanceGraph */, {0, 1.0f}));
    }
    auto* scene = self->scene.get();
    self->modelGroups_10C.address = addressOf(construct);
    auto* model_160 = construct->model_160.get();
    auto* unitPartInstance_C = model_160->unitPartInstance_C.get();
    luaObject.owned.address = addressOf(unitPartInstance_C);
    exe::Node_PropagateRootRegistration(unitPartInstance_C, model_160, scene);
    struct { Matrix part; u8 rest[4]; } matrix_{};
    Matrix& matrix = matrix_.part;
    matrix.row = float(1.0);
    matrix.field_4 = float(0.0);
    matrix.field_8 = float(0.0);
    matrix.w0 = float(0.0);
    matrix.up = float(0.0);
    matrix.field_14 = float(1.0);
    matrix.field_18 = float(0.0);
    matrix.w1 = float(0.0);
    matrix.forward = float(0.0);
    matrix.field_24 = float(0.0);
    matrix.field_28 = float(1.0);
    matrix.w2 = float(0.0);
    matrix.place = float(0.0);
    matrix.field_34 = float(0.0);
    matrix.field_38 = float(0.0);
    matrix.one = float(1.0);
    callVirtual(unitPartInstance_C, 13, {&matrix});
    exe::ModelGroups_SelectVisibleGroup(self->modelGroups_10C, 0);
    exe::LuaObject_GetByName(advance(&string2, 100), advance(&string2, 36), kText_Platforms);
    LuaObject* isTable = pointer<LuaObject>(exe::LuaObject_IsTable(advance(&string2, 36)));
    LuaObject luaObject2{};
    LuaObject luaObject3{};
    CharacterString characterString{};
    struct { Vector3f part; u8 rest[8]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    if (u8(addressOf(isTable)) != 0) {
        exe::LuaObject_Construct(advance(&string2, 8));
        exe::LuaObject_Construct(&luaObject2);
        exe::LuaObject_IterateFirst(advance(&string2, 36), advance(&string2, 8), &luaObject2);
        LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string2, 8)));
        u32 value2 = 0u;
        Vec3* result{};
        LuaObject* isTable2{};
        Vec3* result2{};
        LuaObject* byName{};
        bool isTable3{};
        Vec3* result3{};
        Vec3* result4{};
        LuaObject* byName2{};
        Vec3* result5{};
        LuaObject* luaObject6{};
        LuaObject* destruct{};
        Vec3* result6{};
        LuaObject* byName3{};
        LuaObject* byIndex{};
        Vec3* result7{};
        double number{};
        u32 value3{};
        LuaObject* byName4{};
        LuaObject* isTable4{};
        Vec3* assignCross{};
        double number2{};
        LuaObject* byIndex2{};
        while (u8(addressOf(isUnbound)) == 0) {
            if (exe::LuaObject_IsInteger(advance(&string2, 8))) {
                do {
                    byName = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_Gun);
                    value2 = u8(value2 | 1);
                    isTable4 = pointer<LuaObject>(exe::LuaObject_IsTable(byName));
                    if (u8(addressOf(isTable4)) != 0) {
                        byIndex = exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(&luaObject2, &luaObject3, kText_Gun), &luaObject4, 1);
                        value2 = u8(value2 | 2) | 4;
                        isTable4 = pointer<LuaObject>(exe::LuaObject_IsInteger(byIndex));
                        value3 &= 0xFFFFFFu;
                        if (u8(addressOf(isTable4)) != 0) break;
                    }
                    value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
                } while (false);
                if (value2 & 4) {
                    value2 &= 0xFBu;
                    isTable4 = exe::LuaObject_Destruct(&luaObject4, isTable4);
                }
                if (value2 & 2) {
                    value2 &= 0xFDu;
                    isTable4 = exe::LuaObject_Destruct(&luaObject3, isTable4);
                }
                if (value2 & 1) {
                    value2 &= 0xFEu;
                    exe::LuaObject_Destruct(&luaObject, isTable4);
                }
                if (value3 >> 24 == 0u) {
                    auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(&luaObject2, &luaObject3, kText_Gun), &luaObject, 1));
                    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject, integer));
                    const bool isString = exe::LuaObject_IsString(exe::LuaObject_GetByName(exe::LuaObject_GetByIndex(advance(&string2, 80), &luaObject3, integer), &luaObject, kText_Mesh));
                    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject, isString));
                    if (isString) {
                        characterString.field_18 = 15u;
                        characterString.field_14 = 0;
                        characterString.field_4 = 0;
                        exe::CharacterString_AssignCounted(&characterString, kText_slot, 4);
                        auto* integer2 = exe::LuaObject_GetInteger(advance(&string2, 8));
                        auto* lastNamedPointGroup = exe::GameResource_FindLastNamedPointGroup(self->gameResource_108, &characterString, integer2);
                        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
                        characterString.field_18 = 15u;
                        characterString.field_14 = 0;
                        characterString.field_4 = 0;
                        if (lastNamedPointGroup) {
                            const s32 value_4 = lastNamedPointGroup->field_44.field_4;
                            auto* object = &lastNamedPointGroup->field_44;
                            if (value_4 != 0) {
                                const s32 value4 = (object->field_8 - value_4) / 12;
                                if (value4 > 2) {
                                    do {
                                        matrix.row = float(1.0);
                                        matrix.field_4 = float(0.0);
                                        matrix.field_8 = float(0.0);
                                        matrix.w0 = float(0.0);
                                        matrix.up = float(0.0);
                                        matrix.field_14 = float(1.0);
                                        matrix.field_18 = float(0.0);
                                        matrix.w1 = float(0.0);
                                        matrix.forward = float(0.0);
                                        matrix.field_24 = float(0.0);
                                        matrix.field_28 = float(1.0);
                                        matrix.w2 = float(0.0);
                                        matrix.place = float(0.0);
                                        matrix.field_34 = float(0.0);
                                        matrix.field_38 = float(0.0);
                                        matrix.one = float(1.0);
                                        result4 = exe::function_4803A0(object, 0);
                                        matrix.place = result4->x;
                                        matrix.field_34 = result4->y;
                                        matrix.field_38 = result4->z;
                                        result6 = exe::function_4803A0(object, 0);
                                        result7 = exe::function_4803A0(object, 2);
                                        at<float>(&string, 12) = float(double(result7->x) - result6->x);
                                        at<float>(&string, 8) = float(double(result7->y) - result6->y);
                                        at<float>(&string, 16) = float(double(result7->z) - result6->z);
                                        matrix.forward = at<float>(&string, 12);
                                        matrix.field_24 = at<float>(&string, 8);
                                        matrix.field_28 = at<float>(&string, 16);
                                        result3 = exe::function_4803A0(object, 0);
                                        result5 = exe::function_4803A0(object, 1);
                                        at<float>(&string, 16) = float(double(result5->x) - result3->x);
                                        at<float>(&string, 8) = float(double(result5->y) - result3->y);
                                        at<float>(&string, 12) = float(double(result5->z) - result3->z);
                                        at<float>(&string2, 68) = at<float>(&string, 16);
                                        at<float>(&string2, 72) = at<float>(&string, 8);
                                        at<float>(&string2, 76) = at<float>(&string, 12);
                                        result = exe::function_4803A0(object, 0);
                                        result2 = exe::function_4803A0(object, 2);
                                        at<float>(&string, 16) = float(double(result2->x) - result->x);
                                        at<float>(&string, 8) = float(double(result2->y) - result->y);
                                        at<float>(&string, 12) = float(double(result2->z) - result->z);
                                        at<float>(&string2, 56) = at<float>(&string, 16);
                                        at<float>(&string2, 60) = at<float>(&string, 8);
                                        at<float>(&string2, 64) = at<float>(&string, 12);
                                        assignCross = exe::Vector3f_AssignCross(&vector3f, advance(&string2, 56), advance(&string2, 68));
                                        matrix.up = assignCross->x;
                                        matrix.field_14 = assignCross->y;
                                        matrix.field_18 = assignCross->z;
                                        exe::Matrix_OrthonormalizeBasisRows(&matrix);
                                        string.length = bitsOf(float(0.0));
                                        string.characters.address = bitsOf(float(0.0));
                                        isTable3 = exe::LuaObject_IsTable(exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_RestAngles));
                                        exe::LuaObject_Destruct(&luaObject, isTable3);
                                        if (!isTable3) {
                                            do {
                                                byName3 = exe::LuaObject_GetByName(&luaObject2, &luaObject4, kText_Windows);
                                                value2 = u8(value2 | 8);
                                                isTable2 = pointer<LuaObject>(exe::LuaObject_IsTable(byName3));
                                                if (u8(addressOf(isTable2)) != 0) {
                                                    byIndex2 = exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(&luaObject2, &luaObject3, kText_Windows), &luaObject, 1);
                                                    value2 = u8(value2 | 0x10u) | 0x20u;
                                                    isTable2 = pointer<LuaObject>(exe::LuaObject_IsTable(byIndex2));
                                                    value3 = (value3 & 0xFFFFFFu) | 0x1000000u;
                                                    if (u8(addressOf(isTable2)) != 0) break;
                                                }
                                                value3 &= 0xFFFFFFu;
                                            } while (false);
                                            if (value2 & 0x20u) {
                                                value2 &= 0xDFu;
                                                isTable2 = exe::LuaObject_Destruct(&luaObject, isTable2);
                                            }
                                            if (value2 & 0x10u) {
                                                value2 &= 0xEFu;
                                                isTable2 = exe::LuaObject_Destruct(&luaObject3, isTable2);
                                            }
                                            if (value2 & 8) {
                                                value2 &= 0xF7u;
                                                exe::LuaObject_Destruct(&luaObject4, isTable2);
                                            }
                                            if (value3 >> 24 == 0u) break;
                                            exe::LuaObject_Destruct(&luaObject, exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_Windows), &luaObject4, 1));
                                            byName4 = exe::LuaObject_GetByName(&luaObject4, &characterString, kText_MinHorzAngle);
                                            at<double>(&string, 16) = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject4, &luaObject3, kText_MaxHorzAngle));
                                            number2 = exe::LuaObject_GetNumber(byName4);
                                            string.length = bitsOf(float((number2 + at<double>(&string, 16)) * 0.5));
                                            exe::LuaObject_Destruct(&characterString, exe::LuaObject_Destruct(&luaObject3, 0));
                                            byName2 = exe::LuaObject_GetByName(&luaObject4, &luaObject3, kText_MinVertAngle);
                                            at<double>(&string, 16) = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&luaObject4, &characterString, kText_MaxVertAngle));
                                            number = exe::LuaObject_GetNumber(byName2);
                                            string.characters.address = bitsOf(float((number + at<double>(&string, 16)) * 0.5));
                                            destruct = exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&characterString, 0));
                                            luaObject6 = &luaObject4;
                                        }
                                        else {
                                            destruct = exe::LuaObject_GetVector2(exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_RestAngles), advance(&string2, 140));
                                            string.length = bitsOf(destruct->words);
                                            string.characters.address = bitsOf(destruct->kind);
                                            luaObject6 = &luaObject;
                                        }
                                        exe::LuaObject_Destruct(luaObject6, destruct);
                                    } while (false);
                                    exe::NativeString_Assign(&string2, exe::LuaObject_GetString(exe::LuaObject_GetByName(exe::LuaObject_GetByIndex(advance(&string2, 80), &luaObject, integer), &characterString, kText_Mesh)));
                                    auto* withGameFactory = exe::Resource_LoadWithGameFactory(&string2);
                                    s32 characters3 = string2.characters.address;
                                    at<s32>(&string, 16) = addressOf(withGameFactory);
                                    if (characters3 != 0) {
                                        const s32 value5 = string2.length + 1;
                                        auto* singleton3 = exe::SizedStoragePool_GetSingleton(value5);
                                        characters3 = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, value5, 1);
                                    }
                                    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&characterString, characters3));
                                    auto* allocate3 = as<UnitPartInstance>(allocate(428u));
                                    at<s32>(&string, 8) = addressOf(allocate3);
                                    ModelGroups* construct2{};
                                    if (!allocate3) {
                                        construct2 = nullptr;
                                    }
                                    else {
                                        construct2 = exe::UnitPartInstance_Construct(allocate3, 0, callVirtual<s32>(withGameFactory, 2 /* BuildNodeInstanceGraph */, {0, 1.0f}));
                                    }
                                    auto* model_1602 = construct2->model_160.get();
                                    self = luaObject.accuracy50percentRange.get();
                                    auto* scene2 = self->scene.get();
                                    auto* unitPartInstance_C2 = model_1602->unitPartInstance_C.get();
                                    at<s32>(&string, 8) = addressOf(construct2);
                                    exe::Node_PropagateRootRegistration(unitPartInstance_C2, model_1602, scene2);
                                    exe::Node_SetParent(unitPartInstance_C2, luaObject.owned);
                                    s32* p = pointer<s32>(unitPartInstance_C2->table + 56);
                                    const s32 multiply4x4 = exe::Matrix_Multiply4x4(exe::Matrix_SetRotationYNegated(&fileBlock.field_5C, string.length), &fileBlock.field_1C, &matrix);
                                    call(u32(*p), unitPartInstance_C2, {multiply4x4});
                                    auto* noteNode = exe::Model_FindNoteNode(construct2->model_160, kText_barrel);
                                    if (noteNode) {
                                        s32* p2 = pointer<s32>(*noteNode + 56);
                                        const s32 setRotationXNegated = exe::Matrix_SetRotationXNegated(&fileBlock.field_9C, string.characters);
                                        call(u32(*p2), noteNode, {setRotationXNegated});
                                    }
                                    exe::ModelGroups_SelectVisibleGroup(construct2, 0);
                                    exe::function_680CC0(&self->firstList, advance(&string, 16));
                                    exe::function_680D30(&self->secondList, advance(&string, 8));
                                }
                            }
                        }
                    }
                }
            }
            exe::LuaObject_IterateNext(advance(&string2, 36), advance(&string2, 8), &luaObject2);
            isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string2, 8)));
        }
        isTable = exe::LuaObject_Destruct(advance(&string2, 8), exe::LuaObject_Destruct(&luaObject2, isUnbound));
    }
    exe::LuaObject_Destruct(advance(&string2, 120), exe::LuaObject_Destruct(advance(&string2, 80), exe::LuaObject_Destruct(advance(&string2, 100), exe::LuaObject_Destruct(advance(&string2, 36), isTable))));
    exe::FileBlock_Destroy(&fileBlock);
}

// 681BA0
// to polish: block left with break
void UnitLibraryScreen_Update(UnitLibraryScreen* self, u32) {
    const s32 mode = self->mode;
    if (mode == 0) {
        const bool yes = exe::GuiListbox_GetSelectedIndex(self->guiListbox_70) == 0;
        const u32 value = (exe::GuiListbox_GetSelectedIndex(self->guiListbox_70) == 1) * 0x1000000;
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75) != 0) {
            exe::FrontEndManager_PushInterfaceRequest(g_E198AC, 1, 0);
            return;
        }
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 76) != 0 || exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 77) != 0) {
            if (!yes) {
                if (value >> 24 != 0u) {
                    if (!exe::InputManager_IsActionHeld(76)) {
                        exe::DigitSpinner_StepDigit(self, 1);
                    }
                    else {
                        exe::DigitSpinner_StepDigit(self, -1);
                    }
                }
            }
            else if (!exe::InputManager_IsActionHeld(76)) {
                ++self->field_EC;
            }
            else {
                --self->field_EC;
            }
        }
    }
    else if (mode == 1) {
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75) != 0) {
            exe::UnitLibraryScreen_ResetSelection(self);
            return;
        }
        exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74);
    }
    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 76) == 0) {
        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 77) != 0) self->field_E4 = 1;
    }
    else {
        self->field_E4 = -1;
    }
    if (self->field_E4 == 0) return;
    LuaObject luaObject2{};
    LuaObject luaObject3{};
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, &luaObject3), &luaObject2, kText_VehicleClass));
    LuaObject luaObject{};
    exe::LuaObject_Construct(&luaObject);
    u32 value2 = 0u;
    LuaObject luaObject4{};
    LuaObject* luaObject5{};
    s32 value3{};
    LuaObject* isTable{};
    LuaObject* byName{};
    do {
        do {
            luaObject5 = pointer<LuaObject>(s32(addressOf(&self->tablesAreLoaded->items_3E8[self->field_E4])) % 1000);
            self->tablesAreLoaded.address = addressOf(luaObject5);
            exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Assign(&luaObject, exe::LuaObject_GetByIndex(&luaObject2, &luaObject4, luaObject5)));
            isTable = pointer<LuaObject>(exe::LuaObject_IsTable(&luaObject));
            if (u8(addressOf(isTable)) != 0) {
                byName = exe::LuaObject_GetByName(&luaObject, &luaObject4, kText_Mesh);
                value2 = u8(value2 | 1);
                isTable = pointer<LuaObject>(exe::LuaObject_IsString(byName));
                if (u8(addressOf(isTable)) != 0) {
                    value3 = 0;
                    break;
                }
            }
            value3 = 1;
        } while (false);
        if (value2 & 1) {
            value2 &= 0xFEu;
            exe::LuaObject_Destruct(&luaObject4, isTable);
        }
    } while (u8(value3) != 0);
    auto* unitModel = exe::UnitLibraryScreen_LoadUnitModel(self);
    self->field_E4 = 0;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, unitModel));
}

// 681EF0
void HudWarningScreen_ResetWidgets(HudWarningScreen* self) {
    if (self->keepWidgets == 0) {
        callVirtual(self->sign.get(), 13, {0});
        callVirtual(self->field_50.get(), 19, {1.0f});
        callVirtual(self->field_54.get(), 19, {1.0f});
        callVirtual(self->field_58.get(), 19, {1.0f});
    }
}

// ---- functions whose arguments come in registers
void enter_67CF50(Cpu& c) { enterPrivate(c, 0, [&] { return PressStartScreen_RunInviteFastPath(incoming<PressStartScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::PressStartScreen_Enter), "auto_menu", "PressStartScreen_Enter", GAME_MEMBER(PressStartScreen_Enter)},
    {s32(game::exe::fn::other::BSP_PressStartScreen_RunInviteFastPath), "auto_menu", "PressStartScreen_RunInviteFastPath", enter_67CF50},
    {EXE_ROW(fn::menu::PressStartScreen_Update), "auto_menu", "PressStartScreen_Update", GAME_MEMBER(PressStartScreen_Update)},
    {EXE_ROW(fn::hud::BSP_GuiText_SetSourceRange), "auto_menu", "GuiText_SetSourceRange", GAME_REGISTERS(GuiText_SetSourceRange)},
    {EXE_ROW(fn::hud::BSP_GuiText_FitRangeToOneLine), "auto_menu", "GuiText_FitRangeToOneLine", GAME_REGISTERS(GuiText_FitRangeToOneLine)},
    {EXE_ROW(fn::other::BSP_UnitLibraryScreen_ResetSelection), "auto_menu", "UnitLibraryScreen_ResetSelection", GAME_MEMBER(UnitLibraryScreen_ResetSelection)},
    {EXE_ROW(fn::menu::UnitLibraryScreen_ToggleDescription), "auto_menu", "UnitLibraryScreen_ToggleDescription", GAME_MEMBER(UnitLibraryScreen_ToggleDescription)},
    {EXE_ROW(fn::models::BSP_UnitLibraryScreen_ReleaseModelParts), "auto_menu", "UnitLibraryScreen_ReleaseModelParts", GAME_MEMBER(UnitLibraryScreen_ReleaseModelParts)},
    {EXE_ROW(fn::menu::UnitLibraryScreen_Register), "auto_menu", "UnitLibraryScreen_Register", GAME_MEMBER(UnitLibraryScreen_Register)},
    {EXE_ROW(fn::models::BSP_UnitLibraryScreen_LoadUnitModel), "auto_menu", "UnitLibraryScreen_LoadUnitModel", GAME_MEMBER(UnitLibraryScreen_LoadUnitModel)},
    {EXE_ROW(fn::menu::UnitLibraryScreen_Update), "auto_menu", "UnitLibraryScreen_Update", GAME_MEMBER(UnitLibraryScreen_Update)},
    {EXE_ROW(fn::menu::HudWarningScreen_ResetWidgets), "auto_menu", "HudWarningScreen_ResetWidgets", GAME_MEMBER(HudWarningScreen_ResetWidgets)},
};
extern "C" const x32::Fn k3a_00680DB0 = GAME_MEMBER(UnitLibraryScreen_LoadUnitModel); extern "C" void k3_00680DB0(x32::Cpu& c) { k3a_00680DB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067D870 = GAME_REGISTERS(GuiText_SetSourceRange); extern "C" void k3_0067D870(x32::Cpu& c) { k3a_0067D870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067D940 = GAME_REGISTERS(GuiText_FitRangeToOneLine); extern "C" void k3_0067D940(x32::Cpu& c) { k3a_0067D940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067E580 = GAME_MEMBER(UnitLibraryScreen_ResetSelection); extern "C" void k3_0067E580(x32::Cpu& c) { k3a_0067E580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067ED30 = GAME_MEMBER(UnitLibraryScreen_ReleaseModelParts); extern "C" void k3_0067ED30(x32::Cpu& c) { k3a_0067ED30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0067CF50 = &::game::xmenu67cb40e::enter_67CF50; extern "C" void k3_0067CF50(x32::Cpu& c) { k3a_0067CF50(c); }   // K3 direct target (batch 6: adapter of this module)
