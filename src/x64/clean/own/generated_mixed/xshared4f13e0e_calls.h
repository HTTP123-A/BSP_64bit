// xshared4f13e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4f13e0e_types.h"

namespace game::xshared4f13e0e {
inline Ref<Object_7>& g_E198AC = global<Ref<Object_7>>(0xE198AC);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline bool STL_NativeStringVector_Buy(Word self, Word a1) { return call<bool>(0x432090, self, {a1}); }
inline s32 STL_NativeStringRange_DestroyDispatch(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x432360, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline bool function_441B20(Word self, Word a1) { return callVia<bool>(k3_00441B20, 0x441B20, self, {a1}); }
inline s32 NativeDword_MoveRange(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00467D90, 0x467D90, 0, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVector_Clear(Word self) { return call<s32>(0x468AF0, self); }
inline s32 STL_NativeStringRange_AssignDispatch(Word a1, Word a2, Word a3) { return call<s32>(0x48F400, 0, {a1, a2, a3}); }
inline s32 STL_CheckedNativeStringVector_Clear(Word self) { return call<s32>(0x498FF0, self); }
inline s32 SpawnPoint_Destruct(Word self) { return callVia<s32>(k3_004F19A0, 0x4F19A0, self); }
inline s32 function_4F54A0(Word a1, Word a2, Word a3) { return call<s32>(0x4F54A0, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x505AD0, self, {a1, a2, a3}); }
inline s32 TacticalLibraryPreview_OnModelLoaded(Word self, Word a1, Word a2) { return call<s32>(0x5072C0, self, {a1, a2}); }
inline s32 ShipCamera_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x5193B0, self, {a1}); }
inline s32 Landscape_Destruct(Word self) { return call<s32>(0x8828E0, self); }
}
}
