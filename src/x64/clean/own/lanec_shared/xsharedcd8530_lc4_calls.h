// xsharedcd8530_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd8530_lc4_types.h"

namespace game::xsharedcd8530_lc4 {
constexpr u32 kFunction_CE0F10 = 0xCE0F10;
constexpr u32 kText_cQuadTreeNode = 0xD636B0;   // "cQuadTreeNode"
inline s32& g_108FF90 = global<s32>(0x108FF90);
inline Ref<TypeId>& g_108FF94 = global<Ref<TypeId>>(0x108FF94);
inline u8& g_10903DC = global<u8>(0x10903DC);
inline s32& g_10903E0 = global<s32>(0x10903E0);
inline s32& g_10903E4 = global<s32>(0x10903E4);
inline Ref<TypeId>& g_10903E8 = global<Ref<TypeId>>(0x10903E8);
inline s32& g_10903EC = global<s32>(0x10903EC);
namespace exe {
inline s32 TypeInfo_Initialize3dNode(Word self) { return call<s32>(0xB6F110, self); }
inline s32 Mit_PoolAllocator_404_32_Construct(Word self) { return call<s32>(0xB90680, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
