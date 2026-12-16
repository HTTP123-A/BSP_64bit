// xmenu543bb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu543bb0e_types.h"

namespace game::xmenu543bb0e {
constexpr u32 kTable_HudScreen2E = 0xCEDF1C;   // table of functions
constexpr u32 kTable_HudWeaponGroupArray = 0xCEDDA0;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_psT = 0xCEDF34;   // "psT"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_30>& g_E198AC = global<Ref<Object_30>>(0xE198AC);
inline Ref<Object_37>& g_E198B4 = global<Ref<Object_37>>(0xE198B4);
inline Ref<Object_42>& g_E198B8 = global<Ref<Object_42>>(0xE198B8);
inline Ref<Object_40>& g_E198C4 = global<Ref<Object_40>>(0xE198C4);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 GuiWidget_DeleteTimedEntry(Word self, Word ebx_, Word a1) { return callWith<s32>(0xAA8B80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 NativeStringVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00426520, 0x426520, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline u32 function_5416D0(Word self) { return call<u32>(0x5416D0, self); }
inline u32 function_541730(Word self) { return call<u32>(0x541730, self); }
inline u32 TMPL_IntBoolPair_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<u32>(0x542200, self, edx_, {a1, a2, a3, a4}); }
inline u32 TMPL_IntBoolPair_UninitCopy_542230(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<u32>(0x542230, self, edx_, {a1, a2, a3, a4}); }
inline u32 TMPL_Pod8_Fill(Word a1, Word a2, Word a3) { return call<u32>(0x542BB0, 0, {a1, a2, a3}); }
inline u32 TMPL_Pod8_Fill_542BE0(Word a1, Word a2, Word a3) { return call<u32>(0x542BE0, 0, {a1, a2, a3}); }
inline s32 TMPL_Pod8_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x543050, 0, {a1, a2, a3}); }
inline s32 TMPL_Pod8_CopyBackward_5430A0(Word a1, Word a2, Word a3) { return call<s32>(0x5430A0, 0, {a1, a2, a3}); }
inline u32 function_5432F0(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x5432F0, self, {a1, a2, a3}); }
inline u32 function_543330(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x543330, self, {a1, a2, a3}); }
inline u32 function_5438E0(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x5438E0, self, {a1, a2, a3}); }
inline u32 function_543910(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x543910, self, {a1, a2, a3}); }
inline s32 function_543AD0() { return callVia<s32>(k3_00543AD0, 0x543AD0, 0); }
inline s32 function_543B40() { return callVia<s32>(k3_00543B40, 0x543B40, 0); }
inline s32 TMPL_ByteSboPair_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00543C20, 0x543C20, self, edx_, {a1, a2}); }
inline Object_3* TMPL_ByteSboPair_Copy(Word a1, Word a2, Word a3) { return callVia<Object_3*>(k3_00543CA0, 0x543CA0, 0, {a1, a2, a3}); }
inline s32 HudWeaponGroupEntryA_Destruct(Word self) { return call<s32>(0x545550, self); }
inline s32 HudWeaponGroupEntryB_Destruct(Word self) { return call<s32>(0x545600, self); }
inline s32 TMPL_PtrArray_Resize(Word self, Word a1) { return call<s32>(0x545FE0, self, {a1}); }
inline s32 TMPL_PtrArray_Resize_546030(Word self, Word a1) { return call<s32>(0x546030, self, {a1}); }
inline s32 HudWeaponGroupArray_Resize(Word self, Word a1) { return call<s32>(0x5467B0, self, {a1}); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return call<s32>(0x549260, self, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
}
}
