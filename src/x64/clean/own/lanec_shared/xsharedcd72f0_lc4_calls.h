// xsharedcd72f0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd72f0_lc4_types.h"

namespace game::xsharedcd72f0_lc4 {
constexpr u32 kFunction_CE0AB0 = 0xCE0AB0;
constexpr u32 kText_cGuiSection = 0xD5C8D8;   // "cGuiSection"
inline s32& g_F8BC88 = global<s32>(0xF8BC88);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(0xF8BC8C);
inline u8& g_F8BEA8 = global<u8>(0xF8BEA8);
inline s32& g_F8BEE4 = global<s32>(0xF8BEE4);
inline s32& g_F8BEE8 = global<s32>(0xF8BEE8);
inline Ref<TypeId>& g_F8BEEC = global<Ref<TypeId>>(0xF8BEEC);
inline s32& g_F8BEF0 = global<s32>(0xF8BEF0);
namespace exe {
inline s32 GuiElement_TypeIdInit(Word self) { return call<s32>(0xAA8200, self); }
inline s32 GuiSectionPool_Construct(Word self) { return call<s32>(0xABEE60, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
