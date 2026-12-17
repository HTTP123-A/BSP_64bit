// xmenu599340e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu599340e_types.h"

namespace game::xmenu599340e {
constexpr u32 kFunction_MainMenu_OnMissionDetailPromptResult = game::exe::fn::script::BSP_MainMenu_OnMissionDetailPromptResult;
constexpr u32 kFunction_MainMenu_OnPlayMissionPromptResultThunk = game::exe::fn::script::BSP_MainMenu_OnPlayMissionPromptResultThunk;
constexpr u32 kText_FE_xbox_xsm_dlcdamaged = game::exe::var::text::FE_xbox_xsm_dlcdamaged;   // "FE_xbox.xsm_dlcdamaged"
constexpr u32 kText_FE_xbox_xsm_dlcdownloaded = game::exe::var::text::FE_xbox_xsm_dlcdownloaded;   // "FE_xbox.xsm_dlcdownloaded"
constexpr u32 kText_Title = game::exe::var::rdata::rdata_CEFF08;   // "\nTitle: "
constexpr u32 kText_globals_checkpoint_available = game::exe::var::text::globals_checkpoint_available;   // "globals.checkpoint_available"
constexpr u32 kText_globals_checkpoint_unit_locked = game::exe::var::rdata::rdata_CEFE98;   // "globals.checkpoint_unit_locked|.\n|."
constexpr u32 kText_globals_checkpoint_unit_notavailable = game::exe::var::rdata::rdata_CEFE6C;   // "globals.checkpoint_unit_notavailable|.\n|."
constexpr u32 kText_globals_continue_without_checkpoint = game::exe::var::rdata::rdata_CEFEBC;   // "|.\n|globals.continue_without_checkpoint"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CEFF14;   // " \n\n"
inline Ref<Object_5>& g_E08874 = global<Ref<Object_5>>(game::exe::var::menu::menuState);
inline Ref<Object_5>& g_E08878 = global<Ref<Object_5>>(game::exe::var::data::shownSession);
inline u8& g_E0887C = global<u8>(game::exe::var::data::data_E0887C);
inline float& g_E08890 = global<float>(game::exe::var::data::mapOriginX);
inline float& g_E08894 = global<float>(game::exe::var::data::mapOriginY);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<Object_5>& g_E194DC = global<Ref<Object_5>>(game::exe::var::data::selectedMission);
inline Ref<Object_18>& g_E198AC = global<Ref<Object_18>>(game::exe::var::menus::main);
inline Ref<Object_28>& g_F8A2FC = global<Ref<Object_28>>(game::exe::var::networkSession);
inline Ref<Object_25>& g_F8A304 = global<Ref<Object_25>>(game::exe::var::data::onlineEntry);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Object_35>& g_F8BBF4 = global<Ref<Object_35>>(game::exe::var::inputDevices);
inline Ref<Object_54>& g_109CF04 = global<Ref<Object_54>>(game::exe::var::application);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline s32 TextOwner_DispatchQueuedEvents(Word self, Word a1) { return callVia<s32>(k3_00A96F40, game::exe::fn::hud::BSP_TextOwner_DispatchQueuedEvents, self, {a1}); }
inline Object_12* STL_inst(Word self, Word a1) { return callVia<Object_12*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline Object_5* GuiListbox_SelectIndex(Word self, Word a1) { return callVia<Object_5*>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline Object_5* GuiListbox_GetSelectedIndex(Word self) { return callVia<Object_5*>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline Object_5* GuiListbox_GetSelectedData(Word self) { return callVia<Object_5*>(k3_00A9C990, game::exe::fn::listbox::rowData, self); }
inline Object_52* GuiWidget_GetSize(Word self) { return callVia<Object_52*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline Object_45* Material_GetDiffuseColor(Word self, Word a1) { return callVia<Object_45*>(k3_00B179F0, game::exe::fn::menu::materialColour, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(game::exe::fn::other::BSP_StringBuilder_AppendCString, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline StringBuilder* StringBuilder_AppendPointer(Word self, Word a1) { return callVia<StringBuilder*>(k3_00BD1E80, game::exe::fn::other::BSP_StringBuilder_AppendPointer, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline float Math_Lerp(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00414130, game::exe::fn::other::BSP_Math_Lerp, self, edx_, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 STL_inst_425E50(Word self) { return callVia<s32>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, game::exe::fn::other::BSP_StringBuilder_Destroy, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, game::exe::fn::other::BSP_StringBuilder_Construct, self); }
inline bool AutoTest_Step(Word self, Word a1) { return callVia<bool>(k3_00427190, game::exe::fn::autoTest::step, self, {a1}); }
inline Object_5* NativeStringAt0C_DestroyStorage(Word self) { return callVia<Object_5*>(k3_00436490, game::exe::fn::other::BSP_NativeStringAt0C_DestroyStorage_00436490, self); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_33* InputManager_GetSingleton(Word self) { return callVia<Object_33*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 FrontEndPrompt_FocusFirstNavigation(Word self) { return callVia<s32>(k3_00530670, game::exe::fn::frontEndPrompt::focusFirstNavigation, self); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return callVia<s32>(k3_00530C20, game::exe::fn::frontEndPrompt::focusLastNavigation, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline MissionRecord* MainMenu_GetSelectedMission() { return callVia<MissionRecord*>(k3_005806A0, game::exe::fn::script::BSP_MainMenu_GetSelectedMission, 0); }
inline Ref<Object_7>* function_582130(Word self) { return callVia<Ref<Object_7>*>(k3_00582130, game::exe::fn::menu::fn_582130, self); }
inline Object_5* function_582160(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_00582160, game::exe::fn::menu::fn_582160, self, {a1, a2}); }
inline bool MainMenu_IsVehicleClassUnlocked(Word a1, Word a2) { return callVia<bool>(k3_00584750, game::exe::fn::hud::BSP_MainMenu_IsVehicleClassUnlocked, 0, {a1, a2}); }
inline Object_5* MainMenu_BuildTopLevelPage(Word self, Word a1) { return call<Object_5*>(game::exe::fn::hud::BSP_MainMenu_BuildTopLevelPage, self, {a1}); }
inline Object_5* MainMenu_BuildSinglePlayerPage(Word self) { return callVia<Object_5*>(k3_00584F50, game::exe::fn::hud::BSP_MainMenu_BuildSinglePlayerPage, self); }
inline Object_5* MainMenu_OpenTacticalLibraryWithSelection() { return callVia<Object_5*>(k3_005885D0, game::exe::fn::hud::BSP_MainMenu_OpenTacticalLibraryWithSelection, 0); }
inline Object_5* MainMenu_OpenTacticalLibrary() { return callVia<Object_5*>(k3_005886C0, game::exe::fn::hud::BSP_MainMenu_OpenTacticalLibrary, 0); }
inline Object_5* MainMenu_ActivateTopLevelItem(Word self, Word ebx_) { return callWith<Object_5*>(game::exe::fn::hud::BSP_MainMenu_ActivateTopLevelItem, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MainMenuScreen_UpdateMapPointGeometry(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00588C70, game::exe::fn::hud::BSP_MainMenuScreen_UpdateMapPointGeometry, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_5* MainMenu_BuildMissionDetailPage(Word self) { return callVia<Object_5*>(k3_0058C010, game::exe::fn::mainMenu::buildMissionDetailPage, self); }
inline s32 MainMenu_FinishAsyncTextRequest(Word self, Word a1) { return callVia<s32>(k3_00590A00, game::exe::fn::mainMenu::finishAsyncTextRequest, self, {a1}); }
inline Object_5* MainMenu_PlaySelectedMission(Word self, Word ebx_) { return callWith<Object_5*>(game::exe::fn::script::BSP_MainMenu_PlaySelectedMission, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_5* MainMenu_BuildObjectiveRows(Word self) { return callVia<Object_5*>(k3_00594BF0, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows, self); }
inline s32 MainMenuScreen_BuildMissionListPage(Word self, Word a1) { return callVia<s32>(k3_00597870, game::exe::fn::script::BSP_MainMenuScreen_BuildMissionListPage, self, {a1}); }
inline Object_5* MainMenuScreen_ReturnToSelectedMissionList(Word self) { return callVia<Object_5*>(k3_00599340, game::exe::fn::script::BSP_MainMenuScreen_ReturnToSelectedMissionList, self); }
inline s32 MissionRecord_SideIndex(Word self) { return callVia<s32>(k3_005C27E0, game::exe::fn::script::BSP_MissionRecord_SideIndex, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, game::exe::fn::hud::BSP_GuiScroller_Update, self, {a1}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, game::exe::fn::hud::BSP_GuiScroller_BeginThumbDrag, self); }
inline bool function_7F8D60(Word self, Word a1) { return callVia<bool>(k3_007F8D60, game::exe::fn::script::hasCheckpointCall, self, {a1}); }
inline bool PlayerProfile_CheckpointVehicleClassValid(Word self, Word a1) { return callVia<bool>(k3_007FC370, game::exe::fn::files::BSP_PlayerProfile_CheckpointVehicleClassValid, self, {a1}); }
inline s32 ProfileCheckpointMap_GetCopy(Word self, Word a1, Word a2) { return callVia<s32>(k3_007FC490, game::exe::fn::other::BSP_ProfileCheckpointMap_GetCopy, self, {a1, a2}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, game::exe::fn::side::relation, self, edx_); }
inline float function_939F70(Word self) { return callFloatVia(k3_00939F70, game::exe::fn::shared::fn_939F70, self); }
inline float function_939F80(Word self) { return callFloatVia(k3_00939F80, game::exe::fn::shared::fn_939F80, self); }
}
}
