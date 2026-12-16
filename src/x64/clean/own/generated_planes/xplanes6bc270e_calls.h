// xplanes6bc270e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6bc270e_types.h"

namespace game::xplanes6bc270e {
constexpr u32 kText_Pl = 0xCF87D4;   // " Pl"
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_3>& g_F89A54 = global<Ref<Object_3>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_3>& g_F89AA8 = global<Ref<Object_3>>(0xF89AA8);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<s32>(k3_006BCD20, 0x6BCD20, self, edx_); }
inline s32 STL_List_BuyHeadNode() { return call<s32>(0x6BFA20, 0); }
inline s32 AirOps_FillSlot(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6C0F00, self, {a1, a2, a3}); }
inline s32 STL_List_Clear(Word self) { return call<s32>(0x6C1430, self); }
}
}
