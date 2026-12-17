// xmenu60de90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu60de90e_types.h"

namespace game::xmenu60de90e {
constexpr u32 kFunction_HudScoringScreen_ListboxInputFilter = game::exe::fn::camera::BSP_HudScoringScreen_ListboxInputFilter;
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_Connection_Group = game::exe::var::text::Connection_Group;   // "Connection_Group"
constexpr u32 kText_GUI_scoring = game::exe::var::text::GUI_scoring;   // "GUI_scoring"
constexpr u32 kText_Header_Group = game::exe::var::text::Header_Group;   // "Header_Group"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_Player_Group = game::exe::var::text::Player_Group;   // "Player_Group"
constexpr u32 kText_Player_point_Text = game::exe::var::text::Player_point_Text;   // "Player_point_Text"
constexpr u32 kText_USN_Icon = game::exe::var::text::USN_Icon;   // "USN_Icon"
constexpr u32 kText_USN_point_Text = game::exe::var::text::USN_point_Text;   // "USN_point_Text"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_showgamercard = game::exe::var::text::globals_showgamercard;   // "globals.showgamercard"
constexpr u32 kText_mic_Icon = game::exe::var::text::mic_Icon;   // "mic_Icon"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline Ref<Object_27>& g_E198C4 = global<Ref<Object_27>>(game::exe::var::view);
inline Ref<Object_47>& g_F8A2FC = global<Ref<Object_47>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline s32 function_A4D440(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D440, game::exe::fn::network::showGamerCard, 0, {a1, a2, a3}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_SetInputFilter(Word self, Word a1) { return callVia<s32>(k3_00A9AC70, game::exe::fn::camera::BSP_GuiListbox_SetInputFilter, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_36* GuiWidget_GetSize(Word self) { return callVia<Object_36*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiWidget_SetAlphaRecursive(Word self, Word a1) { return callVia<s32>(k3_00AA8610, game::exe::fn::hud::BSP_GuiWidget_SetAlphaRecursive, self, {a1}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_4* STL_inst(Word self) { return callVia<Object_4*>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return callVia<String*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline bool XenonSystemManager_IsSignedIntoLive(Word self) { return callVia<bool>(k3_004B44F0, game::exe::fn::other::BSP_XenonSystemManager_IsSignedIntoLive, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 HudScoringScreen_Close(Word self) { return callVia<s32>(k3_0060DD10, game::exe::fn::hud::BSP_HudScoringScreen_Close, self); }
inline s32 HudScoringScreen_HidePingIcons(Word a1) { return callVia<s32>(k3_0060EF50, game::exe::fn::hud::BSP_HudScoringScreen_HidePingIcons, 0, {a1}); }
inline s32 HudRadialIcon_SetLargeIconAlpha(Word a1, Word a2) { return callVia<s32>(k3_0065E870, game::exe::fn::hud::BSP_HudRadialIcon_SetLargeIconAlpha, 0, {a1, a2}); }
inline bool VoiceMuteTable_IsMutedOneWay(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00778740, game::exe::fn::sound::BSP_VoiceMuteTable_IsMutedOneWay, self, {a1, a2, a3, a4}); }
inline bool PlayerRecord_IsTalking(Word self) { return callVia<bool>(k3_007F74B0, game::exe::fn::other::BSP_PlayerRecord_IsTalking, self); }
}
}
