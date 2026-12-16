// xmenu5cd1a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5cd1a0e_types.h"

namespace game::xmenu5cd1a0e {
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_HudMovieCameraDebugScreen = 0xCF1968;   // table of functions
constexpr u32 kTable_HudMovieCameraDebugScreen_ = 0xCF1950;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<UnitInstance>& g_E188D8 = global<Ref<UnitInstance>>(0xE188D8);
inline u8& g_E19894 = global<u8>(0xE19894);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(0xE198C4);
inline Ref<Object_32>& g_F8A2FC = global<Ref<Object_32>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, 0xA3EAD0, self); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return call<s32>(0xA933F0, self, {a1, a2}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 RenderService_SetValue224(Word self, Word a1) { return call<s32>(0xB0D0B0, self, {a1}); }
inline s32 RandomThreads_Seed(Word self, Word edx_) { return callRegistersVia<s32>(k3_00BD2FD0, 0xBD2FD0, self, edx_); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_13* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_13*>(k3_00411700, 0x411700, self, {a1}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 CutscenePlayer_Destruct(Word self) { return callVia<s32>(k3_0045D930, 0x45D930, self); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, 0x4C53E0, self, {a1, a2}); }
inline s32 WideString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004C8DD0, 0x4C8DD0, self, {a1}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 GuiScreens_ParkWidgets(Word a1, Word a2) { return call<s32>(0x4D6480, 0, {a1, a2}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 function_5CB4D0(Word self, Word a1) { return call<s32>(0x5CB4D0, self, {a1}); }
inline Object_13* function_5CB520(Word self) { return call<Object_13*>(0x5CB520, self); }
inline Object_13* function_5CB540(Word self) { return call<Object_13*>(0x5CB540, self); }
inline s32 function_5CB560(Word self, Word a1) { return call<s32>(0x5CB560, self, {a1}); }
inline s32 function_5CB690(Word self) { return call<s32>(0x5CB690, self); }
inline s32 HudMovieScreen_EnsureCamera(Word self) { return call<s32>(0x5CC170, self); }
inline Object_25* function_5CC2E0() { return call<Object_25*>(0x5CC2E0, 0); }
inline Object_24* function_5CC330() { return call<Object_24*>(0x5CC330, 0); }
inline s32 HudMovieScreen_EngageMovieInterface(Word self, Word a1) { return callVia<s32>(k3_005CD1A0, 0x5CD1A0, self, {a1}); }
inline s32 function_5CD710(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5CD710, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5CE2C0(Word self, Word a1) { return callVia<s32>(k3_005CE2C0, 0x5CE2C0, self, {a1}); }
inline s32 function_5CE340(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5CE340, self, {a1, a2, a3, a4, a5}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return call<s32>(0x6881F0, self); }
inline s32 MultiMenu_PopRequestInterfaceUpTo(Word self, Word a1) { return callVia<s32>(k3_00688B20, 0x688B20, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
}
}
