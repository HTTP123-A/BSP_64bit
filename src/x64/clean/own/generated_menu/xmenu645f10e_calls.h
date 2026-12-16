// xmenu645f10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu645f10e_types.h"

namespace game::xmenu645f10e {
constexpr u32 kTable_InGameHudRootScreen = 0xCF5A9C;   // table of functions
constexpr u32 kTable_InGameHudRootScreen_ = 0xCF5A84;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_ClosedUnitHUD_Group = 0xCF5A18;   // "ClosedUnitHUD_Group"
constexpr u32 kText_FlagJP_Icon = 0xCED818;   // "FlagJP_Icon"
constexpr u32 kText_FlagUS_Icon = 0xCED80C;   // "FlagUS_Icon"
constexpr u32 kText_GUI_powerups = 0xCF5A74;   // "GUI_powerups"
constexpr u32 kText_GUI_selector = 0xCF5A38;   // "GUI_selector"
constexpr u32 kText_GUI_unit = 0xCED994;   // "GUI_unit"
constexpr u32 kText_Medal_Icon = 0xCF5A0C;   // "Medal_Icon"
constexpr u32 kText_Medal_Text = 0xCF5A00;   // "Medal_Text"
constexpr u32 kText_Units_Group = 0xCF5A2C;   // "Units_Group"
constexpr u32 kText_WeaponInfo_Text = 0xCF59F0;   // "WeaponInfo_Text"
constexpr u32 kText_circletemplate_Section = 0xCF5A48;   // "circletemplate_Section"
constexpr u32 kText_puptemplate_Icon = 0xCF5A60;   // "puptemplate_Icon"
constexpr u32 kText_unit_HP_damage_Icon = 0xCED7E4;   // "unit_HP_damage_Icon"
constexpr u32 kText_unit_HP_healthy_Icon = 0xCED7CC;   // "unit_HP_healthy_Icon"
constexpr u32 kText_unit_command_Icon = 0xCED7B8;   // "unit_command_Icon"
constexpr u32 kText_unit_name_Text = 0xCED824;   // "unit_name_Text"
constexpr u32 kText_unit_payload_Icon = 0xCED7F8;   // "unit_payload_Icon"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(0xE188A8);
inline Ref<Object_11>& g_E188D8 = global<Ref<Object_11>>(0xE188D8);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(0xE198C4);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA6750, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline char* memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<char*>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline bool Unit_IsSelectableForControl(Word self, Word edx_, Word a1) { return callRegisters<bool>(0x645060, self, edx_, {a1}); }
inline s32 InGameHudRoot_SetControlledUnit(Word self, Word a1) { return call<s32>(0x645600, self, {a1}); }
inline s32 NativeStringPair_DestroyStorage(Word self) { return call<s32>(0x645FC0, self); }
inline s32 InGameHudRoot_PushControlledUnitInterface() { return call<s32>(0x647040, 0); }
inline s32 function_647540(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x647540, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_647AD0(Word self) { return callVia<s32>(k3_00647AD0, 0x647AD0, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
}
}
