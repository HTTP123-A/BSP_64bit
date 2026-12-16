// xmenu66cc80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu66cc80e_types.h"

namespace game::xmenu66cc80e {
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kTable_HudSupportManagerScreen = 0xCF6B44;   // table of functions
constexpr u32 kTable_HudSupportManagerScreen_ = 0xCF6544;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kText_FE_initial = 0xCF6DB8;   // "FE_initial"
constexpr u32 kText_GUI_binoculars = 0xCEC9E8;   // "GUI_binoculars"
constexpr u32 kText_Main_Listbox = 0xCEB334;   // "Main_Listbox"
constexpr u32 kText_TacticalSheetGui = 0xCF6D14;   // "TacticalSheetGui"
inline Ref<Object_62>& g_E188A8 = global<Ref<Object_62>>(0xE188A8);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<Object_58>& g_F8BBF4 = global<Ref<Object_58>>(0xF8BBF4);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
namespace exe {
inline bool InputAction_HasDeviceQuery1C(Word self) { return call<bool>(0xA92090, self); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiListbox*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetAlphaRecursive(Word self, Word a1) { return call<s32>(0xAA8610, self, {a1}); }
inline s32 RenderService_GetTransition(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB0CFC0, self, {a1, a2, a3}); }
inline s32 RenderService_SetTransition(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B0D6A0, 0xB0D6A0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline InGameInterface* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<InGameInterface*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline s32 GameSettings_GetSingleton(Word self) { return call<s32>(0x424C40, self); }
inline InGameInterface* GameTuning_GetSingleton(Word self) { return call<InGameInterface*>(0x42E740, self); }
inline s32 function_4870F0() { return call<s32>(0x4870F0, 0); }
inline s32 ControlledListener_Publish(Word self) { return callVia<s32>(k3_004BCA80, 0x4BCA80, self); }
inline Object_48* InputManager_GetSingleton(Word self) { return call<Object_48*>(0x4BEC00, self); }
inline s32 Singleton_Destroy(Word self) { return call<s32>(0x4C0EF0, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 function_4C1630() { return call<s32>(0x4C1630, 0); }
inline s32 function_4E79F0() { return call<s32>(0x4E79F0, 0); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 HudWeaponGroupScreen_Update(Word self) { return call<s32>(0x5484F0, self); }
inline Object_38* function_5828E0() { return call<Object_38*>(0x5828E0, 0); }
inline s32 function_59FD60() { return call<s32>(0x59FD60, 0); }
inline bool InputManager_IsActionEnabled(Word a1) { return callVia<bool>(k3_00606250, 0x606250, 0, {a1}); }
inline InGameInterface* InGameHudRoot_ForceSelectUnit(Word self, Word edi_) { return callWith<InGameInterface*>(0x6485A0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 function_659350() { return call<s32>(0x659350, 0); }
inline s32 function_6593A0() { return call<s32>(0x6593A0, 0); }
inline s32 function_659480() { return call<s32>(0x659480, 0); }
inline s32 function_659550() { return call<s32>(0x659550, 0); }
inline s32 function_6595C0() { return call<s32>(0x6595C0, 0); }
inline s32 function_659630() { return call<s32>(0x659630, 0); }
inline s32 function_6596A0() { return call<s32>(0x6596A0, 0); }
inline s32 function_6596C0() { return call<s32>(0x6596C0, 0); }
inline s32 function_659760() { return call<s32>(0x659760, 0); }
inline Object_35* function_659B40() { return call<Object_35*>(0x659B40, 0); }
inline Object_34* function_659B90() { return call<Object_34*>(0x659B90, 0); }
inline Object_36* function_659EB0() { return call<Object_36*>(0x659EB0, 0); }
inline Object_37* function_659F40() { return call<Object_37*>(0x659F40, 0); }
inline Object_39* function_659F90() { return call<Object_39*>(0x659F90, 0); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_664450(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x664450, self, {a1, a2, a3, a4, a5}); }
inline s32 function_66CC80(Word self, Word a1) { return callVia<s32>(k3_0066CC80, 0x66CC80, self, {a1}); }
inline s32 function_66DC90(Word self, Word a1) { return callVia<s32>(k3_0066DC90, 0x66DC90, self, {a1}); }
inline s32 HudSupportManagerScreen_RefreshView(Word self) { return call<s32>(0x670020, self); }
inline s32 HudBinoculars_UpdateViewAndRecentre(Word self, Word a1) { return call<s32>(0x67C0E0, self, {a1}); }
inline bool InGameInterface_ApplyPendingLevelChange(Word self) { return callVia<bool>(k3_0068A9C0, 0x68A9C0, self); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline s32 UnitInstance_IssueOrder(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x816A40, self, {a1, a2, a3}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
}
}
