// xmenu646350_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu646350_types.h"

namespace game::xmenu646350 {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(0xE198C4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 SubmarineCamera_SelectMode(Word self, Word a1) { return call<s32>(0x42CB70, self, {a1}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, 0x465080, self, {a1, a2}); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 HudBinoculars_UpdateView(Word self, Word a1) { return call<s32>(0x51F330, self, {a1}); }
inline s32 HudScreen2E_SetViewCentre(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5454B0, self, {a1, a2, a3}); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return call<s32>(0x5470C0, self); }
inline s32 HudWeaponGroupScreen_Update(Word self) { return call<s32>(0x5484F0, self); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return call<s32>(0x549260, self, {a1, a2}); }
inline s32 function_644680(Word self) { return call<s32>(0x644680, self); }
inline s32 NativeStringPair_DestroyStorage(Word self) { return call<s32>(0x645FC0, self); }
inline s32 STL_Copy_NativeStringPair(Word a1, Word a2, Word a3) { return call<s32>(0x6462A0, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward_NativeStringPair(Word a1, Word a2, Word a3) { return call<s32>(0x646350, 0, {a1, a2, a3}); }
inline s32 NativeStringPair_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00646E20, 0x646E20, self, {a1}); }
inline s32 STL_Fill_NativeStringPair(Word a1, Word a2, Word a3) { return call<s32>(0x646F20, 0, {a1, a2, a3}); }
inline s32 function_647270(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x647270, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_6473E0() { return callVia<s32>(k3_006473E0, 0x6473E0, 0); }
inline s32 function_6474C0(Word a1, Word a2, Word a3) { return call<s32>(0x6474C0, 0, {a1, a2, a3}); }
inline s32 function_647AA0(Word a1, Word a2) { return callVia<s32>(k3_00647AA0, 0x647AA0, 0, {a1, a2}); }
inline s32 function_647B20(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00647B20, 0x647B20, self, {a1, a2, a3}); }
inline s32 function_647D80(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x647D80, self, {a1, a2, a3}); }
inline s32 HudShipView_UpdateViewInput(Word self, Word a1) { return call<s32>(0x64A400, self, {a1}); }
inline s32 SessionMessage148_Construct(Word self) { return callVia<s32>(k3_0064A820, 0x64A820, self); }
inline s32 HudUnitOrder_UpdateIntegratedControls(Word self, Word a1) { return call<s32>(0x64B870, self, {a1}); }
inline s32 HudPeriscopeScreen_AttachUnit(Word self) { return call<s32>(0x650210, self); }
inline s32 SubmarineCamera_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x6508F0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline s32 function_812960(Word self) { return callVia<s32>(k3_00812960, 0x812960, self); }
inline s32 Unit_TorpedoStockTotal(Word self) { return call<s32>(0x815850, self); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
}
}
