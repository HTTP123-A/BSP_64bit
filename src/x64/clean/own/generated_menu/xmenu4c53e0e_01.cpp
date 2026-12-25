// xmenu4c53e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu4c53e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu4c53e0e {
namespace {
// 4C8950
void Game_SetCommandLineText(Game* self, s32 arg1) {
    auto* string = &self->field_600;
    void* p{};
    if (arg1 == 0) {
        p = nullptr;
    }
    else {
        p = pointer<void>(s32(std::strlen(as<char>(pointer<void>(arg1)))));
    }
    exe::NativeString_Resize(string, p, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(arg1), u32(string->length));
}

// 4C9680
void FrontEndFrame_SelectDefault() {
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    exe::FrontEndFrame_Select(-1, -1, -1, &string);
    string.destroy();
}

// 4C9A00
Screenshot* Screenshot_NextFramePath(Screenshot* self) {
    s32 global_E1899C = g_E1899C;
    if (global_E1899C == 0) global_E1899C = game::exe::var::data::data_E18B1C;
    u32 local[128]{};
    exe::FormatString512(local, kText_s_04d_scr_04d_png, global_E1899C, g_E08210, g_E188B8);
    ++g_E188B8;
    exe::NativeString_Assign(self, local);
    return self;
}

// 4C9CA0
// to polish: 8 places without a name
void Game_ApplyInGameInterface(Game* self, s32 arg1) {
    auto* menuPromptScreen = g_E198C4.get();
    if (u8(arg1) == 0) {
        auto* child_D4 = menuPromptScreen->field_D4.get();
        if (child_D4->field_5 != 0) callVirtual(child_D4, 7 /* BaseExit */);
        child_D4->field_4 = 0;
        child_D4->field_5 = 0;
        exe::FrontEndScreen_CommitVisibility(child_D4);
        auto* menuPromptScreen2 = g_E198C4.get();
        auto* child_D42 = menuPromptScreen2->field_D4.get();
        auto* p = &menuPromptScreen2->field_D4;
        if (child_D42) {
            callVirtual(child_D42, 3, {1});
            (*p).address = 0;
        }
        String string{};
        exe::NativeString_Assign(&string, kText_interface_textures_allbutingame_ats);
        exe::TextureAtlas_Unload(g_F8C26C, &string);
        string.destroy();
        exe::FrontEndFrame_SelectLayoutSet(exe::FrontEndFrame_GetOrCreate(0), 3, 1);
        auto* game2 = g_E188A8.get();
        const bool result = exe::function_7F8D60(advance(game2, 1616), advance(game2, 8600));
        g_E188A8->field_1EE0 = !result;
        if (self->sessionMode != 0 && self->paused == 0) {
            exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), 30, 0);
            Object_10* object = pointer<Object_10>(at<s32>(self, self->localPlayer * 4 + 6348));
            object->recon_30.address = addressOf(exe::Recon_EnsureSlot(object->recon_28));
            Recon* recon = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(self, self->localPlayer * 4 + 6348)), 48));
            exe::Recon_RebuildSlotLists(recon);
            self->controlsUnit = 0;
            exe::Game_BuildLocalPlayerUnitLists(self);
            exe::InGameHudRoot_ForceSelectUnit(g_E198C4->stringVectors, object);
        }
    }
    else {
        if (!menuPromptScreen->field_D4) {
            auto* allocate2 = as<HudSceneInitScreen>(allocate(52u));
            FrontEndScreen* construct{};
            if (!allocate2) {
                construct = nullptr;
            }
            else {
                construct = exe::HudSceneInitScreen_Construct(allocate2);
            }
            g_E198C4->field_D4.address = addressOf(construct);
            callVirtual(construct, 4 /* Register */);
        }
        auto* menuPromptScreen3 = g_E198C4.get();
        menuPromptScreen3->field_D4->field_4 = 1;
        if (self->sessionMode != 0 && self->paused == 0) {
            auto* singleton = exe::MenuPromptScreen_GetSingleton(menuPromptScreen3);
            exe::function_530630(singleton, 0);
            exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(singleton), 30, 5);
        }
    }
}

// 4CAC30
void Game_PumpFrontEndFrame(s32 extra) {
    exe::FrontEndScreens_Pump(0);
    exe::GuiManager_Update(exe::GuiManager_GetOrCreate(0), 0, 0);
    auto* p = &g_E188A8->field_34;
    if (*p == 0 && exe::RenderCommandQueue_GetRetentionControl(exe::RenderCommandQueue_GetSingleton(0)) == 0) {
        callVirtual(g_F8D394.get(), 3);
        *p = 1;
    }
    exe::Game_Render(g_E188A8, extra);
    exe::Game_FinishRenderFrame(g_E188A8);
}

// 4CC460
void FrontEndManager_PushInterfaceRequest(FrontEndManager* self, s32 arg1, s32 arg2) {
    if (g_E19894 != 0 && exe::FrontEndManager_RejectInterfaceRequest(arg1)) return;
    InterfaceRequest interfaceRequest{};
    exe::InterfaceRequest_Construct(&interfaceRequest, arg2);
    interfaceRequest.field_0 = kTable_FrontEndManager;
    auto* observer_14 = interfaceRequest.observer_14.get();
    self->requestedInterface = arg1;
    auto* observer_142 = self->secondObserver.observer_14.get();
    auto* object = &self->secondObserver;
    if (observer_142 != observer_14) {
        if (observer_142) exe::Observer_UnregisterPair(observer_142, object);
        object->observer_14.address = addressOf(observer_14);
        if (observer_14) exe::Observer_RegisterPair(observer_14, object);
    }
    exe::TargetObserver_Destruct(&interfaceRequest);
}

// 4CCE50
void Game_BeginEngineMovie(Game* self) {
    auto* allocate2 = as<EngineMovie>(allocate(116u));
    String string{};
    string.length = addressOf(allocate2);
    EngineMovie* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::EngineMovie_Construct(allocate2);
    }
    self->engineMovie_38.address = addressOf(construct);
    String* string4 = pointer<String>(self->mission + 2316);
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*string4);
    string.construct(pointer<char>(game::exe::var::strings::dot));
    auto* characters = string.characters.get();
    String string3{};
    auto* substring = exe::NativeString_Substring(&string2, &string3, 0, exe::NativeString_ReverseFindHeader(&string2, &string, 0x7fffffff));
    string2.assign(*substring);
    string3.destroy();
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 4, 1);
    auto* characters2 = string.characters.get();
    EngineMovie* length2 = pointer<EngineMovie>(string.length);
    if (characters2) std::memcpy(characters2, pointer<void>(kText_ema), addressOf(&length2->field_1));
    if (length2) {
        EngineMovie* length3 = pointer<EngineMovie>(string2.length);
        exe::NativeString_Resize(&string2, advance(length3, s32(addressOf(length2))), 1);
        std::memcpy(string2.characters.get() + s32(addressOf(length3)), characters2, addressOf(length2));
    }
    if (characters2) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, &length2->field_1, 1);
    }
    exe::EngineMovie_ParseFile(self->engineMovie_38, &string2);
    auto* engineMovie_38 = self->engineMovie_38.get();
    if (engineMovie_38->field_60 == 5) {
        exe::Scene_BuildQuadTreesForType(self->effects);
        auto* object_23 = g_E188B4.get();
        while (object_23) {
            callVirtual(object_23, 0);
            object_23 = object_23->field_8.get();
        }
        auto* engineMovie_382 = self->engineMovie_38.get();
        if (engineMovie_382) {
            exe::CutscenePlayer_Destruct(engineMovie_382);
            exe::free(engineMovie_382);
            self->engineMovie_38.address = 0;
        }
    }
    else {
        exe::EngineMovie_Start(engineMovie_38);
        exe::FrontEndManager_PushInterfaceRequest(g_E198C4, 45, 0);
    }
    string2.destroy();
}

// ---- functions whose arguments come in registers
void enter_4CAC30(Cpu& c) { enterPrivate(c, 0, [&] { return Game_PumpFrontEndFrame(incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_Game_SetCommandLineText), "auto_menu", "Game_SetCommandLineText", GAME_MEMBER(Game_SetCommandLineText)},
    {EXE_ROW(fn::pause::leave), "auto_menu", "FrontEndFrame_SelectDefault", GAME_STDCALL(FrontEndFrame_SelectDefault)},
    {EXE_ROW(fn::app::BSP_Screenshot_NextFramePath), "auto_menu", "Screenshot_NextFramePath", GAME_MEMBER(Screenshot_NextFramePath)},
    {EXE_ROW(fn::mission::showMissionHud), "auto_menu", "Game_ApplyInGameInterface", GAME_MEMBER(Game_ApplyInGameInterface)},
    {s32(game::exe::fn::app::BSP_Game_PumpFrontEndFrame), "auto_menu", "Game_PumpFrontEndFrame", enter_4CAC30},
    {EXE_ROW(fn::screen::open), "auto_menu", "FrontEndManager_PushInterfaceRequest", GAME_MEMBER(FrontEndManager_PushInterfaceRequest)},
    {EXE_ROW(fn::menu::Game_BeginEngineMovie), "auto_menu", "Game_BeginEngineMovie", GAME_MEMBER(Game_BeginEngineMovie)},
};
extern "C" const x32::Fn k3a_004C9680 = GAME_STDCALL(FrontEndFrame_SelectDefault); extern "C" void k3_004C9680(x32::Cpu& c) { k3a_004C9680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C8950 = GAME_MEMBER(Game_SetCommandLineText); extern "C" void k3_004C8950(x32::Cpu& c) { k3a_004C8950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C9CA0 = GAME_MEMBER(Game_ApplyInGameInterface); extern "C" void k3_004C9CA0(x32::Cpu& c) { k3a_004C9CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CC460 = GAME_MEMBER(FrontEndManager_PushInterfaceRequest); extern "C" void k3_004CC460(x32::Cpu& c) { k3a_004CC460(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004CAC30 = &::game::xmenu4c53e0e::enter_4CAC30; extern "C" void k3_004CAC30(x32::Cpu& c) { k3a_004CAC30(c); }   // K3 direct target (batch 6: adapter of this module)
