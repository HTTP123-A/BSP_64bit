// xmenu51f830e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu51f830e_types.h"

namespace game::xmenu51f830e {
constexpr u32 kTable_CheatMenuScreen = 0xCECA24;   // table of functions
constexpr u32 kTable_ObserverHandle = 0xCE74FC;   // table of functions
constexpr u32 kText_CheatMenu = 0xCECA18;   // "_CheatMenu"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_8>& g_E198C4 = global<Ref<Object_8>>(0xE198C4);
namespace exe {
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 CameraMover_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042F650, 0x42F650, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline BSP* ShipCamera_ConstructBase(Word self) { return callVia<BSP*>(k3_00519290, 0x519290, self); }
inline s32 HudBinoculars_BindUnit(Word self, Word a1) { return call<s32>(0x51E730, self, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return call<s32>(0x51E8E0, self); }
inline Object_3* DebugRenderFlags_GetSingleton(Word self) { return call<Object_3*>(0x51F520, self); }
inline s32 Direction_ToPitchYaw(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x521370, self, edx_, {a1}); }
inline s32 TMPL_PtrFloatHeap_PushHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00521D40, 0x521D40, self, edx_, {a1, a2, a3}); }
inline s32 TMPL_PtrFloat_Med3(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00522CF0, 0x522CF0, self, edx_, {a1}); }
inline s32 TMPL_PtrFloatHeap_AdjustHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00522D60, 0x522D60, self, edx_, {a1, a2, a3}); }
inline s32 TMPL_PtrFloat_Median(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00523740, 0x523740, self, edx_, {a1}); }
inline s32 DebugTextList_DestroyRows(Word self, Word ebx_) { return callWith<s32>(0x543E00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return call<s32>(0x5470C0, self); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return call<s32>(0x549260, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline u8 SzurkeNyil_ContainsUnit(Word self, Word a1) { return call<u8>(0x8DDF90, self, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x923870, self, {a1, a2, a3}); }
}
}
