// xmenu667fb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu667fb0e_types.h"

namespace game::xmenu667fb0e {
constexpr u32 kTable_ShipyardStockRecord = 0xCF69A8;   // table of functions
constexpr u32 kText_InferiorFailure = 0xCF0B74;   // "InferiorFailure"
inline Ref<Object_36>& g_E188A8 = global<Ref<Object_36>>(0xE188A8);
inline Ref<UnitInstance>& g_E188D8 = global<Ref<UnitInstance>>(0xE188D8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE520, self, edx_, {a1, a2}); }
inline s32 function_5A0B80(Word self) { return call<s32>(0x5A0B80, self); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, 0x5AAAF0, self, {a1}); }
inline s32 function_654F20(Word self) { return call<s32>(0x654F20, self); }
inline s32 function_659400(Word self, Word a1) { return call<s32>(0x659400, self, {a1}); }
inline Object_39* STL_List_BuyNode(Word a1, Word a2, Word a3) { return call<Object_39*>(0x659AA0, 0, {a1, a2, a3}); }
inline Object_46* STL_Tree_Find(Word self, Word a1, Word a2) { return call<Object_46*>(0x65B160, self, {a1, a2}); }
inline s32 function_65CE20(Word self, Word a1) { return call<s32>(0x65CE20, self, {a1}); }
inline s32 function_662A70(Word self, Word a1) { return call<s32>(0x662A70, self, {a1}); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6649D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x6649D0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_664AF0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x664AF0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_664C10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x664C10, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_664D30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x664D30, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_664E50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x664E50, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_4* function_665AE0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_4*>(0x665AE0, self, {a1, a2, a3, a4}); }
inline s32 function_665D20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00665D20, 0x665D20, self, {a1, a2, a3, a4, a5}); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x84D560, self, {a1, a2, a3}); }
inline float UnitInstance_GetHealth(Word self) { return callFloat(0x923BE0, self); }
}
}
