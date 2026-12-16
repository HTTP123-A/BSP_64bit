// xsharedcd74b0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd74b0_lc4_types.h"

namespace game::xsharedcd74b0_lc4 {
constexpr u32 kFunction_CE0AF0 = 0xCE0AF0;
constexpr u32 kText_cGuiProgressbar = 0xD5CCDC;   // "cGuiProgressbar"
inline s32& g_F8BDD8 = global<s32>(0xF8BDD8);
inline Ref<TypeId>& g_F8BDDC = global<Ref<TypeId>>(0xF8BDDC);
inline s32& g_F8BDE0 = global<s32>(0xF8BDE0);
inline u8& g_F8BFE8 = global<u8>(0xF8BFE8);
inline s32& g_F8BFEC = global<s32>(0xF8BFEC);
inline s32& g_F8BFF0 = global<s32>(0xF8BFF0);
inline Ref<TypeId>& g_F8BFF4 = global<Ref<TypeId>>(0xF8BFF4);
inline s32& g_F8BFF8 = global<s32>(0xF8BFF8);
inline s32& g_F8BFFC = global<s32>(0xF8BFFC);
namespace exe {
inline s32 GuiIcon_TypeIdInit(Word self) { return call<s32>(0xAB3180, self); }
inline s32 GuiScrollbarPool_Construct(Word self) { return call<s32>(0xAC8240, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
