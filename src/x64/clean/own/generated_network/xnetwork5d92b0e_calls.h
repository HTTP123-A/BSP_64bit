// xnetwork5d92b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5d92b0e_types.h"

namespace game::xnetwork5d92b0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_Players_Listbox = 0xCF21C0;   // "Players_Listbox"
inline u8& g_E08700 = global<u8>(0xE08700);
inline s32& g_E08958 = global<s32>(0xE08958);
inline Ref<GuiListbox>& g_E188A8 = global<Ref<GuiListbox>>(0xE188A8);
inline float& g_E19598 = global<float>(0xE19598);
inline float* const table_E1959C = &global<float>(0xE1959C);
inline String& g_E195BC = global<String>(0xE195BC);
inline String& g_E195C4 = global<String>(0xE195C4);
inline Ref<Object_22>& g_E19698 = global<Ref<Object_22>>(0xE19698);
inline Ref<Object_19>& g_E198AC = global<Ref<Object_19>>(0xE198AC);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline Ref<Object_13>& g_F8A2FC = global<Ref<Object_13>>(0xF8A2FC);
namespace exe {
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline SoundRequestQueue* GuiListbox_GetSelectedIndex(Word self) { return call<SoundRequestQueue*>(0xA9C920, self); }
inline s32 GuiManager_ResetScreens(Word self) { return call<s32>(0xAA0F70, self); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiListbox*>(0xAA7E00, self, {a1, a2}); }
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, 0xAB2690, self, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 function_BF83F1(Word a1) { return call<s32>(0xBF83F1, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, 0x467CF0, self, {a1, a2}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline GuiListbox* SoundRequestQueue_GetSingleton(Word self) { return call<GuiListbox*>(0x4C1B90, self); }
inline s32 TacticalLibraryScreen_SetMapsAvailable(Word self, Word a1) { return callVia<s32>(k3_004FBE90, 0x4FBE90, self, {a1}); }
inline bool TacticalLibrary_CountAvailableMaps(Word self, Word a1, Word a2) { return callVia<bool>(k3_004FD3A0, 0x4FD3A0, self, {a1, a2}); }
inline s32 MenuPromptScreen_DismissSlot(Word self, Word a1) { return call<s32>(0x532A20, self, {a1}); }
inline bool Game_IsStandardGameMode(Word self) { return call<bool>(0x5D4A10, self); }
inline s32 MultiGameLobby_ResetSlotsOnEnter() { return callVia<s32>(k3_005D5340, 0x5D5340, 0); }
inline MultiGameLobby* MultiGameLobby_SelectedPlayerSlot(Word self) { return callVia<MultiGameLobby*>(k3_005D63A0, 0x5D63A0, self); }
inline s32 MultiGameLobby_SetFocus(Word self, Word a1) { return call<s32>(0x5D67E0, self, {a1}); }
inline s32 MultiGameLobbyScreen_RefreshMapAvailabilityIcon(Word self) { return callVia<s32>(k3_005D6C10, 0x5D6C10, self); }
inline s32 MultiGameLobby_LeaveToMenu(Word self) { return callVia<s32>(k3_005D8410, 0x5D8410, self); }
inline s32 MultiGameLobby_ConfirmKickPlayer(Word self, Word ebx_) { return callWith<s32>(0x5D8530, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_24* function_5D8650() { return callVia<Object_24*>(k3_005D8650, 0x5D8650, 0); }
inline GuiListbox* MultiGameLobby_OnPlayerRowActivate(Word self) { return call<GuiListbox*>(0x5D8700, self); }
inline s32 MultiGameLobbyScreen_DeleteRowObjects(Word self) { return callVia<s32>(k3_005D8A70, 0x5D8A70, self); }
inline bool MultiGameLobby_IsLocalMapAvailable() { return callVia<bool>(k3_005D8B30, 0x5D8B30, 0); }
inline s32 MultiGameLobby_SelectMapByName(Word self, Word a1, Word a2) { return call<s32>(0x5D92B0, self, {a1, a2}); }
inline s32 MultiGameLobby_RefreshMapAvailability(Word self) { return callVia<s32>(k3_005D98E0, 0x5D98E0, self); }
inline s32 MultiGameLobby_CloseGame(Word self) { return callVia<s32>(k3_005D9EF0, 0x5D9EF0, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 Session_SetSlotAiSkillLevel(Word self, Word a1, Word a2) { return call<s32>(0x76CC40, self, {a1, a2}); }
inline s32 Session_RequestSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_007718F0, 0x7718F0, self, {a1, a2}); }
inline s32 Session_SwapSlotRequest(Word self, Word a1, Word a2) { return call<s32>(0x771990, self, {a1, a2}); }
inline s32 Session_RequestSlotAiEnable(Word self, Word a1, Word a2) { return call<s32>(0x771E80, self, {a1, a2}); }
inline s32 Session_BroadcastGameClosed(Word self, Word a1) { return callVia<s32>(k3_007728B0, 0x7728B0, self, {a1}); }
}
}
