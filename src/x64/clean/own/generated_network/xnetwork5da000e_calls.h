// xnetwork5da000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5da000e_types.h"

namespace game::xnetwork5da000e {
constexpr u32 kFunction_PromptResult_CloseGame = game::exe::fn::other::BSP_PromptResult_CloseGame;
constexpr u32 kFunction_PromptResult_LeaveLobby = game::exe::fn::network::BSP_PromptResult_LeaveLobby;
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_multi_lobby_clientleaveconfirm = game::exe::var::text::FE_multi_lobby_clientleaveconfirm;   // "FE.multi_lobby_clientleaveconfirm"
constexpr u32 kText_FE_multi_lobby_serverleaveconfirm = game::exe::var::text::FE_multi_lobby_serverleaveconfirm;   // "FE.multi_lobby_serverleaveconfirm"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_E19594 = global<s32>(game::exe::var::data::data_E19594);
inline String& g_E195C4 = global<String>(game::exe::var::data::data_E195C4);
inline Ref<Object_12>& g_E198AC = global<Ref<Object_12>>(game::exe::var::menus::main);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 STL_inst(Word self, Word a1) { return callVia<s32>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, game::exe::fn::other::BSP_Game_SelectSceneRecord, self, {a1}); }
inline s32 Game_SetCommandLineText(Word self, Word a1) { return callVia<s32>(k3_004C8950, game::exe::fn::hud::BSP_Game_SetCommandLineText, self, {a1}); }
inline s32 Game_AssignConsoleString2198(Word self, Word a1) { return callVia<s32>(k3_004C89A0, game::exe::fn::other::BSP_Game_AssignConsoleString2198, self, {a1}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline Object_25* RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return callVia<Object_25*>(k3_004D0990, game::exe::fn::render::BSP_RenderAliasList_EraseNode, self, {a1, a2, a3}); }
inline s32 Game_ClearPendingMissionName(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_Game_ClearPendingMissionName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, game::exe::fn::other::BSP_StringVector_Assign, self, {a1}); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return callVia<s32>(k3_00530C20, game::exe::fn::frontEndPrompt::focusLastNavigation, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32 LoadingScreen_SetMissionText(Word self) { return callVia<s32>(k3_0057D060, game::exe::fn::script::BSP_LoadingScreen_SetMissionText, self); }
inline s32 function_5D5160(Word self) { return callVia<s32>(k3_005D5160, game::exe::fn::network::fn_5D5160, self); }
inline Object_4* MultiGameLobbyScreen_SetEditable(Word self, Word a1) { return callVia<Object_4*>(k3_005D5870, game::exe::fn::network::BSP_MultiGameLobbyScreen_SetEditable, self, {a1}); }
inline s32 MultiGameLobby_ApplySettings() { return callVia<s32>(k3_005D62B0, game::exe::fn::network::BSP_MultiGameLobby_ApplySettings, 0); }
inline Object_4* MultiGameLobby_SetFocus(Word self, Word a1) { return callVia<Object_4*>(k3_005D67E0, game::exe::fn::network::BSP_MultiGameLobby_SetFocus, self, {a1}); }
inline s32 MultiGameLobby_LeaveToMenu(Word self) { return callVia<s32>(k3_005D8410, game::exe::fn::hud::BSP_MultiGameLobby_LeaveToMenu, self); }
inline MissionStats* function_5D8650() { return callVia<MissionStats*>(k3_005D8650, game::exe::fn::network::fn_5D8650, 0); }
inline u64 MultiGameLobby_SelectedMapNumberMask(Word a1) { callVia<u32>(k3_005D9C50, game::exe::fn::network::BSP_MultiGameLobby_SelectedMapNumberMask, 0, {a1}); return bothWords(); }
inline Object_4* MultiGameLobby_ApplyLocalMap() { return callVia<Object_4*>(k3_005D9F90, game::exe::fn::network::BSP_MultiGameLobby_ApplyLocalMap, 0); }
inline s32 MultiGameLobby_ConfirmLeave(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_ConfirmLeave, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_30* function_5DADB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<Object_30*>(k3_005DADB0, game::exe::fn::network::fn_5DADB0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 MissionStats_ResetForMission(Word self) { return callVia<s32>(k3_00626930, game::exe::fn::script::BSP_MissionStats_ResetForMission, self); }
inline Object_4* MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<Object_4*>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
}
}
