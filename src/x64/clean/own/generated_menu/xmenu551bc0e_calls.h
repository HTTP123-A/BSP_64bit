// xmenu551bc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu551bc0e_types.h"

namespace game::xmenu551bc0e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_ControlBindingScreen = game::exe::var::rdata::rdata_CEE524;   // table of functions
constexpr u32 kTable_ControlBindingScreen_ = game::exe::var::rdata::rdata_CEE510;   // table of functions
constexpr u32 kTable_ControlBindingScreen__ = game::exe::var::rdata::rdata_CEE4F0;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_controls_PC = game::exe::var::text::FE_controls_PC;   // "FE_controls_PC"
constexpr u32 kText_FE_controls_PC_listbox = game::exe::var::text::FE_controls_PC_listbox;   // "FE_controls_PC_listbox"
constexpr u32 kText_FE_pc_controls_conflict = game::exe::var::text::FE_pc_controls_conflict;   // "FE_pc.controls_conflict|.: |"
constexpr u32 kText_map_set_T_too_long = game::exe::var::text::map_set_T_too_long;   // "map/set<T> too long"
inline s32& g_E086A0 = global<s32>(game::exe::var::data::data_E086A0);
inline s32& g_E086A4 = global<s32>(game::exe::var::data::data_E086A4);
inline s32& g_E086A8 = global<s32>(game::exe::var::data::data_E086A8);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_7* GuiWidget_GetSize(Word self) { return callVia<Object_7*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline GuiWidget* STL_inst(Word self) { return callVia<GuiWidget*>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 STL_Tree_Rotate_552340(Word self, Word a1) { return callVia<s32>(k3_00552340, game::exe::fn::other::STL_Tree_Rotate_00552340, self, {a1}); }
inline s32 STL_Tree_Rotate(Word self, Word a1) { return callVia<s32>(k3_00553F00, game::exe::fn::other::STL_Tree_Rotate_00553f00, self, {a1}); }
inline s32 function_554020(Word self) { return callVia<s32>(k3_00554020, game::exe::fn::menu::fn_554020, self); }
inline InputSettings* InputSettings_GetSingleton(Word self) { return callVia<InputSettings*>(k3_005547D0, game::exe::fn::mission::inputSettings, self); }
inline char* STL_WordVectorMap_LowerBound(Word self, Word a1) { return callVia<char*>(k3_005548C0, game::exe::fn::other::STL_WordVectorMap_LowerBound_005548C0, self, {a1}); }
inline String* function_555940(Word self, Word a1, Word a2) { return callVia<String*>(k3_00555940, game::exe::fn::menu::fn_555940, self, {a1, a2}); }
inline s32 ControlBindingScreen_Destroy(Word self, Word a1) { return callVia<s32>(k3_00555C40, game::exe::fn::camera::BSP_ControlBindingScreen_Destroy, self, {a1}); }
inline Object_11* STL_Tree_Buynode_InputDevicePair(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_11*>(k3_0055BB40, game::exe::fn::camera::STL_Tree_Buynode_InputDevicePair_0055bb40, 0, {a1, a2, a3, a4, a5}); }
inline Object_10* function_55BBE0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_0055BBE0, game::exe::fn::menu::fn_55BBE0, self, {a1, a2, a3, a4}); }
inline String* STL_InputDeviceMap_Index_N9C(Word self, Word a1) { return callVia<String*>(k3_0055C110, game::exe::fn::inputSettings::ofDevice, self, {a1}); }
inline s32 ControlBindingScreen_ShowConflictText(Word self) { return callVia<s32>(k3_0055C200, game::exe::fn::camera::BSP_ControlBindingScreen_ShowConflictText, self); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, game::exe::fn::menu::constructScroller, self); }
inline bool InputSettings_FindBindingConflict(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_006AAC50, game::exe::fn::camera::BSP_InputSettings_FindBindingConflict, self, {a1, a2, a3, a4}); }
}
}
