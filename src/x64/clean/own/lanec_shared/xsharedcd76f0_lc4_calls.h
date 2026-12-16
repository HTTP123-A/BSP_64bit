// xsharedcd76f0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd76f0_lc4_types.h"

namespace game::xsharedcd76f0_lc4 {
constexpr u32 kFunction_CE0B40 = 0xCE0B40;
constexpr u32 kText_cGuiClipBox = 0xD5D0E4;   // "cGuiClipBox"
inline s32& g_F8BC88 = global<s32>(0xF8BC88);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(0xF8BC8C);
inline u8& g_F8C138 = global<u8>(0xF8C138);
inline s32& g_F8C174 = global<s32>(0xF8C174);
inline s32& g_F8C178 = global<s32>(0xF8C178);
inline Ref<TypeId>& g_F8C17C = global<Ref<TypeId>>(0xF8C17C);
inline s32& g_F8C180 = global<s32>(0xF8C180);
namespace exe {
inline s32 GuiElement_TypeIdInit(Word self) { return call<s32>(0xAA8200, self); }
inline s32 GuiFrameBoxPool_Construct(Word self) { return call<s32>(0xACFF70, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
