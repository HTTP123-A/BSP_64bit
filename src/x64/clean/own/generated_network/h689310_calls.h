#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h689310_types.h"

namespace game::h689310 {
inline u8& g_E08701 = global<u8>(0xE08701);
inline Ref<OnlineService>& g_F8A2FC = global<Ref<OnlineService>>(0xF8A2FC);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return call<s32>(0x4B3FC0, 0, {a1, a2, a3}); }
inline s32 OnlinePlayerInfo_Assign(Word self, Word a1) { return callVia<s32>(k3_006883B0, 0x6883B0, self, {a1}); }
inline s32 STL_List_ClearStrings(Word self) { return call<s32>(0x688780, self); }
}
}
