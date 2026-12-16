// xmenu549c30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu549c30e_types.h"

namespace game::xmenu549c30e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = 0x415270;
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kTable_BriefingScreen = 0xCEB110;   // table of functions
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_MainMenuCommandOwner = 0xCEDFDC;   // table of functions
constexpr u32 kTable_MainMenuCommandOwner_ = 0xCEDFC4;   // table of functions
constexpr u32 kTable_MainMenuCommandOwner__ = 0xCEDFA4;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_5>& g_E198AC = global<Ref<Object_5>>(0xE198AC);
inline Ref<Object_12>& g_E198B4 = global<Ref<Object_12>>(0xE198B4);
inline Ref<Object_16>& g_E198B8 = global<Ref<Object_16>>(0xE198B8);
inline Ref<Object_17>& g_E198C4 = global<Ref<Object_17>>(0xE198C4);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_20* LegacySboString_AllocateBytes(Word a1) { return callVia<Object_20*>(k3_00408B60, 0x408B60, 0, {a1}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 function_549850(Word self) { return call<s32>(0x549850, self); }
inline s32 function_54A430(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x54A430, self, edx_, {a1, a2, a3, a4}); }
inline Object_20* function_54A570(Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_0054A570, 0x54A570, 0, {a1, a2, a3}); }
inline s32 function_54A590(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0054A590, 0x54A590, 0, {a1, a2, a3}); }
inline s32 function_54A5C0(Word a1, Word a2, Word a3) { return call<s32>(0x54A5C0, 0, {a1, a2, a3}); }
inline s32 function_54A810(Word a1, Word a2, Word a3) { return call<s32>(0x54A810, 0, {a1, a2, a3}); }
inline s32 NativeString_AppendByte(Word self, Word a1) { return callVia<s32>(k3_0054AA70, 0x54AA70, self, {a1}); }
inline s32 function_54AB10(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x54AB10, self, {a1, a2, a3}); }
inline Object_20* function_54AB90(Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_0054AB90, 0x54AB90, 0, {a1, a2, a3}); }
inline Object_20* function_54ACA0(Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_0054ACA0, 0x54ACA0, 0, {a1, a2, a3}); }
inline s32 function_54AD00(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x54AD00, self, {a1, a2, a3}); }
inline s32 function_54AD60() { return callVia<s32>(k3_0054AD60, 0x54AD60, 0); }
inline s32 function_54ADD0() { return callVia<s32>(k3_0054ADD0, 0x54ADD0, 0); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
}
}
