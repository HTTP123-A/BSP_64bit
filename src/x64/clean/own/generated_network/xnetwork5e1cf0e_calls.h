// xnetwork5e1cf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5e1cf0e_types.h"

namespace game::xnetwork5e1cf0e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen = game::exe::var::rdata::rdata_CF23E4;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen_ = game::exe::var::rdata::rdata_CF23D0;   // table of functions
constexpr u32 kTable_MultiGameLobbyScreen__ = game::exe::var::rdata::rdata_CF23B0;   // table of functions
constexpr u32 kText_FE_multi_lobby_players = game::exe::var::text::FE_multi_lobby_players;   // "FE.multi_lobby_players|.: "
constexpr u32 kText_Players_Listbox = game::exe::var::text::Players_Listbox;   // "Players_Listbox"
inline u8& g_E08880 = global<u8>(game::exe::var::data::data_E08880);
inline s32& g_E08904 = global<s32>(game::exe::var::data::data_E08904);
inline s32* const table_E08908 = &global<s32>(game::exe::var::data::data_E08908);
inline u8& g_E0C978 = global<u8>(game::exe::var::modifiersOn);
inline float& g_E0CFB4 = global<float>(game::exe::var::data::data_E0CFB4);
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MultiGameLobby>* const table_E1955C = &global<Ref<MultiGameLobby>>(game::exe::var::data::data_E1955C);
inline s32& g_E19560 = global<s32>(game::exe::var::data::data_E19560);
inline u32& g_E19564 = global<u32>(game::exe::var::menu::setModeValue);
inline u32& g_E19568 = global<u32>(game::exe::var::menu::setModeValue2);
inline s32& g_E1956C = global<s32>(game::exe::var::data::data_E1956C);
inline Ref<MultiGameLobby>& g_E19570 = global<Ref<MultiGameLobby>>(game::exe::var::data::data_E19570);
inline Ref<MultiGameLobby>& g_E1957C = global<Ref<MultiGameLobby>>(game::exe::var::data::data_E1957C);
inline s32& g_E19584 = global<s32>(game::exe::var::data::data_E19584);
inline s32& g_E19588 = global<s32>(game::exe::var::data::data_E19588);
inline s32& g_E1958C = global<s32>(game::exe::var::data::data_E1958C);
inline Ref<MenuRecords>& g_E19594 = global<Ref<MenuRecords>>(game::exe::var::data::data_E19594);
inline String& g_E195BC = global<String>(game::exe::var::data::data_E195BC);
inline String& g_E195C4 = global<String>(game::exe::var::data::data_E195C4);
inline Ref<Object_12>& g_E198AC = global<Ref<Object_12>>(game::exe::var::menus::main);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline s32& g_E19900 = global<s32>(game::exe::var::mission::awards);
inline Ref<GuiListbox>& g_F8A2FC = global<Ref<GuiListbox>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 function_A4D440(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D440, game::exe::fn::network::showGamerCard, 0, {a1, a2, a3}); }
inline s32 function_A4D452(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D452, game::exe::fn::network::fn_A4D452, 0, {a1, a2, a3}); }
inline s32 function_A4D458(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D458, game::exe::fn::network::fn_A4D458, 0, {a1, a2, a3}); }
inline s32 function_A4D45E(Word a1) { return callVia<s32>(k3_00A4D45E, game::exe::fn::network::fn_A4D45E, 0, {a1}); }
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A933F0, game::exe::fn::input::setContext, self, {a1, a2}); }
inline s32 STL_inst(Word self, Word a1) { return callVia<s32>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline LobbySettings* GuiListbox_GetSelectedIndex(Word self) { return callVia<LobbySettings*>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline Object_42* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Object_42*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline Object_41* GuiWidget_GetLocalPosition(Word self) { return callVia<Object_41*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetLocalZ(Word self, Word a1) { return callVia<s32>(k3_00AA7910, game::exe::fn::hud::BSP_GuiWidget_SetLocalZ, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiListbox*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline char* LuaObject_SetNil(Word self, Word a1) { return callVia<char*>(k3_00B67350, game::exe::fn::mission::setNilAtName, self, {a1}); }
inline s32 LuaObject_SetNativeStringInteger(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67460, game::exe::fn::scriptArgs::setField, self, {a1, a2}); }
inline char* LuaObject_SetNewTable(Word self, Word a1) { return callVia<char*>(k3_00B67580, game::exe::fn::mission::setTableAtName, self, {a1}); }
inline s32 LuaObject_SetString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67630, game::exe::fn::luaObject::setString, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline AwardRecord* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<AwardRecord*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeStringVector_Size(Word self) { return callVia<s32>(k3_00427AC0, game::exe::fn::other::BSP_NativeStringVector_Size, self); }
inline Object_13* function_4B4E60(Word self, Word a1) { return callVia<Object_13*>(k3_004B4E60, game::exe::fn::network::fn_4B4E60, self, {a1}); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, game::exe::fn::menu::setGameMode, self, {a1, a2}); }
inline u32 Game_GetEffectiveGameMode(Word self) { return callVia<u32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return callVia<s32>(k3_00501FA0, game::exe::fn::other::BSP_AwardRecord_DestroyActualStorage, self); }
inline s32 AwardRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0050A210, game::exe::fn::other::BSP_AwardRecord_CopyConstruct, self, {a1}); }
inline s32 AwardTable_FindRecord(Word self, Word a1) { return callVia<s32>(k3_0050FC30, game::exe::fn::mission::findAward, self, {a1}); }
inline s32 TacticalLibraryScreen_Leave(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TacticalLibraryScreen_Leave, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 BriefingScreen_SetMissionData(Word self, Word a1, Word a2) { return callVia<s32>(k3_0051DCE0, game::exe::fn::script::BSP_BriefingScreen_SetMissionData, self, {a1, a2}); }
inline s32* function_573410(Word self, Word a1) { return callVia<s32*>(k3_00573410, game::exe::fn::network::fn_573410, self, {a1}); }
inline Object_10* function_575E80(Word self, Word a1) { return callVia<Object_10*>(k3_00575E80, game::exe::fn::network::fn_575E80, self, {a1}); }
inline s32 function_575FD0(Word self, Word a1) { return callVia<s32>(k3_00575FD0, game::exe::fn::network::fn_575FD0, self, {a1}); }
inline Object_11* MultiLobbyOptionRegistry_GetSingleton(Word self) { return callVia<Object_11*>(k3_00576B10, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, self); }
inline u8* function_5C49C0(Word self, Word a1) { return callVia<u8*>(k3_005C49C0, game::exe::fn::network::fn_5C49C0, self, {a1}); }
inline s32 function_5C6850(Word self, Word a1) { return callVia<s32>(k3_005C6850, game::exe::fn::network::fn_5C6850, self, {a1}); }
inline s32 MultiChatScreen_SetTeamOnly(Word self, Word a1) { return callVia<s32>(k3_005D1000, game::exe::fn::other::BSP_MultiChatScreen_SetTeamOnly, self, {a1}); }
inline s32 MultiChatScreen_SetChatMode(Word self, Word a1) { return callVia<s32>(k3_005D11F0, game::exe::fn::other::BSP_MultiChatScreen_SetChatMode, self, {a1}); }
inline bool LobbySlotSwap_HasPair(Word self) { return callVia<bool>(k3_005D4910, game::exe::fn::network::BSP_LobbySlotSwap_HasPair, self); }
inline bool Game_IsStandardGameMode(Word self) { return callVia<bool>(k3_005D4A10, game::exe::fn::other::BSP_Game_IsStandardGameMode, self); }
inline s32* function_5D4AF0(Word self, Word a1) { return callVia<s32*>(k3_005D4AF0, game::exe::fn::network::fn_5D4AF0, self, {a1}); }
inline GuiListbox* Game_GetLocalSlotRecord(Word self) { return callVia<GuiListbox*>(k3_005D5130, game::exe::fn::other::BSP_Game_GetLocalSlotRecord, self); }
inline s32 function_5D5160(Word self) { return callVia<s32>(k3_005D5160, game::exe::fn::network::fn_5D5160, self); }
inline s32 MultiGameLobby_ResetSlotsOnEnter() { return callVia<s32>(k3_005D5340, game::exe::fn::network::BSP_MultiGameLobby_ResetSlotsOnEnter, 0); }
inline bool MultiGameLobby_IsSettingsOpen(Word self) { return callVia<bool>(k3_005D5490, game::exe::fn::network::BSP_MultiGameLobby_IsSettingsOpen, self); }
inline s32 LobbySettings_MenuRowForSlot(Word self) { return callVia<s32>(k3_005D5500, game::exe::fn::hud::BSP_LobbySettings_MenuRowForSlot, self); }
inline MultiGameLobby* LobbySettings_SlotForMenuRow(Word self) { return callVia<MultiGameLobby*>(k3_005D5630, game::exe::fn::hud::BSP_LobbySettings_SlotForMenuRow, self); }
inline s32 MultiGameLobbyScreen_SetEditable(Word self, Word a1) { return callVia<s32>(k3_005D5870, game::exe::fn::network::BSP_MultiGameLobbyScreen_SetEditable, self, {a1}); }
inline s32 MultiGameLobby_SetFocus(Word self, Word a1) { return callVia<s32>(k3_005D67E0, game::exe::fn::network::BSP_MultiGameLobby_SetFocus, self, {a1}); }
inline s32 MultiGameLobbyScreen_RefreshMapAvailabilityIcon(Word self) { return callVia<s32>(k3_005D6C10, game::exe::fn::hud::BSP_MultiGameLobbyScreen_RefreshMapAvailabilityI, self); }
inline s32 MenuRecords_FindForEntryKind(Word self) { return callVia<s32>(k3_005D7070, game::exe::fn::hud::BSP_MenuRecords_FindForEntryKind, self); }
inline u8 MultiGameLobby_CheckClientCompatibility(Word self) { return callVia<u8>(k3_005D71B0, game::exe::fn::network::BSP_MultiGameLobby_CheckClientCompatibility, self); }
inline s32 MultiGameLobby_ConfirmKickPlayer(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_ConfirmKickPlayer, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_5D8650() { return callVia<s32>(k3_005D8650, game::exe::fn::network::fn_5D8650, 0); }
inline s32 MultiGameLobbyScreen_StepSelectedSlotAi(Word self, Word a1, Word a2) { return callVia<s32>(k3_005D9660, game::exe::fn::network::BSP_MultiGameLobbyScreen_StepSelectedSlotAi, self, {a1, a2}); }
inline s32 MultiGameLobby_RefreshMapAvailability(Word self) { return callVia<s32>(k3_005D98E0, game::exe::fn::network::BSP_MultiGameLobby_RefreshMapAvailability, self); }
inline s32 MultiGameLobby_ApplyLocalMap() { return callVia<s32>(k3_005D9F90, game::exe::fn::network::BSP_MultiGameLobby_ApplyLocalMap, 0); }
inline s32 MultiGameLobby_ConfirmLeave(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_ConfirmLeave, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiGameLobby_ApplySelectedMap(Word self) { return callVia<s32>(k3_005DA530, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap, self); }
inline u32 LobbySettings_GetOptionTable() { return callVia<u32>(k3_005E1990, game::exe::fn::network::BSP_LobbySettings_GetOptionTable, 0); }
inline s32 MultiGameLobby_StepMapIndex(Word self, Word a1) { return callVia<s32>(k3_005E1BF0, game::exe::fn::network::BSP_MultiGameLobby_StepMapIndex, self, {a1}); }
inline s32 MultiGameLobby_StepSetting(Word self, Word a1) { return callVia<s32>(k3_005E1CF0, game::exe::fn::network::BSP_MultiGameLobby_StepSetting, self, {a1}); }
inline s32 LobbySettings_FormatOptionLabel(Word self, Word edx_) { return callRegistersVia<s32>(k3_005E2320, game::exe::fn::network::BSP_LobbySettings_FormatOptionLabel, self, edx_); }
inline s32 MultiGameLobbyScreen_RefreshSettingRows(Word self) { return callVia<s32>(k3_005E3580, game::exe::fn::network::BSP_MultiGameLobbyScreen_RefreshSettingRows, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, game::exe::fn::menu::constructScroller, self); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, game::exe::fn::hud::BSP_GuiScroller_BeginThumbDrag, self); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, game::exe::fn::hud::BSP_MenuManager_HasScreen, self, {a1, a2}); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 Session_SetSlotAiSkillLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076CC40, game::exe::fn::network::BSP_Session_SetSlotAiSkillLevel, self, {a1, a2}); }
inline s32 Session_RequestPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00771DD0, game::exe::fn::network::BSP_Session_RequestPlayerReady, self, {a1, a2, a3}); }
inline s32 Session_RequestSlotAiEnable(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771E80, game::exe::fn::network::BSP_Session_RequestSlotAiEnable, self, {a1, a2}); }
}
}
