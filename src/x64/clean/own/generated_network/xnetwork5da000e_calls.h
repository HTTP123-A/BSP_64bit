#pragma once
#include "../generated_shared_layouts/xlayout5da000e_calls.h"

namespace game::xlayout5da000e::exe {
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 STL_inst(Word self, Word a1) { return callVia<s32>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 Game_AssignConsoleString2198(Word self, Word a1) { return callVia<s32>(k3_004C89A0, game::exe::fn::other::BSP_Game_AssignConsoleString2198, self, {a1}); }
inline s32 Game_ClearPendingMissionName(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_Game_ClearPendingMissionName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, game::exe::fn::other::BSP_StringVector_Assign, self, {a1}); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return callVia<s32>(k3_00530C20, game::exe::fn::frontEndPrompt::focusLastNavigation, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32 LoadingScreen_SetMissionText(Word self) { return callVia<s32>(k3_0057D060, game::exe::fn::script::BSP_LoadingScreen_SetMissionText, self); }
inline Object_4* MultiGameLobbyScreen_SetEditable(Word self, Word a1) { return callVia<Object_4*>(k3_005D5870, game::exe::fn::network::BSP_MultiGameLobbyScreen_SetEditable, self, {a1}); }
inline Object_4* MultiGameLobby_SetFocus(Word self, Word a1) { return callVia<Object_4*>(k3_005D67E0, game::exe::fn::network::BSP_MultiGameLobby_SetFocus, self, {a1}); }
inline s32 MultiGameLobby_LeaveToMenu(Word self) { return callVia<s32>(k3_005D8410, game::exe::fn::hud::BSP_MultiGameLobby_LeaveToMenu, self); }
inline MissionStats* function_5D8650() { return callVia<MissionStats*>(k3_005D8650, game::exe::fn::network::fn_5D8650, 0); }
inline Object_4* MultiGameLobby_ApplyLocalMap() { return callVia<Object_4*>(k3_005D9F90, game::exe::fn::network::BSP_MultiGameLobby_ApplyLocalMap, 0); }
inline s32 MissionStats_ResetForMission(Word self) { return callVia<s32>(k3_00626930, game::exe::fn::script::BSP_MissionStats_ResetForMission, self); }
inline Object_4* MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<Object_4*>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
}
