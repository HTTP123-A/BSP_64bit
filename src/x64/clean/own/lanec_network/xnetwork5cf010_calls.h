// xnetwork5cf010_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5cf010_types.h"

namespace game::xnetwork5cf010 {
constexpr u32 kFunction_4C8B30 = 0x4C8B30;
constexpr u32 kFunction_NativeStringList_DestroyStorage = 0x4D2640;
inline u8& g_E1AE75 = global<u8>(0xE1AE75);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline Object_21* PooledStringList_AllocateSentinel() { return call<Object_21*>(0x4C3020, 0); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 STL_ChatOverlayList_DestroyNodeValue(Word self) { return call<s32>(0x5CF0F0, self); }
inline s32 STL_ChatHistoryList_DestroyNodeValue(Word self) { return call<s32>(0x5CF180, self); }
inline s32 ChatOverlayLine_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005CF460, 0x5CF460, self, {a1}); }
inline s32 ChatHistoryLine_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005CF4F0, 0x5CF4F0, self, {a1}); }
inline s32 function_5DEE40(Word self, Word a1) { return callVia<s32>(k3_005DEE40, 0x5DEE40, self, {a1}); }
}
}
