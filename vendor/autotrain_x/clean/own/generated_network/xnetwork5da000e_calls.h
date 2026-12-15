// xnetwork5da000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xnetwork5da000e_types.h"

namespace game::xnetwork5da000e {
constexpr u32 kFunction_PromptResult_CloseGame = 0x5D9FE0;
constexpr u32 kFunction_PromptResult_LeaveLobby = 0x5D98C0;
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_FE_multi_lobby_clientleaveconfirm = 0xCF21D0;   // "FE.multi_lobby_clientleaveconfirm"
constexpr u32 kText_FE_multi_lobby_serverleaveconfirm = 0xCF21F4;   // "FE.multi_lobby_serverleaveconfirm"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_E19594 = global<s32>(0xE19594);
inline String& g_E195C4 = global<String>(0xE195C4);
inline Ref<Object_12>& g_E198AC = global<Ref<Object_12>>(0xE198AC);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
namespace exe {
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 STL_inst(Word self, Word a1) { return call<s32>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return call<s32>(0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return call<s32>(0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return call<s32>(0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return call<s32>(0x425F40, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return call<s32>(0x4BCA50, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return call<s32>(0x4C6890, self, {a1}); }
inline s32 Game_SetCommandLineText(Word self, Word a1) { return call<s32>(0x4C8950, self, {a1}); }
inline s32 Game_AssignConsoleString2198(Word self, Word a1) { return call<s32>(0x4C89A0, self, {a1}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline Object_25* RenderAliasList_EraseNode(Word self, Word a1, Word a2, Word a3) { return call<Object_25*>(0x4D0990, self, {a1, a2, a3}); }
inline s32 Game_ClearPendingMissionName(Word self, Word ebx_) { return callWith<s32>(0x4D2A80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 StringVector_Assign(Word self, Word a1) { return call<s32>(0x506C80, self, {a1}); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return call<s32>(0x530C20, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return call<s32>(0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
inline s32 LoadingScreen_SetMissionText(Word self) { return call<s32>(0x57D060, self); }
inline s32 function_5D5160(Word self) { return call<s32>(0x5D5160, self); }
inline Object_4* MultiGameLobbyScreen_SetEditable(Word self, Word a1) { return call<Object_4*>(0x5D5870, self, {a1}); }
inline s32 MultiGameLobby_ApplySettings() { return call<s32>(0x5D62B0, 0); }
inline Object_4* MultiGameLobby_SetFocus(Word self, Word a1) { return call<Object_4*>(0x5D67E0, self, {a1}); }
inline s32 MultiGameLobby_LeaveToMenu(Word self) { return call<s32>(0x5D8410, self); }
inline MissionStats* function_5D8650() { return call<MissionStats*>(0x5D8650, 0); }
inline u64 MultiGameLobby_SelectedMapNumberMask(Word a1) { call(0x5D9C50, 0, {a1}); return bothWords(); }
inline Object_4* MultiGameLobby_ApplyLocalMap() { return call<Object_4*>(0x5D9F90, 0); }
inline s32 MultiGameLobby_ConfirmLeave(Word self, Word ebx_) { return callWith<s32>(0x5DA210, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_30* function_5DADB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return call<Object_30*>(0x5DADB0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 MissionStats_ResetForMission(Word self) { return call<s32>(0x626930, self); }
inline Object_4* MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return call<Object_4*>(0x688AD0, self, {a1}); }
}
}
