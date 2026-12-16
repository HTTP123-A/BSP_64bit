// xsharedcd9120_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd9120_lc4_types.h"

namespace game::xsharedcd9120_lc4 {
constexpr u32 kText_cShaderAnimTextureSource = 0xD79B38;   // "cShaderAnimTextureSource"
constexpr u32 kText_cShaderTextureSource = 0xD79B20;   // "cShaderTextureSource"
inline Ref<TypeId>& g_F8D428 = global<Ref<TypeId>>(0xF8D428);
inline Ref<TypeId>& g_F8D42C = global<Ref<TypeId>>(0xF8D42C);
inline u8& g_109E9C0 = global<u8>(0x109E9C0);
inline u8& g_109E9C1 = global<u8>(0x109E9C1);
inline s32& g_109E9C4 = global<s32>(0x109E9C4);
inline Ref<TypeId>& g_109E9C8 = global<Ref<TypeId>>(0x109E9C8);
inline Ref<TypeId>& g_109E9CC = global<Ref<TypeId>>(0x109E9CC);
inline s32& g_109E9D0 = global<s32>(0x109E9D0);
inline s32& g_109E9D4 = global<s32>(0x109E9D4);
inline s32& g_109E9D8 = global<s32>(0x109E9D8);
inline Ref<TypeId>& g_109E9DC = global<Ref<TypeId>>(0x109E9DC);
inline Ref<TypeId>& g_109E9E0 = global<Ref<TypeId>>(0x109E9E0);
inline s32& g_109E9E4 = global<s32>(0x109E9E4);
inline s32& g_109EA00 = global<s32>(0x109EA00);
inline s32& g_109EA04 = global<s32>(0x109EA04);
inline s32& g_109EA08 = global<s32>(0x109EA08);
namespace exe {
inline s32 TypeInfo_InitializeShaderDataSource(Word self) { return callVia<s32>(k3_00B19C70, 0xB19C70, self); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
