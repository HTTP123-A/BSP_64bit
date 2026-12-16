// xnetwork5e1cf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5e1cf0e_types.h"

namespace game::xnetwork5e1cf0e {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_BriefingScreen_ = 0xCEB110;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen = 0xCF23E4;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen_ = 0xCF23D0;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen__ = 0xCF23B0;   // table of functions
constexpr u32 kText_FE_multi_lobby_players = 0xCF2518;   // "FE.multi_lobby_players|.: "
constexpr u32 kText_Players_Listbox = 0xCF21C0;   // "Players_Listbox"
inline u8& g_E08880 = global<u8>(0xE08880);
inline s32& g_E08904 = global<s32>(0xE08904);
inline s32* const table_E08908 = &global<s32>(0xE08908);
inline u8& g_E0C978 = global<u8>(0xE0C978);
inline float& g_E0CFB4 = global<float>(0xE0CFB4);
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<MultiGameLobby>* const table_E1955C = &global<Ref<MultiGameLobby>>(0xE1955C);
inline s32& g_E19560 = global<s32>(0xE19560);
inline u32& g_E19564 = global<u32>(0xE19564);
inline u32& g_E19568 = global<u32>(0xE19568);
inline s32& g_E1956C = global<s32>(0xE1956C);
inline Ref<MultiGameLobby>& g_E19570 = global<Ref<MultiGameLobby>>(0xE19570);
inline Ref<MultiGameLobby>& g_E1957C = global<Ref<MultiGameLobby>>(0xE1957C);
inline s32& g_E19584 = global<s32>(0xE19584);
inline s32& g_E19588 = global<s32>(0xE19588);
inline s32& g_E1958C = global<s32>(0xE1958C);
inline Ref<MenuRecords>& g_E19594 = global<Ref<MenuRecords>>(0xE19594);
inline String& g_E195BC = global<String>(0xE195BC);
inline String& g_E195C4 = global<String>(0xE195C4);
inline Ref<Object_12>& g_E198AC = global<Ref<Object_12>>(0xE198AC);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline s32& g_E19900 = global<s32>(0xE19900);
inline Ref<GuiListbox>& g_F8A2FC = global<Ref<GuiListbox>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 function_A4D440(Word a1, Word a2, Word a3) { return call<s32>(0xA4D440, 0, {a1, a2, a3}); }
inline s32 function_A4D452(Word a1, Word a2, Word a3) { return call<s32>(0xA4D452, 0, {a1, a2, a3}); }
inline s32 function_A4D458(Word a1, Word a2, Word a3) { return call<s32>(0xA4D458, 0, {a1, a2, a3}); }
inline s32 function_A4D45E(Word a1) { return call<s32>(0xA4D45E, 0, {a1}); }
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return call<s32>(0xA933F0, self, {a1, a2}); }
inline s32 STL_inst(Word self, Word a1) { return call<s32>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline LobbySettings* GuiListbox_GetSelectedIndex(Word self) { return call<LobbySettings*>(0xA9C920, self); }
inline Object_42* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Object_42*>(0xAA6750, self, {a1}); }
inline Object_41* GuiWidget_GetLocalPosition(Word self) { return call<Object_41*>(0xAA67F0, self); }
inline s32 GuiWidget_SetLocalZ(Word self, Word a1) { return call<s32>(0xAA7910, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiListbox*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline char* LuaObject_SetNil(Word self, Word a1) { return call<char*>(0xB67350, self, {a1}); }
inline s32 LuaObject_SetNativeStringInteger(Word self, Word a1, Word a2) { return call<s32>(0xB67460, self, {a1, a2}); }
inline char* LuaObject_SetNewTable(Word self, Word a1) { return call<char*>(0xB67580, self, {a1}); }
inline s32 LuaObject_SetString(Word self, Word a1, Word a2) { return call<s32>(0xB67630, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<char*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline AwardRecord* NativeString_Concat(Word self, Word a1, Word a2) { return call<AwardRecord*>(0x4261A0, self, {a1, a2}); }
inline s32 NativeStringVector_Size(Word self) { return callVia<s32>(k3_00427AC0, 0x427AC0, self); }
inline Object_13* function_4B4E60(Word self, Word a1) { return callVia<Object_13*>(k3_004B4E60, 0x4B4E60, self, {a1}); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, 0x4BC890, self, {a1, a2}); }
inline u32 Game_GetEffectiveGameMode(Word self) { return callVia<u32>(k3_004BCA50, 0x4BCA50, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return call<s32>(0x501FA0, self); }
inline s32 AwardRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0050A210, 0x50A210, self, {a1}); }
inline s32 AwardTable_FindRecord(Word self, Word a1) { return callVia<s32>(k3_0050FC30, 0x50FC30, self, {a1}); }
inline s32 TacticalLibraryScreen_Leave(Word self, Word ebx_) { return callWith<s32>(0x515BC0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 BriefingScreen_SetMissionData(Word self, Word a1, Word a2) { return callVia<s32>(k3_0051DCE0, 0x51DCE0, self, {a1, a2}); }
inline s32* function_573410(Word self, Word a1) { return callVia<s32*>(k3_00573410, 0x573410, self, {a1}); }
inline Object_10* function_575E80(Word self, Word a1) { return callVia<Object_10*>(k3_00575E80, 0x575E80, self, {a1}); }
inline s32 function_575FD0(Word self, Word a1) { return callVia<s32>(k3_00575FD0, 0x575FD0, self, {a1}); }
inline Object_11* MultiLobbyOptionRegistry_GetSingleton(Word self) { return call<Object_11*>(0x576B10, self); }
inline u8* function_5C49C0(Word self, Word a1) { return call<u8*>(0x5C49C0, self, {a1}); }
inline s32 function_5C6850(Word self, Word a1) { return call<s32>(0x5C6850, self, {a1}); }
inline s32 MultiChatScreen_SetTeamOnly(Word self, Word a1) { return callVia<s32>(k3_005D1000, 0x5D1000, self, {a1}); }
inline s32 MultiChatScreen_SetChatMode(Word self, Word a1) { return callVia<s32>(k3_005D11F0, 0x5D11F0, self, {a1}); }
inline bool LobbySlotSwap_HasPair(Word self) { return callVia<bool>(k3_005D4910, 0x5D4910, self); }
inline bool Game_IsStandardGameMode(Word self) { return call<bool>(0x5D4A10, self); }
inline s32* function_5D4AF0(Word self, Word a1) { return call<s32*>(0x5D4AF0, self, {a1}); }
inline GuiListbox* Game_GetLocalSlotRecord(Word self) { return callVia<GuiListbox*>(k3_005D5130, 0x5D5130, self); }
inline s32 function_5D5160(Word self) { return callVia<s32>(k3_005D5160, 0x5D5160, self); }
inline s32 MultiGameLobby_ResetSlotsOnEnter() { return callVia<s32>(k3_005D5340, 0x5D5340, 0); }
inline bool MultiGameLobby_IsSettingsOpen(Word self) { return callVia<bool>(k3_005D5490, 0x5D5490, self); }
inline s32 LobbySettings_MenuRowForSlot(Word self) { return callVia<s32>(k3_005D5500, 0x5D5500, self); }
inline MultiGameLobby* LobbySettings_SlotForMenuRow(Word self) { return callVia<MultiGameLobby*>(k3_005D5630, 0x5D5630, self); }
inline s32 MultiGameLobbyScreen_SetEditable(Word self, Word a1) { return callVia<s32>(k3_005D5870, 0x5D5870, self, {a1}); }
inline s32 MultiGameLobby_SetFocus(Word self, Word a1) { return call<s32>(0x5D67E0, self, {a1}); }
inline s32 MultiGameLobbyScreen_RefreshMapAvailabilityIcon(Word self) { return callVia<s32>(k3_005D6C10, 0x5D6C10, self); }
inline s32 MenuRecords_FindForEntryKind(Word self) { return callVia<s32>(k3_005D7070, 0x5D7070, self); }
inline u8 MultiGameLobby_CheckClientCompatibility(Word self) { return callVia<u8>(k3_005D71B0, 0x5D71B0, self); }
inline s32 MultiGameLobby_ConfirmKickPlayer(Word self, Word ebx_) { return callWith<s32>(0x5D8530, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_5D8650() { return callVia<s32>(k3_005D8650, 0x5D8650, 0); }
inline s32 MultiGameLobbyScreen_StepSelectedSlotAi(Word self, Word a1, Word a2) { return callVia<s32>(k3_005D9660, 0x5D9660, self, {a1, a2}); }
inline s32 MultiGameLobby_RefreshMapAvailability(Word self) { return callVia<s32>(k3_005D98E0, 0x5D98E0, self); }
inline s32 MultiGameLobby_ApplyLocalMap() { return callVia<s32>(k3_005D9F90, 0x5D9F90, 0); }
inline s32 MultiGameLobby_ConfirmLeave(Word self, Word ebx_) { return callWith<s32>(0x5DA210, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobby_ApplySelectedMap(Word self) { return call<s32>(0x5DA530, self); }
inline u32 LobbySettings_GetOptionTable() { return callVia<u32>(k3_005E1990, 0x5E1990, 0); }
inline s32 MultiGameLobby_StepMapIndex(Word self, Word a1) { return call<s32>(0x5E1BF0, self, {a1}); }
inline s32 MultiGameLobby_StepSetting(Word self, Word a1) { return call<s32>(0x5E1CF0, self, {a1}); }
inline s32 LobbySettings_FormatOptionLabel(Word self, Word edx_) { return callRegisters<s32>(0x5E2320, self, edx_); }
inline s32 MultiGameLobbyScreen_RefreshSettingRows(Word self) { return call<s32>(0x5E3580, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, 0x683610, self); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, 0x683A40, self); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, 0x687860, self, {a1, a2}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 Session_SetSlotAiSkillLevel(Word self, Word a1, Word a2) { return call<s32>(0x76CC40, self, {a1, a2}); }
inline s32 Session_RequestPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00771DD0, 0x771DD0, self, {a1, a2, a3}); }
inline s32 Session_RequestSlotAiEnable(Word self, Word a1, Word a2) { return call<s32>(0x771E80, self, {a1, a2}); }
}
}
