// xsharedcd72a0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedcd72a0_lc4_types.h"

namespace game::xsharedcd72a0_lc4 {
constexpr u32 kText_cGuiCurve = 0xD5C7DC;   // "cGuiCurve"
inline s32& g_F8BC88 = global<s32>(0xF8BC88);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(0xF8BC8C);
inline u8& g_F8BE58 = global<u8>(0xF8BE58);
inline s32& g_F8BE94 = global<s32>(0xF8BE94);
inline s32& g_F8BE98 = global<s32>(0xF8BE98);
inline Ref<TypeId>& g_F8BE9C = global<Ref<TypeId>>(0xF8BE9C);
inline s32& g_F8BEA0 = global<s32>(0xF8BEA0);
namespace exe {
inline s32 GuiElement_TypeIdInit(Word self) { return call<s32>(0xAA8200, self); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
