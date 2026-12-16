// xmenu4c53e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4c53e0e_types.h"

namespace game::xmenu4c53e0e {
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kText_ema = 0xCE7838;   // ".ema"
constexpr u32 kText_interface_textures_allbutingame_ats = 0xCE765C;   // "interface/textures/allbutingame.ats"
constexpr u32 kText_s_04d_scr_04d_png = 0xCE7648;   // "%s%04d\scr%04d.png"
inline s32& g_E08210 = global<s32>(0xE08210);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_23>& g_E188B4 = global<Ref<Object_23>>(0xE188B4);
inline s32& g_E188B8 = global<s32>(0xE188B8);
inline s32& g_E1899C = global<s32>(0xE1899C);
inline u8& g_E19894 = global<u8>(0xE19894);
inline Ref<MenuPromptScreen>& g_E198C4 = global<Ref<MenuPromptScreen>>(0xE198C4);
inline Ref<TextureAtlas>& g_F8C26C = global<Ref<TextureAtlas>>(0xF8C26C);
inline Ref<Object_27>& g_F8D394 = global<Ref<Object_27>>(0xF8D394);
namespace exe {
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return call<s32>(0xA933F0, self, {a1, a2}); }
inline s32 GuiManager_Update(Word self, Word a1, Word a2) { return call<s32>(0xAA4F80, self, {a1, a2}); }
inline s32 TextureAtlas_Unload(Word self, Word a1) { return call<s32>(0xAEFA30, self, {a1}); }
inline s32 RenderCommandQueue_GetRetentionControl(Word self) { return call<s32>(0xB1BF90, self); }
inline s32 Scene_BuildQuadTreesForType(Word self) { return call<s32>(0xB72030, self); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline InputManager* MenuPromptScreen_GetSingleton(Word self) { return call<InputManager*>(0x425D10, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline s32 CutscenePlayer_Destruct(Word self) { return callVia<s32>(k3_0045D930, 0x45D930, self); }
inline s32 EngineMovie_Start(Word self) { return call<s32>(0x45DB40, self); }
inline s32 EngineMovie_ParseFile(Word self, Word a1) { return call<s32>(0x4602C0, self, {a1}); }
inline EngineMovie* EngineMovie_Construct(Word self) { return call<EngineMovie*>(0x460B80, self); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, 0x467CF0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
template <class... A> s32 FormatString512(A... a) { return call<s32>(0x4B7F70, 0, {Word(a)...}); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 InterfaceRequest_Construct(Word self, Word a1) { return call<s32>(0x4BEF00, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return call<RenderCommandQueue*>(0x4C11F0, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline FrontEndFrame* FrontEndFrame_GetOrCreate(Word self) { return callVia<FrontEndFrame*>(k3_004C1AC0, 0x4C1AC0, self); }
inline s32 Game_BuildLocalPlayerUnitLists(Word self) { return call<s32>(0x4C3CB0, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, 0x4C53E0, self, {a1, a2}); }
inline s32 HintDefinition_Destruct(Word self) { return call<s32>(0x4C8F00, self); }
inline s32 Game_FinishRenderFrame(Word self) { return call<s32>(0x4CA1F0, self); }
inline s32 Game_Render(Word self, Word ebx_) { return callWith<s32>(0x4CA440, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline EndOfMissionMovie* EndOfMissionMovie_Construct(Word self, Word a1) { return callVia<EndOfMissionMovie*>(k3_004CC3F0, 0x4CC3F0, self, {a1}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 FrontEndScreens_Pump(Word a1) { return call<s32>(0x4F8830, 0, {a1}); }
inline s32 FrontEndFrame_SelectLayoutSet(Word self, Word a1, Word a2) { return call<s32>(0x518250, self, {a1, a2}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 function_530630(Word self, Word a1) { return callVia<s32>(k3_00530630, 0x530630, self, {a1}); }
inline FrontEndScreen* HudSceneInitScreen_Construct(Word self) { return call<FrontEndScreen*>(0x636D90, self); }
inline s32 InGameHudRoot_ForceSelectUnit(Word self, Word edi_) { return callWith<s32>(0x6485A0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline bool FrontEndManager_RejectInterfaceRequest(Word a1) { return call<bool>(0x683E90, 0, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline bool function_7F8D60(Word self, Word a1) { return callVia<bool>(k3_007F8D60, 0x7F8D60, self, {a1}); }
inline Recon* Recon_EnsureSlot(Word self) { return call<Recon*>(0x8053C0, self); }
inline s32 Recon_RebuildSlotLists(Word self) { return call<s32>(0x8073C0, self); }
}
}
