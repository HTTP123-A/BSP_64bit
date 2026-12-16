// xmenu551bc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu551bc0e_types.h"

namespace game::xmenu551bc0e {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_BriefingScreen_ = 0xCEB110;   // table of functions
constexpr u32 kTable_ControlBindingScreen = 0xCEE524;   // table of functions
constexpr u32 kTable_ControlBindingScreen_ = 0xCEE510;   // table of functions
constexpr u32 kTable_ControlBindingScreen__ = 0xCEE4F0;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_FE_controls_PC = 0xCEE54C;   // "FE_controls_PC"
constexpr u32 kText_FE_controls_PC_listbox = 0xCEE55C;   // "FE_controls_PC_listbox"
constexpr u32 kText_FE_pc_controls_conflict = 0xCEE63C;   // "FE_pc.controls_conflict|.: |"
constexpr u32 kText_map_set_T_too_long = 0xCE47BC;   // "map/set<T> too long"
inline s32& g_E086A0 = global<s32>(0xE086A0);
inline s32& g_E086A4 = global<s32>(0xE086A4);
inline s32& g_E086A8 = global<s32>(0xE086A8);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_7* GuiWidget_GetSize(Word self) { return call<Object_7*>(0xAA6740, self); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<s32>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline GuiWidget* STL_inst(Word self) { return call<GuiWidget*>(0x425E50, self); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 STL_Tree_Rotate_552340(Word self, Word a1) { return call<s32>(0x552340, self, {a1}); }
inline s32 STL_Tree_Rotate(Word self, Word a1) { return call<s32>(0x553F00, self, {a1}); }
inline s32 function_554020(Word self) { return callVia<s32>(k3_00554020, 0x554020, self); }
inline InputSettings* InputSettings_GetSingleton(Word self) { return call<InputSettings*>(0x5547D0, self); }
inline char* STL_WordVectorMap_LowerBound(Word self, Word a1) { return call<char*>(0x5548C0, self, {a1}); }
inline String* function_555940(Word self, Word a1, Word a2) { return callVia<String*>(k3_00555940, 0x555940, self, {a1, a2}); }
inline s32 ControlBindingScreen_Destroy(Word self, Word a1) { return call<s32>(0x555C40, self, {a1}); }
inline Object_11* STL_Tree_Buynode_InputDevicePair(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_11*>(0x55BB40, 0, {a1, a2, a3, a4, a5}); }
inline Object_10* function_55BBE0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_0055BBE0, 0x55BBE0, self, {a1, a2, a3, a4}); }
inline String* STL_InputDeviceMap_Index_N9C(Word self, Word a1) { return call<String*>(0x55C110, self, {a1}); }
inline s32 ControlBindingScreen_ShowConflictText(Word self) { return callVia<s32>(k3_0055C200, 0x55C200, self); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, 0x683610, self); }
inline bool InputSettings_FindBindingConflict(Word self, Word a1, Word a2, Word a3, Word a4) { return call<bool>(0x6AAC50, self, {a1, a2, a3, a4}); }
}
}
