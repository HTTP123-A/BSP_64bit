// xmenu599340e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu599340e_types.h"

namespace game::xmenu599340e {
constexpr u32 kFunction_MainMenu_OnMissionDetailPromptResult = 0x58F540;
constexpr u32 kFunction_MainMenu_OnPlayMissionPromptResultThunk = 0x592AD0;
constexpr u32 kText_FE_xbox_xsm_dlcdamaged = 0xCEFF34;   // "FE_xbox.xsm_dlcdamaged"
constexpr u32 kText_FE_xbox_xsm_dlcdownloaded = 0xCEFF18;   // "FE_xbox.xsm_dlcdownloaded"
constexpr u32 kText_Title = 0xCEFF08;   // "\nTitle: "
constexpr u32 kText_globals_checkpoint_available = 0xCEFEE4;   // "globals.checkpoint_available"
constexpr u32 kText_globals_checkpoint_unit_locked = 0xCEFE98;   // "globals.checkpoint_unit_locked|.\n|."
constexpr u32 kText_globals_checkpoint_unit_notavailable = 0xCEFE6C;   // "globals.checkpoint_unit_notavailable|.\n|."
constexpr u32 kText_globals_continue_without_checkpoint = 0xCEFEBC;   // "|.\n|globals.continue_without_checkpoint"
constexpr u32 kText_x = 0xCEFF14;   // " \n\n"
inline Ref<Object_5>& g_E08874 = global<Ref<Object_5>>(0xE08874);
inline Ref<Object_5>& g_E08878 = global<Ref<Object_5>>(0xE08878);
inline u8& g_E0887C = global<u8>(0xE0887C);
inline float& g_E08890 = global<float>(0xE08890);
inline float& g_E08894 = global<float>(0xE08894);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<Object_5>& g_E194DC = global<Ref<Object_5>>(0xE194DC);
inline Ref<Object_18>& g_E198AC = global<Ref<Object_18>>(0xE198AC);
inline Ref<Object_28>& g_F8A2FC = global<Ref<Object_28>>(0xF8A2FC);
inline Ref<Object_25>& g_F8A304 = global<Ref<Object_25>>(0xF8A304);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<Object_35>& g_F8BBF4 = global<Ref<Object_35>>(0xF8BBF4);
inline Ref<Object_54>& g_109CF04 = global<Ref<Object_54>>(0x109CF04);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, 0xA3EAD0, self); }
inline s32 TextOwner_DispatchQueuedEvents(Word self, Word a1) { return call<s32>(0xA96F40, self, {a1}); }
inline Object_12* STL_inst(Word self, Word a1) { return call<Object_12*>(0xA9BE00, self, {a1}); }
inline Object_5* GuiListbox_SelectIndex(Word self, Word a1) { return call<Object_5*>(0xA9C7C0, self, {a1}); }
inline Object_5* GuiListbox_GetSelectedIndex(Word self) { return call<Object_5*>(0xA9C920, self); }
inline Object_5* GuiListbox_GetSelectedData(Word self) { return call<Object_5*>(0xA9C990, self); }
inline Object_52* GuiWidget_GetSize(Word self) { return call<Object_52*>(0xAA6740, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline Object_45* Material_GetDiffuseColor(Word self, Word a1) { return call<Object_45*>(0xB179F0, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(0xBD1A60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline StringBuilder* StringBuilder_AppendPointer(Word self, Word a1) { return callVia<StringBuilder*>(k3_00BD1E80, 0xBD1E80, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline float Math_Lerp(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00414130, 0x414130, self, edx_, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 STL_inst_425E50(Word self) { return call<s32>(0x425E50, self); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, 0x425F80, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, 0x426500, self); }
inline bool AutoTest_Step(Word self, Word a1) { return call<bool>(0x427190, self, {a1}); }
inline Object_5* NativeStringAt0C_DestroyStorage(Word self) { return callVia<Object_5*>(k3_00436490, 0x436490, self); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_33* InputManager_GetSingleton(Word self) { return call<Object_33*>(0x4BEC00, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline s32 FrontEndPrompt_FocusFirstNavigation(Word self) { return call<s32>(0x530670, self); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return call<s32>(0x530C20, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline MissionRecord* MainMenu_GetSelectedMission() { return call<MissionRecord*>(0x5806A0, 0); }
inline Ref<Object_7>* function_582130(Word self) { return call<Ref<Object_7>*>(0x582130, self); }
inline Object_5* function_582160(Word self, Word a1, Word a2) { return call<Object_5*>(0x582160, self, {a1, a2}); }
inline bool MainMenu_IsVehicleClassUnlocked(Word a1, Word a2) { return call<bool>(0x584750, 0, {a1, a2}); }
inline Object_5* MainMenu_BuildTopLevelPage(Word self, Word a1) { return call<Object_5*>(0x584AE0, self, {a1}); }
inline Object_5* MainMenu_BuildSinglePlayerPage(Word self) { return call<Object_5*>(0x584F50, self); }
inline Object_5* MainMenu_OpenTacticalLibraryWithSelection() { return call<Object_5*>(0x5885D0, 0); }
inline Object_5* MainMenu_OpenTacticalLibrary() { return call<Object_5*>(0x5886C0, 0); }
inline Object_5* MainMenu_ActivateTopLevelItem(Word self, Word ebx_) { return callWith<Object_5*>(0x588A80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MainMenuScreen_UpdateMapPointGeometry(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x588C70, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_5* MainMenu_BuildMissionDetailPage(Word self) { return call<Object_5*>(0x58C010, self); }
inline s32 MainMenu_FinishAsyncTextRequest(Word self, Word a1) { return callVia<s32>(k3_00590A00, 0x590A00, self, {a1}); }
inline Object_5* MainMenu_PlaySelectedMission(Word self, Word ebx_) { return callWith<Object_5*>(0x5922F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_5* MainMenu_BuildObjectiveRows(Word self) { return call<Object_5*>(0x594BF0, self); }
inline s32 MainMenuScreen_BuildMissionListPage(Word self, Word a1) { return call<s32>(0x597870, self, {a1}); }
inline Object_5* MainMenuScreen_ReturnToSelectedMissionList(Word self) { return callVia<Object_5*>(k3_00599340, 0x599340, self); }
inline s32 MissionRecord_SideIndex(Word self) { return callVia<s32>(k3_005C27E0, 0x5C27E0, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, 0x683300, self, {a1, a2, a3}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, 0x683820, self, {a1}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, 0x683A40, self); }
inline bool function_7F8D60(Word self, Word a1) { return callVia<bool>(k3_007F8D60, 0x7F8D60, self, {a1}); }
inline bool PlayerProfile_CheckpointVehicleClassValid(Word self, Word a1) { return callVia<bool>(k3_007FC370, 0x7FC370, self, {a1}); }
inline s32 ProfileCheckpointMap_GetCopy(Word self, Word a1, Word a2) { return callVia<s32>(k3_007FC490, 0x7FC490, self, {a1, a2}); }
inline s32 Recon_RelationIfIdentified(Word self, Word edx_) { return callRegistersVia<s32>(k3_00803CE0, 0x803CE0, self, edx_); }
inline float function_939F70(Word self) { return callFloatVia(k3_00939F70, 0x939F70, self); }
inline float function_939F80(Word self) { return callFloatVia(k3_00939F80, 0x939F80, self); }
}
}
