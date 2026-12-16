// xscenecd7d30_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenecd7d30_lc3_types.h"

namespace game::xscenecd7d30_lc3 {
constexpr u32 kText_c3dNode = 0xD62C7C;   // "c3dNode"
constexpr u32 kText_cCamera = 0xD62CE4;   // "cCamera"
inline u8& g_108FF54 = global<u8>(0x108FF54);
inline s32& g_108FF90 = global<s32>(0x108FF90);
inline Ref<TypeId>& g_108FF94 = global<Ref<TypeId>>(0x108FF94);
inline s32& g_108FF98 = global<s32>(0x108FF98);
inline u8& g_108FF9C = global<u8>(0x108FF9C);
inline s32& g_108FFA0 = global<s32>(0x108FFA0);
inline s32& g_108FFA4 = global<s32>(0x108FFA4);
inline Ref<TypeId>& g_108FFA8 = global<Ref<TypeId>>(0x108FFA8);
inline s32& g_108FFAC = global<s32>(0x108FFAC);
inline Ref<TypeId>& g_109DB84 = global<Ref<TypeId>>(0x109DB84);
namespace exe {
inline s32 TypeInfo_Initialize3dNode(Word self) { return call<s32>(0xB6F110, self); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, 0xBEA780, self); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return callVia<Object_1*>(k3_006FAC20, 0x6FAC20, self); }
}
}
