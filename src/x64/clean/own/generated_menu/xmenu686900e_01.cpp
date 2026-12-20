// xmenu686900e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu686900e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu686900e {
namespace {
// 686900
void function_686900() {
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

// 686C90
// to polish: 82 places without a name, long
void MainMenu_Destroy(MainMenu* self) {
    self->field_0 = kTable_MainMenu;
    struct { String part; u8 rest[96]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 28) = 0;
    at<s32>(&string, 32) = 0;
    at<s32>(&string, 36) = 0;
    string.length = self->missions;
    exe::function_686C20(advance(&string, 24), &string);
    string.length = self->field_60;
    exe::function_686C20(advance(&string, 24), &string);
    string.length = self->field_64;
    exe::function_686C20(advance(&string, 24), &string);
    string.length = self->field_68;
    exe::function_686C20(advance(&string, 24), &string);
    string.length = self->field_6C;
    exe::function_686C20(advance(&string, 24), &string);
    string.length = self->field_70;
    exe::function_686C20(advance(&string, 24), &string);
    string.length = self->field_58;
    exe::function_686C20(advance(&string, 24), &string);
    Object_5* object = pointer<Object_5>(at<s32>(&string, 28));
    Object_5* object2 = pointer<Object_5>(at<s32>(&string, 32));
    checked::checkIteratorRange(addressOf(object), addressOf(object2));
    Object_5* object3{};
    for (;;) {
        checked::checkIteratorRange(at<u32>(&string, 28), addressOf(object2));
        object3 = object2;
        if (object == object2) break;
        checked::checkIterator(addressOf(object) < addressOf(object3));
        auto* frontEndScreen_0 = object->frontEndScreen_0.get();
        if (frontEndScreen_0->field_5 != 0) callVirtual(frontEndScreen_0, 7 /* BaseExit */);
        frontEndScreen_0->field_4 = 0;
        frontEndScreen_0->field_5 = 0;
        exe::FrontEndScreen_CommitVisibility(frontEndScreen_0);
        object2 = pointer<Object_5>(at<s32>(&string, 32));
        checked::checkIterator(addressOf(object) < addressOf(object2));
        object = advance(object, 4);
    }
    Object_5* object4 = pointer<Object_5>(at<s32>(&string, 28));
    checked::checkIteratorRange(addressOf(object4), addressOf(object3));
    for (;;) {
        checked::checkIteratorRange(at<u32>(&string, 28), addressOf(object3));
        auto* object5 = object3;
        if (object4 == object3) break;
        checked::checkIterator(addressOf(object4) < addressOf(object5));
        auto* frontEndScreen_02 = object4->frontEndScreen_0.get();
        if (frontEndScreen_02) {
            callVirtual(frontEndScreen_02, 3, {1});
            object5 = pointer<Object_5>(at<s32>(&string, 32));
        }
        checked::checkIterator(addressOf(object4) < addressOf(object5));
        object3 = object5;
        object4 = advance(object4, 4);
    }
    exe::FrontEndManager_Deactivate(self);
    auto* frontEndScreen = g_E1930C.get();
    auto* p = &frontEndScreen->field_5;
    if (frontEndScreen->field_5 != 0) callVirtual(frontEndScreen, 7 /* BaseExit */);
    frontEndScreen->field_4 = 0;
    *p = 0;
    exe::FrontEndScreen_CommitVisibility(frontEndScreen);
    g_E198AC = 0;
    string.construct(pointer<char>(kText_interface_textures_menu_ats));
    exe::TextureAtlas_Unload(g_F8C26C, &string);
    string.destroy();
    auto* child_50 = self->field_50.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_50) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_50, 4)}) == 0) callVirtual(child_50, 0);
        self->field_50.address = 0;
    }
    auto* child_54 = self->field_54.get();
    if (child_54) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_54, 4)}) == 0) callVirtual(child_54, 0);
        self->field_54.address = 0;
    }
    auto* singleton = exe::FileStoreFactory_GetSingleton(0);
    auto* string2 = &self->field_40;
    exe::FileStore_RemoveFile(exe::FileStoreFactory_GetOrCreate(singleton), string2);
    string.construct(pointer<char>(kText_def));
    auto* characters = string.characters.get();
    auto* concat = exe::NativeString_Concat(exe::NativeString_Substring(string2, advance(&string, 16), 0, string2->length - 4), advance(&string, 8), &string);
    exe::FileStore_RemoveFile(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), concat);
    advance(&string, 8)->destroy();
    advance(&string, 16)->destroy();
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, sizedStoragePool, 1);
    }
    auto* singleton3 = exe::FileStoreFactory_GetSingleton(0);
    auto* string3 = &self->field_48;
    exe::FileStore_RemoveFile(exe::FileStoreFactory_GetOrCreate(singleton3), string3);
    string.construct(pointer<char>(kText_def));
    auto* characters2 = string.characters.get();
    auto* concat2 = exe::NativeString_Concat(exe::NativeString_Substring(string3, advance(&string, 8), 0, string3->length - 4), advance(&string, 16), &string);
    exe::FileStore_RemoveFile(exe::FileStoreFactory_GetOrCreate(exe::FileStoreFactory_GetSingleton(0)), concat2);
    advance(&string, 16)->destroy();
    advance(&string, 8)->destroy();
    if (characters2) {
        SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters2, sizedStoragePool2, 1);
    }
    at<float>(&string, 40) = 1.0f;
    at<float>(&string, 44) = 0.0f;
    at<float>(&string, 48) = 0.0f;
    at<float>(&string, 52) = 0.0f;
    at<float>(&string, 56) = 0.0f;
    at<float>(&string, 60) = 1.0f;
    at<float>(&string, 64) = 0.0f;
    at<float>(&string, 68) = 0.0f;
    at<float>(&string, 72) = 0.0f;
    at<float>(&string, 76) = 0.0f;
    at<float>(&string, 80) = 1.0f;
    at<float>(&string, 84) = 0.0f;
    at<float>(&string, 88) = 0.0f;
    at<float>(&string, 92) = 0.0f;
    at<float>(&string, 96) = 0.0f;
    at<float>(&string, 100) = 1.0f;
    callVirtual(g_F8BBD8.get(), 1, {advance(&string, 40), 0, 0, 0});
    at<float>(&string, 40) = 1.0f;
    at<float>(&string, 44) = 0.0f;
    at<float>(&string, 48) = 0.0f;
    at<float>(&string, 52) = 0.0f;
    at<float>(&string, 56) = 0.0f;
    at<float>(&string, 60) = 1.0f;
    at<float>(&string, 64) = 0.0f;
    at<float>(&string, 68) = 0.0f;
    at<float>(&string, 72) = 0.0f;
    at<float>(&string, 76) = 0.0f;
    at<float>(&string, 80) = 1.0f;
    at<float>(&string, 84) = 0.0f;
    at<float>(&string, 88) = 0.0f;
    at<float>(&string, 92) = 0.0f;
    at<float>(&string, 96) = 0.0f;
    at<float>(&string, 100) = 1.0f;
    callVirtual(g_F8BBD8.get(), 1, {advance(&string, 40), 0, 0, 0});
    Object_5* object6 = pointer<Object_5>(at<s32>(&string, 28));
    if (object6) exe::free(object6);
    auto* characters3 = string3->characters.get();
    at<s32>(&string, 28) = 0;
    at<s32>(&string, 32) = 0;
    at<s32>(&string, 36) = 0;
    if (characters3) {
        SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(string3->length + 1);
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(sizedStoragePool3);
        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters3, sizedStoragePool3, 1);
    }
    auto* characters4 = self->field_40.characters.get();
    auto* string4 = &self->field_40;
    if (characters4) {
        SizedStoragePool* sizedStoragePool4 = pointer<SizedStoragePool>(string4->length + 1);
        auto* singleton6 = exe::SizedStoragePool_GetSingleton(sizedStoragePool4);
        exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters4, sizedStoragePool4, 1);
    }
    exe::FrontEndManager_DestroyBase(self);
}

// 687860
bool MenuManager_HasScreen(MenuManager* self, s32 arg1, s32 arg2) {
    if (u8(arg2) != 0 || self->field_20 != arg1) {
        u32 value = 0u;
        for (;;) {
            auto* child_5C = self->field_5C.get();
            if (!child_5C || value >= u32(self->field_60 - s32(addressOf(child_5C)) >> 2)) return false;
            checked::checkIndex<4>(advance(self, 88), value);
            if (at<s32>(self->field_5C.get(), s32(value * 4)) == arg1) break;
            ++value;
        }
    }
    return true;
}

// 689A10
// to polish: 38 places without a name
void OptionsMenu_Destroy(char* self) {
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    string.characters.address = addressOf(self);
    at<s32>(self, 0) = kTable_OptionsMenu;
    at<s32>(&string, 12) = 0;
    at<s32>(&string, 16) = 0;
    at<s32>(&string, 20) = 0;
    string.length = at<s32>(self, 64);
    exe::function_686C20(advance(&string, 8), &string);
    string.length = at<s32>(self, 68);
    exe::function_686C20(advance(&string, 8), &string);
    string.length = at<s32>(self, 72);
    exe::function_686C20(advance(&string, 8), &string);
    Object_14* object = pointer<Object_14>(at<s32>(&string, 12));
    Object_14* object2 = pointer<Object_14>(at<s32>(&string, 16));
    checked::checkIteratorRange(addressOf(object), addressOf(object2));
    Object_14* object3{};
    for (;;) {
        checked::checkIteratorRange(at<u32>(&string, 12), addressOf(object2));
        object3 = object2;
        if (object == object2) break;
        checked::checkIterator(addressOf(object) < addressOf(object3));
        auto* frontEndScreen_0 = object->frontEndScreen_0.get();
        if (frontEndScreen_0->field_5 != 0) callVirtual(frontEndScreen_0, 7 /* BaseExit */);
        frontEndScreen_0->field_4 = 0;
        frontEndScreen_0->field_5 = 0;
        exe::FrontEndScreen_CommitVisibility(frontEndScreen_0);
        object2 = pointer<Object_14>(at<s32>(&string, 16));
        checked::checkIterator(addressOf(object) < addressOf(object2));
        object = advance(object, 4);
    }
    Object_14* object4 = pointer<Object_14>(at<s32>(&string, 12));
    checked::checkIteratorRange(addressOf(object4), addressOf(object3));
    for (;;) {
        checked::checkIteratorRange(at<u32>(&string, 12), addressOf(object3));
        auto* object5 = object3;
        if (object4 == object3) break;
        checked::checkIterator(addressOf(object4) < addressOf(object5));
        auto* frontEndScreen_02 = object4->frontEndScreen_0.get();
        if (frontEndScreen_02) {
            callVirtual(frontEndScreen_02, 3, {1});
            object5 = pointer<Object_14>(at<s32>(&string, 16));
        }
        checked::checkIterator(addressOf(object4) < addressOf(object5));
        object3 = object5;
        object4 = advance(object4, 4);
    }
    Object_14* object6 = pointer<Object_14>(at<s32>(&string, 12));
    g_E198B8 = 0;
    if (object6) exe::free(object6);
    at<s32>(&string, 12) = 0;
    at<s32>(&string, 16) = 0;
    at<s32>(&string, 20) = 0;
    exe::FrontEndManager_DestroyBase(self);
}

// 689C00
void AttractScreen_Deactivate(AttractScreen* self) {
    exe::FrontEndManager_Deactivate(self);
    callVirtual(self->page.get(), 13, {0});
    self->field_3C = 0;
    auto* frontEndScreen = g_E18D48.get();
    auto* p = &frontEndScreen->field_5;
    if (frontEndScreen->field_5 != 0) callVirtual(frontEndScreen, 7 /* BaseExit */);
    frontEndScreen->field_4 = 0;
    *p = 0;
    exe::FrontEndScreen_CommitVisibility(frontEndScreen);
    exe::MoviePlayer_Stop(g_E18D48);
    self->field_44 = 45.0f;
}

// 689CC0
void Game_UpdateBlockingScreen(Game* self, float x1) {
    const bool result = exe::InputDeviceTable_AnyDynamicDeviceButtonDown(g_F8BBF4);
    s32 value = result | exe::InputDeviceTable_AnyJoystickButtonDown(g_F8BBF4);
    if (self->inputConfiguration == 0) {
        const s32 value2 = u8(value) | (self->field_48 == 0);
        auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
        value = u8(value2) | singleton->field_5;
    }
    if (u8(value) == 0) {
        if (x1 > 1.0f) x1 = 1.0f;
        self->field_44 -= x1;
    }
    else {
        self->field_44 = 45.0f;
    }
    if (self->inputConfiguration == 0) {
        if (0.0f > self->field_44) {
            const s32 value_5D4 = g_E188A8->field_5D4;
            if (value_5D4 != 13 && value_5D4 != 16 && value_5D4 != 17) callVirtual(self, 2);
        }
    }
    else if (u8(value) != 0) {
        callVirtual(self, 3);
        auto* object_19 = g_E198C8.get();
        if (object_19) callVirtual(object_19, 2);
    }
}

// 689D90
AttractScreen* AttractScreen_Construct(AttractScreen* self) {
    exe::FrontEndManager_ConstructBase(self);
    self->field_0 = kTable_AttractScreen;
    self->field_44 = 45.0f;
    g_E198BC.address = addressOf(self);
    self->field_48 = 1;
    String string{};
    string.construct(pointer<char>(kText_FE_attract));
    auto* page = exe::GuiManager_LoadPage(exe::GuiManager_GetOrCreate(0), 0, &string, 1, 0);
    auto* characters = string.characters.get();
    self->page.address = addressOf(page);
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    return self;
}

// 68A160
void InGameInterface_UpdateScreen98Spectate(InGameInterface* self, s32 extra) {
    auto* movCam_98 = self->movCam_98.get();
    if (movCam_98->submode388 == 0) {
        exe::MovCam_SpectateUnit(movCam_98, g_E188D8);
        return;
    }
    const s32 ensureTarget = exe::MovCam_EnsureTarget(movCam_98);
    InGameHudRoot* screenConstructed{};
    if (exe::function_78E470(ensureTarget) && callVirtual<bool>(exe::function_78E470(ensureTarget), 23, {2})) {
        auto* result = exe::function_78E470(ensureTarget);
        if (callVirtual<bool>(result, 23, {15})) result = result->squadron.get();
        const bool result2 = exe::Unit_IsSelectableForCurrentPlayer(result, 1);
        screenConstructed = self->screenConstructed.get();
        if (result2) {
            exe::InGameHudRoot_SetSpectatedUnit(screenConstructed, result);
            return;
        }
    }
    else {
        screenConstructed = self->screenConstructed.get();
    }
    exe::InGameHudRoot_ForceSelectUnit(screenConstructed, extra);
}

// 68A1F0
void InGameInterface_UpdateScreen9CSpectate(InGameInterface* self, s32 extra) {
    auto* hudMovieScreen_9C = self->hudMovieScreen_9C.get();
    if (hudMovieScreen_9C->mask == 0) {
        exe::HudMovieScreen_EngageMovieInterface(hudMovieScreen_9C, g_E188D8);
        return;
    }
    const s32 camera = exe::HudMovieScreen_GetCamera(hudMovieScreen_9C);
    if (camera != 0) {
        InGameHudRoot* screenConstructed{};
        if (exe::function_798C40(camera) && callVirtual<bool>(exe::function_798C40(camera), 23, {2})) {
            auto* result = exe::function_798C40(camera);
            if (callVirtual<bool>(result, 23, {15})) result = result->squadron.get();
            const bool result2 = exe::Unit_IsSelectableForCurrentPlayer(result, 1);
            screenConstructed = self->screenConstructed.get();
            if (result2) {
                exe::InGameHudRoot_SetSpectatedUnit(screenConstructed, result);
                return;
            }
        }
        else {
            screenConstructed = self->screenConstructed.get();
        }
        exe::InGameHudRoot_ForceSelectUnit(screenConstructed, extra);
    }
}

// 68A9C0
bool InGameInterface_ApplyPendingLevelChange(InGameInterface* self) {
    auto* object_18 = g_E188A8.get();
    if (object_18) {
        auto* child_1ED4 = object_18->field_1ED4.get();
        if (child_1ED4 && callVirtual<bool>(child_1ED4, 23, {84})) self->field_FD = 0;
    }
    if (self->field_FD == 0) return false;
    if (self->field_4 == self->field_20 && self->field_1C == self->field_38) exe::FrontEndManager_PushInterfaceRequest(self, 52, 0);
    const s32 value_20 = self->field_20;
    if (self->field_4 != value_20 || self->field_1C != self->field_38) {
        callVirtual(self, 4 /* ApplyPendingInterface */, {value_20, self->field_38});
    }
    self->field_FD = 0;
    return true;
}

// 68AAD0
void InGameInterface_PushControlledUnitRequest(InGameInterface* self) {
    if (callVirtual<bool>(g_E188D8.get(), 23, {9}) || callVirtual<bool>(g_E188D8.get(), 23, {69})) {
        exe::FrontEndManager_PushInterfaceRequest(self, 50, g_E188D8);
        return;
    }
    if (callVirtual<bool>(g_E188D8.get(), 23, {70})) exe::FrontEndManager_PushInterfaceRequest(self, 49, g_E188D8);
}

// ---- functions whose arguments come in registers
void enter_68A160(Cpu& c) { enterPrivate(c, 0, [&] { return InGameInterface_UpdateScreen98Spectate(incoming<InGameInterface*>(c.ecx), incoming<s32>(c.edi)); }); }
void enter_68A1F0(Cpu& c) { enterPrivate(c, 0, [&] { return InGameInterface_UpdateScreen9CSpectate(incoming<InGameInterface*>(c.ecx), incoming<s32>(c.edi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_686900), "auto_menu", "function_686900", GAME_STDCALL(function_686900)},
    {EXE_ROW(fn::menu::MainMenu_Destroy), "auto_menu", "MainMenu_Destroy", GAME_MEMBER(MainMenu_Destroy)},
    {EXE_ROW(fn::hud::BSP_MenuManager_HasScreen), "auto_menu", "MenuManager_HasScreen", GAME_MEMBER(MenuManager_HasScreen)},
    {EXE_ROW(fn::menu::OptionsMenu_Destroy), "auto_menu", "OptionsMenu_Destroy", GAME_MEMBER(OptionsMenu_Destroy)},
    {EXE_ROW(fn::menu::AttractScreen_Deactivate), "auto_menu", "AttractScreen_Deactivate", GAME_MEMBER(AttractScreen_Deactivate)},
    {EXE_ROW(fn::menu::Game_UpdateBlockingScreen), "auto_menu", "Game_UpdateBlockingScreen", GAME_MEMBER(Game_UpdateBlockingScreen)},
    {EXE_ROW(fn::other::BSP_AttractScreen_Construct), "auto_menu", "AttractScreen_Construct", GAME_MEMBER(AttractScreen_Construct)},
    {s32(game::exe::fn::other::BSP_InGameInterface_UpdateScreen98Spectate), "auto_menu", "InGameInterface_UpdateScreen98Spectate", enter_68A160},
    {s32(game::exe::fn::other::BSP_InGameInterface_UpdateScreen9CSpectate), "auto_menu", "InGameInterface_UpdateScreen9CSpectate", enter_68A1F0},
    {EXE_ROW(fn::other::BSP_InGameInterface_ApplyPendingLevelChange), "auto_menu", "InGameInterface_ApplyPendingLevelChange", GAME_MEMBER(InGameInterface_ApplyPendingLevelChange)},
    {EXE_ROW(fn::other::BSP_InGameInterface_PushControlledUnitRequest), "auto_menu", "InGameInterface_PushControlledUnitRequest", GAME_MEMBER(InGameInterface_PushControlledUnitRequest)},
};
extern "C" const x32::Fn k3a_00687860 = GAME_MEMBER(MenuManager_HasScreen); extern "C" void k3_00687860(x32::Cpu& c) { k3a_00687860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00689D90 = GAME_MEMBER(AttractScreen_Construct); extern "C" void k3_00689D90(x32::Cpu& c) { k3a_00689D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0068A9C0 = GAME_MEMBER(InGameInterface_ApplyPendingLevelChange); extern "C" void k3_0068A9C0(x32::Cpu& c) { k3a_0068A9C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0068AAD0 = GAME_MEMBER(InGameInterface_PushControlledUnitRequest); extern "C" void k3_0068AAD0(x32::Cpu& c) { k3a_0068AAD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
