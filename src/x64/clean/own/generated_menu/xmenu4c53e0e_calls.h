// xmenu4c53e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4c53e0e_types.h"

namespace game::xmenu4c53e0e {
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
constexpr u32 kText_ema = game::exe::var::text::ema;   // ".ema"
constexpr u32 kText_interface_textures_allbutingame_ats = game::exe::var::text::interface_textures_allbutingame_ats;   // "interface/textures/allbutingame.ats"
constexpr u32 kText_s_04d_scr_04d_png = game::exe::var::text::s_04d_scr_04d_png;   // "%s%04d\scr%04d.png"
inline s32& g_E08210 = global<s32>(game::exe::var::data::data_E08210);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_23>& g_E188B4 = global<Ref<Object_23>>(game::exe::var::scene::newestPool);
inline s32& g_E188B8 = global<s32>(game::exe::var::data::data_E188B8);
inline s32& g_E1899C = global<s32>(game::exe::var::data::data_E1899C);
inline u8& g_E19894 = global<u8>(game::exe::var::data::locked);
inline Ref<MenuPromptScreen>& g_E198C4 = global<Ref<MenuPromptScreen>>(game::exe::var::view);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(game::exe::var::effects::atlas);
inline Ref<Object_27>& g_F8D394 = global<Ref<Object_27>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A933F0, game::exe::fn::input::setContext, self, {a1, a2}); }
inline s32 GuiManager_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA4F80, game::exe::fn::hud::BSP_GuiManager_Update, self, {a1, a2}); }
inline s32 TextureAtlas_Unload(Word self, Word a1) { return callVia<s32>(k3_00AEFA30, game::exe::fn::scene::unloadAtlas, self, {a1}); }
inline s32 RenderCommandQueue_GetRetentionControl(Word self) { return callVia<s32>(k3_00B1BF90, game::exe::fn::render::BSP_RenderCommandQueue_GetRetentionControl, self); }
inline s32 Scene_BuildQuadTreesForType(Word self) { return callVia<s32>(k3_00B72030, game::exe::fn::other::BSP_Scene_BuildQuadTreesForType, self); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline InputManager* MenuPromptScreen_GetSingleton(Word self) { return callVia<InputManager*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline s32 CutscenePlayer_Destruct(Word self) { return callVia<s32>(k3_0045D930, game::exe::fn::other::BSP_CutscenePlayer_Destruct, self); }
inline s32 EngineMovie_Start(Word self) { return callVia<s32>(k3_0045DB40, game::exe::fn::planes::BSP_EngineMovie_Start, self); }
inline s32 EngineMovie_ParseFile(Word self, Word a1) { return callVia<s32>(k3_004602C0, game::exe::fn::planes::BSP_EngineMovie_ParseFile, self, {a1}); }
inline EngineMovie* EngineMovie_Construct(Word self) { return callVia<EngineMovie*>(k3_00460B80, game::exe::fn::planes::BSP_EngineMovie_Construct, self); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
template <class... A> s32 FormatString512(A... a) { return callVia<s32>(k3_004B7F70, game::exe::fn::other::BSP_FormatString512, 0, {Word(a)...}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 InterfaceRequest_Construct(Word self, Word a1) { return callVia<s32>(k3_004BEF00, game::exe::fn::other::BSP_InterfaceRequest_Construct, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline FrontEndFrame* FrontEndFrame_GetOrCreate(Word self) { return callVia<FrontEndFrame*>(k3_004C1AC0, game::exe::fn::menu::frameOwner, self); }
inline s32 Game_BuildLocalPlayerUnitLists(Word self) { return callVia<s32>(k3_004C3CB0, game::exe::fn::mission::listLocalUnits, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
inline s32 HintDefinition_Destruct(Word self) { return callVia<s32>(k3_004C8F00, game::exe::fn::app::BSP_HintDefinition_Destruct_004c8f00, self); }
inline s32 Game_FinishRenderFrame(Word self) { return callVia<s32>(k3_004CA1F0, game::exe::fn::render::BSP_Game_FinishRenderFrame, self); }
inline s32 Game_Render(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::render::BSP_Game_Render, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline EndOfMissionMovie* EndOfMissionMovie_Construct(Word self, Word a1) { return callVia<EndOfMissionMovie*>(k3_004CC3F0, game::exe::fn::script::BSP_EndOfMissionMovie_Construct, self, {a1}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 FrontEndScreens_Pump(Word a1) { return callVia<s32>(k3_004F8830, game::exe::fn::other::BSP_FrontEndScreens_Pump, 0, {a1}); }
inline s32 FrontEndFrame_SelectLayoutSet(Word self, Word a1, Word a2) { return callVia<s32>(k3_00518250, game::exe::fn::app::BSP_FrontEndFrame_SelectLayoutSet, self, {a1, a2}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 function_530630(Word self, Word a1) { return callVia<s32>(k3_00530630, game::exe::fn::menu::fn_530630, self, {a1}); }
inline FrontEndScreen* HudSceneInitScreen_Construct(Word self) { return callVia<FrontEndScreen*>(k3_00636D90, game::exe::fn::hud::BSP_HudSceneInitScreen_Construct, self); }
inline s32 InGameHudRoot_ForceSelectUnit(Word self, Word edi_) { return callWith<s32>(game::exe::fn::inGameHudRoot::forceSelectUnit, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline bool FrontEndManager_RejectInterfaceRequest(Word a1) { return callVia<bool>(k3_00683E90, game::exe::fn::other::BSP_FrontEndManager_RejectInterfaceRequest, 0, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline bool function_7F8D60(Word self, Word a1) { return callVia<bool>(k3_007F8D60, game::exe::fn::script::hasCheckpointCall, self, {a1}); }
inline Recon* Recon_EnsureSlot(Word self) { return callVia<Recon*>(k3_008053C0, game::exe::fn::entity::knowledgeOf, self); }
inline s32 Recon_RebuildSlotLists(Word self) { return callVia<s32>(k3_008073C0, game::exe::fn::planes::rebuildSightings, self); }
}
}
