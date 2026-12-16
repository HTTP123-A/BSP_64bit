// xmenucd73f0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenucd73f0_lc3_types.h"

namespace game::xmenucd73f0_lc3 {
constexpr u32 kFunction_GuiGroupPool_DestroyGlobal = 0xCE0AE0;
constexpr u32 kText_cGuiLayer = 0xD5CB0C;   // "cGuiLayer"
inline s32& g_F8BC88 = global<s32>(0xF8BC88);
inline Ref<TypeId>& g_F8BC8C = global<Ref<TypeId>>(0xF8BC8C);
inline u8& g_F8BF48 = global<u8>(0xF8BF48);
inline s32& g_F8BF88 = global<s32>(0xF8BF88);
inline s32& g_F8BF8C = global<s32>(0xF8BF8C);
inline Ref<TypeId>& g_F8BF90 = global<Ref<TypeId>>(0xF8BF90);
inline s32& g_F8BF94 = global<s32>(0xF8BF94);
namespace exe {
inline s32 GuiElement_TypeIdInit(Word self) { return call<s32>(0xAA8200, self); }
inline s32 GuiGroupPool_Construct(Word self) { return call<s32>(0xAC7410, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline Object_2* TypeId_GetCounterSingleton(Word self) { return callVia<Object_2*>(k3_006FAC20, 0x6FAC20, self); }
}
}
