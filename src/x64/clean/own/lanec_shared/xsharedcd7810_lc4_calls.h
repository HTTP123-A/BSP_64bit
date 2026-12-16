// xsharedcd7810_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd7810_lc4_types.h"

namespace game::xsharedcd7810_lc4 {
constexpr u32 kFunction_CE0B80 = 0xCE0B80;
constexpr u32 kText_MwParticleSystem = 0xD5DA3C;   // "MwParticleSystem"
inline s32& g_F8C284 = global<s32>(0xF8C284);
inline u8& g_F8D2CC = global<u8>(0xF8D2CC);
inline s32& g_F8D308 = global<s32>(0xF8D308);
inline s32& g_F8D30C = global<s32>(0xF8D30C);
inline Ref<TypeId>& g_F8D310 = global<Ref<TypeId>>(0xF8D310);
inline s32& g_F8D314 = global<s32>(0xF8D314);
inline s32& g_F8D318 = global<s32>(0xF8D318);
inline s32& g_1090034 = global<s32>(0x1090034);
inline Ref<TypeId>& g_1090038 = global<Ref<TypeId>>(0x1090038);
inline s32& g_109003C = global<s32>(0x109003C);
namespace exe {
inline s32 TypeInfo_Initialize3dObject(Word self) { return call<s32>(0xB74F90, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
