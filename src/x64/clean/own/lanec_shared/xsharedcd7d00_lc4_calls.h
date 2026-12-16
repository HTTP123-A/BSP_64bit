// xsharedcd7d00_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd7d00_lc4_types.h"

namespace game::xsharedcd7d00_lc4 {
constexpr u32 kFunction_CE0D90 = 0xCE0D90;
constexpr u32 kText_cMesh = 0xD62D58;   // "cMesh"
inline u8& g_108FFE8 = global<u8>(0x108FFE8);
inline s32& g_108FFEC = global<s32>(0x108FFEC);
inline s32& g_108FFF0 = global<s32>(0x108FFF0);
inline s32& g_108FFF4 = global<s32>(0x108FFF4);
inline s32& g_109DB84 = global<s32>(0x109DB84);
namespace exe {
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, 0xBEA780, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline Object_1* TypeId_GetCounterSingleton(Word self) { return callVia<Object_1*>(k3_006FAC20, 0x6FAC20, self); }
}
}
