// xmenu648060e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu648060e_types.h"

namespace game::xmenu648060e {
constexpr u32 kFunction_RefCountedHandle_InitializeSlot = 0x415680;
constexpr u32 kFunction_RefCountedHandle_Release = 0x41DE40;
constexpr u32 kTable_HudPeriscopeScreen = 0xCF639C;   // table of functions
constexpr u32 kTable_HudPeriscopeScreen_ = 0xCF6384;   // table of functions
constexpr u32 kTable_LandStateObserverVector = 0xCF5C94;   // table of functions
constexpr u32 kTable_Unknown = 0xCF5E30;   // table of functions
constexpr u32 kText_Periscope_Model = 0xCF6480;   // "Periscope_Model"
constexpr u32 kText_Tavcso_Model = 0xCEC9F8;   // "Tavcso_Model"
constexpr u32 kText_fe = 0xCF5AC4;   // "fe/"
constexpr u32 kText_gui = 0xCF5AC8;   // "gui/"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_E188D8 = global<s32>(0xE188D8);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(0xE198C4);
inline Ref<AwardTable>& g_E19900 = global<Ref<AwardTable>>(0xE19900);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline Object_25* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_25*>(0xAA7E00, self, {a1, a2}); }
inline InGameHudTicker* GuiTimedEntry_GetOrCreate(Word self, Word ebx_, Word a1) { return callWith<InGameHudTicker*>(0xAA8B00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 GUI_SetStateTexture(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB44B0, 0xAB44B0, self, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 InGameHudTicker_SetRange(Word self, Word a1, Word a2) { return call<s32>(0xAC2F20, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 String_ReplaceSubstrings(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4CAD40, self, {a1, a2, a3}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline s32 Game_SetViewFov(Word self, Word a1, Word a2) { return callVia<s32>(k3_004DC940, 0x4DC940, self, {a1, a2}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 HudScreen2E_SetViewCentre(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5454B0, self, {a1, a2, a3}); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return call<s32>(0x5470C0, self); }
inline s32 InGameHudRootScreen_GetSelectedListUnit(Word self) { return callVia<s32>(k3_00644A60, 0x644A60, self); }
inline s32 InGameHudRoot_SetControlledUnit(Word self, Word a1) { return call<s32>(0x645600, self, {a1}); }
inline s32 InGameHudRootScreen_ClampSelection(Word self) { return call<s32>(0x645710, self); }
inline s32 NativeStringPair_DestroyStorage(Word self) { return call<s32>(0x645FC0, self); }
inline s32 InGameHudRoot_PushControlledUnitInterface() { return call<s32>(0x647040, 0); }
inline s32 STL_Vector_Erase(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x647CA0, self, {a1, a2, a3}); }
inline s32 InGameHudRootScreen_RebuildUnitLists(Word self) { return call<s32>(0x648290, self); }
inline s32 function_648A20(Word self, Word a1) { return call<s32>(0x648A20, self, {a1}); }
inline s32 HudPeriscopeScreen_AttachUnit(Word self) { return call<s32>(0x650210, self); }
inline s32 HudPeriscopeScreen_DetachUnit(Word self) { return callVia<s32>(k3_006506E0, 0x6506E0, self); }
inline s32 HudUnitView_EnsureSubmarineCamera(Word self) { return callVia<s32>(k3_00651370, 0x651370, self); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline String* AwardTable_CopyRecordBuffer14(Word self, Word a1, Word a2) { return callVia<String*>(k3_006B9F70, 0x6B9F70, self, {a1, a2}); }
inline String* AwardTable_CopyRecordBuffer00(Word self, Word a1, Word a2) { return call<String*>(0x6B9FD0, self, {a1, a2}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
}
}
